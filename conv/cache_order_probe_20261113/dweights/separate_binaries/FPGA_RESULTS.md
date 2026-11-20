# FPGA single-call binaries, same PL

L4_V2048 conv1_1 FLAT dWeights N32. All four binaries ran on the existing PL with NO reprogramming between or before these runs. Normal reset/load, binary verification, runtime startup/exit retained. Identical binary SHA256: b87d14aa8bb858f923ddbcef1f504ea20d802bb3fcdbfa44190468f5566eba17.

| Binary | Whole-layer cycles | Result |
|---|---:|---|
| 01 | 15881400 | PASS |
| 02 | 15863713 | PASS |
| 03 | 15879129 | PASS |
| 04 | 15878366 | PASS |

Each checked 864 outputs, bad=0. No timeout or recorded trap. All four values remain close to the fast first invocation in repeat4 (~15.876M), rather than subsequent invocations (~16.02M). Fresh PL is therefore not required to recover the faster time in these observations. Reset/load/runtime effects are not separately isolated; runtime includes LLC flushing. Main sweep remains paused.

Raw logs: board_01..04/result.txt. Analysis: board_analysis.json.
