# MiniVGGNet Pluto operator flow

[Batch normalization](BATCHNORM.md)

## Max pooling

FP32 max-pooling with batch 32, 2 × 2 windows and stride 2. `pool1` has 32
channels and maps 32 × 32 to 16 × 16. `pool2` has 64 channels and maps
16 × 16 to 8 × 8.

The scalar inputs come from the corresponding TileMind cells. Pluto chooses
the new schedules and tiles using a 2 MiB cache budget, `--maxfuse` and
`--prevector`. Each cell records the exact command and keeps the raw output.

| Cell | Vector axis | Axis extent | RVV unrolls |
| --- | --- | ---: | ---: |
| [pool1/bwd/NCHW](pool1/bwd/NCHW/README.md) | `out_x` | 16 | 18 |
| [pool1/bwd/NHWC](pool1/bwd/NHWC/README.md) | `c` | 32 | 36 |
| [pool1/bwd/NHWC_to_NCHW](pool1/bwd/NHWC_to_NCHW/README.md) | `c` | 32 | 36 |
| [pool1/fwd/NCHW](pool1/fwd/NCHW/README.md) | `out_x` | 16 | 18 |
| [pool1/fwd/NCHW_to_NHWC](pool1/fwd/NCHW_to_NHWC/README.md) | `c` | 32 | 36 |
| [pool1/fwd/NHWC](pool1/fwd/NHWC/README.md) | `c` | 32 | 36 |
| [pool2/bwd/NCHW](pool2/bwd/NCHW/README.md) | `out_x` | 8 | 18 |
| [pool2/bwd/NHWC](pool2/bwd/NHWC/README.md) | `c` | 64 | 51 |
| [pool2/bwd/NHWC_to_NCHW](pool2/bwd/NHWC_to_NCHW/README.md) | `c` | 64 | 51 |
| [pool2/fwd/NCHW](pool2/fwd/NCHW/README.md) | `out_x` | 8 | 18 |
| [pool2/fwd/NCHW_to_NHWC](pool2/fwd/NCHW_to_NHWC/README.md) | `c` | 64 | 51 |
| [pool2/fwd/NHWC](pool2/fwd/NHWC/README.md) | `c` | 64 | 51 |
| Total | | | 420 |

## RVV lowering

Forward loads the four window positions in row-major order. It updates the
value and local index with the same strict `vmflt.vv` mask. This preserves
the first maximum on ties, the sign of a selected zero and the selected NaN
payload. Backward loads the pooled gradient and local index, reuses both for
four `vmseq.vi` and `vmerge.vvm` steps, then writes each input position once.

The NCHW and mixed layouts use the same strided memory operations as TileMind.
NHWC vectorizes across contiguous channels. The mixed forward writes NHWC
directly from NCHW input, and the matching backward reads NHWC and writes NCHW.

## Generating and checking variants

Run `python3 -B generate_unrolls.py` from this directory. The generator targets
VLEN 512, 1024, 2048 and 4096 and checks LMUL 1, 2, 4 and 8. A layout can skip
a larger LMUL when its axis would occupy at most half of the vector group.
The unrolls group independent windows under the 32-register limit and hoist
`vsetvli`. Forward groups the running value and index for each strip.
Backward groups gradient and index loads and reuses a zero vector.

To check the Pluto output on a host, compile `harness/check.c` with `tiled.c`.
For FPGA, build the selected RVV source with the same harness, `-DFPGA` and
the FPGA runtime. The harness compares full arrays and exercises distinct
values, ties, signed zeros, infinities and NaNs. It checks all four writes per
backward window, including zeroes. The manifests mark board measurements
`NOT_RUN`.

## Validation

All 12 Pluto outputs reproduced byte-for-byte from their recorded commands
and passed the host reference checks. All 12 simple kernels and 420 generated
variants compiled and linked with the FPGA runtime. Spike passed 60 checks
across the 12 cells and four target VLEN values. Each check used three
datasets and compared values bit-for-bit and forward argmax indices exactly.
