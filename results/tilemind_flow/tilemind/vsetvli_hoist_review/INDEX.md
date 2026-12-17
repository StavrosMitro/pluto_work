# Review: vsetvli έξω από το strip unroll

Διορθωμένα δείγματα, όχι πρόσθετο FPGA run set. Η αρχική μεγάλη συλλογή δεν έχει αναγεννηθεί.

| Case | RVV | Στατικές θέσεις vsetvli πριν → μετά | Έλεγχοι |
|---|---|---:|---|
| conv1_1_flat_dinput | [κώδικας](conv1_1_flat_dinput/unrolls/v4096_m1_un2_uk2_ur3_us3_uvt7_sl/rvv.c) | 18 → 4 | [PASS](../../tss/tilemind/runs/vsetvli_hoist_review/conv1_1_flat_dinput/validation/result.json) |
| conv1_1_flat_dweights | [κώδικας](conv1_1_flat_dweights/unrolls/v4096_m1_uk1_uc2_ur2_us2_uvt3_sl/rvv.c) | 49 → 17 | [PASS](../../tss/tilemind/runs/vsetvli_hoist_review/conv1_1_flat_dweights/validation/result.json) |
| conv1_1_flat_fwd | [κώδικας](conv1_1_flat_fwd/unrolls/v4096_m1_un2_uk2_ur3_us3_uvt7_sl/rvv.c) | 7 → 2 | [PASS](../../tss/tilemind/runs/vsetvli_hoist_review/conv1_1_flat_fwd/validation/result.json) |
| conv2_1_flat_dinput | [κώδικας](conv2_1_flat_dinput/unrolls/v4096_m1_un2_uk4_ur3_us3_uvt3_sl/rvv.c) | 9 → 2 | [PASS](../../tss/tilemind/runs/vsetvli_hoist_review/conv2_1_flat_dinput/validation/result.json) |
| conv2_1_flat_dweights | [κώδικας](conv2_1_flat_dweights/unrolls/v4096_m1_uk1_uc2_ur2_us2_uvt3_sl/rvv.c) | 21 → 9 | [PASS](../../tss/tilemind/runs/vsetvli_hoist_review/conv2_1_flat_dweights/validation/result.json) |
| conv2_1_flat_fwd | [κώδικας](conv2_1_flat_fwd/unrolls/v4096_m1_un2_uk4_ur3_us3_uvt3_sl/rvv.c) | 9 → 2 | [PASS](../../tss/tilemind/runs/vsetvli_hoist_review/conv2_1_flat_fwd/validation/result.json) |
