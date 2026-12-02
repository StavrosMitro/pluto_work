# conv2_1 · backward ως προς τα βάρη (dWeights) · NCHW

Ροή: **tilemind_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 193 μετρήσεις: PASS 161, NUMERICAL_FAIL 23, TIMEOUT 9 |
| `rvv/` | οι 186 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |
| `harness/` | ο driver της μέτρησης (`driver.c`), contract, reference και logs |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L4_V512 | 136.045.301 | `m2_rows13_strips1` | 32 |
| L2_V1024 | 105.725.681 | `m2_rows13_strips1` | 32 |
| L4_V2048 | 67.222.122 | `packed_tiled_m1_rows16` | 32 |
| L2_V4096 | 65.051.711 | `packed_tiled_m1_rows16` | 32 |
| L4_V4096 | 48.092.928 | `packed_tiled_m1_rows16` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
