# conv2_2 · backward ως προς την είσοδο (dInput) · NHWC

Ροή: **patched_pluto_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 219 μετρήσεις: PASS 173, TIMEOUT 46 |
| `rvv/` | οι 54 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) (δεν σώθηκε tiled έξοδος: εδώ είναι το scalar input του Pluto) |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L2_V256 | 105.774.867 | `c_n1h3w2k1_m4_db` | 32 |
| L4_V512 | 53.211.443 | `c_n1h3w2k1_m4_db` | 32 |
| L2_V1024 | 83.784.249 | `c_n1h3w4k1_m2_db` | 32 |
| L4_V2048 | 49.073.942 | `c_n1h3w8k1_m1_db` | 32 |
| L2_V4096 | 84.348.012 | `c_n1h3w8k1_m1_db` | 32 |
| L4_V8192 | 48.986.341 | `c_n1h3w8k1_m1_db` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
