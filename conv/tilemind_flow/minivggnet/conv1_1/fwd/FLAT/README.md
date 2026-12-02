# conv1_1 · forward · FLAT

Ροή: **tilemind_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 251 μετρήσεις: PASS 216, TIMEOUT 35 |
| `rvv/` | οι 251 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |
| `harness/` | ο driver της μέτρησης (`driver.c`), contract, reference και logs |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L4_V512 | 13.578.280 | `v512_m2_un1_uk8_ur3_us3_uvt1_sp` | 32 |
| L2_V1024 | 18.137.116 | `v1024_m2_un1_uk8_ur3_us3_uvt1_sp` | 32 |
| L4_V2048 | 10.764.835 | `v2048_m2_un1_uk3_ur3_us3_uvt4_sp` | 32 |
| L2_V4096 | 17.368.050 | `v4096_m2_un1_uk3_ur3_us3_uvt4_sp` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
