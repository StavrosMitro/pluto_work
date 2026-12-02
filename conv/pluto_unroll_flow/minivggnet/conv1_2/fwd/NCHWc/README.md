# conv1_2 · forward · NCHWc

Ροή: **pluto_unroll_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 84 μετρήσεις: PASS 84 |
| `rvv/` | οι 24 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L2_V256 | 3.816.247 | `p_conv1_2_B16_p2q4_m2_db` | 1 |
| L4_V512 | 3.122.521 | `p_conv1_2_B16_p2q8_m1_db` | 1 |
| L2_V1024 | 3.865.753 | `p_conv1_2_B16_p2q8_m1_db` | 1 |
| L4_V2048 | 3.181.261 | `p_conv1_2_B16_p2q8_m1_db` | 1 |
| L2_V4096 | 3.865.765 | `p_conv1_2_B16_p2q8_m1_db` | 1 |
| L4_V8192 | 3.180.633 | `p_conv1_2_B16_p2q8_m1_db` | 1 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
