# conv1_2 · backward ως προς την είσοδο (dInput) · NCHW

Ροή: **patched_pluto_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 200 μετρήσεις: PASS 146, TIMEOUT 54 |
| `rvv/` | οι 49 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) (δεν σώθηκε tiled έξοδος: εδώ είναι το scalar input του Pluto) |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L2_V256 | 114.446.701 | `c_n1c4h1k1_m4_sl` | 32 |
| L4_V512 | 67.047.003 | `c_n1c4h3k1_m2_sl` | 32 |
| L2_V1024 | 95.868.420 | `c_n1c8h3k1_m1_sl` | 32 |
| L4_V2048 | 62.623.405 | `c_n1c8h3k1_m1_sl` | 32 |
| L2_V4096 | 95.884.091 | `c_n1c8h3k1_m1_sl` | 32 |
| L4_V8192 | 62.579.259 | `c_n1c8h3k1_m1_sl` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
