# Pluto χωρίς `--identity` (2026-11-28)

Report: [docs/PLUTO_NO_IDENTITY_20261128.md](../../docs/PLUTO_NO_IDENTITY_20261128.md).

| Φάκελος / αρχείο | Περιεχόμενο |
|---|---|
| `scripts/sweep_skew_conv1_1_fwd_nchw.sh` | 64 συνδυασμοί flags + 8 επιπλέον, conv1_1 fwd NCHW |
| `scripts/sweep_skew_conv2_1.sh` | ίδιο, στα 9 kernels του conv2_1 |
| `scripts/sweep_determine_free_conv1_1_conv2_1.sh` | `--determine-tile-size` χωρίς `--identity`, conv1_1/conv2_1 (χωρίς `stdbuf`) |
| `scripts/sweep_determine_free.sh` | ίδιο, με `stdbuf` και `flags.txt` ανά run· χρησιμοποιήθηκε για conv1_2/conv2_2 και NHWC του repo |
| `scripts/gen_conv1_2_conv2_2.py` | inputs conv1_2/conv2_2 στη μορφή των probe inputs του TileMind |
| `scripts/harness_conv2_1_fwd_nchw.c`, `precut_conv2_1_fwd_nchw_B`, `tile.sizes_B` | αριθμητικός έλεγχος και `.precut` του §7 |
| `scripts/summarize.py` | ξαναβγάζει τα `results/*.tsv` από τα logs |
| `inputs/` | τα C inputs κάθε sweep |
| `results/` | ένα TSV ανά sweep, από τα logs |
| `runs.tar.xz` | όλα τα runs (input.c, log, out.c, rc), και των §6–8 |
| `scripts/run_coeff_fix.sh`, `inputs/coeff_fix/`, `runs_coeff_fix.tar.xz`, `results/coeff_fix.tsv` | §12: `--coeff-bound` στα kernels που κρασάρουν |
| `scripts/fit_tiles.py`, `results/coeff_fit.tsv`, `runs_coeff_whole.tar.xz` | πόση cache πιάνει κάθε tile (2 MiB, 8 ways) με `--coeff-bound=2048`· και η εκδοχή με δικά μας sizes. Πίνακες ο ένας μετά τον άλλον, ευθυγραμμισμένοι στα 128 B (υπόθεση) |

Μέσα στο `runs.tar.xz` υπάρχουν και τα `results.tsv` που έγραψαν τα ίδια τα sweeps. Σε δύο από αυτά
(`skewflags_c21`, `determine_free`) η στήλη της band είναι λάθος, γιατί μετρούσε και τα `t` της λέξης «stmts».
Χρησιμοποίησε τα `results/*.tsv` του `summarize.py`.

`asan/`: AddressSanitizer σε αντίγραφο του Pluto (`asan_stock.tsv` = χωρίς αλλαγή, `asan_guarded.tsv` = με τους δύο ελέγχους του `guard_experiment.diff`), `run_asan_sweep.sh`. Το `bigger_vector_experiment.diff` είναι η δοκιμή που αποτυγχάνει στο assert. Δεν έχει εφαρμοστεί τίποτα στο `~/pluto`.
