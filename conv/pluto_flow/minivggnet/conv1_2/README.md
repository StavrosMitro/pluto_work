# MiniVGGNet conv1_2 Pluto flow

FP32 convolution with batch 32, 32 input channels, 32 output channels, a 32 × 32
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
| [dInput NCHW](dInput/NCHW/README.md) | 73 | 144 |
| [dInput FLAT](dInput/FLAT/README.md) | 77 | 147 |
| [dInput NHWC](dInput/NHWC/README.md) | 73 | 73 |
| [dWeights NCHW in Pluto order](dWeights_pluto_order/NCHW/README.md) | 18 | 18 |
| [dWeights NHWC in Pluto order](dWeights_pluto_order/NHWC/README.md) | 24 | 24 |
| [dWeights NCHW with reduction](dWeights_reduction_NCHW/README.md) | 71 | 180 |
| [dWeights FLAT with reduction](dWeights_reduction_flat/README.md) | 89 | 317 |
| Total | 624 | 1328 |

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

The harness times preparation separately from kernel execution. For dInput
unrolls, the harness reports weight rotation and packing in a separate interval. FLAT forward and
dInput record output compaction separately. `NOT_RUN` in the manifest is the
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
| dInput, all layouts | `dInput_<layout>=reference_mac`, `pad_dO_<layout>=reference_pad` |
| dWeights in Pluto order | `dWeights_<layout>=reference` |
| dWeights reduction NCHW | `dWeights_NCHW=reference_mac` |
| dWeights reduction FLAT | `dWeights_FLAT=reference_mac`, `pad_dWeights_FLAT=reference_pad` |

Pass the renames as `-Dold_symbol=new_symbol`. Set `FPGA` or `SPIKE` when
compiling the harness for the corresponding runtime. The harness defaults to
three datasets and accepts `-DDATASETS=1` for a shorter check.

## Board comparison pending

Compare load-only and alternating load/slide on the same planar register
blocks and VLEN. Since 2026-12-05 the planar variants load the `s_lo` tap and make the next two taps
with `vfslide1down`, as in conv2_2 and conv2_1, so that the three layers are measured with the same rule.
Before, the `s_lo + 2` tap was loaded instead of slid.

## Validation

All 11 Pluto outputs reproduced byte-for-byte from their recorded commands
and passed the host scalar-reference checks with three datasets per cell.
All 11 `simple.c` sources and 1,952 RVV variants compiled and linked with the
FPGA runtime. Spike passed 68 checks covering all cells at the target VLEN
values, including three additional checks with two active vector strips.
