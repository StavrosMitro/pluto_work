# conv2_2 · backward ως προς την είσοδο (dInput) · FLAT

Ροή: **patched_pluto_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 93 μετρήσεις: PASS 78, TIMEOUT 15 |
| `rvv/` | οι 16 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) (δεν σώθηκε tiled έξοδος: εδώ είναι το scalar input του Pluto) |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L2_V256 | 138.896.095 | `c_n1c4k1_m4_sl` | 32 |
| L4_V512 | 74.328.003 | `c_n1c4k1_m4_sl` | 32 |
| L2_V1024 | 109.273.005 | `c_n1c4k1_m4_sl` | 32 |
| L4_V2048 | 59.551.101 | `c_n3c4k1_m2_sl` | 32 |
| L2_V4096 | 101.126.001 | `c_n3c8k1_m1_sl` | 32 |
| L4_V8192 | 52.854.833 | `c_n3c4k1_m2_sl` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
