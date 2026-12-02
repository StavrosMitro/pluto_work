> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../../../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# FLAT / H1 — inline RVV assembly

[Simple χωρίς unroll](simple.c) · [Κανόνες και flow](../../../../../../../../experiments/fusion/four_variants_20261116/ASM_README.md)

126 maximal configurations, 0 historical controls. Όλα compile PASS για τα δύο ABIs.

| VLEN | LMUL | Factors | Conv regs | Πραγματικά Spike VLENS | C |
|---|---|---|---|---|---|
| 256 | 1 | Un=1 Uk=1 Uv=30 | 32 | 256 | [v256_m1_un1_uk1_uv30.c](v256_m1_un1_uk1_uv30.c) |
| 256 | 1 | Un=1 Uk=3 Uv=10 | 32 | 256 | [v256_m1_un1_uk3_uv10.c](v256_m1_un1_uk3_uv10.c) |
| 256 | 1 | Un=2 Uk=2 Uv=7 | 30 | 256 | [v256_m1_un2_uk2_uv7.c](v256_m1_un2_uk2_uv7.c) |
| 256 | 8 | Un=1 Uk=1 Uv=2 | 32 | 256 | [v256_m8_un1_uk1_uv2.c](v256_m8_un1_uk1_uv2.c) |
| 512 | 1 | Un=1 Uk=1 Uv=18 | 20 |  | [v512_m1_un1_uk1_uv18.c](v512_m1_un1_uk1_uv18.c) |
| 512 | 1 | Un=1 Uk=3 Uv=10 | 32 |  | [v512_m1_un1_uk3_uv10.c](v512_m1_un1_uk3_uv10.c) |
| 512 | 1 | Un=2 Uk=2 Uv=7 | 30 |  | [v512_m1_un2_uk2_uv7.c](v512_m1_un2_uk2_uv7.c) |
| 512 | 8 | Un=1 Uk=1 Uv=2 | 32 |  | [v512_m8_un1_uk1_uv2.c](v512_m8_un1_uk1_uv2.c) |
| 256 | 1 | Un=1 Uk=2 Uv=15 | 32 |  | [v256_m1_un1_uk2_uv15.c](v256_m1_un1_uk2_uv15.c) |
| 256 | 1 | Un=1 Uk=4 Uv=7 | 30 |  | [v256_m1_un1_uk4_uv7.c](v256_m1_un1_uk4_uv7.c) |
| 256 | 1 | Un=1 Uk=5 Uv=6 | 32 |  | [v256_m1_un1_uk5_uv6.c](v256_m1_un1_uk5_uv6.c) |
| 256 | 1 | Un=1 Uk=6 Uv=5 | 32 |  | [v256_m1_un1_uk6_uv5.c](v256_m1_un1_uk6_uv5.c) |
| 256 | 1 | Un=1 Uk=7 Uv=4 | 30 |  | [v256_m1_un1_uk7_uv4.c](v256_m1_un1_uk7_uv4.c) |
| 256 | 1 | Un=1 Uk=10 Uv=3 | 32 |  | [v256_m1_un1_uk10_uv3.c](v256_m1_un1_uk10_uv3.c) |
| 256 | 1 | Un=1 Uk=15 Uv=2 | 32 |  | [v256_m1_un1_uk15_uv2.c](v256_m1_un1_uk15_uv2.c) |
| 256 | 1 | Un=1 Uk=30 Uv=1 | 32 |  | [v256_m1_un1_uk30_uv1.c](v256_m1_un1_uk30_uv1.c) |
| 256 | 1 | Un=2 Uk=1 Uv=15 | 32 |  | [v256_m1_un2_uk1_uv15.c](v256_m1_un2_uk1_uv15.c) |
| 256 | 1 | Un=2 Uk=3 Uv=5 | 32 |  | [v256_m1_un2_uk3_uv5.c](v256_m1_un2_uk3_uv5.c) |
| 256 | 1 | Un=2 Uk=5 Uv=3 | 32 |  | [v256_m1_un2_uk5_uv3.c](v256_m1_un2_uk5_uv3.c) |
| 256 | 1 | Un=2 Uk=7 Uv=2 | 30 |  | [v256_m1_un2_uk7_uv2.c](v256_m1_un2_uk7_uv2.c) |
| 256 | 1 | Un=2 Uk=15 Uv=1 | 32 |  | [v256_m1_un2_uk15_uv1.c](v256_m1_un2_uk15_uv1.c) |
| 256 | 2 | Un=1 Uk=1 Uv=14 | 32 |  | [v256_m2_un1_uk1_uv14.c](v256_m2_un1_uk1_uv14.c) |
| 256 | 2 | Un=1 Uk=2 Uv=7 | 32 |  | [v256_m2_un1_uk2_uv7.c](v256_m2_un1_uk2_uv7.c) |
| 256 | 2 | Un=1 Uk=3 Uv=4 | 28 |  | [v256_m2_un1_uk3_uv4.c](v256_m2_un1_uk3_uv4.c) |
| 256 | 2 | Un=1 Uk=4 Uv=3 | 28 |  | [v256_m2_un1_uk4_uv3.c](v256_m2_un1_uk4_uv3.c) |
| 256 | 2 | Un=1 Uk=7 Uv=2 | 32 |  | [v256_m2_un1_uk7_uv2.c](v256_m2_un1_uk7_uv2.c) |
| 256 | 2 | Un=1 Uk=14 Uv=1 | 32 |  | [v256_m2_un1_uk14_uv1.c](v256_m2_un1_uk14_uv1.c) |
| 256 | 2 | Un=2 Uk=1 Uv=7 | 32 |  | [v256_m2_un2_uk1_uv7.c](v256_m2_un2_uk1_uv7.c) |
| 256 | 2 | Un=2 Uk=2 Uv=3 | 28 |  | [v256_m2_un2_uk2_uv3.c](v256_m2_un2_uk2_uv3.c) |
| 256 | 2 | Un=2 Uk=3 Uv=2 | 28 |  | [v256_m2_un2_uk3_uv2.c](v256_m2_un2_uk3_uv2.c) |
| 256 | 2 | Un=2 Uk=7 Uv=1 | 32 |  | [v256_m2_un2_uk7_uv1.c](v256_m2_un2_uk7_uv1.c) |
| 256 | 4 | Un=1 Uk=1 Uv=6 | 32 |  | [v256_m4_un1_uk1_uv6.c](v256_m4_un1_uk1_uv6.c) |
| 256 | 4 | Un=1 Uk=2 Uv=3 | 32 |  | [v256_m4_un1_uk2_uv3.c](v256_m4_un1_uk2_uv3.c) |
| 256 | 4 | Un=1 Uk=3 Uv=2 | 32 |  | [v256_m4_un1_uk3_uv2.c](v256_m4_un1_uk3_uv2.c) |
| 256 | 4 | Un=1 Uk=6 Uv=1 | 32 |  | [v256_m4_un1_uk6_uv1.c](v256_m4_un1_uk6_uv1.c) |
| 256 | 4 | Un=2 Uk=1 Uv=3 | 32 |  | [v256_m4_un2_uk1_uv3.c](v256_m4_un2_uk1_uv3.c) |
| 256 | 4 | Un=2 Uk=3 Uv=1 | 32 |  | [v256_m4_un2_uk3_uv1.c](v256_m4_un2_uk3_uv1.c) |
| 256 | 8 | Un=1 Uk=2 Uv=1 | 32 |  | [v256_m8_un1_uk2_uv1.c](v256_m8_un1_uk2_uv1.c) |
| 256 | 8 | Un=2 Uk=1 Uv=1 | 32 |  | [v256_m8_un2_uk1_uv1.c](v256_m8_un2_uk1_uv1.c) |
| 512 | 1 | Un=1 Uk=2 Uv=15 | 32 |  | [v512_m1_un1_uk2_uv15.c](v512_m1_un1_uk2_uv15.c) |
| 512 | 1 | Un=1 Uk=4 Uv=7 | 30 |  | [v512_m1_un1_uk4_uv7.c](v512_m1_un1_uk4_uv7.c) |
| 512 | 1 | Un=1 Uk=5 Uv=6 | 32 |  | [v512_m1_un1_uk5_uv6.c](v512_m1_un1_uk5_uv6.c) |
| 512 | 1 | Un=1 Uk=6 Uv=5 | 32 |  | [v512_m1_un1_uk6_uv5.c](v512_m1_un1_uk6_uv5.c) |
| 512 | 1 | Un=1 Uk=7 Uv=4 | 30 |  | [v512_m1_un1_uk7_uv4.c](v512_m1_un1_uk7_uv4.c) |
| 512 | 1 | Un=1 Uk=10 Uv=3 | 32 |  | [v512_m1_un1_uk10_uv3.c](v512_m1_un1_uk10_uv3.c) |
| 512 | 1 | Un=1 Uk=15 Uv=2 | 32 |  | [v512_m1_un1_uk15_uv2.c](v512_m1_un1_uk15_uv2.c) |
| 512 | 1 | Un=1 Uk=30 Uv=1 | 32 |  | [v512_m1_un1_uk30_uv1.c](v512_m1_un1_uk30_uv1.c) |
| 512 | 1 | Un=2 Uk=1 Uv=15 | 32 |  | [v512_m1_un2_uk1_uv15.c](v512_m1_un2_uk1_uv15.c) |
| 512 | 1 | Un=2 Uk=3 Uv=5 | 32 |  | [v512_m1_un2_uk3_uv5.c](v512_m1_un2_uk3_uv5.c) |
| 512 | 1 | Un=2 Uk=5 Uv=3 | 32 |  | [v512_m1_un2_uk5_uv3.c](v512_m1_un2_uk5_uv3.c) |
| 512 | 1 | Un=2 Uk=7 Uv=2 | 30 |  | [v512_m1_un2_uk7_uv2.c](v512_m1_un2_uk7_uv2.c) |
| 512 | 1 | Un=2 Uk=15 Uv=1 | 32 |  | [v512_m1_un2_uk15_uv1.c](v512_m1_un2_uk15_uv1.c) |
| 512 | 2 | Un=1 Uk=1 Uv=9 | 22 |  | [v512_m2_un1_uk1_uv9.c](v512_m2_un1_uk1_uv9.c) |
| 512 | 2 | Un=1 Uk=2 Uv=7 | 32 |  | [v512_m2_un1_uk2_uv7.c](v512_m2_un1_uk2_uv7.c) |
| 512 | 2 | Un=1 Uk=3 Uv=4 | 28 |  | [v512_m2_un1_uk3_uv4.c](v512_m2_un1_uk3_uv4.c) |
| 512 | 2 | Un=1 Uk=4 Uv=3 | 28 |  | [v512_m2_un1_uk4_uv3.c](v512_m2_un1_uk4_uv3.c) |
| 512 | 2 | Un=1 Uk=7 Uv=2 | 32 |  | [v512_m2_un1_uk7_uv2.c](v512_m2_un1_uk7_uv2.c) |
| 512 | 2 | Un=1 Uk=14 Uv=1 | 32 |  | [v512_m2_un1_uk14_uv1.c](v512_m2_un1_uk14_uv1.c) |
| 512 | 2 | Un=2 Uk=1 Uv=7 | 32 |  | [v512_m2_un2_uk1_uv7.c](v512_m2_un2_uk1_uv7.c) |
| 512 | 2 | Un=2 Uk=2 Uv=3 | 28 |  | [v512_m2_un2_uk2_uv3.c](v512_m2_un2_uk2_uv3.c) |
| 512 | 2 | Un=2 Uk=3 Uv=2 | 28 |  | [v512_m2_un2_uk3_uv2.c](v512_m2_un2_uk3_uv2.c) |
| 512 | 2 | Un=2 Uk=7 Uv=1 | 32 |  | [v512_m2_un2_uk7_uv1.c](v512_m2_un2_uk7_uv1.c) |
| 512 | 4 | Un=1 Uk=1 Uv=4 | 24 |  | [v512_m4_un1_uk1_uv4.c](v512_m4_un1_uk1_uv4.c) |
| 512 | 4 | Un=1 Uk=2 Uv=3 | 32 |  | [v512_m4_un1_uk2_uv3.c](v512_m4_un1_uk2_uv3.c) |
| 512 | 4 | Un=1 Uk=3 Uv=2 | 32 |  | [v512_m4_un1_uk3_uv2.c](v512_m4_un1_uk3_uv2.c) |
| 512 | 4 | Un=1 Uk=6 Uv=1 | 32 |  | [v512_m4_un1_uk6_uv1.c](v512_m4_un1_uk6_uv1.c) |
| 512 | 4 | Un=2 Uk=1 Uv=3 | 32 |  | [v512_m4_un2_uk1_uv3.c](v512_m4_un2_uk1_uv3.c) |
| 512 | 4 | Un=2 Uk=3 Uv=1 | 32 |  | [v512_m4_un2_uk3_uv1.c](v512_m4_un2_uk3_uv1.c) |
| 512 | 8 | Un=1 Uk=2 Uv=1 | 32 |  | [v512_m8_un1_uk2_uv1.c](v512_m8_un1_uk2_uv1.c) |
| 512 | 8 | Un=2 Uk=1 Uv=1 | 32 |  | [v512_m8_un2_uk1_uv1.c](v512_m8_un2_uk1_uv1.c) |
| 1024 | 1 | Un=1 Uk=3 Uv=9 | 29 |  | [v1024_m1_un1_uk3_uv9.c](v1024_m1_un1_uk3_uv9.c) |
| 1024 | 1 | Un=1 Uk=4 Uv=7 | 30 |  | [v1024_m1_un1_uk4_uv7.c](v1024_m1_un1_uk4_uv7.c) |
| 1024 | 1 | Un=1 Uk=5 Uv=6 | 32 |  | [v1024_m1_un1_uk5_uv6.c](v1024_m1_un1_uk5_uv6.c) |
| 1024 | 1 | Un=1 Uk=6 Uv=5 | 32 |  | [v1024_m1_un1_uk6_uv5.c](v1024_m1_un1_uk6_uv5.c) |
| 1024 | 1 | Un=1 Uk=7 Uv=4 | 30 |  | [v1024_m1_un1_uk7_uv4.c](v1024_m1_un1_uk7_uv4.c) |
| 1024 | 1 | Un=1 Uk=10 Uv=3 | 32 |  | [v1024_m1_un1_uk10_uv3.c](v1024_m1_un1_uk10_uv3.c) |
| 1024 | 1 | Un=1 Uk=15 Uv=2 | 32 |  | [v1024_m1_un1_uk15_uv2.c](v1024_m1_un1_uk15_uv2.c) |
| 1024 | 1 | Un=1 Uk=30 Uv=1 | 32 |  | [v1024_m1_un1_uk30_uv1.c](v1024_m1_un1_uk30_uv1.c) |
| 1024 | 1 | Un=2 Uk=1 Uv=9 | 20 |  | [v1024_m1_un2_uk1_uv9.c](v1024_m1_un2_uk1_uv9.c) |
| 1024 | 1 | Un=2 Uk=2 Uv=7 | 30 |  | [v1024_m1_un2_uk2_uv7.c](v1024_m1_un2_uk2_uv7.c) |
| 1024 | 1 | Un=2 Uk=3 Uv=5 | 32 |  | [v1024_m1_un2_uk3_uv5.c](v1024_m1_un2_uk3_uv5.c) |
| 1024 | 1 | Un=2 Uk=5 Uv=3 | 32 |  | [v1024_m1_un2_uk5_uv3.c](v1024_m1_un2_uk5_uv3.c) |
| 1024 | 1 | Un=2 Uk=7 Uv=2 | 30 |  | [v1024_m1_un2_uk7_uv2.c](v1024_m1_un2_uk7_uv2.c) |
| 1024 | 1 | Un=2 Uk=15 Uv=1 | 32 |  | [v1024_m1_un2_uk15_uv1.c](v1024_m1_un2_uk15_uv1.c) |
| 1024 | 2 | Un=1 Uk=3 Uv=4 | 28 |  | [v1024_m2_un1_uk3_uv4.c](v1024_m2_un1_uk3_uv4.c) |
| 1024 | 2 | Un=1 Uk=4 Uv=3 | 28 |  | [v1024_m2_un1_uk4_uv3.c](v1024_m2_un1_uk4_uv3.c) |
| 1024 | 2 | Un=1 Uk=7 Uv=2 | 32 |  | [v1024_m2_un1_uk7_uv2.c](v1024_m2_un1_uk7_uv2.c) |
| 1024 | 2 | Un=1 Uk=14 Uv=1 | 32 |  | [v1024_m2_un1_uk14_uv1.c](v1024_m2_un1_uk14_uv1.c) |
| 1024 | 2 | Un=2 Uk=1 Uv=4 | 20 |  | [v1024_m2_un2_uk1_uv4.c](v1024_m2_un2_uk1_uv4.c) |
| 1024 | 2 | Un=2 Uk=2 Uv=3 | 28 |  | [v1024_m2_un2_uk2_uv3.c](v1024_m2_un2_uk2_uv3.c) |
| 1024 | 2 | Un=2 Uk=3 Uv=2 | 28 |  | [v1024_m2_un2_uk3_uv2.c](v1024_m2_un2_uk3_uv2.c) |
| 1024 | 2 | Un=2 Uk=7 Uv=1 | 32 |  | [v1024_m2_un2_uk7_uv1.c](v1024_m2_un2_uk7_uv1.c) |
| 1024 | 4 | Un=1 Uk=3 Uv=2 | 32 |  | [v1024_m4_un1_uk3_uv2.c](v1024_m4_un1_uk3_uv2.c) |
| 1024 | 4 | Un=1 Uk=6 Uv=1 | 32 |  | [v1024_m4_un1_uk6_uv1.c](v1024_m4_un1_uk6_uv1.c) |
| 1024 | 4 | Un=2 Uk=1 Uv=2 | 24 |  | [v1024_m4_un2_uk1_uv2.c](v1024_m4_un2_uk1_uv2.c) |
| 1024 | 4 | Un=2 Uk=3 Uv=1 | 32 |  | [v1024_m4_un2_uk3_uv1.c](v1024_m4_un2_uk3_uv1.c) |
| 1024 | 8 | Un=1 Uk=2 Uv=1 | 32 |  | [v1024_m8_un1_uk2_uv1.c](v1024_m8_un1_uk2_uv1.c) |
| 1024 | 8 | Un=2 Uk=1 Uv=1 | 32 |  | [v1024_m8_un2_uk1_uv1.c](v1024_m8_un2_uk1_uv1.c) |
| 2048 | 1 | Un=1 Uk=7 Uv=4 | 30 |  | [v2048_m1_un1_uk7_uv4.c](v2048_m1_un1_uk7_uv4.c) |
| 2048 | 1 | Un=1 Uk=10 Uv=3 | 32 |  | [v2048_m1_un1_uk10_uv3.c](v2048_m1_un1_uk10_uv3.c) |
| 2048 | 1 | Un=1 Uk=15 Uv=2 | 32 |  | [v2048_m1_un1_uk15_uv2.c](v2048_m1_un1_uk15_uv2.c) |
| 2048 | 1 | Un=1 Uk=30 Uv=1 | 32 |  | [v2048_m1_un1_uk30_uv1.c](v2048_m1_un1_uk30_uv1.c) |
| 2048 | 1 | Un=2 Uk=3 Uv=4 | 26 |  | [v2048_m1_un2_uk3_uv4.c](v2048_m1_un2_uk3_uv4.c) |
| 2048 | 1 | Un=2 Uk=5 Uv=3 | 32 |  | [v2048_m1_un2_uk5_uv3.c](v2048_m1_un2_uk5_uv3.c) |
| 2048 | 1 | Un=2 Uk=7 Uv=2 | 30 |  | [v2048_m1_un2_uk7_uv2.c](v2048_m1_un2_uk7_uv2.c) |
| 2048 | 1 | Un=2 Uk=15 Uv=1 | 32 |  | [v2048_m1_un2_uk15_uv1.c](v2048_m1_un2_uk15_uv1.c) |
| 2048 | 2 | Un=1 Uk=7 Uv=2 | 32 |  | [v2048_m2_un1_uk7_uv2.c](v2048_m2_un1_uk7_uv2.c) |
| 2048 | 2 | Un=1 Uk=14 Uv=1 | 32 |  | [v2048_m2_un1_uk14_uv1.c](v2048_m2_un1_uk14_uv1.c) |
| 2048 | 2 | Un=2 Uk=3 Uv=2 | 28 |  | [v2048_m2_un2_uk3_uv2.c](v2048_m2_un2_uk3_uv2.c) |
| 2048 | 2 | Un=2 Uk=7 Uv=1 | 32 |  | [v2048_m2_un2_uk7_uv1.c](v2048_m2_un2_uk7_uv1.c) |
| 2048 | 4 | Un=1 Uk=6 Uv=1 | 32 |  | [v2048_m4_un1_uk6_uv1.c](v2048_m4_un1_uk6_uv1.c) |
| 2048 | 4 | Un=2 Uk=3 Uv=1 | 32 |  | [v2048_m4_un2_uk3_uv1.c](v2048_m4_un2_uk3_uv1.c) |
| 2048 | 8 | Un=1 Uk=2 Uv=1 | 32 |  | [v2048_m8_un1_uk2_uv1.c](v2048_m8_un1_uk2_uv1.c) |
| 2048 | 8 | Un=2 Uk=1 Uv=1 | 32 |  | [v2048_m8_un2_uk1_uv1.c](v2048_m8_un2_uk1_uv1.c) |
| 4096 | 1 | Un=1 Uk=15 Uv=2 | 32 |  | [v4096_m1_un1_uk15_uv2.c](v4096_m1_un1_uk15_uv2.c) |
| 4096 | 1 | Un=1 Uk=30 Uv=1 | 32 |  | [v4096_m1_un1_uk30_uv1.c](v4096_m1_un1_uk30_uv1.c) |
| 4096 | 1 | Un=2 Uk=7 Uv=2 | 30 |  | [v4096_m1_un2_uk7_uv2.c](v4096_m1_un2_uk7_uv2.c) |
| 4096 | 1 | Un=2 Uk=15 Uv=1 | 32 |  | [v4096_m1_un2_uk15_uv1.c](v4096_m1_un2_uk15_uv1.c) |
| 4096 | 2 | Un=1 Uk=14 Uv=1 | 32 |  | [v4096_m2_un1_uk14_uv1.c](v4096_m2_un1_uk14_uv1.c) |
| 4096 | 2 | Un=2 Uk=7 Uv=1 | 32 |  | [v4096_m2_un2_uk7_uv1.c](v4096_m2_un2_uk7_uv1.c) |
| 4096 | 4 | Un=1 Uk=6 Uv=1 | 32 |  | [v4096_m4_un1_uk6_uv1.c](v4096_m4_un1_uk6_uv1.c) |
| 4096 | 4 | Un=2 Uk=3 Uv=1 | 32 |  | [v4096_m4_un2_uk3_uv1.c](v4096_m4_un2_uk3_uv1.c) |
| 8192 | 1 | Un=1 Uk=30 Uv=1 | 32 |  | [v8192_m1_un1_uk30_uv1.c](v8192_m1_un1_uk30_uv1.c) |
| 8192 | 1 | Un=2 Uk=15 Uv=1 | 32 |  | [v8192_m1_un2_uk15_uv1.c](v8192_m1_un2_uk15_uv1.c) |
| 8192 | 2 | Un=1 Uk=14 Uv=1 | 32 |  | [v8192_m2_un1_uk14_uv1.c](v8192_m2_un1_uk14_uv1.c) |
| 8192 | 2 | Un=2 Uk=7 Uv=1 | 32 |  | [v8192_m2_un2_uk7_uv1.c](v8192_m2_un2_uk7_uv1.c) |
