# dInput batch-32 FPGA measurements

Updated: 2026-10-29T17:45:13+02:00. One dataset, FP32, 50 MHz.

Coverage: 1 PASS, 0 numerical FAIL, 0 isolated timeouts/traps, 1631 pending, of 1632 eligible executions.

Cycles cover the kernel call; preparation and correctness checking are excluded.
Only complete hash-verified doses contribute measured rows. The best observed
kernel can change until all measurements are collected.

| Architecture | Layout / layer | Measured | Best observed kernel | Cycles | ms |
|---|---|---:|---|---:|---:|
| L4_V512 | flat / conv1_2 | 1 | c_n1c1k1_m1_sl | 337,607,508 | 6752.150 |

[All measured rows](../../../results/conv/fpga/dinput_n32/measurements.csv). [Coverage and missing cases](coverage.json).
