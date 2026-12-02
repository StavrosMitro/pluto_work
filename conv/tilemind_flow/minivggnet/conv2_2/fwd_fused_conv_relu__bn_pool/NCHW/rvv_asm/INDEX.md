> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# NCHW / H2 — inline RVV assembly

[Simple χωρίς unroll](simple.c) · [Κανόνες και flow](../../../../../../../../experiments/fusion/four_variants_20261116/ASM_README.md)

240 maximal configurations, 6 historical controls. Όλα compile PASS για τα δύο ABIs.

| VLEN | LMUL | Factors | Conv regs | Πραγματικά Spike VLENS | C |
|---|---|---|---|---|---|
| 256 | 1 | Un=1 Uk=1 Uh=15 Uv=2 | 32 | 256 | [v256_m1_un1_uk1_uh15_uv2.c](v256_m1_un1_uk1_uh15_uv2.c) |
| 256 | 1 | Un=2 Uk=2 Uh=3 Uv=2 | 26 | 256 | [v256_m1_un2_uk2_uh3_uv2.c](v256_m1_un2_uk2_uh3_uv2.c) |
| 256 | 1 | Un=3 Uk=3 Uh=3 Uv=1 | 29 | 256 | [v256_m1_un3_uk3_uh3_uv1.c](v256_m1_un3_uk3_uh3_uv1.c) |
| 256 | 2 | Un=1 Uk=1 Uh=14 Uv=1 | 32 | 256 | [v256_m2_un1_uk1_uh14_uv1.c](v256_m2_un1_uk1_uh14_uv1.c) |
| 512 | 1 | Un=1 Uk=1 Uh=16 Uv=1 | 18 |  | [v512_m1_un1_uk1_uh16_uv1.c](v512_m1_un1_uk1_uh16_uv1.c) |
| 512 | 1 | Un=2 Uk=2 Uh=7 Uv=1 | 30 |  | [v512_m1_un2_uk2_uh7_uv1.c](v512_m1_un2_uk2_uh7_uv1.c) |
| 512 | 1 | Un=3 Uk=3 Uh=3 Uv=1 | 29 |  | [v512_m1_un3_uk3_uh3_uv1.c](v512_m1_un3_uk3_uh3_uv1.c) |
| 256 | 1 | Un=1 Uk=1 Uh=16 Uv=1 | 18 |  | [v256_m1_un1_uk1_uh16_uv1.c](v256_m1_un1_uk1_uh16_uv1.c) |
| 256 | 1 | Un=1 Uk=2 Uh=7 Uv=2 | 30 |  | [v256_m1_un1_uk2_uh7_uv2.c](v256_m1_un1_uk2_uh7_uv2.c) |
| 256 | 1 | Un=1 Uk=2 Uh=15 Uv=1 | 32 |  | [v256_m1_un1_uk2_uh15_uv1.c](v256_m1_un1_uk2_uh15_uv1.c) |
| 256 | 1 | Un=1 Uk=3 Uh=5 Uv=2 | 32 |  | [v256_m1_un1_uk3_uh5_uv2.c](v256_m1_un1_uk3_uh5_uv2.c) |
| 256 | 1 | Un=1 Uk=3 Uh=10 Uv=1 | 32 |  | [v256_m1_un1_uk3_uh10_uv1.c](v256_m1_un1_uk3_uh10_uv1.c) |
| 256 | 1 | Un=1 Uk=4 Uh=7 Uv=1 | 30 |  | [v256_m1_un1_uk4_uh7_uv1.c](v256_m1_un1_uk4_uh7_uv1.c) |
| 256 | 1 | Un=1 Uk=5 Uh=3 Uv=2 | 32 |  | [v256_m1_un1_uk5_uh3_uv2.c](v256_m1_un1_uk5_uh3_uv2.c) |
| 256 | 1 | Un=1 Uk=5 Uh=6 Uv=1 | 32 |  | [v256_m1_un1_uk5_uh6_uv1.c](v256_m1_un1_uk5_uh6_uv1.c) |
| 256 | 1 | Un=1 Uk=6 Uh=5 Uv=1 | 32 |  | [v256_m1_un1_uk6_uh5_uv1.c](v256_m1_un1_uk6_uh5_uv1.c) |
| 256 | 1 | Un=1 Uk=7 Uh=2 Uv=2 | 30 |  | [v256_m1_un1_uk7_uh2_uv2.c](v256_m1_un1_uk7_uh2_uv2.c) |
| 256 | 1 | Un=1 Uk=7 Uh=4 Uv=1 | 30 |  | [v256_m1_un1_uk7_uh4_uv1.c](v256_m1_un1_uk7_uh4_uv1.c) |
| 256 | 1 | Un=1 Uk=10 Uh=3 Uv=1 | 32 |  | [v256_m1_un1_uk10_uh3_uv1.c](v256_m1_un1_uk10_uh3_uv1.c) |
| 256 | 1 | Un=1 Uk=15 Uh=1 Uv=2 | 32 |  | [v256_m1_un1_uk15_uh1_uv2.c](v256_m1_un1_uk15_uh1_uv2.c) |
| 256 | 1 | Un=1 Uk=15 Uh=2 Uv=1 | 32 |  | [v256_m1_un1_uk15_uh2_uv1.c](v256_m1_un1_uk15_uh2_uv1.c) |
| 256 | 1 | Un=1 Uk=30 Uh=1 Uv=1 | 32 |  | [v256_m1_un1_uk30_uh1_uv1.c](v256_m1_un1_uk30_uh1_uv1.c) |
| 256 | 1 | Un=2 Uk=1 Uh=7 Uv=2 | 30 |  | [v256_m1_un2_uk1_uh7_uv2.c](v256_m1_un2_uk1_uh7_uv2.c) |
| 256 | 1 | Un=2 Uk=1 Uh=15 Uv=1 | 32 |  | [v256_m1_un2_uk1_uh15_uv1.c](v256_m1_un2_uk1_uh15_uv1.c) |
| 256 | 1 | Un=2 Uk=2 Uh=7 Uv=1 | 30 |  | [v256_m1_un2_uk2_uh7_uv1.c](v256_m1_un2_uk2_uh7_uv1.c) |
| 256 | 1 | Un=2 Uk=3 Uh=2 Uv=2 | 26 |  | [v256_m1_un2_uk3_uh2_uv2.c](v256_m1_un2_uk3_uh2_uv2.c) |
| 256 | 1 | Un=2 Uk=3 Uh=5 Uv=1 | 32 |  | [v256_m1_un2_uk3_uh5_uv1.c](v256_m1_un2_uk3_uh5_uv1.c) |
| 256 | 1 | Un=2 Uk=5 Uh=3 Uv=1 | 32 |  | [v256_m1_un2_uk5_uh3_uv1.c](v256_m1_un2_uk5_uh3_uv1.c) |
| 256 | 1 | Un=2 Uk=7 Uh=1 Uv=2 | 30 |  | [v256_m1_un2_uk7_uh1_uv2.c](v256_m1_un2_uk7_uh1_uv2.c) |
| 256 | 1 | Un=2 Uk=7 Uh=2 Uv=1 | 30 |  | [v256_m1_un2_uk7_uh2_uv1.c](v256_m1_un2_uk7_uh2_uv1.c) |
| 256 | 1 | Un=2 Uk=15 Uh=1 Uv=1 | 32 |  | [v256_m1_un2_uk15_uh1_uv1.c](v256_m1_un2_uk15_uh1_uv1.c) |
| 256 | 1 | Un=3 Uk=1 Uh=5 Uv=2 | 32 |  | [v256_m1_un3_uk1_uh5_uv2.c](v256_m1_un3_uk1_uh5_uv2.c) |
| 256 | 1 | Un=3 Uk=1 Uh=10 Uv=1 | 32 |  | [v256_m1_un3_uk1_uh10_uv1.c](v256_m1_un3_uk1_uh10_uv1.c) |
| 256 | 1 | Un=3 Uk=2 Uh=2 Uv=2 | 26 |  | [v256_m1_un3_uk2_uh2_uv2.c](v256_m1_un3_uk2_uh2_uv2.c) |
| 256 | 1 | Un=3 Uk=2 Uh=5 Uv=1 | 32 |  | [v256_m1_un3_uk2_uh5_uv1.c](v256_m1_un3_uk2_uh5_uv1.c) |
| 256 | 1 | Un=3 Uk=5 Uh=1 Uv=2 | 32 |  | [v256_m1_un3_uk5_uh1_uv2.c](v256_m1_un3_uk5_uh1_uv2.c) |
| 256 | 1 | Un=3 Uk=5 Uh=2 Uv=1 | 32 |  | [v256_m1_un3_uk5_uh2_uv1.c](v256_m1_un3_uk5_uh2_uv1.c) |
| 256 | 1 | Un=3 Uk=10 Uh=1 Uv=1 | 32 |  | [v256_m1_un3_uk10_uh1_uv1.c](v256_m1_un3_uk10_uh1_uv1.c) |
| 256 | 1 | Un=4 Uk=1 Uh=7 Uv=1 | 30 |  | [v256_m1_un4_uk1_uh7_uv1.c](v256_m1_un4_uk1_uh7_uv1.c) |
| 256 | 1 | Un=4 Uk=7 Uh=1 Uv=1 | 30 |  | [v256_m1_un4_uk7_uh1_uv1.c](v256_m1_un4_uk7_uh1_uv1.c) |
| 256 | 1 | Un=5 Uk=1 Uh=3 Uv=2 | 32 |  | [v256_m1_un5_uk1_uh3_uv2.c](v256_m1_un5_uk1_uh3_uv2.c) |
| 256 | 1 | Un=5 Uk=1 Uh=6 Uv=1 | 32 |  | [v256_m1_un5_uk1_uh6_uv1.c](v256_m1_un5_uk1_uh6_uv1.c) |
| 256 | 1 | Un=5 Uk=2 Uh=3 Uv=1 | 32 |  | [v256_m1_un5_uk2_uh3_uv1.c](v256_m1_un5_uk2_uh3_uv1.c) |
| 256 | 1 | Un=5 Uk=3 Uh=1 Uv=2 | 32 |  | [v256_m1_un5_uk3_uh1_uv2.c](v256_m1_un5_uk3_uh1_uv2.c) |
| 256 | 1 | Un=5 Uk=3 Uh=2 Uv=1 | 32 |  | [v256_m1_un5_uk3_uh2_uv1.c](v256_m1_un5_uk3_uh2_uv1.c) |
| 256 | 1 | Un=5 Uk=6 Uh=1 Uv=1 | 32 |  | [v256_m1_un5_uk6_uh1_uv1.c](v256_m1_un5_uk6_uh1_uv1.c) |
| 256 | 1 | Un=6 Uk=1 Uh=5 Uv=1 | 32 |  | [v256_m1_un6_uk1_uh5_uv1.c](v256_m1_un6_uk1_uh5_uv1.c) |
| 256 | 1 | Un=6 Uk=5 Uh=1 Uv=1 | 32 |  | [v256_m1_un6_uk5_uh1_uv1.c](v256_m1_un6_uk5_uh1_uv1.c) |
| 256 | 1 | Un=7 Uk=1 Uh=2 Uv=2 | 30 |  | [v256_m1_un7_uk1_uh2_uv2.c](v256_m1_un7_uk1_uh2_uv2.c) |
| 256 | 1 | Un=7 Uk=1 Uh=4 Uv=1 | 30 |  | [v256_m1_un7_uk1_uh4_uv1.c](v256_m1_un7_uk1_uh4_uv1.c) |
| 256 | 1 | Un=7 Uk=2 Uh=1 Uv=2 | 30 |  | [v256_m1_un7_uk2_uh1_uv2.c](v256_m1_un7_uk2_uh1_uv2.c) |
| 256 | 1 | Un=7 Uk=2 Uh=2 Uv=1 | 30 |  | [v256_m1_un7_uk2_uh2_uv1.c](v256_m1_un7_uk2_uh2_uv1.c) |
| 256 | 1 | Un=7 Uk=4 Uh=1 Uv=1 | 30 |  | [v256_m1_un7_uk4_uh1_uv1.c](v256_m1_un7_uk4_uh1_uv1.c) |
| 256 | 1 | Un=8 Uk=1 Uh=1 Uv=2 | 18 |  | [v256_m1_un8_uk1_uh1_uv2.c](v256_m1_un8_uk1_uh1_uv2.c) |
| 256 | 1 | Un=8 Uk=1 Uh=3 Uv=1 | 26 |  | [v256_m1_un8_uk1_uh3_uv1.c](v256_m1_un8_uk1_uh3_uv1.c) |
| 256 | 1 | Un=8 Uk=3 Uh=1 Uv=1 | 26 |  | [v256_m1_un8_uk3_uh1_uv1.c](v256_m1_un8_uk3_uh1_uv1.c) |
| 256 | 2 | Un=1 Uk=2 Uh=7 Uv=1 | 32 |  | [v256_m2_un1_uk2_uh7_uv1.c](v256_m2_un1_uk2_uh7_uv1.c) |
| 256 | 2 | Un=1 Uk=3 Uh=4 Uv=1 | 28 |  | [v256_m2_un1_uk3_uh4_uv1.c](v256_m2_un1_uk3_uh4_uv1.c) |
| 256 | 2 | Un=1 Uk=4 Uh=3 Uv=1 | 28 | 256 | [v256_m2_un1_uk4_uh3_uv1.c](v256_m2_un1_uk4_uh3_uv1.c) |
| 256 | 2 | Un=1 Uk=7 Uh=2 Uv=1 | 32 |  | [v256_m2_un1_uk7_uh2_uv1.c](v256_m2_un1_uk7_uh2_uv1.c) |
| 256 | 2 | Un=1 Uk=14 Uh=1 Uv=1 | 32 |  | [v256_m2_un1_uk14_uh1_uv1.c](v256_m2_un1_uk14_uh1_uv1.c) |
| 256 | 2 | Un=2 Uk=1 Uh=7 Uv=1 | 32 |  | [v256_m2_un2_uk1_uh7_uv1.c](v256_m2_un2_uk1_uh7_uv1.c) |
| 256 | 2 | Un=2 Uk=2 Uh=3 Uv=1 | 28 |  | [v256_m2_un2_uk2_uh3_uv1.c](v256_m2_un2_uk2_uh3_uv1.c) |
| 256 | 2 | Un=2 Uk=3 Uh=2 Uv=1 | 28 |  | [v256_m2_un2_uk3_uh2_uv1.c](v256_m2_un2_uk3_uh2_uv1.c) |
| 256 | 2 | Un=2 Uk=7 Uh=1 Uv=1 | 32 |  | [v256_m2_un2_uk7_uh1_uv1.c](v256_m2_un2_uk7_uh1_uv1.c) |
| 256 | 2 | Un=3 Uk=1 Uh=4 Uv=1 | 28 |  | [v256_m2_un3_uk1_uh4_uv1.c](v256_m2_un3_uk1_uh4_uv1.c) |
| 256 | 2 | Un=3 Uk=2 Uh=2 Uv=1 | 28 |  | [v256_m2_un3_uk2_uh2_uv1.c](v256_m2_un3_uk2_uh2_uv1.c) |
| 256 | 2 | Un=3 Uk=4 Uh=1 Uv=1 | 28 |  | [v256_m2_un3_uk4_uh1_uv1.c](v256_m2_un3_uk4_uh1_uv1.c) |
| 256 | 2 | Un=4 Uk=1 Uh=3 Uv=1 | 28 |  | [v256_m2_un4_uk1_uh3_uv1.c](v256_m2_un4_uk1_uh3_uv1.c) |
| 256 | 2 | Un=4 Uk=3 Uh=1 Uv=1 | 28 |  | [v256_m2_un4_uk3_uh1_uv1.c](v256_m2_un4_uk3_uh1_uv1.c) |
| 256 | 2 | Un=7 Uk=1 Uh=2 Uv=1 | 32 |  | [v256_m2_un7_uk1_uh2_uv1.c](v256_m2_un7_uk1_uh2_uv1.c) |
| 256 | 2 | Un=7 Uk=2 Uh=1 Uv=1 | 32 |  | [v256_m2_un7_uk2_uh1_uv1.c](v256_m2_un7_uk2_uh1_uv1.c) |
| 256 | 2 | Un=8 Uk=1 Uh=1 Uv=1 | 20 |  | [v256_m2_un8_uk1_uh1_uv1.c](v256_m2_un8_uk1_uh1_uv1.c) |
| 512 | 1 | Un=1 Uk=2 Uh=15 Uv=1 | 32 |  | [v512_m1_un1_uk2_uh15_uv1.c](v512_m1_un1_uk2_uh15_uv1.c) |
| 512 | 1 | Un=1 Uk=3 Uh=10 Uv=1 | 32 |  | [v512_m1_un1_uk3_uh10_uv1.c](v512_m1_un1_uk3_uh10_uv1.c) |
| 512 | 1 | Un=1 Uk=4 Uh=7 Uv=1 | 30 |  | [v512_m1_un1_uk4_uh7_uv1.c](v512_m1_un1_uk4_uh7_uv1.c) |
| 512 | 1 | Un=1 Uk=5 Uh=6 Uv=1 | 32 |  | [v512_m1_un1_uk5_uh6_uv1.c](v512_m1_un1_uk5_uh6_uv1.c) |
| 512 | 1 | Un=1 Uk=6 Uh=5 Uv=1 | 32 |  | [v512_m1_un1_uk6_uh5_uv1.c](v512_m1_un1_uk6_uh5_uv1.c) |
| 512 | 1 | Un=1 Uk=7 Uh=4 Uv=1 | 30 | 512,1024,2048,4096 | [v512_m1_un1_uk7_uh4_uv1.c](v512_m1_un1_uk7_uh4_uv1.c) |
| 512 | 1 | Un=1 Uk=10 Uh=3 Uv=1 | 32 |  | [v512_m1_un1_uk10_uh3_uv1.c](v512_m1_un1_uk10_uh3_uv1.c) |
| 512 | 1 | Un=1 Uk=15 Uh=2 Uv=1 | 32 |  | [v512_m1_un1_uk15_uh2_uv1.c](v512_m1_un1_uk15_uh2_uv1.c) |
| 512 | 1 | Un=1 Uk=30 Uh=1 Uv=1 | 32 |  | [v512_m1_un1_uk30_uh1_uv1.c](v512_m1_un1_uk30_uh1_uv1.c) |
| 512 | 1 | Un=2 Uk=1 Uh=15 Uv=1 | 32 |  | [v512_m1_un2_uk1_uh15_uv1.c](v512_m1_un2_uk1_uh15_uv1.c) |
| 512 | 1 | Un=2 Uk=3 Uh=5 Uv=1 | 32 |  | [v512_m1_un2_uk3_uh5_uv1.c](v512_m1_un2_uk3_uh5_uv1.c) |
| 512 | 1 | Un=2 Uk=5 Uh=3 Uv=1 | 32 |  | [v512_m1_un2_uk5_uh3_uv1.c](v512_m1_un2_uk5_uh3_uv1.c) |
| 512 | 1 | Un=2 Uk=7 Uh=2 Uv=1 | 30 |  | [v512_m1_un2_uk7_uh2_uv1.c](v512_m1_un2_uk7_uh2_uv1.c) |
| 512 | 1 | Un=2 Uk=15 Uh=1 Uv=1 | 32 |  | [v512_m1_un2_uk15_uh1_uv1.c](v512_m1_un2_uk15_uh1_uv1.c) |
| 512 | 1 | Un=3 Uk=1 Uh=10 Uv=1 | 32 |  | [v512_m1_un3_uk1_uh10_uv1.c](v512_m1_un3_uk1_uh10_uv1.c) |
| 512 | 1 | Un=3 Uk=2 Uh=5 Uv=1 | 32 |  | [v512_m1_un3_uk2_uh5_uv1.c](v512_m1_un3_uk2_uh5_uv1.c) |
| 512 | 1 | Un=3 Uk=5 Uh=2 Uv=1 | 32 |  | [v512_m1_un3_uk5_uh2_uv1.c](v512_m1_un3_uk5_uh2_uv1.c) |
| 512 | 1 | Un=3 Uk=10 Uh=1 Uv=1 | 32 |  | [v512_m1_un3_uk10_uh1_uv1.c](v512_m1_un3_uk10_uh1_uv1.c) |
| 512 | 1 | Un=4 Uk=1 Uh=7 Uv=1 | 30 |  | [v512_m1_un4_uk1_uh7_uv1.c](v512_m1_un4_uk1_uh7_uv1.c) |
| 512 | 1 | Un=4 Uk=7 Uh=1 Uv=1 | 30 |  | [v512_m1_un4_uk7_uh1_uv1.c](v512_m1_un4_uk7_uh1_uv1.c) |
| 512 | 1 | Un=5 Uk=1 Uh=6 Uv=1 | 32 |  | [v512_m1_un5_uk1_uh6_uv1.c](v512_m1_un5_uk1_uh6_uv1.c) |
| 512 | 1 | Un=5 Uk=2 Uh=3 Uv=1 | 32 |  | [v512_m1_un5_uk2_uh3_uv1.c](v512_m1_un5_uk2_uh3_uv1.c) |
| 512 | 1 | Un=5 Uk=3 Uh=2 Uv=1 | 32 |  | [v512_m1_un5_uk3_uh2_uv1.c](v512_m1_un5_uk3_uh2_uv1.c) |
| 512 | 1 | Un=5 Uk=6 Uh=1 Uv=1 | 32 |  | [v512_m1_un5_uk6_uh1_uv1.c](v512_m1_un5_uk6_uh1_uv1.c) |
| 512 | 1 | Un=6 Uk=1 Uh=5 Uv=1 | 32 |  | [v512_m1_un6_uk1_uh5_uv1.c](v512_m1_un6_uk1_uh5_uv1.c) |
| 512 | 1 | Un=6 Uk=5 Uh=1 Uv=1 | 32 |  | [v512_m1_un6_uk5_uh1_uv1.c](v512_m1_un6_uk5_uh1_uv1.c) |
| 512 | 1 | Un=7 Uk=1 Uh=4 Uv=1 | 30 |  | [v512_m1_un7_uk1_uh4_uv1.c](v512_m1_un7_uk1_uh4_uv1.c) |
| 512 | 1 | Un=7 Uk=2 Uh=2 Uv=1 | 30 |  | [v512_m1_un7_uk2_uh2_uv1.c](v512_m1_un7_uk2_uh2_uv1.c) |
| 512 | 1 | Un=7 Uk=4 Uh=1 Uv=1 | 30 |  | [v512_m1_un7_uk4_uh1_uv1.c](v512_m1_un7_uk4_uh1_uv1.c) |
| 512 | 1 | Un=8 Uk=1 Uh=3 Uv=1 | 26 |  | [v512_m1_un8_uk1_uh3_uv1.c](v512_m1_un8_uk1_uh3_uv1.c) |
| 512 | 1 | Un=8 Uk=3 Uh=1 Uv=1 | 26 |  | [v512_m1_un8_uk3_uh1_uv1.c](v512_m1_un8_uk3_uh1_uv1.c) |
| 1024 | 1 | Un=1 Uk=1 Uh=16 Uv=1 | 18 |  | [v1024_m1_un1_uk1_uh16_uv1.c](v1024_m1_un1_uk1_uh16_uv1.c) |
| 1024 | 1 | Un=1 Uk=2 Uh=15 Uv=1 | 32 |  | [v1024_m1_un1_uk2_uh15_uv1.c](v1024_m1_un1_uk2_uh15_uv1.c) |
| 1024 | 1 | Un=1 Uk=3 Uh=10 Uv=1 | 32 |  | [v1024_m1_un1_uk3_uh10_uv1.c](v1024_m1_un1_uk3_uh10_uv1.c) |
| 1024 | 1 | Un=1 Uk=4 Uh=7 Uv=1 | 30 |  | [v1024_m1_un1_uk4_uh7_uv1.c](v1024_m1_un1_uk4_uh7_uv1.c) |
| 1024 | 1 | Un=1 Uk=5 Uh=6 Uv=1 | 32 |  | [v1024_m1_un1_uk5_uh6_uv1.c](v1024_m1_un1_uk5_uh6_uv1.c) |
| 1024 | 1 | Un=1 Uk=6 Uh=5 Uv=1 | 32 |  | [v1024_m1_un1_uk6_uh5_uv1.c](v1024_m1_un1_uk6_uh5_uv1.c) |
| 1024 | 1 | Un=1 Uk=7 Uh=4 Uv=1 | 30 | 512,1024,2048,4096 | [v1024_m1_un1_uk7_uh4_uv1.c](v1024_m1_un1_uk7_uh4_uv1.c) |
| 1024 | 1 | Un=1 Uk=10 Uh=3 Uv=1 | 32 |  | [v1024_m1_un1_uk10_uh3_uv1.c](v1024_m1_un1_uk10_uh3_uv1.c) |
| 1024 | 1 | Un=1 Uk=15 Uh=2 Uv=1 | 32 |  | [v1024_m1_un1_uk15_uh2_uv1.c](v1024_m1_un1_uk15_uh2_uv1.c) |
| 1024 | 1 | Un=1 Uk=30 Uh=1 Uv=1 | 32 |  | [v1024_m1_un1_uk30_uh1_uv1.c](v1024_m1_un1_uk30_uh1_uv1.c) |
| 1024 | 1 | Un=2 Uk=1 Uh=15 Uv=1 | 32 |  | [v1024_m1_un2_uk1_uh15_uv1.c](v1024_m1_un2_uk1_uh15_uv1.c) |
| 1024 | 1 | Un=2 Uk=2 Uh=7 Uv=1 | 30 |  | [v1024_m1_un2_uk2_uh7_uv1.c](v1024_m1_un2_uk2_uh7_uv1.c) |
| 1024 | 1 | Un=2 Uk=3 Uh=5 Uv=1 | 32 |  | [v1024_m1_un2_uk3_uh5_uv1.c](v1024_m1_un2_uk3_uh5_uv1.c) |
| 1024 | 1 | Un=2 Uk=5 Uh=3 Uv=1 | 32 |  | [v1024_m1_un2_uk5_uh3_uv1.c](v1024_m1_un2_uk5_uh3_uv1.c) |
| 1024 | 1 | Un=2 Uk=7 Uh=2 Uv=1 | 30 |  | [v1024_m1_un2_uk7_uh2_uv1.c](v1024_m1_un2_uk7_uh2_uv1.c) |
| 1024 | 1 | Un=2 Uk=15 Uh=1 Uv=1 | 32 |  | [v1024_m1_un2_uk15_uh1_uv1.c](v1024_m1_un2_uk15_uh1_uv1.c) |
| 1024 | 1 | Un=3 Uk=1 Uh=10 Uv=1 | 32 |  | [v1024_m1_un3_uk1_uh10_uv1.c](v1024_m1_un3_uk1_uh10_uv1.c) |
| 1024 | 1 | Un=3 Uk=2 Uh=5 Uv=1 | 32 |  | [v1024_m1_un3_uk2_uh5_uv1.c](v1024_m1_un3_uk2_uh5_uv1.c) |
| 1024 | 1 | Un=3 Uk=3 Uh=3 Uv=1 | 29 |  | [v1024_m1_un3_uk3_uh3_uv1.c](v1024_m1_un3_uk3_uh3_uv1.c) |
| 1024 | 1 | Un=3 Uk=5 Uh=2 Uv=1 | 32 |  | [v1024_m1_un3_uk5_uh2_uv1.c](v1024_m1_un3_uk5_uh2_uv1.c) |
| 1024 | 1 | Un=3 Uk=10 Uh=1 Uv=1 | 32 |  | [v1024_m1_un3_uk10_uh1_uv1.c](v1024_m1_un3_uk10_uh1_uv1.c) |
| 1024 | 1 | Un=4 Uk=1 Uh=7 Uv=1 | 30 |  | [v1024_m1_un4_uk1_uh7_uv1.c](v1024_m1_un4_uk1_uh7_uv1.c) |
| 1024 | 1 | Un=4 Uk=7 Uh=1 Uv=1 | 30 |  | [v1024_m1_un4_uk7_uh1_uv1.c](v1024_m1_un4_uk7_uh1_uv1.c) |
| 1024 | 1 | Un=5 Uk=1 Uh=6 Uv=1 | 32 |  | [v1024_m1_un5_uk1_uh6_uv1.c](v1024_m1_un5_uk1_uh6_uv1.c) |
| 1024 | 1 | Un=5 Uk=2 Uh=3 Uv=1 | 32 |  | [v1024_m1_un5_uk2_uh3_uv1.c](v1024_m1_un5_uk2_uh3_uv1.c) |
| 1024 | 1 | Un=5 Uk=3 Uh=2 Uv=1 | 32 |  | [v1024_m1_un5_uk3_uh2_uv1.c](v1024_m1_un5_uk3_uh2_uv1.c) |
| 1024 | 1 | Un=5 Uk=6 Uh=1 Uv=1 | 32 |  | [v1024_m1_un5_uk6_uh1_uv1.c](v1024_m1_un5_uk6_uh1_uv1.c) |
| 1024 | 1 | Un=6 Uk=1 Uh=5 Uv=1 | 32 |  | [v1024_m1_un6_uk1_uh5_uv1.c](v1024_m1_un6_uk1_uh5_uv1.c) |
| 1024 | 1 | Un=6 Uk=5 Uh=1 Uv=1 | 32 |  | [v1024_m1_un6_uk5_uh1_uv1.c](v1024_m1_un6_uk5_uh1_uv1.c) |
| 1024 | 1 | Un=7 Uk=1 Uh=4 Uv=1 | 30 |  | [v1024_m1_un7_uk1_uh4_uv1.c](v1024_m1_un7_uk1_uh4_uv1.c) |
| 1024 | 1 | Un=7 Uk=2 Uh=2 Uv=1 | 30 |  | [v1024_m1_un7_uk2_uh2_uv1.c](v1024_m1_un7_uk2_uh2_uv1.c) |
| 1024 | 1 | Un=7 Uk=4 Uh=1 Uv=1 | 30 |  | [v1024_m1_un7_uk4_uh1_uv1.c](v1024_m1_un7_uk4_uh1_uv1.c) |
| 1024 | 1 | Un=8 Uk=1 Uh=3 Uv=1 | 26 |  | [v1024_m1_un8_uk1_uh3_uv1.c](v1024_m1_un8_uk1_uh3_uv1.c) |
| 1024 | 1 | Un=8 Uk=3 Uh=1 Uv=1 | 26 |  | [v1024_m1_un8_uk3_uh1_uv1.c](v1024_m1_un8_uk3_uh1_uv1.c) |
| 2048 | 1 | Un=1 Uk=1 Uh=16 Uv=1 | 18 |  | [v2048_m1_un1_uk1_uh16_uv1.c](v2048_m1_un1_uk1_uh16_uv1.c) |
| 2048 | 1 | Un=1 Uk=2 Uh=15 Uv=1 | 32 |  | [v2048_m1_un1_uk2_uh15_uv1.c](v2048_m1_un1_uk2_uh15_uv1.c) |
| 2048 | 1 | Un=1 Uk=3 Uh=10 Uv=1 | 32 |  | [v2048_m1_un1_uk3_uh10_uv1.c](v2048_m1_un1_uk3_uh10_uv1.c) |
| 2048 | 1 | Un=1 Uk=4 Uh=7 Uv=1 | 30 |  | [v2048_m1_un1_uk4_uh7_uv1.c](v2048_m1_un1_uk4_uh7_uv1.c) |
| 2048 | 1 | Un=1 Uk=5 Uh=6 Uv=1 | 32 |  | [v2048_m1_un1_uk5_uh6_uv1.c](v2048_m1_un1_uk5_uh6_uv1.c) |
| 2048 | 1 | Un=1 Uk=6 Uh=5 Uv=1 | 32 |  | [v2048_m1_un1_uk6_uh5_uv1.c](v2048_m1_un1_uk6_uh5_uv1.c) |
| 2048 | 1 | Un=1 Uk=7 Uh=4 Uv=1 | 30 | 512,1024,2048,4096 | [v2048_m1_un1_uk7_uh4_uv1.c](v2048_m1_un1_uk7_uh4_uv1.c) |
| 2048 | 1 | Un=1 Uk=10 Uh=3 Uv=1 | 32 |  | [v2048_m1_un1_uk10_uh3_uv1.c](v2048_m1_un1_uk10_uh3_uv1.c) |
| 2048 | 1 | Un=1 Uk=15 Uh=2 Uv=1 | 32 |  | [v2048_m1_un1_uk15_uh2_uv1.c](v2048_m1_un1_uk15_uh2_uv1.c) |
| 2048 | 1 | Un=1 Uk=30 Uh=1 Uv=1 | 32 |  | [v2048_m1_un1_uk30_uh1_uv1.c](v2048_m1_un1_uk30_uh1_uv1.c) |
| 2048 | 1 | Un=2 Uk=1 Uh=15 Uv=1 | 32 |  | [v2048_m1_un2_uk1_uh15_uv1.c](v2048_m1_un2_uk1_uh15_uv1.c) |
| 2048 | 1 | Un=2 Uk=2 Uh=7 Uv=1 | 30 |  | [v2048_m1_un2_uk2_uh7_uv1.c](v2048_m1_un2_uk2_uh7_uv1.c) |
| 2048 | 1 | Un=2 Uk=3 Uh=5 Uv=1 | 32 |  | [v2048_m1_un2_uk3_uh5_uv1.c](v2048_m1_un2_uk3_uh5_uv1.c) |
| 2048 | 1 | Un=2 Uk=5 Uh=3 Uv=1 | 32 |  | [v2048_m1_un2_uk5_uh3_uv1.c](v2048_m1_un2_uk5_uh3_uv1.c) |
| 2048 | 1 | Un=2 Uk=7 Uh=2 Uv=1 | 30 |  | [v2048_m1_un2_uk7_uh2_uv1.c](v2048_m1_un2_uk7_uh2_uv1.c) |
| 2048 | 1 | Un=2 Uk=15 Uh=1 Uv=1 | 32 |  | [v2048_m1_un2_uk15_uh1_uv1.c](v2048_m1_un2_uk15_uh1_uv1.c) |
| 2048 | 1 | Un=3 Uk=1 Uh=10 Uv=1 | 32 |  | [v2048_m1_un3_uk1_uh10_uv1.c](v2048_m1_un3_uk1_uh10_uv1.c) |
| 2048 | 1 | Un=3 Uk=2 Uh=5 Uv=1 | 32 |  | [v2048_m1_un3_uk2_uh5_uv1.c](v2048_m1_un3_uk2_uh5_uv1.c) |
| 2048 | 1 | Un=3 Uk=3 Uh=3 Uv=1 | 29 |  | [v2048_m1_un3_uk3_uh3_uv1.c](v2048_m1_un3_uk3_uh3_uv1.c) |
| 2048 | 1 | Un=3 Uk=5 Uh=2 Uv=1 | 32 |  | [v2048_m1_un3_uk5_uh2_uv1.c](v2048_m1_un3_uk5_uh2_uv1.c) |
| 2048 | 1 | Un=3 Uk=10 Uh=1 Uv=1 | 32 |  | [v2048_m1_un3_uk10_uh1_uv1.c](v2048_m1_un3_uk10_uh1_uv1.c) |
| 2048 | 1 | Un=4 Uk=1 Uh=7 Uv=1 | 30 |  | [v2048_m1_un4_uk1_uh7_uv1.c](v2048_m1_un4_uk1_uh7_uv1.c) |
| 2048 | 1 | Un=4 Uk=7 Uh=1 Uv=1 | 30 |  | [v2048_m1_un4_uk7_uh1_uv1.c](v2048_m1_un4_uk7_uh1_uv1.c) |
| 2048 | 1 | Un=5 Uk=1 Uh=6 Uv=1 | 32 |  | [v2048_m1_un5_uk1_uh6_uv1.c](v2048_m1_un5_uk1_uh6_uv1.c) |
| 2048 | 1 | Un=5 Uk=2 Uh=3 Uv=1 | 32 |  | [v2048_m1_un5_uk2_uh3_uv1.c](v2048_m1_un5_uk2_uh3_uv1.c) |
| 2048 | 1 | Un=5 Uk=3 Uh=2 Uv=1 | 32 |  | [v2048_m1_un5_uk3_uh2_uv1.c](v2048_m1_un5_uk3_uh2_uv1.c) |
| 2048 | 1 | Un=5 Uk=6 Uh=1 Uv=1 | 32 |  | [v2048_m1_un5_uk6_uh1_uv1.c](v2048_m1_un5_uk6_uh1_uv1.c) |
| 2048 | 1 | Un=6 Uk=1 Uh=5 Uv=1 | 32 |  | [v2048_m1_un6_uk1_uh5_uv1.c](v2048_m1_un6_uk1_uh5_uv1.c) |
| 2048 | 1 | Un=6 Uk=5 Uh=1 Uv=1 | 32 |  | [v2048_m1_un6_uk5_uh1_uv1.c](v2048_m1_un6_uk5_uh1_uv1.c) |
| 2048 | 1 | Un=7 Uk=1 Uh=4 Uv=1 | 30 |  | [v2048_m1_un7_uk1_uh4_uv1.c](v2048_m1_un7_uk1_uh4_uv1.c) |
| 2048 | 1 | Un=7 Uk=2 Uh=2 Uv=1 | 30 |  | [v2048_m1_un7_uk2_uh2_uv1.c](v2048_m1_un7_uk2_uh2_uv1.c) |
| 2048 | 1 | Un=7 Uk=4 Uh=1 Uv=1 | 30 |  | [v2048_m1_un7_uk4_uh1_uv1.c](v2048_m1_un7_uk4_uh1_uv1.c) |
| 2048 | 1 | Un=8 Uk=1 Uh=3 Uv=1 | 26 |  | [v2048_m1_un8_uk1_uh3_uv1.c](v2048_m1_un8_uk1_uh3_uv1.c) |
| 2048 | 1 | Un=8 Uk=3 Uh=1 Uv=1 | 26 |  | [v2048_m1_un8_uk3_uh1_uv1.c](v2048_m1_un8_uk3_uh1_uv1.c) |
| 4096 | 1 | Un=1 Uk=1 Uh=16 Uv=1 | 18 |  | [v4096_m1_un1_uk1_uh16_uv1.c](v4096_m1_un1_uk1_uh16_uv1.c) |
| 4096 | 1 | Un=1 Uk=2 Uh=15 Uv=1 | 32 |  | [v4096_m1_un1_uk2_uh15_uv1.c](v4096_m1_un1_uk2_uh15_uv1.c) |
| 4096 | 1 | Un=1 Uk=3 Uh=10 Uv=1 | 32 |  | [v4096_m1_un1_uk3_uh10_uv1.c](v4096_m1_un1_uk3_uh10_uv1.c) |
| 4096 | 1 | Un=1 Uk=4 Uh=7 Uv=1 | 30 |  | [v4096_m1_un1_uk4_uh7_uv1.c](v4096_m1_un1_uk4_uh7_uv1.c) |
| 4096 | 1 | Un=1 Uk=5 Uh=6 Uv=1 | 32 |  | [v4096_m1_un1_uk5_uh6_uv1.c](v4096_m1_un1_uk5_uh6_uv1.c) |
| 4096 | 1 | Un=1 Uk=6 Uh=5 Uv=1 | 32 |  | [v4096_m1_un1_uk6_uh5_uv1.c](v4096_m1_un1_uk6_uh5_uv1.c) |
| 4096 | 1 | Un=1 Uk=7 Uh=4 Uv=1 | 30 | 512,1024,2048,4096 | [v4096_m1_un1_uk7_uh4_uv1.c](v4096_m1_un1_uk7_uh4_uv1.c) |
| 4096 | 1 | Un=1 Uk=10 Uh=3 Uv=1 | 32 |  | [v4096_m1_un1_uk10_uh3_uv1.c](v4096_m1_un1_uk10_uh3_uv1.c) |
| 4096 | 1 | Un=1 Uk=15 Uh=2 Uv=1 | 32 |  | [v4096_m1_un1_uk15_uh2_uv1.c](v4096_m1_un1_uk15_uh2_uv1.c) |
| 4096 | 1 | Un=1 Uk=30 Uh=1 Uv=1 | 32 |  | [v4096_m1_un1_uk30_uh1_uv1.c](v4096_m1_un1_uk30_uh1_uv1.c) |
| 4096 | 1 | Un=2 Uk=1 Uh=15 Uv=1 | 32 |  | [v4096_m1_un2_uk1_uh15_uv1.c](v4096_m1_un2_uk1_uh15_uv1.c) |
| 4096 | 1 | Un=2 Uk=2 Uh=7 Uv=1 | 30 |  | [v4096_m1_un2_uk2_uh7_uv1.c](v4096_m1_un2_uk2_uh7_uv1.c) |
| 4096 | 1 | Un=2 Uk=3 Uh=5 Uv=1 | 32 |  | [v4096_m1_un2_uk3_uh5_uv1.c](v4096_m1_un2_uk3_uh5_uv1.c) |
| 4096 | 1 | Un=2 Uk=5 Uh=3 Uv=1 | 32 |  | [v4096_m1_un2_uk5_uh3_uv1.c](v4096_m1_un2_uk5_uh3_uv1.c) |
| 4096 | 1 | Un=2 Uk=7 Uh=2 Uv=1 | 30 |  | [v4096_m1_un2_uk7_uh2_uv1.c](v4096_m1_un2_uk7_uh2_uv1.c) |
| 4096 | 1 | Un=2 Uk=15 Uh=1 Uv=1 | 32 |  | [v4096_m1_un2_uk15_uh1_uv1.c](v4096_m1_un2_uk15_uh1_uv1.c) |
| 4096 | 1 | Un=3 Uk=1 Uh=10 Uv=1 | 32 |  | [v4096_m1_un3_uk1_uh10_uv1.c](v4096_m1_un3_uk1_uh10_uv1.c) |
| 4096 | 1 | Un=3 Uk=2 Uh=5 Uv=1 | 32 |  | [v4096_m1_un3_uk2_uh5_uv1.c](v4096_m1_un3_uk2_uh5_uv1.c) |
| 4096 | 1 | Un=3 Uk=3 Uh=3 Uv=1 | 29 |  | [v4096_m1_un3_uk3_uh3_uv1.c](v4096_m1_un3_uk3_uh3_uv1.c) |
| 4096 | 1 | Un=3 Uk=5 Uh=2 Uv=1 | 32 |  | [v4096_m1_un3_uk5_uh2_uv1.c](v4096_m1_un3_uk5_uh2_uv1.c) |
| 4096 | 1 | Un=3 Uk=10 Uh=1 Uv=1 | 32 |  | [v4096_m1_un3_uk10_uh1_uv1.c](v4096_m1_un3_uk10_uh1_uv1.c) |
| 4096 | 1 | Un=4 Uk=1 Uh=7 Uv=1 | 30 |  | [v4096_m1_un4_uk1_uh7_uv1.c](v4096_m1_un4_uk1_uh7_uv1.c) |
| 4096 | 1 | Un=4 Uk=7 Uh=1 Uv=1 | 30 |  | [v4096_m1_un4_uk7_uh1_uv1.c](v4096_m1_un4_uk7_uh1_uv1.c) |
| 4096 | 1 | Un=5 Uk=1 Uh=6 Uv=1 | 32 |  | [v4096_m1_un5_uk1_uh6_uv1.c](v4096_m1_un5_uk1_uh6_uv1.c) |
| 4096 | 1 | Un=5 Uk=2 Uh=3 Uv=1 | 32 |  | [v4096_m1_un5_uk2_uh3_uv1.c](v4096_m1_un5_uk2_uh3_uv1.c) |
| 4096 | 1 | Un=5 Uk=3 Uh=2 Uv=1 | 32 |  | [v4096_m1_un5_uk3_uh2_uv1.c](v4096_m1_un5_uk3_uh2_uv1.c) |
| 4096 | 1 | Un=5 Uk=6 Uh=1 Uv=1 | 32 |  | [v4096_m1_un5_uk6_uh1_uv1.c](v4096_m1_un5_uk6_uh1_uv1.c) |
| 4096 | 1 | Un=6 Uk=1 Uh=5 Uv=1 | 32 |  | [v4096_m1_un6_uk1_uh5_uv1.c](v4096_m1_un6_uk1_uh5_uv1.c) |
| 4096 | 1 | Un=6 Uk=5 Uh=1 Uv=1 | 32 |  | [v4096_m1_un6_uk5_uh1_uv1.c](v4096_m1_un6_uk5_uh1_uv1.c) |
| 4096 | 1 | Un=7 Uk=1 Uh=4 Uv=1 | 30 |  | [v4096_m1_un7_uk1_uh4_uv1.c](v4096_m1_un7_uk1_uh4_uv1.c) |
| 4096 | 1 | Un=7 Uk=2 Uh=2 Uv=1 | 30 |  | [v4096_m1_un7_uk2_uh2_uv1.c](v4096_m1_un7_uk2_uh2_uv1.c) |
| 4096 | 1 | Un=7 Uk=4 Uh=1 Uv=1 | 30 |  | [v4096_m1_un7_uk4_uh1_uv1.c](v4096_m1_un7_uk4_uh1_uv1.c) |
| 4096 | 1 | Un=8 Uk=1 Uh=3 Uv=1 | 26 |  | [v4096_m1_un8_uk1_uh3_uv1.c](v4096_m1_un8_uk1_uh3_uv1.c) |
| 4096 | 1 | Un=8 Uk=3 Uh=1 Uv=1 | 26 |  | [v4096_m1_un8_uk3_uh1_uv1.c](v4096_m1_un8_uk3_uh1_uv1.c) |
| 8192 | 1 | Un=1 Uk=1 Uh=16 Uv=1 | 18 |  | [v8192_m1_un1_uk1_uh16_uv1.c](v8192_m1_un1_uk1_uh16_uv1.c) |
| 8192 | 1 | Un=1 Uk=2 Uh=15 Uv=1 | 32 |  | [v8192_m1_un1_uk2_uh15_uv1.c](v8192_m1_un1_uk2_uh15_uv1.c) |
| 8192 | 1 | Un=1 Uk=3 Uh=10 Uv=1 | 32 |  | [v8192_m1_un1_uk3_uh10_uv1.c](v8192_m1_un1_uk3_uh10_uv1.c) |
| 8192 | 1 | Un=1 Uk=4 Uh=7 Uv=1 | 30 |  | [v8192_m1_un1_uk4_uh7_uv1.c](v8192_m1_un1_uk4_uh7_uv1.c) |
| 8192 | 1 | Un=1 Uk=5 Uh=6 Uv=1 | 32 |  | [v8192_m1_un1_uk5_uh6_uv1.c](v8192_m1_un1_uk5_uh6_uv1.c) |
| 8192 | 1 | Un=1 Uk=6 Uh=5 Uv=1 | 32 |  | [v8192_m1_un1_uk6_uh5_uv1.c](v8192_m1_un1_uk6_uh5_uv1.c) |
| 8192 | 1 | Un=1 Uk=7 Uh=4 Uv=1 | 30 | 512,1024,2048,4096 | [v8192_m1_un1_uk7_uh4_uv1.c](v8192_m1_un1_uk7_uh4_uv1.c) |
| 8192 | 1 | Un=1 Uk=10 Uh=3 Uv=1 | 32 |  | [v8192_m1_un1_uk10_uh3_uv1.c](v8192_m1_un1_uk10_uh3_uv1.c) |
| 8192 | 1 | Un=1 Uk=15 Uh=2 Uv=1 | 32 |  | [v8192_m1_un1_uk15_uh2_uv1.c](v8192_m1_un1_uk15_uh2_uv1.c) |
| 8192 | 1 | Un=1 Uk=30 Uh=1 Uv=1 | 32 |  | [v8192_m1_un1_uk30_uh1_uv1.c](v8192_m1_un1_uk30_uh1_uv1.c) |
| 8192 | 1 | Un=2 Uk=1 Uh=15 Uv=1 | 32 |  | [v8192_m1_un2_uk1_uh15_uv1.c](v8192_m1_un2_uk1_uh15_uv1.c) |
| 8192 | 1 | Un=2 Uk=2 Uh=7 Uv=1 | 30 |  | [v8192_m1_un2_uk2_uh7_uv1.c](v8192_m1_un2_uk2_uh7_uv1.c) |
| 8192 | 1 | Un=2 Uk=3 Uh=5 Uv=1 | 32 |  | [v8192_m1_un2_uk3_uh5_uv1.c](v8192_m1_un2_uk3_uh5_uv1.c) |
| 8192 | 1 | Un=2 Uk=5 Uh=3 Uv=1 | 32 |  | [v8192_m1_un2_uk5_uh3_uv1.c](v8192_m1_un2_uk5_uh3_uv1.c) |
| 8192 | 1 | Un=2 Uk=7 Uh=2 Uv=1 | 30 |  | [v8192_m1_un2_uk7_uh2_uv1.c](v8192_m1_un2_uk7_uh2_uv1.c) |
| 8192 | 1 | Un=2 Uk=15 Uh=1 Uv=1 | 32 |  | [v8192_m1_un2_uk15_uh1_uv1.c](v8192_m1_un2_uk15_uh1_uv1.c) |
| 8192 | 1 | Un=3 Uk=1 Uh=10 Uv=1 | 32 |  | [v8192_m1_un3_uk1_uh10_uv1.c](v8192_m1_un3_uk1_uh10_uv1.c) |
| 8192 | 1 | Un=3 Uk=2 Uh=5 Uv=1 | 32 |  | [v8192_m1_un3_uk2_uh5_uv1.c](v8192_m1_un3_uk2_uh5_uv1.c) |
| 8192 | 1 | Un=3 Uk=3 Uh=3 Uv=1 | 29 |  | [v8192_m1_un3_uk3_uh3_uv1.c](v8192_m1_un3_uk3_uh3_uv1.c) |
| 8192 | 1 | Un=3 Uk=5 Uh=2 Uv=1 | 32 |  | [v8192_m1_un3_uk5_uh2_uv1.c](v8192_m1_un3_uk5_uh2_uv1.c) |
| 8192 | 1 | Un=3 Uk=10 Uh=1 Uv=1 | 32 |  | [v8192_m1_un3_uk10_uh1_uv1.c](v8192_m1_un3_uk10_uh1_uv1.c) |
| 8192 | 1 | Un=4 Uk=1 Uh=7 Uv=1 | 30 |  | [v8192_m1_un4_uk1_uh7_uv1.c](v8192_m1_un4_uk1_uh7_uv1.c) |
| 8192 | 1 | Un=4 Uk=7 Uh=1 Uv=1 | 30 |  | [v8192_m1_un4_uk7_uh1_uv1.c](v8192_m1_un4_uk7_uh1_uv1.c) |
| 8192 | 1 | Un=5 Uk=1 Uh=6 Uv=1 | 32 |  | [v8192_m1_un5_uk1_uh6_uv1.c](v8192_m1_un5_uk1_uh6_uv1.c) |
| 8192 | 1 | Un=5 Uk=2 Uh=3 Uv=1 | 32 |  | [v8192_m1_un5_uk2_uh3_uv1.c](v8192_m1_un5_uk2_uh3_uv1.c) |
| 8192 | 1 | Un=5 Uk=3 Uh=2 Uv=1 | 32 |  | [v8192_m1_un5_uk3_uh2_uv1.c](v8192_m1_un5_uk3_uh2_uv1.c) |
| 8192 | 1 | Un=5 Uk=6 Uh=1 Uv=1 | 32 |  | [v8192_m1_un5_uk6_uh1_uv1.c](v8192_m1_un5_uk6_uh1_uv1.c) |
| 8192 | 1 | Un=6 Uk=1 Uh=5 Uv=1 | 32 |  | [v8192_m1_un6_uk1_uh5_uv1.c](v8192_m1_un6_uk1_uh5_uv1.c) |
| 8192 | 1 | Un=6 Uk=5 Uh=1 Uv=1 | 32 |  | [v8192_m1_un6_uk5_uh1_uv1.c](v8192_m1_un6_uk5_uh1_uv1.c) |
| 8192 | 1 | Un=7 Uk=1 Uh=4 Uv=1 | 30 |  | [v8192_m1_un7_uk1_uh4_uv1.c](v8192_m1_un7_uk1_uh4_uv1.c) |
| 8192 | 1 | Un=7 Uk=2 Uh=2 Uv=1 | 30 |  | [v8192_m1_un7_uk2_uh2_uv1.c](v8192_m1_un7_uk2_uh2_uv1.c) |
| 8192 | 1 | Un=7 Uk=4 Uh=1 Uv=1 | 30 |  | [v8192_m1_un7_uk4_uh1_uv1.c](v8192_m1_un7_uk4_uh1_uv1.c) |
| 8192 | 1 | Un=8 Uk=1 Uh=3 Uv=1 | 26 |  | [v8192_m1_un8_uk1_uh3_uv1.c](v8192_m1_un8_uk1_uh3_uv1.c) |
| 8192 | 1 | Un=8 Uk=3 Uh=1 Uv=1 | 26 |  | [v8192_m1_un8_uk3_uh1_uv1.c](v8192_m1_un8_uk3_uh1_uv1.c) |
| 1024 | 1 | Un=1 Uk=7 Uh=4 Uv=1 | 30 | 512,1024,2048,4096 | [v1024_m1_un1_uk7_uh4_uv1_old_control.c](v1024_m1_un1_uk7_uh4_uv1_old_control.c) |
| 256 | 2 | Un=1 Uk=4 Uh=3 Uv=1 | 28 | 256 | [v256_m2_un1_uk4_uh3_uv1_old_control.c](v256_m2_un1_uk4_uh3_uv1_old_control.c) |
| 4096 | 1 | Un=1 Uk=7 Uh=4 Uv=1 | 30 | 512,1024,2048,4096 | [v4096_m1_un1_uk7_uh4_uv1_old_control.c](v4096_m1_un1_uk7_uh4_uv1_old_control.c) |
| 2048 | 1 | Un=1 Uk=7 Uh=4 Uv=1 | 30 | 512,1024,2048,4096 | [v2048_m1_un1_uk7_uh4_uv1_old_control.c](v2048_m1_un1_uk7_uh4_uv1_old_control.c) |
| 512 | 1 | Un=1 Uk=7 Uh=4 Uv=1 | 30 | 512,1024,2048,4096 | [v512_m1_un1_uk7_uh4_uv1_old_control.c](v512_m1_un1_uk7_uh4_uv1_old_control.c) |
| 8192 | 1 | Un=1 Uk=7 Uh=4 Uv=1 | 30 | 512,1024,2048,4096 | [v8192_m1_un1_uk7_uh4_uv1_old_control.c](v8192_m1_un1_uk7_uh4_uv1_old_control.c) |
