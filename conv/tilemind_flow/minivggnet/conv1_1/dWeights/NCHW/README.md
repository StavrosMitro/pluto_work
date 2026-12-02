# conv1_1 · backward ως προς τα βάρη (dWeights) · NCHW

Ροή: **tilemind_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 93 μετρήσεις: PASS 89, NUMERICAL_FAIL 4 |
| `rvv/` | οι 89 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |
| `harness/` | ο driver της μέτρησης (`driver.c`), contract, reference και logs |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L4_V512 | 38.529.250 | `m2_rows8_strips1` | 32 |
| L2_V1024 | 18.198.490 | `v1024_m1_uk10_uc1_ur1_us2_uvw1_uph2_sp` | 32 |
| L4_V2048 | 11.567.936 | `v2048_m1_uk10_uc1_ur1_us2_uvw1_uph2_sp` | 32 |
| L2_V4096 | 18.189.046 | `v4096_m1_uk10_uc1_ur1_us2_uvw1_uph2_sp` | 32 |
| L4_V4096 | 27.336.562 | `packed_tiled_m1_rows16` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
