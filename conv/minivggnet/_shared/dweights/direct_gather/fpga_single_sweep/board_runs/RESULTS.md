# FPGA gather dWeights results

Phase: finished. Completed: 172/172.

Counts: {'PASS': 86, 'TIMEOUT': 86}.

Total includes padding + one gather dWeights batch32 call. Geometry offsets setup is outside total.
Each task has one attempt, no retry; reprogram after five consecutive timeouts.
Times below are only numerical PASS runs. They are single-run minima among candidates, not repeated statistical estimates.

| Layer | Bitstream | PASS | Numerical FAIL | Timeout | Trap | Best PASS cycles | Kernel |
|---|---|---:|---:|---:|---:|---:|---|
| conv1_1 | L2_V1024 | 1 | 0 | 0 | 0 | 41382746 | v1024_m1_uk8_uvd1_upq2_db_gather |
| conv1_1 | L2_V4096 | 1 | 0 | 0 | 0 | 41394082 | v4096_m1_uk8_uvd1_upq2_db_gather |
| conv1_1 | L4_V2048 | 1 | 0 | 0 | 0 | 38530126 | v2048_m1_uk8_uvd1_upq2_db_gather |
| conv1_1 | L4_V4096 | 1 | 0 | 0 | 0 | 38528084 | v4096_m1_uk8_uvd1_upq2_db_gather |
| conv1_1 | L4_V512 | 2 | 0 | 0 | 0 | 38529250 | v512_m2_uk8_uvd1_upq2_db_gather |
| conv1_2 | L2_V1024 | 0 | 0 | 14 | 0 | — | — |
| conv1_2 | L2_V4096 | 3 | 0 | 1 | 0 | 199963106 | v4096_m1_uk16_uvd1_upq2_db_gather |
| conv1_2 | L4_V2048 | 3 | 0 | 5 | 0 | 225452321 | v2048_m1_uk16_uvd1_upq2_db_gather |
| conv1_2 | L4_V4096 | 3 | 0 | 1 | 0 | 174265795 | v4096_m1_uk16_uvd1_upq2_db_gather |
| conv1_2 | L4_V512 | 0 | 0 | 19 | 0 | — | — |
| conv2_1 | L2_V1024 | 13 | 0 | 1 | 0 | 105725681 | v1024_m2_uk13_uvd1_upq2_db_gather |
| conv2_1 | L2_V4096 | 4 | 0 | 0 | 0 | 79807196 | v4096_m1_uk29_uvd1_upq2_db_gather |
| conv2_1 | L4_V2048 | 7 | 0 | 1 | 0 | 77423038 | v2048_m2_uk13_uvd1_upq2_db_gather |
| conv2_1 | L4_V4096 | 4 | 0 | 0 | 0 | 68460695 | v4096_m1_uk29_uvd1_upq2_db_gather |
| conv2_1 | L4_V512 | 8 | 0 | 11 | 0 | 136045301 | v512_m2_uk13_uvd1_upq2_db_gather |
| conv2_2 | L2_V1024 | 8 | 0 | 11 | 0 | 200409244 | v1024_m2_uk13_uvd1_upq2_db_gather |
| conv2_2 | L2_V4096 | 7 | 0 | 1 | 0 | 144708870 | v4096_m1_uk29_uvd1_upq2_db_gather |
| conv2_2 | L4_V2048 | 10 | 0 | 4 | 0 | 144677338 | v2048_m2_uk13_uvd1_upq2_db_gather |
| conv2_2 | L4_V4096 | 7 | 0 | 1 | 0 | 123339637 | v4096_m1_uk29_uvd1_upq2_db_gather |
| conv2_2 | L4_V512 | 3 | 0 | 16 | 0 | 275046594 | v512_m2_uk13_uvd1_upq2_db_gather |
