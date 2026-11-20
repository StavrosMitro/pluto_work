# Interrupted dInput N32 sweep: timeout evidence

The user disconnected the FPGA on 2026-10-29. The host runner was stopped.
UART was already unavailable: board reset and SD unmount were not confirmed.
Do not resume the full sweep automatically. Existing sources, binaries and
verified measurements are retained.

## Coverage and scope

Only L4/V512 was reached. There are 26 numerical PASS results, zero numerical
FAIL results, 25 confirmed isolated timeouts and 510 pending eligible cases,
out of 561. NHWC and the other five architectures were not reached. The final
incomplete dose was interrupted and is not counted as a timeout or measurement.

| LMUL | Measured PASS | Isolated timeout |
|---|---:|---:|
| 1 | 5 | 25 |
| 2 | 14 | 0 |
| 4 | 5 | 0 |
| 8 | 2 | 0 |

These are the cases actually attempted, not exhaustive per-LMUL comparisons.
All isolated timeouts have recorded trap_flag=0 and sentinel=0xDEADDEAD.
This means no trap was observed in the host-readable diagnostics; it is not
proof of the exact stalled instruction or of an RTL deadlock.

## Where the time went

The session started at 18:07:35 and was interrupted around 19:15:58, about
68 minutes. Completed dose metadata accounts for:

| Dose outcome | Doses | Wall time |
|---|---:|---:|
| Complete | 13 | 664.522 s (11.08 min) |
| Timeout | 48 | 3336.646 s (55.61 min) |

The 48 timeout doses include both failing groups and isolated attempts: they
are not 48 distinct failed kernels. Their timeout polling alone totals
1620 seconds (27 min). Each retry also reprogrammed PL and loaded the binary.
The 26 successful kernel calls total only 63.778 seconds inside the timed
sections. That excludes all time spent in failed/incomplete calls, startup,
data preparation, checking, console output and reprogramming.

The initial screen logging default delayed UART handshakes by up to ten
seconds. Live `logfile flush 1` and the same setting in run_board.sh reduced
subsequent healthy dose wall time from roughly 70 seconds to 31–47 seconds.
No kernel instruction or cycle-counter placement changed. See
[host_logging_improvement.json](host_logging_improvement.json).

Repeatedly bisecting every failing group was a poor strategy once the m1
pattern became systematic. It added retries instead of quickly switching to
a small diagnostic comparison or direct isolated attempts.

## What the evidence supports

- The failures concentrate in particular m1 instruction streams on this
  architecture. They are not numerical FAIL results.
- High vector occupancy alone is not a sufficient explanation. NCHW
  `c_n1c2h14k1_m1_sl` passed using 32 registers, while other m1 blocks failed
  using 28, 29, 31 or 32 registers.
- There are scalar stack accesses, but static stack-op counts are not a
  runtime traffic measurement and do not establish the cause. A passing m1
  object has more static stack accesses than several failing ones.
- The exact Flat `c_n1c28k1_m1_sl` FPGA object passed a VLEN=512 Spike check
  over 1,048,576 useful outputs. Its reference bytes match the FPGA reference.
  This validates that sampled object's ISA-level calculation; Spike does not
  reproduce the board's cache, bus or pipeline timing.
- The examined NCHW m1 objects have one vsetvli and no external calls. Flat
  m1 timeouts also occur with dynamic vsetvli, so the NCHW configuration
  hoisting cannot by itself explain all observed timeouts.
- Completed build audits found no D instructions or whole-vector spills.

## Unresolved hypotheses

The leading area to investigate is interaction between short-vector m1
instruction scheduling and the actual Ara/CVA6/memory implementation. Candidate
locations include slide/load/FMA dependency handling and LSU/LLC backpressure.
Scalar spills, address calculation and memory/cache interactions can affect
this behavior. These are hypotheses, not identified defects.

The logs contain the application header, but no independently visible markers
around the kernel, checker and exit flush. Consequently the current evidence
does not distinguish a stall inside the kernel, very slow execution, a later
checking problem, or a stuck runtime/LLC exit flush. No specific instruction
or known upstream issue has been established as the cause.

## Next diagnostic, using existing kernels only

Use three existing NCHW conv1_2 N32 objects on L4/V512:

| Existing case | Registers | Observed result |
|---|---:|---|
| c_n1c1h28k1_m1_sl | 32 | isolated timeout |
| c_n1c2h14k1_m1_sl | 32 | PASS, 119864221 cycles |
| c_n1c2h6k1_m2_sl | 32 | PASS, 68291558 cycles |

First distinguish input preparation, kernel entry/return, output checking and
exit flush using diagnostic markers with verified visibility to the PS.
If available, inspect PC and valid/ready activity in an ILA to distinguish
forward progress from a stuck handshake. Then reduce only the implicated
instruction sequence. Do not infer a hardware bug just by increasing the
timeout or by observing that Spike passes. Diagnostic runs must remain
separate from the performance ranking. No new kernels or diagnostics have
been generated or run by this analysis.

[Machine-readable totals](timeout_analysis.json),
[measurements](../../../results/conv/fpga/dinput_n32_vector_blocks/measurements.csv), [coverage](coverage.json),
[sampled Spike evidence](../../../results/conv/fpga/dinput_n32_vector_blocks/diagnostics/flat_c28_m1_v512/README.md).
