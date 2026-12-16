# Pluto flow με coalescing, v2 (κανόνες RVV lowering)

Ίδιο tiling με το [pluto_coalesced_flow](../pluto_coalesced_flow/README.md) (v1): ίδια `scalar.c`, ίδια εντολή Pluto, ίδια `tiled.c`. Αλλάζουν μόνο οι κανόνες του `generate_unrolls.py`, ώστε το coalesced να μετρηθεί με τους κανόνες lowering που έχουν ήδη το TileMind και το batch tiling. Το v1 μένει όπως μετρήθηκε. Η σύγκριση v1 με v2 δείχνει τι κόστιζαν οι κανόνες, χωριστά από το tiling.

## Κατάσταση 2026-12-13: αντίγραφο του v1, χωρίς αλλαγές

- **Τι αντιγράφηκε:** τα 41 κελιά των conv2_2, conv2_1, conv1_2 (11 το καθένα) και conv1_1 (8, χωρίς dInput). Από κάθε κελί πήραμε `scalar.c`, `pluto_command.txt`, `pluto.log`, `schedule.json`, `tiled.c`, `tiled.pluto.cloog` και `harness/`. Από κάθε layer πήραμε `generate_unrolls.py`, `generate_tiled.py`, `verify.py`, τους κοινούς headers, το `harness/` και τα md. Από το `investigation/` του v1 πήραμε μόνο τα `selected_schedules.json`, `selection_confirmed.tsv` και `commands.tsv`. Οι διαδρομές `investigation/trials/...` μέσα στο JSON αναφέρονται στο v1.
- **Τι δεν αντιγράφηκε:** τα `simple.c`, `rvv/` και `measurements.csv`, που παράγονται ξανά εδώ. Επίσης τα updates (`update/`, `update_check.h`), που δεν είναι convolution και δεν επηρεάζονται.
- **Έλεγχος ταυτότητας:** ο `generate_unrolls.py`, χωρίς αλλαγές, έτρεξε στα 4 layers. Όλοι οι έλεγχοι schedule πέρασαν. Τα 3.595 αρχεία του v2 (Pluto, harness, scripts, `simple.c`, `rvv/*.c`) είναι byte-identical με του v1. Τα `measurements.csv` έχουν τις ίδιες πηγές με του v1, 3.260 γραμμές, όλες `NOT_RUN`.
- **Στατικός έλεγχος (baseline, 13/12):** ο [static_check.py](investigation/scripts/static_check.py) μεταγλωττίζει κάθε kernel με τα flags του board και μετρά στους βρόχους του MAC εντολές ανά FMA, φορτώσεις ανά FMA και spills (`sp`). Αποτέλεσμα στο [static_check.tsv](investigation/static_check.tsv): 3.260 kernels, όλοι ≤ 32 vector registers. Σε 12 `fwd/FLAT` `sc` με μεγάλο LMUL δεν βρίσκει βρόχο MAC. Τα spills στον εσωτερικό MAC είναι στα horizontal dWeights και στα `sp` του `fwd/NCHW`.
- **Τρία αρχεία μόνο στο v1:** τα `conv1_2/dInput/FLAT/rvv/m1_up1_uv17_{plain,sc,sp}.c` είναι στο git του v1 (10/12), αλλά ο σημερινός generator δεν τα βγάζει. Δεν είναι ούτε στο `measurements.csv` ούτε στα board runs. Δεν αντιγράφηκαν.

## Κανόνες του φακέλου

- **Εντολή Pluto:** όλα τα κελιά τρέχουν με `--intratileopt`, που είναι και το default του Pluto `dc46216`. Τα 37 έχουν `--nofuse` και τα 4 fused `--maxfuse`. Ο έλεγχος της 13/12 έτρεξε ξανά τον Pluto σε όλα τα κελιά. Τα `tiled.c`, `tiled.pluto.cloog` και `schedule.json` βγήκαν byte-identical, και τα `pluto.log` ίδια εκτός από τους χρόνους. Το pluto_flow διαφέρει σε 8 κελιά, τα `dWeights_reduction_NCHW` και `_flat`, που τρέχουν με `--nointratileopt`. Με το default, ο Pluto εκεί κάνει διανυσματική τη διάσταση `s`, που έχει μήκος 3, και μικραίνει τα reduction tiles από 24 σε 8 (NCHW) και από 80 σε 8 (FLAT). Άρα η εξαίρεση ευνοεί το baseline. Στο coalesced το flag αλλάζει μόνο τη σειρά των βρόχων μέσα στο tile· η διαμέριση (`p/32`, ένα πέρασμα) μένει ίδια.
- **Tiling:** τα αρχεία του Pluto μένουν byte-identical με του v1. Ένα κελί αλλάζει schedule μόνο με απόφαση. Τότε γράφεται στο [schedule_changes.tsv](investigation/schedule_changes.tsv) (layer, κελί, λόγος) και στο `selected_schedules.json` του v2.
- **Modules του pluto_flow:** ο generator εισάγει από το `conv/pluto_flow` τον `Emitter`, το `maximal_blocks` και τους emitters του `fwd/FLAT`. Αυτά δεν αλλάζουν, γιατί είναι baseline που έχει ήδη μετρηθεί. Ό,τι αλλάζει γίνεται override στον `generate_unrolls.py` του v2, που μένει το ίδιο αρχείο και στα 4 layers.
- **Ονόματα κελιών:** ίδια με του v1, ώστε οι συγκρίσεις να ζευγαρώνουν τα κελιά κατευθείαν.
- **Πριν από κάθε board run:** τρέχει το [compare_with_v1.py](investigation/scripts/compare_with_v1.py). Ένας kernel με ίδιο sha256 με του v1 είναι ο κώδικας που μέτρησε το v1. Οι υπόλοιποι είναι νέοι.

## Αλλαγές (1, 3–6 υλοποιήθηκαν 14/12 και μετρήθηκαν στο board· 7 υλοποιήθηκε 15/12)

Το σχέδιο ανά kernel (ποια αλλαγή μπαίνει πού, ποια runs, σύγκριση) είναι στο [todo/coalesced_v2](../../todo/coalesced_v2/README.md). Στις 14/12 αποφασίστηκε ότι η αλλαγή 2 μένει μόνο ως διευθύνσεις ανά tap στα NHWC. Επίσης η αλλαγή 5 παίρνει το schedule του ίδιου του Pluto (`k/1024`), όχι το `kb=16` της δοκιμής.

1. Αρχικοποίηση (bias ή μηδέν) σε registers, στο πρώτο reduction tile κάθε block, χωρίς χωριστό pass.
2. Διευθύνσεις με base pointer και σταθερές μετατοπίσεις: pointers ανά γραμμή στα NHWC taps, 27 διευθύνσεις ανά γραμμή στα horizontal dWeights.
3. Taps `ur`, `us` ως παράγοντες: rolled και πλήρες 3×3.
4. `uk>1` στα dWeights NCHW/FLAT, με το `k` ως γρήγορο άξονα στη συνένωση του `p`. Χρειάζεται νέα `scalar.c`, άρα νέο Pluto run, και μπαίνει μόνο αν ο έλεγχος στο host δείξει ξανά ένα πέρασμα και ≤ 2 MiB.
5. `fwd/FLAT` με ένα πέρασμα, από τη δοκιμή που περιμένει στο coroni ([FLAT_FULL_REDUCTION.md](../../experiments/pluto_coalesced_flow/conv2_2_board/FLAT_FULL_REDUCTION.md)).
6. `vfslide1down` υπό `tu` στα horizontal dWeights, ως νέο mode, μόνο αφού περάσει απομονωμένο τεστ στο board.
7. **(15/12) Λιγότερες scalar εντολές στα horizontal dWeights (`grouped_alt`, variants `*_grouped_alt_lean`).**
   - Ένας pointer ανά γραμμή του dO και ανά γραμμή του I του block, που ορίζεται μία φορά ανά εικόνα.
   - Τα strips τρέχουν σε counted βρόχο με VL = `reduce_vl`, χωρίς `min`/`vsetvli` ανά strip, και οι pointers προχωρούν κατά `vl`.
   - Το υπόλοιπο της γραμμής, όταν υπάρχει, τρέχει μία φορά σε tail.
   - Στο NCHW, όταν το `reduce_vl` καλύπτει τη γραμμή, ο βρόχος του `h` είναι ο ίδιος ο βρόχος των strips, με σταθερό `vl`.
   - Τα strips, τα banks και η σειρά είναι τα ίδια με πριν, άρα το αποτέλεσμα είναι bit-identical.
   - Scalar εντολές ανά 24 FMA στον εσωτερικό βρόχο (clang με τα flags του board, conv2_1):

     | | Πριν | Τώρα | TileMind |
     |---|---:|---:|---:|
     | FLAT | ~26 | 14 | 11.5 |
     | NCHW | ~42 | 13.3 | 13.7 |

   - Οι πηγές πριν από την αλλαγή, που είναι και αυτές που μετρήθηκαν, είναι στο `investigation/grouped_alt_before_lean/`.

Η αιτιολόγηση και η πρόβλεψη (≈ ×1 έναντι του TileMind) είναι στην ανάλυση της 13/12, με εντολές ανά FMA, περάσματα και spills.

## Board

Τα scripts και οι οδηγίες είναι στο [experiments/pluto_coalesced_v2_flow/board](../../experiments/pluto_coalesced_v2_flow/board/README.md). Το run root στο coroni είναι το `~/pluto_work_runs/pluto_coalesced_v2_20261214`, χωριστό από το sweep του v1 (`~/pluto_work_runs/pluto_coalesced_audit_20261210`).

## Παραγωγή

Εκτέλεσε από τη ρίζα του project.

```bash
layer=conv/pluto_coalesced_v2_flow/minivggnet/conv2_1
python3 -B "$layer/generate_unrolls.py" [--cell fwd/NHWC] [--check-only]
python3 -B conv/pluto_coalesced_v2_flow/investigation/scripts/compare_with_v1.py [--layer conv2_1] [--list]
```
