# conv1_2 · backward ως προς την είσοδο (dInput) · NHWC

Ροή: **patched_pluto_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 211 μετρήσεις: PASS 160, TIMEOUT 51 |
| `rvv/` | οι 54 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) (δεν σώθηκε tiled έξοδος: εδώ είναι το scalar input του Pluto) |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L2_V256 | 112.871.211 | `c_n1h3w2k1_m4_db` | 32 |
| L4_V512 | 63.557.355 | `c_n1h4w3k1_m2_db` | 32 |
| L2_V1024 | 95.040.293 | `c_n1h3w8k1_m1_db` | 32 |
| L4_V2048 | 61.705.156 | `c_n1h3w8k1_m1_db` | 32 |
| L2_V4096 | 94.690.557 | `c_n1h3w8k1_m1_db` | 32 |
| L4_V8192 | 61.530.512 | `c_n1h3w8k1_m1_db` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
