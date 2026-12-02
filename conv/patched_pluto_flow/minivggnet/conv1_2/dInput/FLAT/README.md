# conv1_2 · backward ως προς την είσοδο (dInput) · FLAT

Ροή: **patched_pluto_flow**.

convolution 3×3/1/1. FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 78 μετρήσεις: PASS 69, TIMEOUT 9 |
| `rvv/` | οι 13 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) (δεν σώθηκε tiled έξοδος: εδώ είναι το scalar input του Pluto) |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L2_V256 | 129.441.832 | `c_n1c4k1_m4_sl` | 32 |
| L4_V512 | 68.939.815 | `c_n1c4k1_m4_sl` | 32 |
| L2_V1024 | 105.456.084 | `c_n1c4k1_m4_sl` | 32 |
| L4_V2048 | 57.305.983 | `c_n1c4k1_m4_sl` | 32 |
| L2_V4096 | 99.829.872 | `c_n1c16k1_m1_sl` | 32 |
| L4_V8192 | 53.415.944 | `c_n3c8k1_m1_sl` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
