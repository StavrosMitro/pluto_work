# conv2_2 · backward ως προς τα βάρη (dWeights) · FLAT

Ροή: **patched_pluto_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 130 μετρήσεις: PASS 63, NUMERICAL_FAIL 55, TIMEOUT 12 |
| `rvv/` | οι 22 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L2_V256 | 333.149.102 | `k4c2r1s3_n1_m1_sl` | 32 |
| L4_V512 | 168.460.114 | `k4c2r1s3_n1_m1_sl` | 32 |
| L2_V1024 | 219.359.330 | `k4c1r2s3_n1_m1_sl` | 32 |
| L4_V2048 | 129.799.985 | `k7c1r1s3_n1_m1_sl` | 32 |
| L2_V4096 | 223.496.238 | `k7c1r1s3_n1_m1_sl` | 32 |
| L4_V8192 | 119.821.700 | `k3c1r1s3_n1_m2_sl` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
