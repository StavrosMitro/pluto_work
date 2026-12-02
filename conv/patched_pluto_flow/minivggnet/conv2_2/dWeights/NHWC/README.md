# conv2_2 · backward ως προς τα βάρη (dWeights) · NHWC

Ροή: **patched_pluto_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 98 μετρήσεις: PASS 80, TIMEOUT 18 |
| `rvv/` | οι 28 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) (δεν σώθηκε tiled έξοδος: εδώ είναι το scalar input του Pluto) |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L2_V256 | 138.292.360 | `k1c7r1s1_n1_m4_ld` | 32 |
| L4_V512 | 68.754.546 | `k1c7r1s1_n1_m4_ld` | 32 |
| L2_V1024 | 98.852.179 | `k1c5r1s3_n1_m2_ld` | 32 |
| L4_V2048 | 50.473.466 | `k1c10r1s3_n1_m1_ld` | 32 |
| L2_V4096 | 88.719.731 | `k1c3r3s3_n1_m1_ld` | 32 |
| L4_V8192 | 50.390.946 | `k1c10r1s3_n1_m1_ld` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
