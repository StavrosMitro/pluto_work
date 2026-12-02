# dInput FPGA measurements, batch 32

**Superseded:** this package includes Uk>1 and is retained as history only.
The active Uk=1 vector-blocking suite is
[../dinput_n32_vector_blocks/](../dinput_n32_vector_blocks/README.md).
The current dinput_sweep.py targets that new suite; do not copy or schedule
this older SD package for the current study.

The run uses existing FP32 sources only: Flat, NCHW and NHWC, conv1_2 and
conv2_2. Main candidates use componentwise-maximal feasible output blocks and
the existing Uk=1/4/8 choices. All existing batch-32 comparison controls remain.
There are 406 unique sources (387 main, 19 controls), and 1,632 eligible
kernel/bitstream combinations across the six existing architectures.

`selection.json` records the exact source fingerprints, factors, controls and
architecture eligibility. `build/<group>/build.json` records each ELF/binary,
compiler flags, source identities and reference hash. Compilation retains the
existing strict FP32 flags; no generated kernel source is edited.

One deterministic dataset is used. An independent integer scatter reference is
generated on the host for each layer, and checked against the tiled scalar
implementation. Every FPGA kernel is checked over all useful N*C*P*Q outputs.
The timed section includes only the kernel call and the surrounding cycle CSR
reads/fences; input preparation, weight rotation, output poisoning and output
checking are outside it. Cycles are hardware cycles at the existing 50 MHz.
Flat's padded output columns are excluded from the useful-output comparison.

The runner reprograms PL before each dose, verifies deployment by MD5 and
DDR selection patches by JTAG readback, and retains identical kernel addresses
within a group. Normal doses contain up to 12 kernels with a 60-second bound.
The initial single-kernel check per group/architecture allows 120 seconds.
Flat m8 at VLEN>=4096 is isolated with a 30-second bound because of historical
forward timeouts. A failed multi-kernel dose is divided to isolate the cause.
Trap flag/mcause/mepc/mtval and raw console output are retained. Timeouts are
not reported as successful timings or numerical failures.

`latest.json` points to the current session. Each `runs/<session>/dose_*/`
contains the raw output, programming/JTAG logs, exact selection patch/readback,
transfer evidence and metadata. Completed matching-binary doses can be reused
on resume. The core is held in reset after each dose; the SD remains mounted.

```sh
PYTHONDONTWRITEBYTECODE=1 python fpga/dinput_sweep.py --plan
PYTHONDONTWRITEBYTECODE=1 python -u fpga/dinput_sweep.py --run
```

`--run` actively reprograms and executes the FPGA; it requires host hardware
access. This operation was explicitly authorized by the user on 2026-10-29.
