# conv2_2 · backward ως προς την είσοδο (dInput) · NCHW

Ροή: **patched_pluto_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 180 μετρήσεις: TIMEOUT 108, PASS 72 |
| `rvv/` | οι 45 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) (δεν σώθηκε tiled έξοδος: εδώ είναι το scalar input του Pluto) |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L2_V256 | 134.921.657 | `c_n1c4h3k1_m2_sl` | 32 |
| L2_V1024 | 120.228.684 | `c_n1c7h4k1_m1_sl` | 32 |
| L2_V4096 | 120.219.097 | `c_n1c7h4k1_m1_sl` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
