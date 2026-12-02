# conv1_2 · forward · FLAT

Ροή: **pluto_unroll_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 1200 μετρήσεις: PASS 1168, TIMEOUT 32 |
| `rvv/` | οι 200 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L2_V256 | 3.477.463 | `g_m4_k4_c2_r3_s3_sl` | 1 |
| L4_V512 | 1.761.198 | `g_m4_k4_c2_r3_s3_sl` | 1 |
| L2_V1024 | 2.777.752 | `g_m4_k4_c2_r3_s3_sl` | 1 |
| L4_V2048 | 1.404.149 | `g_m2_k8_c2_r3_s3_sl` | 1 |
| L2_V4096 | 2.616.052 | `g_m1_k16_c1_r3_s3_sl` | 1 |
| L4_V8192 | 1.328.449 | `g_m1_k16_c1_r3_s3_sl` | 1 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
