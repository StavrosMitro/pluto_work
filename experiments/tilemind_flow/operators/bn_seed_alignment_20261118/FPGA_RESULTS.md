# Full MiniVGGNet BN: aligned-seed FPGA runs

Status: **COMPLETE**, 92/92 runs. Outcomes: `{'NUMERICAL_FAIL': 92}`.

Full MiniVGGNet, batch32. Complete forward/backward outputs and scratch; one call per binary, periodic finite input, no warmup.
Initialization, checking and printing are outside the fenced cycle timer. Same dataset/timing scope for all variants.
Fresh reset/load and DDR binary verification for each image; normal startup/exit LLC flush. No cold-cache claim.
Paired ping-pong input banks, up to two chunks per bank. Spatial backward retains four ordered seeds; NC batch reductions use only useful m1. Scalar channel/feature work remains C. L4_V512 excluded.

Numerical interpretation: all 92 bit-exact failures are provisionally suspected to be rounding differences. Confirmed per-element for BN5 backward simple on L4_V4096 only (inverse: 1 ULP; d_input: at most 2 ULP). Other cases remain unverified. See [evidence and scope](NUMERICAL_INTERPRETATION.md).

## Best measured

| Case | Architecture | Simple cycles | Best cycles | Speedup | LMUL | Factors | Source |
|---|---|---:|---:|---:|---:|---|---|

## Recorded cycles, including numerical mismatches

Cycles are retained for PASS and NUMERICAL_FAIL. Numerical outcomes remain unchanged.

| Case | Architecture | Kind | LMUL | Result | Cycles |
|---|---|---|---:|---|---:|
| bn1_bn2_NCHW_training_forward | L2_V1024 | simple | 1 | NUMERICAL_FAIL | 30379202 |
| bn1_bn2_NCHW_training_forward | L4_V2048 | simple | 1 | NUMERICAL_FAIL | 23423819 |
| bn1_bn2_NCHW_training_forward | L2_V4096 | simple | 1 | NUMERICAL_FAIL | 23643338 |
| bn1_bn2_NCHW_training_forward | L4_V4096 | simple | 1 | NUMERICAL_FAIL | 21069740 |
| bn1_bn2_NCHW_training_forward | L2_V1024 | unroll | 1 | NUMERICAL_FAIL | 24270766 |
| bn1_bn2_NCHW_training_forward | L2_V1024 | unroll | 2 | NUMERICAL_FAIL | 22495399 |
| bn1_bn2_NCHW_training_forward | L2_V1024 | unroll | 4 | NUMERICAL_FAIL | 21659987 |
| bn1_bn2_NCHW_training_forward | L2_V1024 | unroll | 8 | NUMERICAL_FAIL | 21404446 |
| bn1_bn2_NCHW_training_forward | L4_V2048 | unroll | 1 | NUMERICAL_FAIL | 20288592 |
| bn1_bn2_NCHW_training_forward | L4_V2048 | unroll | 2 | NUMERICAL_FAIL | 19462899 |
| bn1_bn2_NCHW_training_forward | L4_V2048 | unroll | 4 | NUMERICAL_FAIL | 19176587 |
| bn1_bn2_NCHW_training_forward | L4_V2048 | unroll | 8 | NUMERICAL_FAIL | 19190518 |
| bn1_bn2_NCHW_training_forward | L2_V4096 | unroll | 1 | NUMERICAL_FAIL | 21653012 |
| bn1_bn2_NCHW_training_forward | L4_V4096 | unroll | 1 | NUMERICAL_FAIL | 19467928 |
| bn1_bn2_NCHW_training_forward | L2_V4096 | unroll | 2 | NUMERICAL_FAIL | 21373597 |
| bn1_bn2_NCHW_training_forward | L4_V4096 | unroll | 2 | NUMERICAL_FAIL | 19180028 |
| bn1_bn2_NCHW_training_forward | L2_V4096 | unroll | 4 | NUMERICAL_FAIL | 21436561 |
| bn1_bn2_NCHW_training_forward | L4_V4096 | unroll | 4 | NUMERICAL_FAIL | 19181383 |
| bn1_bn2_NCHW_training_forward | L2_V4096 | unroll | 8 | NUMERICAL_FAIL | 21938763 |
| bn1_bn2_NCHW_training_forward | L4_V4096 | unroll | 8 | NUMERICAL_FAIL | 19486118 |
| bn3_bn4_NCHW_training_forward | L2_V1024 | simple | 1 | NUMERICAL_FAIL | 14906046 |
| bn3_bn4_NCHW_training_forward | L4_V2048 | simple | 1 | NUMERICAL_FAIL | 11686525 |
| bn3_bn4_NCHW_training_forward | L2_V4096 | simple | 1 | NUMERICAL_FAIL | 11761550 |
| bn3_bn4_NCHW_training_forward | L4_V4096 | simple | 1 | NUMERICAL_FAIL | 10587189 |
| bn3_bn4_NCHW_training_forward | L2_V1024 | unroll | 1 | NUMERICAL_FAIL | 12055810 |
| bn3_bn4_NCHW_training_forward | L2_V1024 | unroll | 2 | NUMERICAL_FAIL | 11316111 |
| bn3_bn4_NCHW_training_forward | L2_V1024 | unroll | 4 | NUMERICAL_FAIL | 11268498 |
| bn3_bn4_NCHW_training_forward | L2_V1024 | unroll | 8 | NUMERICAL_FAIL | 11421578 |
| bn3_bn4_NCHW_training_forward | L4_V2048 | unroll | 1 | NUMERICAL_FAIL | 10292787 |
| bn3_bn4_NCHW_training_forward | L4_V2048 | unroll | 2 | NUMERICAL_FAIL | 10236557 |
| bn3_bn4_NCHW_training_forward | L4_V2048 | unroll | 4 | NUMERICAL_FAIL | 10258602 |
| bn3_bn4_NCHW_training_forward | L2_V4096 | unroll | 1 | NUMERICAL_FAIL | 11263387 |
| bn3_bn4_NCHW_training_forward | L4_V4096 | unroll | 1 | NUMERICAL_FAIL | 10240705 |
| bn3_bn4_NCHW_training_forward | L2_V4096 | unroll | 2 | NUMERICAL_FAIL | 11413941 |
| bn3_bn4_NCHW_training_forward | L4_V4096 | unroll | 2 | NUMERICAL_FAIL | 10259597 |
| bn5_NC_forward | L2_V1024 | simple | 1 | NUMERICAL_FAIL | 1230719 |
| bn5_NC_forward | L4_V2048 | simple | 1 | NUMERICAL_FAIL | 1219540 |
| bn5_NC_forward | L2_V4096 | simple | 1 | NUMERICAL_FAIL | 1229566 |
| bn5_NC_forward | L4_V4096 | simple | 1 | NUMERICAL_FAIL | 1219166 |
| bn5_NC_forward | L2_V1024 | unroll | 1 | NUMERICAL_FAIL | 1235131 |
| bn5_NC_forward | L2_V1024 | unroll | 2 | NUMERICAL_FAIL | 1234620 |
| bn5_NC_forward | L2_V1024 | unroll | 4 | NUMERICAL_FAIL | 1234758 |
| bn5_NC_forward | L2_V1024 | unroll | 8 | NUMERICAL_FAIL | 1229524 |
| bn5_NC_forward | L4_V2048 | unroll | 1 | NUMERICAL_FAIL | 1224246 |
| bn5_NC_forward | L4_V2048 | unroll | 2 | NUMERICAL_FAIL | 1224335 |
| bn5_NC_forward | L4_V2048 | unroll | 4 | NUMERICAL_FAIL | 1219148 |
| bn5_NC_forward | L4_V2048 | unroll | 8 | NUMERICAL_FAIL | 1218863 |
| bn5_NC_forward | L2_V4096 | unroll | 1 | NUMERICAL_FAIL | 1234797 |
| bn5_NC_forward | L4_V4096 | unroll | 1 | NUMERICAL_FAIL | 1224334 |
| bn5_NC_forward | L2_V4096 | unroll | 2 | NUMERICAL_FAIL | 1229571 |
| bn5_NC_forward | L4_V4096 | unroll | 2 | NUMERICAL_FAIL | 1219130 |
| bn5_NC_forward | L2_V4096 | unroll | 4 | NUMERICAL_FAIL | 1229271 |
| bn5_NC_forward | L4_V4096 | unroll | 4 | NUMERICAL_FAIL | 1218868 |
| bn1_bn2_NCHW_backward_full | L2_V1024 | simple | 1 | NUMERICAL_FAIL | 42327622 |
| bn1_bn2_NCHW_backward_full | L4_V2048 | simple | 1 | NUMERICAL_FAIL | 37847632 |
| bn1_bn2_NCHW_backward_full | L2_V4096 | simple | 1 | NUMERICAL_FAIL | 38985705 |
| bn1_bn2_NCHW_backward_full | L4_V4096 | simple | 1 | NUMERICAL_FAIL | 36770153 |
| bn1_bn2_NCHW_backward_full | L2_V1024 | unroll | 1 | NUMERICAL_FAIL | 40751374 |
| bn1_bn2_NCHW_backward_full | L2_V1024 | unroll | 2 | NUMERICAL_FAIL | 38636216 |
| bn1_bn2_NCHW_backward_full | L2_V1024 | unroll | 4 | NUMERICAL_FAIL | 38251940 |
| bn1_bn2_NCHW_backward_full | L2_V1024 | unroll | 8 | NUMERICAL_FAIL | 38335348 |
| bn1_bn2_NCHW_backward_full | L4_V2048 | unroll | 1 | NUMERICAL_FAIL | 36660234 |
| bn1_bn2_NCHW_backward_full | L4_V2048 | unroll | 2 | NUMERICAL_FAIL | 36100085 |
| bn1_bn2_NCHW_backward_full | L4_V2048 | unroll | 4 | NUMERICAL_FAIL | 36086596 |
| bn1_bn2_NCHW_backward_full | L4_V2048 | unroll | 8 | NUMERICAL_FAIL | 36078012 |
| bn1_bn2_NCHW_backward_full | L2_V4096 | unroll | 1 | NUMERICAL_FAIL | 37981856 |
| bn1_bn2_NCHW_backward_full | L4_V4096 | unroll | 1 | NUMERICAL_FAIL | 36101456 |
| bn1_bn2_NCHW_backward_full | L2_V4096 | unroll | 2 | NUMERICAL_FAIL | 38155061 |
| bn1_bn2_NCHW_backward_full | L4_V4096 | unroll | 2 | NUMERICAL_FAIL | 36009419 |
| bn1_bn2_NCHW_backward_full | L2_V4096 | unroll | 4 | NUMERICAL_FAIL | 38280807 |
| bn1_bn2_NCHW_backward_full | L4_V4096 | unroll | 4 | NUMERICAL_FAIL | 36026058 |
| bn1_bn2_NCHW_backward_full | L2_V4096 | unroll | 8 | NUMERICAL_FAIL | 38557283 |
| bn1_bn2_NCHW_backward_full | L4_V4096 | unroll | 8 | NUMERICAL_FAIL | 36168618 |
| bn3_bn4_NCHW_backward_full | L2_V1024 | simple | 1 | NUMERICAL_FAIL | 21259912 |
| bn3_bn4_NCHW_backward_full | L4_V2048 | simple | 1 | NUMERICAL_FAIL | 18996738 |
| bn3_bn4_NCHW_backward_full | L2_V4096 | simple | 1 | NUMERICAL_FAIL | 19570430 |
| bn3_bn4_NCHW_backward_full | L4_V4096 | simple | 1 | NUMERICAL_FAIL | 18457945 |
| bn3_bn4_NCHW_backward_full | L2_V1024 | unroll | 1 | NUMERICAL_FAIL | 19877124 |
| bn3_bn4_NCHW_backward_full | L2_V1024 | unroll | 2 | NUMERICAL_FAIL | 19592679 |
| bn3_bn4_NCHW_backward_full | L2_V1024 | unroll | 4 | NUMERICAL_FAIL | 19340793 |
| bn3_bn4_NCHW_backward_full | L2_V1024 | unroll | 8 | NUMERICAL_FAIL | 19523934 |
| bn3_bn4_NCHW_backward_full | L4_V2048 | unroll | 1 | NUMERICAL_FAIL | 18582345 |
| bn3_bn4_NCHW_backward_full | L4_V2048 | unroll | 2 | NUMERICAL_FAIL | 18322698 |
| bn3_bn4_NCHW_backward_full | L4_V2048 | unroll | 4 | NUMERICAL_FAIL | 18241412 |
| bn3_bn4_NCHW_backward_full | L2_V4096 | unroll | 1 | NUMERICAL_FAIL | 19246881 |
| bn3_bn4_NCHW_backward_full | L4_V4096 | unroll | 1 | NUMERICAL_FAIL | 18325189 |
| bn3_bn4_NCHW_backward_full | L2_V4096 | unroll | 2 | NUMERICAL_FAIL | 19364773 |
| bn3_bn4_NCHW_backward_full | L4_V4096 | unroll | 2 | NUMERICAL_FAIL | 18243753 |
| bn5_NC_backward_full | L2_V1024 | simple | 1 | NUMERICAL_FAIL | 1515099 |
| bn5_NC_backward_full | L4_V2048 | simple | 1 | NUMERICAL_FAIL | 1504072 |
| bn5_NC_backward_full | L2_V4096 | simple | 1 | NUMERICAL_FAIL | 1515120 |
| bn5_NC_backward_full | L4_V4096 | simple | 1 | NUMERICAL_FAIL | 1504059 |

[All measurements / provenance](MEASUREMENTS.json) · [Source catalogue](UNROLL_CATALOGUE.json) · [Clobber audit](ALIGNMENT_TESTS.md)
[Raw results](board_runs/)

A partial best is provisional. Non-PASS attempts do not contribute cycles to the ranking.
