# Corrected split: final FPGA outcome

32 unique cases, 39 physical attempts (7 retries of incomplete captures). Final status: **22 PASS, 10 TIMEOUT, 0 numerical FAIL, 0 recorded traps**. All seven retries completed their polling protocol and timed out. Historical incomplete captures remain unchanged; FINAL_STATUS.json supersedes their provisional FAIL labels.

| Bitstream | Pass / layer | Full (2 datasets) | Store-only (1 dataset) |
|---|---|---|---|
| L4_V512 | fwd / conv1_2 | PASS | PASS |
| L4_V512 | fwd / conv2_2 | PASS | PASS |
| L4_V512 | dinput / conv1_2 | TIMEOUT | PASS |
| L4_V512 | dinput / conv2_2 | TIMEOUT | TIMEOUT |
| L2_V1024 | fwd / conv1_2 | PASS | PASS |
| L2_V1024 | fwd / conv2_2 | PASS | PASS |
| L2_V1024 | dinput / conv1_2 | TIMEOUT | TIMEOUT |
| L2_V1024 | dinput / conv2_2 | PASS | PASS |
| L4_V2048 | fwd / conv1_2 | PASS | PASS |
| L4_V2048 | fwd / conv2_2 | PASS | PASS |
| L4_V2048 | dinput / conv1_2 | TIMEOUT | PASS |
| L4_V2048 | dinput / conv2_2 | TIMEOUT | TIMEOUT |
| L2_V4096 | fwd / conv1_2 | PASS | PASS |
| L2_V4096 | fwd / conv2_2 | PASS | PASS |
| L2_V4096 | dinput / conv1_2 | TIMEOUT | TIMEOUT |
| L2_V4096 | dinput / conv2_2 | PASS | PASS |

Full: 10/16 PASS, 6 timeouts. Store-only: 12/16 PASS, 4 timeouts. All forward cases passed in both modes. All timeouts concern dInput N=32. All timeouts are the 20-second whole-executable watchdog, including initialization, execution and checking; they do not independently locate a hardware stall. Store-only includes synthetic vector loads and split stores, not convolution.

Only datasets from complete PASS runs are valid for final performance comparisons. Partial dataset results in interrupted/timed-out runs remain raw diagnostic evidence. No stale FAIL label is treated as an arithmetic mismatch.

[Final status and evidence paths](FINAL_STATUS.json) · [Initial captures](board_runs/status.json) · [Retries](retry_incomplete/status.json)
