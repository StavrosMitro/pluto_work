# MiniVGGNet fully connected Pluto flow

FP32 with batch 32. `fc1` maps 4,096 input features to 512 outputs and `fc2`
maps 512 input features to 100 outputs. The original weights use `W[c][k]`.

| Cell | RVV unrolls |
| --- | ---: |
| [fc1/dInput/NC_transposed](fc1/dInput/NC_transposed/README.md) | 6 |
| [fc1/dInput/W_packed](fc1/dInput/W_packed/README.md) | 54 |
| [fc1/dInput/W_strided](fc1/dInput/W_strided/README.md) | 54 |
| [fc1/dWeights/NC](fc1/dWeights/NC/README.md) | 54 |
| [fc1/fwd/NC](fc1/fwd/NC/README.md) | 54 |
| [fc1/fwd_fused_fc_relu/NC](fc1/fwd_fused_fc_relu/NC/README.md) | 54 |
| [fc2/dInput/NC_transposed](fc2/dInput/NC_transposed/README.md) | 6 |
| [fc2/dInput/W_packed](fc2/dInput/W_packed/README.md) | 54 |
| [fc2/dInput/W_strided](fc2/dInput/W_strided/README.md) | 54 |
| [fc2/dWeights/NC](fc2/dWeights/NC/README.md) | 22 |
| [fc2/fwd/NC](fc2/fwd/NC/README.md) | 22 |
| Total | 434 |

Each cell has the scalar kernel, the unmodified Pluto output, a readable RVV
lowering, generated variants, the exact Pluto command and a correctness
harness. Pluto chooses the schedules and tile sizes using a 2 MiB cache budget.
The forward + ReLU cell uses `--maxfuse` and applies ReLU after the MAC pass.

## dInput layouts

| Layout | Input gradient | Result | MAC operands |
| --- | --- | --- | --- |
| `W_strided` | `dO[n][k]` | `dI[n][c]` | Load a column of the original `W[c][k]` with `vlse32.v` |
| `W_packed` | `dO[n][k]` | `dI[n][c]` | Pack `WT[k][c]` and read it with `vle32.v` |
| `NC_transposed` | `dO_T[k][n]` | `dI_T[c][n]` | Broadcast a scalar from `W[c][k]` and load `dO_T` with `vle32.v` |

The first two layouts compute `dI = dO · Wᵀ`. The transposed layout computes
`dIᵀ = W · dOᵀ` directly. Its caller supplies the input gradient in the
transposed layout and receives the result in that layout.

Compare the strided and packed kernels with both the kernel time and total
time. Packed total time includes the separately timed `prepare_weights()`.
Rerun preparation whenever the forward weights are updated. The original
strided layout has no packing stage. Pluto gives the two `fc1` layouts
different column tile widths, 1,024 for strided and 512 for packed. A
comparison of the resulting kernels measures both layouts with their
respective Pluto schedules.

## Generating and checking variants

Run `python3 -B generate_unrolls.py` from this directory. The generator targets
VLEN 512, 1024, 2048 and 4096 and LMUL 1, 2, 4 and 8. Blocking keeps as many
independent output accumulators as possible within 32 vector registers. The
`reuse` schedule reserves one vector operand group. The `db` schedule
reserves two and loads the next reduction operand while applying the current
operand to the output block. Both reuse scalar and vector operands wherever
the same input feeds multiple accumulators.

Compile the selected kernel with its `harness/check.c`. Use `-fcommon` for
shared tensor symbols and `-ffp-contract=fast` for the FP32 comparisons. For a
host check, link the harness with `tiled.c`. On hardware, build the selected
RVV source and use `-DFPGA` for the harness with the FPGA runtime. The harness
reports the kernel and packing intervals separately. The manifests mark board
measurements as `NOT_RUN`.

## Validation

All 11 Pluto outputs reproduced byte-for-byte and passed host reference checks
with three datasets per cell. All 11 simple kernels and 434 unrolls compiled
and linked with the FPGA runtime. Spike passed 66 checks across the four target
VLEN values, including one non-integer FP32 multi-row block per cell. The
register allocation and maximal blocking factors were checked for every
generated variant.
