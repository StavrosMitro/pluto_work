# FC initial FPGA results

Finished: 2026-11-06T12:17:32+02:00.

**238/238 PASS; 0 numerical FAIL; 0 timeout; 0 trap.**

FP32 FC1, batch 32, 4096 inputs and 512 outputs. Forward RAR excluded as a duplicate. Kernel-only cycles; initialization and reference checks are outside timing.

| Bitstream | Group | PASS |
|---|---|---:|
| L2_V1024 | fwd_auto_pet | 52 |
| L2_V1024 | dw_auto_pet | 52 |
| L2_V1024 | dw_auto_rar | 30 |
| L4_V2048 | fwd_auto_pet | 52 |
| L4_V2048 | dw_auto_pet | 52 |

[Measurements](../../../results/conv/fpga/fc_initial/measurements.csv) · [Executed selection](../../../results/conv/fpga/fc_initial/run_list.csv) · [State](status.json)

All five board attempts completed with zero exit sentinel and complete expected results. Loaded images and fetched board logs were checked with MD5; kernel sources are unchanged.

[Plots PDF](../../../results/conv/fpga/fc_initial/plots/FC_FPGA_results.pdf) · [Plot details](../../../results/conv/fpga/fc_initial/plots/README.md)
