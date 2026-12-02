# conv2_2 · backward ως προς τα βάρη (dWeights) · NCHW

Ροή: **patched_pluto_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 91 μετρήσεις: NUMERICAL_FAIL 40, PASS 35, TIMEOUT 16 |
| `rvv/` | οι 21 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L2_V256 | 290.487.889 | `k4c2r1s3_n1_m1_sl` | 32 |
| L4_V512 | 148.003.860 | `k4c2r1s3_n1_m1_sl` | 32 |
| L2_V1024 | 233.329.710 | `im2col_gemm_e32` | 32 |
| L4_V2048 | 118.132.681 | `im2col_gemm_e32` | 32 |
| L2_V4096 | 114.533.316 | `im2col_gemm_e32` | 32 |
| L4_V8192 | 72.244.519 | `im2col_gemm_e32` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
