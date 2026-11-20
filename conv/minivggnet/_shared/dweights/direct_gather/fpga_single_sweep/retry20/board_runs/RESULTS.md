# FPGA gather dWeights — original timeouts rerun with 20s

Phase: finished. Completed: 86/86.

Counts: {'TIMEOUT': 39, 'PASS': 47}.

Total includes padding + one gather dWeights batch32 call. Geometry offsets setup is outside total.
Each task has one attempt, no retry; reprogram after five consecutive timeouts.
Times below are only numerical PASS runs. They are single-run minima among candidates, not repeated statistical estimates.

| Layer | Bitstream | PASS | Numerical FAIL | Timeout | Trap | Best PASS cycles | Kernel |
|---|---|---:|---:|---:|---:|---:|---|
| conv1_2 | L2_V1024 | 13 | 0 | 1 | 0 | 307599972 | v1024_m2_uk13_uvd1_upq2_db_gather |
| conv1_2 | L2_V4096 | 1 | 0 | 0 | 0 | 386356722 | v4096_m4_uk5_uvd1_upq2_db_gather |
| conv1_2 | L4_V2048 | 4 | 0 | 1 | 0 | 287955267 | v2048_m1_uk14_uvd2_upq2_db_gather |
| conv1_2 | L4_V4096 | 1 | 0 | 0 | 0 | 337359708 | v4096_m4_uk5_uvd1_upq2_db_gather |
| conv1_2 | L4_V512 | 8 | 0 | 11 | 0 | 373711911 | v512_m2_uk13_uvd1_upq2_db_gather |
| conv2_1 | L2_V1024 | 1 | 0 | 0 | 0 | 632208452 | v1024_m8_uk1_uvd1_upq2_db_gather |
| conv2_1 | L4_V2048 | 1 | 0 | 0 | 0 | 580401164 | v2048_m8_uk1_uvd1_upq2_db_gather |
| conv2_1 | L4_V512 | 3 | 0 | 8 | 0 | 604349256 | v512_m8_uk1_uvd1_upq2_db_gather |
| conv2_2 | L2_V1024 | 7 | 0 | 4 | 0 | 372990812 | v1024_m2_uk4_uvd3_upq2_db_gather |
| conv2_2 | L2_V4096 | 0 | 0 | 1 | 0 | — | — |
| conv2_2 | L4_V2048 | 3 | 0 | 1 | 0 | 426305155 | v2048_m2_uk3_uvd4_upq2_db_gather |
| conv2_2 | L4_V4096 | 0 | 0 | 1 | 0 | — | — |
| conv2_2 | L4_V512 | 5 | 0 | 11 | 0 | 375624923 | v512_m2_uk4_uvd3_upq2_db_gather |
