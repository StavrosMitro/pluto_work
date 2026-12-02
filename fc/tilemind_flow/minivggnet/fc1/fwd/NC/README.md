# fc1 · forward · NC

Ροή: **tilemind_flow**.

fully connected (FC1 4096→512, FC2 512→100, batch 32). FP32. Οι μετρήσεις είναι στο board (Ara/Cheshire, ZCU102).

| Φάκελος/αρχείο | Περιεχόμενο |
|---|---|
| `measurements.csv` | 66 μετρήσεις: PASS 57, TIMEOUT 9 |
| `rvv/` | οι 55 RVV kernels που μετρήθηκαν· `rvv/SOURCES.csv`: προέλευση, sha256, πώς επαληθεύτηκε |
| `scalar/` | ο αρχικός scalar κώδικας |
| `pluto/` | ο κώδικας μετά το Pluto (tiling) |
| `harness/` | ο driver της μέτρησης (`driver.c`), contract, reference και logs |
| `history/` | παλιότερες εκδοχές, metadata ανά παραλλαγή και τα παλιά README (ιστορικό) |

## Καλύτερος kernel ανά bitstream (PASS, λιγότεροι κύκλοι)

| Bitstream | Κύκλοι | Kernel | Batch |
|---|---:|---|---:|
| L4_V512 | 12.306.965 | `m8_ui2_uvp1_uj2_db` | 32 |
| L2_V1024 | 18.495.941 | `v1024_m4_ui3_uvp2_uj2_db` | 32 |
| L4_V2048 | 9.267.072 | `v2048_m4_ui3_uvp2_uj2_db` | 32 |
| L2_V4096 | 17.711.798 | `m4_ui6_uvp1_uj2_db` | 32 |

Πηγή των αριθμών: `results/plots/layer_comparison/measurements.csv` (στήλη `evidence` για τα raw logs).
