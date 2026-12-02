# conv2_2 · forward · NCHW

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
| L2_V256 | 4.163.310 | `g_m2_k4_p3_c1_sl` | 1 |
| L4_V512 | 3.441.391 | `g_m1_k7_p4_c1_sl` | 1 |
| L2_V1024 | 3.753.807 | `g_m1_k7_p4_c1_sl` | 1 |
| L4_V2048 | 3.438.167 | `g_m1_k7_p4_c1_sl` | 1 |
| L2_V4096 | 3.753.743 | `g_m1_k7_p4_c1_sl` | 1 |
| L4_V8192 | 3.441.639 | `g_m1_k7_p4_c1_sl` | 1 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
