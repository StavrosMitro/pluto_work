# Best-case IS versus unrolled OS: two-VLEN test

Complete: 32 selected kernel/VLEN profiles, one integer dataset, conv1_2 and conv2_2, VLEN256/4096 only. All passed the independent numerical reference and reproduced their original-Spike instruction counts in the identical profiling ELF.

Selection: best generated candidate per path/layer/VLEN, best previous NCHW OS, both best previous NCHWc OS families, and the best proven input-reuse candidate when different from the overall generated winner. No top-six or additional-VLEN sweep was run for memory profiling. NCHWc rankings use double-buffering variants.

## Do the generated kernels become OS?

- Best generated NCHW and output-channel SIMD NCHWc retain output across the complete reduction: their accumulator lifetime is output stationary.
- This does not make them the best old unrolled OS kernel: output tile size, register allocation, weight/input reuse, filter expansion and traversal/control code differ. None of the measured best-case comparison pairs has identical function bytes plus symbolic relocations.
- Best input-channel SIMD NCHWc retains input across output-channel iterations and performs vector products plus ordered reductions with strided weight loads. It does not become the old output-channel SIMD/FMA kernel.
- A separate matched-tile control already demonstrated full output retention with actual P unroll4 in all three paths. Thus unrolled IS can become OS in lifetime; input reuse and output retention can coexist. See [matched controls](../matched_controls/RESULTS.md).

## Best generated versus best previous OS

L and S below are dynamic executed memory instructions (scalar + vector) inside the kernel function, including compiler spills. A vector load counts as one instruction, regardless of active VL. Instructions are retired instructions, not FPGA cycles. NCHWc uses the best register-blocked OS here; scheduled-OS and best-proven-IS comparisons are in comparisons.csv.

| Path | Layer | VLEN | Instructions new / OS | Loads new / OS | Stores new / OS | New lifetime |
|---|---|---:|---:|---:|---:|---|
| NCHW | conv1_2 | 256 | 1,305,831 / 763,083 | 590,859 / 361,377 | 1,035 / 1,467 | OS |
| NCHW | conv1_2 | 4096 | 1,305,831 / 659,313 | 590,859 / 321,381 | 1,035 / 1,277 | OS |
| NCHW | conv2_2 | 256 | 2,585,735 / 1,373,448 | 1,180,683 / 653,444 | 1,035 / 1,375 | OS |
| NCHW | conv2_2 | 4096 | 2,585,735 / 1,339,965 | 1,180,683 / 641,013 | 1,035 / 1,313 | OS |
| NCHWc output-channel SIMD | conv1_2 | 256 | 1,260,734 / 845,742 | 590,855 / 371,821 | 1,031 / 2,543 | OS |
| NCHWc output-channel SIMD | conv1_2 | 4096 | 1,260,734 / 661,550 | 590,855 / 314,413 | 1,031 / 1,808 | OS |
| NCHWc output-channel SIMD | conv2_2 | 256 | 908,725 / 529,863 | 297,933 / 223,181 | 831 / 848 | OS |
| NCHWc output-channel SIMD | conv2_2 | 4096 | 908,725 / 326,051 | 297,933 / 156,925 | 831 / 433 | OS |
| NCHWc input-channel SIMD | conv1_2 | 256 | 3,163,503 / 845,742 | 604,205 / 371,821 | 294,993 / 2,543 | input reuse / partial output |
| NCHWc input-channel SIMD | conv1_2 | 4096 | 2,936,595 / 661,550 | 712,306 / 314,413 | 199,237 / 1,808 | input reuse / partial output |
| NCHWc input-channel SIMD | conv2_2 | 256 | 1,537,007 / 529,863 | 298,525 / 223,181 | 147,505 / 848 | input reuse / partial output |
| NCHWc input-channel SIMD | conv2_2 | 4096 | 1,434,742 / 326,051 | 349,447 / 156,925 | 99,057 / 433 | input reuse / partial output |

## Memory payload and per-kernel details

Bytes sum scalar access widths and actual active VL times4 for each unmasked e32 vector memory instruction. They are architectural payload bytes, not cache misses, memory transactions or AXI traffic. Counts include bias and stack accesses; they are not tensor-specific counts. Packing, reference comparison and output poisoning are outside the measured functions.

| Family | Layer | VLEN | LMUL | Load instructions scalar + vector | Store instructions scalar + vector | Load bytes | Store bytes | Kernel |
|---|---|---:|---:|---:|---:|---:|---:|---|
| NCHW | conv1_2 | 256 | 4 | 295,947 + 294,912 | 11 + 1,024 | 38,932,568 | 131,160 | `is_nchw_conv1_2_scheduled_channel_u1_m4_ld` |
| NCHW | conv1_2 | 256 | 4 | 302,317 + 303,104 | 4,211 + 294,912 | 40,032,104 | 37,782,424 | `is_nchw_conv1_2_scheduled_full_u1_m4_ld` |
| NCHW | conv1_2 | 4096 | 1 | 295,947 + 294,912 | 11 + 1,024 | 38,932,568 | 131,160 | `is_nchw_conv1_2_scheduled_channel_u1_m1_ld` |
| NCHW | conv1_2 | 4096 | 1 | 302,317 + 303,104 | 4,211 + 294,912 | 40,032,104 | 37,782,424 | `is_nchw_conv1_2_scheduled_full_u1_m1_ld` |
| NCHW | conv2_2 | 256 | 2 | 603,279 + 736,256 | 1,747 + 589,824 | 49,583,224 | 37,762,712 | `is_nchw_conv2_2_preserved_channel_u4_m2_ld` |
| NCHW | conv2_2 | 256 | 2 | 590,859 + 589,824 | 11 + 1,024 | 40,112,216 | 65,624 | `is_nchw_conv2_2_scheduled_channel_u1_m2_ld` |
| NCHW | conv2_2 | 4096 | 1 | 603,279 + 736,256 | 1,747 + 589,824 | 49,583,224 | 37,762,712 | `is_nchw_conv2_2_preserved_channel_u4_m1_ld` |
| NCHW | conv2_2 | 4096 | 1 | 590,859 + 589,824 | 11 + 1,024 | 40,112,216 | 65,624 | `is_nchw_conv2_2_scheduled_channel_u1_m1_ld` |
| NCHWc input-channel SIMD | conv1_2 | 256 | 4 | 300,077 + 304,128 | 294,993 + 0 | 40,149,352 | 1,180,296 | `is_nchwc_input_conv1_2_B32_scheduled_probe_u1_m4_db` |
| NCHWc input-channel SIMD | conv1_2 | 4096 | 1 | 208,498 + 503,808 | 199,237 + 0 | 39,613,328 | 807,464 | `is_nchwc_input_conv1_2_B32_preserved_spatial_u2_m1_db` |
| NCHWc input-channel SIMD | conv2_2 | 256 | 8 | 148,765 + 149,760 | 147,505 + 0 | 38,938,856 | 590,216 | `is_nchwc_input_conv2_2_B64_scheduled_full_u1_m8_db` |
| NCHWc input-channel SIMD | conv2_2 | 4096 | 1 | 100,615 + 248,832 | 99,057 + 0 | 38,651,960 | 399,240 | `is_nchwc_input_conv2_2_B64_preserved_spatial_u2_m1_db` |
| NCHWc output-channel SIMD | conv1_2 | 256 | 4 | 294,923 + 313,344 | 11 + 18,432 | 41,287,768 | 2,359,384 | `is_nchwc_output_conv1_2_B32_preserved_spatial_u31_m4_db` |
| NCHWc output-channel SIMD | conv1_2 | 256 | 4 | 294,919 + 295,936 | 7 + 1,024 | 39,059,512 | 131,128 | `is_nchwc_output_conv1_2_B32_scheduled_full_u1_m4_db` |
| NCHWc output-channel SIMD | conv1_2 | 4096 | 1 | 294,923 + 313,344 | 11 + 18,432 | 41,287,768 | 2,359,384 | `is_nchwc_output_conv1_2_B32_preserved_spatial_u31_m1_db` |
| NCHWc output-channel SIMD | conv1_2 | 4096 | 1 | 294,919 + 295,936 | 7 + 1,024 | 39,059,512 | 131,128 | `is_nchwc_output_conv1_2_B32_scheduled_full_u1_m1_db` |
| NCHWc output-channel SIMD | conv2_2 | 256 | 4 | 148,363 + 313,344 | 321 + 18,432 | 40,705,112 | 2,361,864 | `is_nchwc_output_conv2_2_B32_preserved_full_u31_m4_db` |
| NCHWc output-channel SIMD | conv2_2 | 256 | 8 | 150,221 + 147,712 | 575 + 256 | 38,426,216 | 70,136 | `is_nchwc_output_conv2_2_B64_scheduled_full_u1_m8_db` |
| NCHWc output-channel SIMD | conv2_2 | 4096 | 1 | 250,141 + 184,128 | 21,480 + 36,864 | 48,548,072 | 9,609,024 | `is_nchwc_output_conv2_2_B64_preserved_full_u4_m1_db` |
| NCHWc output-channel SIMD | conv2_2 | 4096 | 1 | 150,221 + 147,712 | 575 + 256 | 38,426,216 | 70,136 | `is_nchwc_output_conv2_2_B64_scheduled_full_u1_m1_db` |
| Previous NCHW OS | conv1_2 | 256 | 4 | 296,865 + 64,512 | 443 + 1,024 | 9,448,712 | 134,616 | `p_id_k1_p2_c32_u6_m4_ld` |
| Previous NCHW OS | conv1_2 | 4096 | 1 | 296,805 + 24,576 | 253 + 1,024 | 4,336,424 | 133,096 | `g_m1_k8_p2_c1_ld` |
| Previous NCHW OS | conv2_2 | 256 | 2 | 592,004 + 61,440 | 351 + 1,024 | 6,304,800 | 68,344 | `g_m2_k7_p2_c1_ld` |
| Previous NCHW OS | conv2_2 | 4096 | 1 | 624,629 + 16,384 | 289 + 1,024 | 3,551,144 | 67,848 | `g_m1_k8_p2_c1_sl` |
| Previous NCHWc OS (register blocking) | conv1_2 | 256 | 4 | 297,837 + 73,984 | 1,519 + 1,024 | 10,673,000 | 143,224 | `p_conv1_2_B32_p1q4_m4_db` |
| Previous NCHWc OS (register blocking) | conv1_2 | 4096 | 1 | 295,917 + 18,496 | 784 + 1,024 | 3,555,176 | 137,344 | `p_conv1_2_B32_p1q16_m1_db` |
| Previous NCHWc OS (register blocking) | conv2_2 | 256 | 8 | 149,325 + 73,856 | 592 + 256 | 19,511,912 | 70,272 | `p_conv2_2_B64_p1q2_m8_db` |
| Previous NCHWc OS (register blocking) | conv2_2 | 4096 | 1 | 147,693 + 9,232 | 177 + 256 | 2,955,112 | 66,952 | `p_conv2_2_B64_p1q16_m1_db` |
| Previous NCHWc OS (scheduled) | conv1_2 | 256 | 4 | 304,045 + 64,736 | 6,640 + 1,024 | 9,538,920 | 184,192 | `p_sched_conv1_2_B32_acq_u6_m4_db` |
| Previous NCHWc OS (scheduled) | conv1_2 | 4096 | 1 | 297,197 + 36,992 | 1,998 + 1,024 | 5,932,904 | 147,056 | `p_sched_conv1_2_B32_acq_u15_m1_db` |
| Previous NCHWc OS (scheduled) | conv2_2 | 256 | 8 | 148,765 + 73,856 | 480 + 256 | 19,507,432 | 69,376 | `p_sched_conv2_2_B64_acq_u2_m8_db` |
| Previous NCHWc OS (scheduled) | conv2_2 | 4096 | 1 | 147,885 + 18,464 | 272 + 256 | 5,320,040 | 67,712 | `p_sched_conv2_2_B64_acq_u8_m1_db` |

Reproduce: `python3 input_stationary/spike_best.py` then `python3 input_stationary/spike_best_report.py`. Numerical/histogram/actual-VL checks and binary hashes are retained in ../memory/shortlist/*.json; original-Spike references in ../runs/*.json. The profiler was independently validated on48 pilot checks. The original accepted kernel sources and FPGA images are unchanged.
