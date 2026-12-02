# fc1 · backward ως προς την είσοδο, μαζί με το backward του ReLU · W_nontransposed

Ροή: **tilemind_flow**.

fully connected (FC1 4096→512, FC2 512→100, batch 32). FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 92 μετρήσεις: PASS 76, TIMEOUT 16 |
| `rvv/` | οι 77 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |
| `harness/` | ο driver της μέτρησης (`driver.c`), contract, reference και logs |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L4_V512 | 69.560.425 | `m4_ui6_uvk1_uj2_db` | 32 |
| L2_V1024 | 72.532.954 | `m4_ui6_uvk1_uj2_db` | 32 |
| L4_V2048 | 48.542.116 | `m1_ui30_uvk1_uj2_db` | 32 |
| L2_V4096 | 42.839.492 | `m1_ui30_uvk1_uj2_db` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
