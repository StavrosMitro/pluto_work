# Scalar spill scan και unroll retries

Στατικά sites, όχι κύκλοι. Τα νέα retries χρειάζονται αριθμητικό έλεγχο και FPGA επαναμέτρηση.

| Case / variant | Inner MAC spills πριν → μετά | Όλα τα loop spills πριν → μετά | Βήματα | Επαναμέτρηση | Αναφορά |
|---|---:|---:|---:|---|---|
| conv1_1_flat_dinput/v1024_m8_un1_uk1_ur3_us3_uvt3_sc | 0 → 0 | 16 → 16 | 0 | False | [JSON](conv1_1_flat_dinput/v1024_m8_un1_uk1_ur3_us3_uvt3_sc/result.json) |
| conv1_1_flat_fwd/v1024_m8_un1_uk1_ur3_us3_uvt3_sc | 0 → 0 | 60 → 60 | 0 | False | [JSON](conv1_1_flat_fwd/v1024_m8_un1_uk1_ur3_us3_uvt3_sc/result.json) |
| conv1_1_nhwc_dinput/m1_un3_uh3_uw3_ur3_us3_upc2_uvk1_db | 150 → 0 | 4237 → 2030 | 1 | True | [JSON](conv1_1_nhwc_dinput/m1_un3_uh3_uw3_ur3_us3_upc2_uvk1_db/result.json) |

[Νέος RVV κώδικας conv1_1_nhwc_dinput](conv1_1_nhwc_dinput/m1_un3_uh3_uw3_ur3_us3_upc2_uvk1_db/step1_un2_uh3_uw3_uv1/rvv.c)


[Αναλυτική εξήγηση και όρια](REPORT.md) · [Λίστα επαναμέτρησης](needs_remeasure.json)
