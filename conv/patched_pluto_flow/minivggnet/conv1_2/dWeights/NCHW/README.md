# conv1_2 · backward ως προς τα βάρη (dWeights) · NCHW

Ροή: **patched_pluto_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 94 μετρήσεις: NUMERICAL_FAIL 44, PASS 42, TIMEOUT 8 |
| `rvv/` | οι 22 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L2_V256 | 312.914.058 | `k3c1r1s3_n1_m2_sl` | 32 |
| L4_V512 | 162.655.340 | `k4c1r2s3_n1_m1_sl` | 32 |
| L2_V1024 | 222.809.025 | `k3c1r3s3_n1_m1_sl` | 32 |
| L4_V2048 | 142.136.019 | `im2col_gemm_e32` | 32 |
| L2_V4096 | 140.092.530 | `im2col_gemm_e32` | 32 |
| L4_V8192 | 96.253.399 | `im2col_gemm_e32` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
