# fc1 · ενημέρωση βαρών (SGD update) · NC

Ροή: **tilemind_flow**.

fully connected (FC1 4096→512, FC2 512→100, batch 32). FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 21 μετρήσεις: NUMERICAL_FAIL 18, TIMEOUT 3 |
| `rvv/` | οι 6 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |
| `harness/` | ο driver της μέτρησης (`driver.c`), contract, reference και logs |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| — | — | κανένα PASS | — |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
