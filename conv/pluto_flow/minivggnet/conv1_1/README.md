# MiniVGGNet conv1_1 Pluto flow

FP32 convolution with batch 32, 3 input channels, 32 output channels, a 32 × 32
output image and a 3 × 3 kernel. Input padding uses a one-element spatial halo.
NCHW and FLAT use KCRS weights. NHWC uses RSCK weights.

Each cell contains its scalar source, Pluto output, RVV lowering, generated
variants and a correctness harness. Its `pluto_command.txt` records the exact
invocation. The fused cell uses `--maxfuse`. The two dWeights reduction cells use
`--nointratileopt` to preserve the reduction axis used by the RVV lowering. All
cells use automatic tile sizing with a 2 MiB cache budget.

| Cell | Baseline RVV variants | Scheduled RVV variants |
| --- | ---: | ---: |
| [Forward NCHW](fwd/NCHW/README.md) | 55 | 144 |
| [Forward FLAT](fwd/FLAT/README.md) | 77 | 147 |
| [Forward NHWC](fwd/NHWC/README.md) | 67 | 67 |
| [Forward + ReLU NHWC](fwd_fused_conv_relu/NHWC/README.md) | 0 | 67 |
| [dWeights NCHW in Pluto order](dWeights_pluto_order/NCHW/README.md) | 9 | 9 |
| [dWeights NHWC in Pluto order](dWeights_pluto_order/NHWC/README.md) | 13 | 13 |
| [dWeights NCHW with reduction](dWeights_reduction_NCHW/README.md) | 46 | 124 |
| [dWeights FLAT with reduction](dWeights_reduction_flat/README.md) | 63 | 247 |
| Total | 330 | 818 |

Regenerate variants from this directory after updating the corresponding
`simple.c` sources.

```sh
python3 -B fwd/NCHW/generate_unrolls.py
python3 -B fwd/generate_unrolls.py
python3 -B generate_backward_unrolls.py
python3 -B generate_scheduled_unrolls.py
```

Register blocking targets VLEN 512, 1024, 2048 and 4096 and LMUL 1, 2, 4 and 8.
The generators keep maximal blocks within 32 vector registers and skip LMUL
values that would use at most half of a vector group on the relevant axis.
Scheduled kernels hoist vector configuration where possible. Planar spatial
kernels alternate input loads and slides. Other output-stationary kernels
use double buffering where supported. The dWeights reduction schedules group
dO loads and keep partial sums in vector registers until horizontal reduction.

The harness times padding separately from kernel execution. FLAT forward
also records output compaction separately. `NOT_RUN` in the manifest is the
initial board measurement status.

## Linking a harness

Compile the chosen `simple.c` or `rvv/*.c`, the cell's `harness/check.c` and
the cell's `scalar.c` as separate objects. Use `-fcommon` for their shared tensor
symbols and `-ffp-contract=fast` for the scalar reference. Apply the reference
renames only when compiling `scalar.c`.

| Cell | Scalar symbol renames |
| --- | --- |
| Forward NCHW | `fwd_NCHW=reference` |
| Forward FLAT | `fwd_FLAT=reference_mac` |
| Forward NHWC and Forward + ReLU NHWC | `forward_relu=reference` |
| dWeights in Pluto order | `dWeights_<layout>=reference` |
| dWeights reduction NCHW | `dWeights_NCHW=reference_mac` |
| dWeights reduction FLAT | `dWeights_FLAT=reference_mac`, `pad_dWeights_FLAT=reference_pad` |

Pass the renames as `-Dold_symbol=new_symbol`. Set `FPGA` or `SPIKE` when
compiling the harness for the corresponding runtime. The harness defaults to
three datasets and accepts `-DDATASETS=1` for a shorter check.

## Board comparison pending

Compare load-only and alternating load/slide on the same planar register
blocks and VLEN. Since 2026-12-05 the planar variants load the `s_lo` tap and make the next two taps
with `vfslide1down`, as in conv2_2, conv2_1 and conv1_2, so that the layers are measured with the same rule.
Before, the `s_lo + 2` tap was loaded instead of slid.

## Validation

All eight Pluto outputs reproduced byte-for-byte from their recorded commands
and passed the host scalar-reference checks with three datasets per cell.
All eight `simple.c` sources and 1,148 RVV variants compiled and linked with the
FPGA runtime. Spike passed 49 checks across all cells and target VLEN values,
including two additional checks with two active vector strips.
