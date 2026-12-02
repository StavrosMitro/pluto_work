# conv2_1 · backward ως προς τα βάρη (dWeights) · FLAT

Ροή: **tilemind_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 481 μετρήσεις: PASS 317, NUMERICAL_FAIL 164 |
| `rvv/` | οι 481 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |
| `harness/` | ο driver της μέτρησης (`driver.c`), contract, reference και logs |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L2_V1024 | 98.652.970 | `v1024_m1_uk4_uc2_ur3_us1_uvt1_upn2_sp` | 32 |
| L4_V2048 | 53.376.894 | `v2048_m1_uk4_uc2_ur3_us1_uvt1_upn2_sp` | 32 |
| L2_V4096 | 76.023.042 | `v4096_m1_uk4_uc2_ur3_us1_uvt1_upn2_sp` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
