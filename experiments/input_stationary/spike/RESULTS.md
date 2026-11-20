# Spike correctness and instruction-cost results

**COMPLETE**

Inventory: 9,710 kernels, 19,420 requested kernel/VLEN checks. Accepted records: 19,420. Results: 19,417 PASS, 3 SKIP.

One integer dataset, full layers, exact independent elementwise reference and poisoned output. New IS correctness includes all accepted LMUL/mode sources. Three previous fixed-VL NCHW kernels are expected to SKIP at VLEN256; SKIP is not PASS.

The metric is retired instructions around the kernel call, **not Ara/FPGA cycles or host simulation time**. The installed Spike supports VLEN up to4096 and does not model lane count, memory latency or pipeline overlap.

## Best instruction costs

NCHWc candidates use double buffering; LMULs that do not increase active VL are omitted from rankings but remain in correctness results.

| Path | Layer | VLEN | Retired instructions | Kernel | Classification |
|---|---|---:|---:|---|---|
| nchw | conv1_2 | 256 | 1,305,838 | `is_nchw_conv1_2_scheduled_channel_u1_m4_ld` | output-stationary convergence |
| nchw | conv1_2 | 4096 | 1,305,838 | `is_nchw_conv1_2_scheduled_channel_u1_m1_ld` | output-stationary convergence |
| nchw | conv2_2 | 256 | 2,585,742 | `is_nchw_conv2_2_scheduled_channel_u1_m2_ld` | output-stationary convergence |
| nchw | conv2_2 | 4096 | 2,585,742 | `is_nchw_conv2_2_scheduled_channel_u1_m1_ld` | output-stationary convergence |
| nchwc_input | conv1_2 | 256 | 3,163,509 | `is_nchwc_input_conv1_2_B32_scheduled_probe_u1_m4_db` | contains input reuse across output loops |
| nchwc_input | conv1_2 | 4096 | 2,936,601 | `is_nchwc_input_conv1_2_B32_preserved_spatial_u2_m1_db` | contains input reuse across output loops |
| nchwc_input | conv2_2 | 256 | 1,537,013 | `is_nchwc_input_conv2_2_B64_scheduled_full_u1_m8_db` | contains input reuse across output loops |
| nchwc_input | conv2_2 | 4096 | 1,434,748 | `is_nchwc_input_conv2_2_B64_preserved_spatial_u2_m1_db` | contains input reuse across output loops |
| nchwc_output | conv1_2 | 256 | 1,260,740 | `is_nchwc_output_conv1_2_B32_scheduled_full_u1_m4_db` | output-stationary convergence |
| nchwc_output | conv1_2 | 4096 | 1,260,740 | `is_nchwc_output_conv1_2_B32_scheduled_full_u1_m1_db` | output-stationary convergence |
| nchwc_output | conv2_2 | 256 | 908,731 | `is_nchwc_output_conv2_2_B64_scheduled_full_u1_m8_db` | output-stationary convergence |
| nchwc_output | conv2_2 | 4096 | 908,731 | `is_nchwc_output_conv2_2_B64_scheduled_full_u1_m1_db` | output-stationary convergence |
| os_nchw | conv1_2 | 256 | 763,090 | `p_id_k1_p2_c32_u6_m4_ld` | previous unrolled output stationary |
| os_nchw | conv1_2 | 4096 | 659,320 | `g_m1_k8_p2_c1_ld` | previous unrolled output stationary |
| os_nchw | conv2_2 | 256 | 1,373,455 | `g_m2_k7_p2_c1_ld` | previous unrolled output stationary |
| os_nchw | conv2_2 | 4096 | 1,339,972 | `g_m1_k8_p2_c1_sl` | previous unrolled output stationary |
| os_nchwc_rb | conv1_2 | 256 | 845,748 | `p_conv1_2_B32_p1q4_m4_db` | previous unrolled output stationary |
| os_nchwc_rb | conv1_2 | 4096 | 661,556 | `p_conv1_2_B32_p1q16_m1_db` | previous unrolled output stationary |
| os_nchwc_rb | conv2_2 | 256 | 529,869 | `p_conv2_2_B64_p1q2_m8_db` | previous unrolled output stationary |
| os_nchwc_rb | conv2_2 | 4096 | 326,057 | `p_conv2_2_B64_p1q16_m1_db` | previous unrolled output stationary |
| os_nchwc_scheduled | conv1_2 | 256 | 855,588 | `p_sched_conv1_2_B32_acq_u6_m4_db` | previous unrolled output stationary |
| os_nchwc_scheduled | conv1_2 | 4096 | 723,506 | `p_sched_conv1_2_B32_acq_u15_m1_db` | previous unrolled output stationary |
| os_nchwc_scheduled | conv2_2 | 256 | 531,295 | `p_sched_conv2_2_B64_acq_u2_m8_db` | previous unrolled output stationary |
| os_nchwc_scheduled | conv2_2 | 4096 | 373,734 | `p_sched_conv2_2_B64_acq_u8_m1_db` | previous unrolled output stationary |

## Convergence and shortlist

There are 168 new sources with proven complete output-stationary retention (8 NCHW,104 kk-SIMD NCHWc,56 cc-SIMD NCHWc), all Pluto ufactor1. This statement is separately supported by zero output-read events and one final write per output element in the previously accepted host semantic model. It is not a Spike load/store trace.

Exact function-byte plus symbolic-relocation matches with prior implementations: 0 pairs among 9710 fingerprinted objects. This strict check does not identify equivalence under register renaming or independent-loop permutation. Input-channel SIMD/reduction can converge to OS retention without becoming the same vector algorithm as output-channel SIMD/FMA.

- `top6.csv`: six lowest instruction counts per path/layer/VLEN.
- `top6_by_stationarity.csv`: separate candidates for proven input reuse, partial schedules and complete OS convergence.
- `comparisons.csv`: best new versus old; separate all-new, input-reuse-proven and OS-converged scopes.
- `os_convergence.csv` and `convergence_examples.md`: concrete scope and source references.
- `measurements.csv`: all correctness/instruction records with source hashes and raw log paths.

Best-case loads/stores are complete:32 selected kernel/VLEN profiles at the same VLEN256/4096. See [best-case comparison and memory counts](best_cases/RESULTS.md). The user narrowed memory profiling to the best cases; the previously prepared top-six selection was not executed.
See also [matched scheduling and code-generation controls](matched_controls/RESULTS.md). No new FPGA run or SD deployment has occurred.
