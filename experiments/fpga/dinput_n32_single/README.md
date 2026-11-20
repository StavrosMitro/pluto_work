# dInput batch 32: one kernel per binary, ten seconds per execution

## Results and plots

[Presentation plots: 12-page PDF, PNG/SVG, tables and CSV](../../../results/conv/fpga/dinput_n32_single/plots/README.md).
The plots use all **355 verified PASS measurements**, including the five earlier
m1/V512 results, and identify timeouts, missing cases and baseline-only winners.

## Current execution policy and completed coverage

The initial skip-all-m1 decision was subsequently relaxed by the user for
`L2_V1024`, `L4_V2048` and `L2_V4096`. The current `execution_policy.json`
records these exceptions. All **366 active executions** finished on 2026-10-30:
**350 PASS, 0 numerical FAIL, 16 timeouts, 0 pending**. Earlier excluded m1/V512
history contains another five PASS and 21 timeouts; these are retained separately
in the execution report and included in the all-measurements plots.

The original 138 binaries and 561-case inventory remain intact. The useful-VL
eligibility filter is unchanged. NCHW/NHWC on L4/V8192 have no measured candidate
because their only eligible LMUL, m1, remains excluded. No replacement kernels
were generated. See [the m1 extension notes](../../../conv/minivggnet/_shared/dinput/notes/FPGA_N32_M1_V1024_V2048_2026-10-30.md).

Current user decision, 2026-10-30: run kernels strictly one at a time and allow
ten seconds from program execution start. No grouped runs, first-run extension,
LMUL-specific longer limit, recursive splitting or automatic retry.

## Prepared package

There are 138 binaries, each with exactly one linked RVV kernel function and
a selection count of one. This is stronger isolation than selecting one entry
inside a larger multi-kernel binary. The six shapes/layout groups retain the
previous selection: 129 maximal vector blocks and nine controls, all Uk=1,
batch 32, FP32, one dataset. There are 561 eligible executions over six
architectures.

The source kernels and all 138 kernel object files are byte-identical to the
previous suite. Only the surrounding harness and linking/package organization
change. New binaries have their own link layout; old measurements and old
timeouts are retained in `../dinput_n32_vector_blocks/` and are not reused as
results for this new experiment.

SD package: [sd_card/](sd_card/README.txt), 138 binaries, 1,416,553,776 bytes
(about 1.42 GB). Copy its `conv/` directory into the SD root, preserving existing
files. The new destination is `/conv/dinput_n32_single/`. Verify the included
`md5sums.txt` after copying.

## Timeout boundary

PL programming, binary loading, identity checks and selection readback finish
before execution starts. The board runs `k4_app_poll.sh 10`, which releases
GPIO reset and polls completion at its existing one-second interval. The host
command asserts GPIO reset immediately after polling returns, before console
extraction. Extra UART/log-transfer allowances do not intentionally extend the
program execution window.

The ten-second program window includes startup, tensor initialization, the
kernel, correctness checking and the runtime exit/flush. The measured cycle
count still covers only the kernel call. The slowest previously measured
successful kernel took 7.23 seconds, excluding the other phases: ten seconds
is therefore a tighter limit and is not proof that every correct program must
finish inside it. That observation is from L4/V512 only; slower architectures
can legitimately need more than ten seconds. The requested fixed limit still
applies to all six architectures. A timeout remains an unmeasured case, not a numeric FAIL or
proof of deadlock.

PL is still reprogrammed before each execution, following the existing stale
cache protocol. Its roughly 25–30 second setup cost is outside the ten-second
limit, so one-at-a-time isolation does not imply ten seconds of total wall time
per case.

## Forward evidence and limits

[Forward dose notes](../../../tools/fpga/DOSE_RUNS.md) record that splitting the 468-kernel Flat
VLEN512 sweep into bounded runs enabled completion. The mechanism of the
original large-run hang was not established. Thirty-two isolated m8/loads
timeouts remained at L2/V4096 and L4/V8192. Smaller groups helped, but do not
guarantee that individual failures disappear.

The previous dInput run also confirmed 25 failures with one selected kernel
at a time, though multiple kernel functions remained linked in that binary.
This new experiment isolates both the call count and the linked kernel count.

## Commands and evidence

```sh
PYTHONDONTWRITEBYTECODE=1 python fpga/dinput_sweep.py --plan
PYTHONDONTWRITEBYTECODE=1 python fpga/dinput_sweep.py --build
# Once the new package is copied and the board is available:
PYTHONDONTWRITEBYTECODE=1 python -u fpga/dinput_sweep.py --run
PYTHONDONTWRITEBYTECODE=1 python fpga/summarize_dinput.py
```

The CLI accepts only `--chunk-size 1` and `--timeout 10` for this protocol.
Normal resume can reuse matching single-kernel ten-second records from this
suite, including verified isolated timeout attempts. It does not import older
grouped-run results or thirty-second timeout records.

- [Selection](selection.json): exact sources, factors, controls and eligibility.
- [Protocol checks](protocol_checks.json): mocked scheduler covered all 561
  eligible cases, one kernel and ten seconds each, without FPGA access.
- [Package audit](package_audit.json): 138 hashes verified, exactly one linked
  kernel each, original object equality, reference checks and complete coverage.
- [SD manifest](sd_card/manifest.json): files, destinations and hashes.
- [Results](RESULTS.md): completed active coverage and retained historical results.

This package preparation did not access or reprogram the disconnected FPGA.
