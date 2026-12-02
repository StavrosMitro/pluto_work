# conv1_2 · backward ως προς τα βάρη (dWeights) · FLAT

Ροή: **patched_pluto_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 126 μετρήσεις: PASS 66, NUMERICAL_FAIL 46, TIMEOUT 14 |
| `rvv/` | οι 21 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L2_V256 | 319.738.189 | `k4c2r1s3_n1_m1_sl` | 32 |
| L4_V512 | 161.606.340 | `k4c2r1s3_n1_m1_sl` | 32 |
| L2_V1024 | 232.310.550 | `k3c1r1s3_n1_m2_sl` | 32 |
| L4_V2048 | 110.659.911 | `k4c1r2s3_n1_m1_sl` | 32 |
| L2_V4096 | 205.249.508 | `k2c2r1s3_n1_m2_sl` | 32 |
| L4_V8192 | 106.492.729 | `k3c1r3s3_n1_m1_sl` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
