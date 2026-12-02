# conv2_1 · forward · FLAT

Ροή: **tilemind_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 212 μετρήσεις: PASS 152, TIMEOUT 39, INCOMPLETE 21 |
| `rvv/` | οι 212 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |
| `harness/` | ο driver της μέτρησης (`driver.c`), contract, reference και logs |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L4_V512 | 68.182.240 | `v512_m8_un1_uk1_ur3_us3_uvt2_sp` | 32 |
| L2_V1024 | 64.930.025 | `v1024_m2_un1_uk7_ur3_us3_uvt2_sp` | 32 |
| L4_V2048 | 36.038.813 | `v2048_m4_un1_uk6_ur3_us3_uvt1_sp` | 32 |
| L2_V4096 | 59.655.490 | `v4096_m1_un1_uk30_ur3_us3_uvt1_sp` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
