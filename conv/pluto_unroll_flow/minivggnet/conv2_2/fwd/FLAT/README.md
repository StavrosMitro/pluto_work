# conv2_2 · forward · FLAT

Ροή: **pluto_unroll_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 600 μετρήσεις: PASS 600 |
| `rvv/` | οι 100 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L2_V256 | 3.921.598 | `p_id_k1_c4_u4_m4_sl` | 1 |
| L4_V512 | 2.061.318 | `g_m4_k4_c2_r3_s3_sl` | 1 |
| L2_V1024 | 3.006.164 | `g_m2_k8_c2_r3_s3_sl` | 1 |
| L4_V2048 | 1.590.967 | `g_m2_k8_c2_r3_s3_sl` | 1 |
| L2_V4096 | 2.832.557 | `g_m4_k4_c2_r3_s3_sl` | 1 |
| L4_V8192 | 1.402.426 | `g_m2_k8_c2_r3_s3_sl` | 1 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
