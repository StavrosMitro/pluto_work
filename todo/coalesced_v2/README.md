# pluto_coalesced_v2_flow: αλλαγές ανά kernel και runs στο board

Σχέδιο της 14/12. Η υλοποίηση έγινε την ίδια μέρα (βλ. «Κατάσταση» παρακάτω). Ο χρήστης έδωσε εντολή να τρέξουν τα runs του v2 στο board χωρίς νέα ερώτηση. Board: [experiments/pluto_coalesced_v2_flow/board](../../experiments/pluto_coalesced_v2_flow/board/README.md).

## Κατάσταση 14/12 (βράδυ)

**Generator του v2** (ίδιο αρχείο και στα 4 layers):
- **Αλλαγή 1:** τα fwd και dInput ξεκινούν από bias ή μηδέν στους registers, χωρίς πέρασμα αρχικοποίησης.
- **NHWC:** ένας δείκτης ανά γραμμή του block. Τα taps είναι είτε `rolled` (όνομα όπως στο v1) είτε `full` (`_ur3_us3_`), με τα 9 taps μέσα στον βρόχο του `c`/`k`, όπως στο TileMind.
  - Στα `full` κάθε έξοδος αθροίζεται με σειρά (c, r, s) αντί για (r, s, c). Ο harness, που συγκρίνει bit προς bit, βγάζει `NUMERICAL_FAIL`.
  - Το Spike τα ελέγχει με όριο στρογγυλέματος. Η μέγιστη απόκλιση είναι 5.7e-6.
- **Horizontal dW:** ένα μόνο mode, το `grouped_alt`. Ανά γραμμή εναλλάσσονται load και `vfslide1down` (load, slide, load), με double buffering. Δεν υπάρχουν ποτέ δύο slides στη σειρά.
- **Αλλαγή 4:** `p = K·c + k` στα conv2_1 και conv2_2 (Pluto `p/32`, ένα πέρασμα, 1.04–1.17 MiB, μέχρι `uk=10`).
  - Στο conv1_2 απορρίπτεται: ένα πέρασμα, αλλά 4.1–4.4 MiB > 2 MiB. Μένει `uk=1`.
  - Το conv1_1 έχει ήδη `uk>1`.
  - Script: `investigation/scripts/kfast_dweights.py`. Οι αλλαγές γράφονται στο `schedule_changes.tsv`.
- **Αλλαγή 5:** fwd/FLAT με ολόκληρο το `k` στο scop. Ο Pluto δίνει `n/32, k/1024, t/512, q/4088`, δηλαδή ένα πέρασμα χωρίς διαίρεση του `k`. Script: `investigation/scripts/flat_one_pass.py`.
- **NCHW:** μόνο η αλλαγή 1.

**Έλεγχοι:**
- **Host:** 82/82 PASS.
- **Compile:** 3.108 variants.
- **Spike:** coverage, και `nhwc_instret.py` για όλα τα db NHWC (352/352 PASS).
  - Τα full taps έχουν συνήθως ×1.18–1.28 περισσότερες εντολές από τα rolled.
  - Επιλέγονται μόνο σε 2 σχήματα ανά κελί του conv2_x στο L2_V1024 και σε 9/10 του conv1_1 fwd.

**Board** (14/12, ~23:10): 885 runs = 3 `slide_test` + 245 main + 30 FLAT + 607 horizontal dW (`tasks_v2.json`).
- **Πρώτος driver:** `tasks_v2_first.json`.
- **Δεύτερος driver:** `tasks_v2_second.json`. Περιμένει στο lock.
- **Τεστ των slides:** 3/3 τελείωσαν χωρίς κόλλημα.
- **Πρώτα νούμερα:**

  | Κελί (bitstream) | v2 | v1 |
  |---|---:|---:|
  | conv2_1 dW NCHW, `uk3` (L2_V1024) | 133 M | 260 M |
  | conv1_1 fwd/NCHW (L2_V1024) | 12.5 M | 18.5 M |
  | conv1_1 dW NHWC, ίδιο binary | 8.38 M | 8.38 M (0.02%) |

## Αποφάσεις 14/12

- **Spills:** δεν τα μελετάμε. Δεν μπαίνει κανόνας «0 spills». Από την αλλαγή 2 μένει μόνο ο υπολογισμός των διευθύνσεων ανά tap στα NHWC. Στα NCHW βγαίνει, γιατί θέλει packing του W. Στα horizontal dW βγαίνει, γιατί κέρδιζε μόνο 2–3%.
- **Επιλογή runs:** διαφορετική ανά κελί (πίνακας πιο κάτω). Τα horizontal dW τρέχουν εξαντλητικά.
- **fwd/FLAT:** παίρνουμε το schedule που διαλέγει ο ίδιος ο Pluto (`k/1024`), όχι το `kb=16` της δοκιμής.

## Ανά kernel

| Kernel | Αρχείο | Αλλαγές v2 | Επιλογή | Runs |
|---|---|---|---|---:|
| fwd/NCHW, dInput/NCHW | [nchw.md](nchw.md) | 1 | ≤ 5% του νικητή v1 | 34 |
| fwd/NHWC, dInput/NHWC | [nhwc.md](nhwc.md) | 1, διευθύνσεις ανά tap, 3 | 10–15 σχήματα ανά κελί, μετά από στατικό έλεγχο | 169 |
| fwd/FLAT | [fwd_flat.md](fwd_flat.md) | 5, με το schedule του Pluto | top-3 ή top-5 της δοκιμής `kb=16` | 18 ή 30 |
| dInput/FLAT | [dinput_flat.md](dinput_flat.md) | 1 | top-1 ή top-3 του v1 | 6 ή 18 |
| horizontal dW (`dWeights_reduction_NCHW`, `_flat`) | [dw_horizontal.md](dw_horizontal.md) | 4, και 6 μετά από τεστ | όλα τα variants | ~900 (700–1.100) |
| dW NHWC και κελιά χωρίς αλλαγή | [unchanged.md](unchanged.md) | καμία | dW NHWC: top-1 ή top-3 | 8 ή 24 |

Όλοι οι αριθμοί αφορούν 2 bitstreams (L2_V1024, L4_V2048). Οι αριθμοί των αλλαγών είναι αυτοί του README του v2:

1. Αρχικοποίηση (bias ή μηδέν) στους registers.
2. Διευθύνσεις με base pointer.
3. Taps `ur`, `us` ως παράγοντες.
4. `uk>1` στα horizontal dW.
5. `fwd/FLAT` με ένα πέρασμα.
6. `vfslide1down` υπό `tu`.

**Σύνολο v2:** περίπου 235–275 runs στα κελιά εκτός horizontal dW, και ~900 στα horizontal dW. Με ~35 s ανά run (wall, από τα sweeps του v1), αυτό είναι ~11 h. Αν περάσει η αλλαγή 6, το νέο mode προσθέτει άλλα ~800 runs (~8 h). Τα baselines είναι χωριστά, στο [comparison.md](comparison.md): 121 runs για top-1 ή 339 για top-3.

## Σειρά

1. **Host, Pluto.**
   - Αλλαγή 4: νέα `scalar.c` με το `k` γρήγορο στα horizontal dW των conv1_2, conv2_1, conv2_2. Γίνεται δεκτή μόνο με ένα πέρασμα και ≤ 2 MiB.
   - `fwd/FLAT`: το schedule του Pluto με `q` και ολόκληρο `k`.
   - Και τα δύο γράφονται στο `schedule_changes.tsv`.
2. **Generator.** Οι αλλαγές 1, διευθύνσεις NHWC, 3, 4 και 5. Πρώτα στο conv2_1 με host και Spike, μετά στα άλλα layers. Το `compare_with_v1.py` δείχνει ποιοι kernels άλλαξαν.
3. **Στατικός έλεγχος NHWC.** Συμπληρώνεται η στήλη `static_instr_per_fma` και το tap mode, και βγαίνει η τελική λίστα NHWC.
4. **Απομονωμένο τεστ της αλλαγής 6** στο board, με εντολή.
5. **Board scripts** στο `experiments/pluto_coalesced_v2_flow/board/`, με δικό τους run root στο coroni.
6. **Board runs**, με εντολή. Πρώτα τα μικρά κελιά (~2.5 h), μετά τα horizontal dW.
7. **Συλλογή** στο `results/pluto_coalesced_v2_flow/` και πίνακες σύγκρισης με δύο scopes ([comparison.md](comparison.md)).

## Ανοιχτά

- **Κύρια μετρική:** `total_with_packing` ή μόνο kernel. Πρόταση: `total_with_packing` έναντι v1, pluto_flow και TileMind, και kernel με kernel έναντι του batch tiling.
- **Baselines:** top-1 ή top-3.
- **Πόσα runs:** dInput/FLAT και dW NHWC top-1 ή top-3. fwd/FLAT top-3 ή top-5.
- **Bitstreams:** μόνο L2_V1024 και L4_V2048 (όλοι οι αριθμοί το υποθέτουν).
- **Fused κελί** (`fwd_fused_conv_relu`): εκτός σύγκρισης.
- **conv1_2 horizontal dW, `uk=1`:** το k-fast δίνει ένα πέρασμα αλλά 4.1–4.4 MiB, οπότε απορρίφθηκε, ενώ στην αλλαγή 5 δεχτήκαμε 3.6–4.9 MiB. Επιλογές και πρόταση στο [dw_horizontal.md](dw_horizontal.md#ανοιχτό-conv1_2-uk1-λόγω-της-σειράς-του-coalescing-1512).

## Αρχεία

- **`data/v1_board_results.csv`:** όλα τα board runs του v1, 5.006 γραμμές. Αντίγραφο (14/12) από το coroni, `~/pluto_work_runs/pluto_coalesced_audit_20261210/runs/<layer>/results.csv`, με στήλη layer. Το `results.csv` δεν έχει packing. Το `total` του δεν περιέχει το packing των dInput (49–493 K κύκλοι), που βρίσκεται μόνο στο `status.json` κάθε run. Για την κατάταξη μέσα σε ένα κελί αρκεί, γιατί το packing είναι ίδιο σε όλα τα variants. Για τη σύγκριση χρησιμοποιούμε το `total_with_packing`.
- **`data/flat_full_reduction_results.csv`:** η δοκιμή `fwd/FLAT` με ένα πέρασμα, 1.161 γραμμές, από `.../runs/flat_full_reduction`.
- **`select_runs.py`:** ξαναβγάζει το `runs/` από τα παραπάνω και τα `measurements.csv` του v2.
- **`runs/`:**
  - `nchw_within5.tsv`
  - `nhwc_groups.tsv`
  - `fwd_flat_top5.tsv`
  - `top3_dinput_flat_dw_nhwc.tsv`
  - `summary.tsv`
