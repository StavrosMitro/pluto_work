# fc1 · backward ως προς τα βάρη (dWeights) · NC

Ροή: **tilemind_flow**.

fully connected (FC1 4096→512, FC2 512→100, batch 32). FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 66 μετρήσεις: PASS 56, TIMEOUT 10 |
| `rvv/` | οι 55 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |
| `harness/` | ο driver της μέτρησης (`driver.c`), contract, reference και logs |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L4_V512 | 13.264.718 | `m4_uk6_uvi1_up2_db` | 32 |
| L2_V1024 | 21.319.279 | `m4_uk6_uvi1_up2_db` | 32 |
| L4_V2048 | 10.449.657 | `m4_uk6_uvi1_up2_db` | 32 |
| L2_V4096 | 20.810.339 | `m4_uk6_uvi1_up2_db` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
