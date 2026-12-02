# conv1_2 · backward ως προς τα βάρη (dWeights) · NHWC

Ροή: **patched_pluto_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 79 μετρήσεις: PASS 61, TIMEOUT 18 |
| `rvv/` | οι 25 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) (δεν σώθηκε tiled έξοδος: εδώ είναι το scalar input του Pluto) |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L2_V256 | 148.377.253 | `k1c2r1s3_n1_m4_ld` | 32 |
| L4_V512 | 81.135.274 | `k1c5r1s3_n1_m2_ld` | 32 |
| L2_V1024 | 101.813.443 | `k1c8r1s3_n1_m1_ld` | 32 |
| L4_V2048 | 62.991.073 | `k1c8r1s3_n1_m1_ld` | 32 |
| L2_V4096 | 101.393.945 | `k1c8r1s3_n1_m1_ld` | 32 |
| L4_V8192 | 62.816.754 | `k1c8r1s3_n1_m1_ld` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
