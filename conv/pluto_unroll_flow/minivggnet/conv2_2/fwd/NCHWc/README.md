# conv2_2 · forward · NCHWc

Ροή: **pluto_unroll_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 139 μετρήσεις: PASS 139 |
| `rvv/` | οι 45 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L2_V256 | 3.181.375 | `p_conv2_2_B32_p4q1_m4_db` | 1 |
| L4_V512 | 1.828.894 | `p_conv2_2_B32_p4q2_m2_db` | 1 |
| L2_V1024 | 2.710.960 | `p_conv2_2_B32_p2q8_m1_db` | 1 |
| L4_V2048 | 1.871.486 | `p_conv2_2_B32_p2q8_m1_db` | 1 |
| L2_V4096 | 2.711.050 | `p_conv2_2_B32_p2q8_m1_db` | 1 |
| L4_V8192 | 1.872.230 | `p_conv2_2_B32_p2q8_m1_db` | 1 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
