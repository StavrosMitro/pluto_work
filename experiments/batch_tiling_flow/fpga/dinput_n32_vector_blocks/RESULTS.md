# dInput batch-32 FPGA measurements

**Stopped by the user after FPGA disconnection. No automatic resumption.**

[Timeout and runtime analysis](TIMEOUT_ANALYSIS.md).

Updated: 2026-10-29T19:16:01+02:00. One dataset, FP32, 50 MHz.

Coverage: 26 PASS, 0 numerical FAIL, 25 isolated timeouts/traps, 510 pending, of 561 eligible executions.

Cycles cover the kernel call; preparation and correctness checking are excluded.
Only complete hash-verified doses contribute measured rows. The best observed
kernel can change until all measurements are collected.

| Architecture | Layout / layer | Measured | Best observed kernel | Cycles | ms |
|---|---|---:|---|---:|---:|
| L4_V512 | flat / conv1_2 | 6 | c_n1c4k1_m4_sl | 57,988,654 | 1159.773 |
| L4_V512 | flat / conv2_2 | 7 | c_n1c4k1_m4_sl | 67,672,871 | 1353.457 |
| L4_V512 | nchw / conv1_2 | 12 | c_n1c4h3k1_m2_sl | 60,536,533 | 1210.731 |
| L4_V512 | nchw / conv2_2 | 1 | c_n1c1h1k1_m1_sl | 318,230,705 | 6364.614 |

[All measured rows](../../../results/conv/fpga/dinput_n32_vector_blocks/measurements.csv). [Coverage and missing cases](coverage.json).
