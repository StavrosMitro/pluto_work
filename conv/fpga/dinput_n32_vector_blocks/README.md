# Active dInput batch-32 vector-blocking suite

**Historical suite:** the 2026-10-30 decision replaces grouped binaries with
[one linked kernel per binary and a ten-second deadline](../dinput_n32_single/README.md).
This directory retains the 2026-10-29 measurements and all original artifacts.
The current dinput_sweep.py targets the new single-kernel suite.

The current decision is to measure only unrolling that adds independent live
vector values. All main kernels use **Uk=1**. Kernel sources are unchanged;
excluded reduction-unroll variants remain in dinput/ and older FPGA packages.

| Layout | conv1_2 | conv2_2 |
|---|---:|---:|
| Flat | 8 | 9 |
| NCHW | 31 | 26 |
| NHWC | 33 | 31 |
| Total | 72 | 66 |

There are **129 maximal output blocks + 9 controls = 138 kernels**. Controls
are six preferred-access vectorized baselines and three existing batch Un=4
blocks, which add independent vector accumulators. Spatial code retains full
3x3 exposure for slides; Flat m8 uses the existing loads fallback when needed.
NHWC uses double buffering. The Uk>1, full-channel-unroll and matched-load
control comparisons are not scheduled. `excluded.json` records exclusions
without deleting their sources.

The **29 SD binaries** contain preselected groups of at most eight kernels,
split by layout, layer and LMUL. The full linked group image remains on the
host. Dose images change only the selection data, preserving every instruction
and tensor address within that group. A normal dose needs no JTAG selection
patch. Initial single-kernel checks and timeout isolation can override only
the DDR selection through the ARM PS, with reset asserted and readback checked.

The active package to copy is [sd_card/](sd_card/README.txt). Copy its `conv/`
directory into the SD root while retaining all existing files. Images go in
`/conv/dinput_n32_vblocks/`. Verify with that directory's `md5sums.txt`.
The older `../dinput_n32/sd_card/` package is retained but is not active.

| Architecture | Eligible kernel executions |
|---|---:|
| L4/V512 | 113 |
| L2/V256 | 138 |
| L2/V1024 | 87 |
| L4/V2048 | 76 |
| L2/V4096 | 75 |
| L4/V8192 | 72 |
| Total | 561 |

FP32, N=32, one deterministic dataset, both layers. Independent host integer
scatter references are checked against the tiled scalar code. Each FPGA run
checks all useful N*C*P*Q output values. Input preparation, weight rotation,
output poisoning and checking are outside the timed kernel call. Flat's extra
padded output columns are not part of the useful-output comparison.

PL is reprogrammed before every dose, following the existing stale-cache
protocol. Normal timeout is 60 seconds; initial single-kernel checks allow
120 seconds. The historical Flat m8/large-VLEN class is isolated at 30 seconds.
Reprogramming and SD loading remain overheads outside kernel cycle counts.
Preparing the package does not execute or reprogram the FPGA.

```sh
PYTHONDONTWRITEBYTECODE=1 python fpga/dinput_sweep.py --plan
PYTHONDONTWRITEBYTECODE=1 python fpga/dinput_sweep.py --build
# After the SD has been copied, returned to the board and mounted:
PYTHONDONTWRITEBYTECODE=1 python -u fpga/dinput_sweep.py --run
PYTHONDONTWRITEBYTECODE=1 python fpga/summarize_dinput.py
```

`selection.json`: policy, factors, source fingerprints and eligibility.
`images.json`: exact image/selection mapping and build provenance.
`sd_card/manifest.json`: files, MD5/SHA256 hashes and SD destination.
`build/<group>/build.json`: compiler flags, ELF fingerprints and checks.
`runs/`: raw console/trap records, readbacks and verified dose metadata.
Old results remain in `../dinput_n32/` and are not mixed with this suite.
