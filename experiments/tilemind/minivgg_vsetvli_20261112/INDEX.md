# Conv1_1 / Conv2_1 — διορθωμένη παραγωγή vsetvli

[Έλεγχος πριν τις μετρήσεις](PREMEASUREMENT_REVIEW.md) · [Αναλυτικό audit](source_audit.json)

[Νεότερη διόρθωση: compact slides](COMPACT_SLIDES.md)

N=32, FP32, NCHW/FLAT/NHWC, forward/dInput/dWeights. VLEN512/1024/2048/4096.
Ίδια Pluto tiles και unroll factors. Νέα χωριστή παραγωγή, χωρίς αλλαγή των παλιών αρχείων.
Τα timing drivers με padding/rotation/compaction και το τελικό execution filtering παραμένουν χωριστό βήμα.

| Case | Kernels | Παράδειγμα | Όλα τα παραγόμενα | Έλεγχοι |
|---|---:|---|---|---|
| conv1_1_flat_dinput | 164 | [RVV](conv1_1_flat_dinput/unrolls/v512_m8_un1_uk1_ur3_us3_uvt3_sc/rvv.c) | [index](conv1_1_flat_dinput/unrolls/INDEX.md) | [validation](conv1_1_flat_dinput/validation/result.json) |
| conv1_1_flat_dweights | 283 | [RVV](conv1_1_flat_dweights/unrolls/v4096_m1_uk1_uc1_ur1_us3_uvt9_sl/rvv.c) | [index](conv1_1_flat_dweights/unrolls/INDEX.md) | [validation](conv1_1_flat_dweights/validation/result.json) |
| conv1_1_flat_fwd | 228 | [RVV](conv1_1_flat_fwd/unrolls/v512_m8_un1_uk1_ur3_us3_uvt3_sc/rvv.c) | [index](conv1_1_flat_fwd/unrolls/INDEX.md) | [validation](conv1_1_flat_fwd/validation/result.json) |
| conv1_1_nchw_dinput | 106 | [RVV](conv1_1_nchw_dinput/unrolls/v512_m1_un1_uk2_uh7_ur3_us3_uvw2_sl/rvv.c) | [index](conv1_1_nchw_dinput/unrolls/INDEX.md) | [validation](conv1_1_nchw_dinput/validation/result.json) |
| conv1_1_nchw_dweights | 84 | [RVV](conv1_1_nchw_dweights/unrolls/v512_m1_uk1_uc2_ur2_us3_uvw2_sl/rvv.c) | [index](conv1_1_nchw_dweights/unrolls/INDEX.md) | [validation](conv1_1_nchw_dweights/validation/result.json) |
| conv1_1_nchw_fwd | 160 | [RVV](conv1_1_nchw_fwd/unrolls/v512_m1_un2_uk2_uh3_ur3_us3_uvw2_sl/rvv.c) | [index](conv1_1_nchw_fwd/unrolls/INDEX.md) | [validation](conv1_1_nchw_fwd/validation/result.json) |
| conv1_1_nhwc_dinput | 34 | [RVV](conv1_1_nhwc_dinput/unrolls/m1_un2_uh2_uw7_ur3_us3_upc2_uvk1_db/rvv.c) | [index](conv1_1_nhwc_dinput/unrolls/INDEX.md) | [validation](conv1_1_nhwc_dinput/validation/result.json) |
| conv1_1_nhwc_dweights | 16 | [RVV](conv1_1_nhwc_dweights/unrolls/v512_m1_ur2_us2_uc3_upw2_uvk2_db/rvv.c) | [index](conv1_1_nhwc_dweights/unrolls/INDEX.md) | [validation](conv1_1_nhwc_dweights/validation/result.json) |
| conv1_1_nhwc_fwd | 172 | [RVV](conv1_1_nhwc_fwd/unrolls/v512_m1_un2_uh2_uw3_ur3_us3_upc2_uvk2_db/rvv.c) | [index](conv1_1_nhwc_fwd/unrolls/INDEX.md) | [validation](conv1_1_nhwc_fwd/validation/result.json) |
| conv2_1_flat_dinput | 198 | [RVV](conv2_1_flat_dinput/unrolls/v512_m8_un1_uk1_ur3_us3_uvt3_sc/rvv.c) | [index](conv2_1_flat_dinput/unrolls/INDEX.md) | [validation](conv2_1_flat_dinput/validation/result.json) |
| conv2_1_flat_dweights | 311 | [RVV](conv2_1_flat_dweights/unrolls/v2048_m1_uk1_uc1_ur2_us2_uvt5_sl/rvv.c) | [index](conv2_1_flat_dweights/unrolls/INDEX.md) | [validation](conv2_1_flat_dweights/validation/result.json) |
| conv2_1_flat_fwd | 198 | [RVV](conv2_1_flat_fwd/unrolls/v512_m8_un1_uk1_ur3_us3_uvt3_sc/rvv.c) | [index](conv2_1_flat_fwd/unrolls/INDEX.md) | [validation](conv2_1_flat_fwd/validation/result.json) |
| conv2_1_nchw_dinput | 124 | [RVV](conv2_1_nchw_dinput/unrolls/v512_m1_un2_uk2_uh7_ur3_us3_uvw1_sl/rvv.c) | [index](conv2_1_nchw_dinput/unrolls/INDEX.md) | [validation](conv2_1_nchw_dinput/validation/result.json) |
| conv2_1_nchw_dweights | 92 | [RVV](conv2_1_nchw_dweights/unrolls/v512_m1_uk1_uc7_ur2_us2_uvw1_sl/rvv.c) | [index](conv2_1_nchw_dweights/unrolls/INDEX.md) | [validation](conv2_1_nchw_dweights/validation/result.json) |
| conv2_1_nchw_fwd | 124 | [RVV](conv2_1_nchw_fwd/unrolls/v512_m1_un2_uk2_uh7_ur3_us3_uvw1_sl/rvv.c) | [index](conv2_1_nchw_fwd/unrolls/INDEX.md) | [validation](conv2_1_nchw_fwd/validation/result.json) |
| conv2_1_nhwc_dinput | 172 | [RVV](conv2_1_nhwc_dinput/unrolls/v512_m1_un2_uh2_uw3_ur3_us3_upc2_uvk2_db/rvv.c) | [index](conv2_1_nhwc_dinput/unrolls/INDEX.md) | [validation](conv2_1_nhwc_dinput/validation/result.json) |
| conv2_1_nhwc_dweights | 99 | [RVV](conv2_1_nhwc_dweights/unrolls/v512_m1_ur1_us2_uc3_upw2_uvk4_db/rvv.c) | [index](conv2_1_nhwc_dweights/unrolls/INDEX.md) | [validation](conv2_1_nhwc_dweights/validation/result.json) |
| conv2_1_nhwc_fwd | 247 | [RVV](conv2_1_nhwc_fwd/unrolls/v512_m1_un1_uh2_uw3_ur3_us3_upc2_uvk4_db/rvv.c) | [index](conv2_1_nhwc_fwd/unrolls/INDEX.md) | [validation](conv2_1_nhwc_fwd/validation/result.json) |
