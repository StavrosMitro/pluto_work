# fc1 · backward ως προς την είσοδο, μαζί με το backward του ReLU · W_transposed

Ροή: **tilemind_flow**.

fully connected (FC1 4096→512, FC2 512→100, batch 32). FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 10 μετρήσεις: PASS 10 |
| `rvv/` | οι 4 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |
| `harness/` | ο driver της μέτρησης (`driver.c`), contract, reference και logs |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L4_V512 | 48.823.226 | `m2_uk14_uvi1_uj2_db` | 32 |
| L2_V1024 | 53.259.278 | `simple` | 32 |
| L4_V2048 | 40.603.954 | `simple` | 32 |
| L2_V4096 | 53.247.024 | `simple` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
