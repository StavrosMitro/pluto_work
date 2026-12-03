# MiniVGGNet batch normalization with Pluto

Training forward and full backward for all five batchnorm layers, with
batch 32. `bn1_bn2` shares a 32-channel, 1,024-position kernel and
`bn3_bn4` shares a 64-channel, 256-position kernel. These two shapes use
NCHW and NHWC. `bn5` uses NC with 512 channels.

| Cell | RVV lanes | Register-blocked variants |
| --- | --- | ---: |
| [bn1_bn2/bwd/NCHW](bn1_bn2/bwd/NCHW/README.md) | spatial | 3 |
| [bn1_bn2/bwd/NHWC](bn1_bn2/bwd/NHWC/README.md) | channel | 2 |
| [bn1_bn2/fwd/NCHW](bn1_bn2/fwd/NCHW/README.md) | spatial | 4 |
| [bn1_bn2/fwd/NHWC](bn1_bn2/fwd/NHWC/README.md) | channel | 2 |
| [bn3_bn4/bwd/NCHW](bn3_bn4/bwd/NCHW/README.md) | spatial | 3 |
| [bn3_bn4/bwd/NHWC](bn3_bn4/bwd/NHWC/README.md) | channel | 2 |
| [bn3_bn4/fwd/NCHW](bn3_bn4/fwd/NCHW/README.md) | spatial | 6 |
| [bn3_bn4/fwd/NHWC](bn3_bn4/fwd/NHWC/README.md) | channel | 2 |
| [bn5/bwd/NC](bn5/bwd/NC/README.md) | channel | 2 |
| [bn5/fwd/NC](bn5/fwd/NC/README.md) | channel | 2 |
| Total | | 28 |

## Fusion and vectorization

Each recorded Pluto command uses `--maxfuse`, automatic tile sizing with a
2 MiB cache budget, and no manually supplied tile sizes. The phases share
the 32-channel tile. Training forward computes the mean, then the centered
variance and inverse standard deviation, then the affine output. It also
updates running mean and the unbiased running variance. Full backward
reduces `d_gamma`, `d_beta`, `S1` and `S2` together before computing
`d_input`.

The forward scalar input attaches the statistics writes to the final point
of their reduction loops. With detached writes, this Pluto build emitted
mean and inverse-standard-deviation stores after some of their consumers.
The recorded `tiled.c` outputs use the affine end-point guards and pass
the independent reference check.

RVV keeps live data within the channel tile and retains the sample tile
bounds. NCHW groups contiguous spatial elements in lanes and uses
`vfredusum.vs`. NHWC and NC group adjacent channels in lanes, so the sums
remain independent per lane. FMA handles squared differences, the affine
output, gradient dot products and the backward correction. The two-pass
variance algorithm and epsilon of 1e-5 are retained.

## Numerical acceptance

Batchnorm uses FP32 results with absolute and relative tolerances against a
reference with FP64 accumulation. Signed reductions use an absolute bound
scaled by the sum of absolute contributions. This handles cancellation near
zero. Bitwise matches reported for historical TileMind kernels describe the
older ordered implementation. This flow accepts FMA and unordered reductions.

The harness covers random values, constant channels, zero variance and
shifted data. It checks outputs, saved tensors, reduction statistics and
running-statistic updates where applicable.

## Build and benchmark

Run `python3 -B generate_batchnorm_unrolls.py` from this directory. The
generator chooses the largest independent accumulation block that fits the
vector register file for the applicable LMUL and VLEN. Each cell has
`scalar.c`, unmodified `tiled.c`, `simple.c`, `rvv/`, `harness/`,
`measurements.csv` and `pluto_command.txt`.

For host correctness, compile the cell's `harness/check.c` with `tiled.c`
and link with `-lm`. For FPGA, compile the harness with `-DFPGA` and
link the selected RVV source with the FPGA runtime, libm and compiler-rt.
Keep fast-math disabled to preserve the FP32 formulas and the tolerance
check's handling of non-finite results. Board measurements are marked
`NOT_RUN`.

## Validation

All ten Pluto outputs reproduced byte-for-byte from their recorded commands.
The scalar and tiled kernels passed the host tolerance checks. All ten
simple kernels and 28 register-blocked variants compiled and linked with the
FPGA runtime. Spike passed 59 checks across VLEN 512, 1024, 2048 and 4096,
including at least one check for every generated variant.
