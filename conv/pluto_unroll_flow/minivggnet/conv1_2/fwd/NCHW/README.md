# conv1_2 · forward · NCHW

Ροή: **pluto_unroll_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 1196 μετρήσεις: PASS 1196 |
| `rvv/` | οι 200 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L2_V256 | 3.183.273 | `g_m4_k4_p1_c2_sl` | 1 |
| L4_V512 | 1.951.488 | `g_m2_k4_p3_c1_sl` | 1 |
| L2_V1024 | 2.762.721 | `g_m1_k8_p2_c1_sl` | 1 |
| L4_V2048 | 1.847.986 | `g_m1_k8_p2_c1_sl` | 1 |
| L2_V4096 | 2.762.702 | `g_m1_k8_p2_c1_sl` | 1 |
| L4_V8192 | 1.847.986 | `g_m1_k8_p2_c1_sl` | 1 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
