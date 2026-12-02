# fc2 · backward ως προς τα βάρη (dWeights) · NC

Ροή: **tilemind_flow**.

fully connected (FC1 4096→512, FC2 512→100, batch 32). FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 19 μετρήσεις: PASS 19 |
| `rvv/` | οι 13 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |
| `harness/` | ο driver της μέτρησης (`driver.c`), contract, reference και logs |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L4_V512 | 350.220 | `m4_uk6_uvi1_up2_db` | 32 |
| L2_V1024 | 519.184 | `m2_uk14_uvi1_up2_db` | 32 |
| L4_V2048 | 252.007 | `m2_uk14_uvi1_up2_db` | 32 |
| L2_V4096 | 574.392 | `m1_uk30_uvi1_up2_db` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
