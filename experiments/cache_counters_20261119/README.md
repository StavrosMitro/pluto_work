# Cache counters (LLC μέσω ILA, L1 μέσω HPM): tiled και untiled

Κατάσταση 2026-11-19: **Φάση 1 ολοκληρώθηκε, αναμονή έγκρισης.** Δεν έχει τρέξει τίποτα στο FPGA και δεν έχει γίνει build.
Οδηγίες εργασίας: [todo/cache_counters_prompt.md](../../todo/cache_counters_prompt.md). Εκκρεμότητες: [todo/cache_counters.md](../../todo/cache_counters.md).

| Αρχείο | Τι είναι |
|---|---|
| [DESIGN.md](DESIGN.md) | σημασία των 6 LLC events, HPM mapping, μηχανισμός συγχρονισμού ILA, εκτιμήσεις, υποθέσεις προς έλεγχο |
| `MEASUREMENT_SET.json` / `.csv` | ένα record ανά image: source, sha256, harness, κύκλοι αναφοράς, κατάσταση |
| `build_measurement_set.py` | παράγει τα παραπάνω (read-only πάνω στα υπάρχοντα experiments) |
| `_candidates_body.py` | αντίγραφο του κανόνα επιλογής του e2e (`select_kernels.py` §1–7), δεν εισάγεται |
| `additions/` | untiled δίδυμα των numerical-FAIL dW νικητών (παράγονται με το `legacy.untile` του untiled_comparison) |

Επανάληψη: `python3 -B experiments/cache_counters_20261119/build_measurement_set.py` (δεν γράφει εκτός αυτού του φακέλου).

## Σύνολο (Φάση 1)
184 ζεύγη του `COMPARISONS.json` (6 αποκλείονται: TIMEOUT στα `fc1_update`/`fc1_dweights_update`), 24 από αυτά `ALREADY_UNTILED`
(ένα image). Προσθήκες 16 images. Σύνολο **360 images** (+8 προαιρετικά BN NHWC, +4 null-kernel):
L2_V1024 98 · L4_V2048 100 · L4_V4096 64 · L2_V4096 98. Λεπτομέρειες, κενά και εκτιμήσεις στο DESIGN.md §4–§5.

## Πρόοδος
- [x] Φάση 1: σύνολο και σχέδιο
- [ ] Φάση 2: harness (αναμονή έγκρισης)
- [ ] Φάση 3: build/Spike/στατικοί έλεγχοι στον coroni
- [ ] Φάση 4: host/ila_sample.tcl, ila_windows.py, tests, worker
- [ ] Φάση 5: RUN_PLAN.md, READY.json
