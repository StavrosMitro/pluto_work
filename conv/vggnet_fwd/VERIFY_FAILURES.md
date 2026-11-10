# Λάθη VERIFY των Pluto forward kernels μέσα στο MiniVGGNet (FPGA)

**Κατάσταση: ανοιχτό, χωρίς εξήγηση του μηχανισμού.** Καταγραφή 2026-10-29, για να επανέλθουμε.
Οι κύκλοι των runs αυτών είναι στα `results/forward_cycles.csv` και `results/network_fwd_calls.csv`.

## Τι είναι το VERIFY

Σε κάθε δίκτυο του `vggnet_fwd` το conv2 (conv1_2) και το conv4 (conv2_2) τρέχουν με τον
μετρημένο Pluto/RVV kernel. Μετά τις timed κλήσεις του layer, το `conv_fwd_check_pluto()`
(`src/kernel/convolution_layer.c`) ξανατρέχει το αρχικό `fconv3d_CHx3x3_f32` του δικτύου για
κάθε εικόνα. Συγκρίνει με την έξοδο του Pluto kernel και βάζει FAIL όταν max |Δ| > 1e-3. Ρύθμιση:
batch 2 (δύο κλήσεις kernel ανά layer, εικόνα 0 και εικόνα 1), He-uniform init.

## Ποιες περιπτώσεις αποτυγχάνουν

3 από τις 24 (4 bitstreams × 3 layouts × 2 layers) στο round1. Τα 12 δίκτυα τρέχουν από μία
φορά, εκτός από όσα ξανατρέξαμε.

| δίκτυο | layer | kernel | round1 | rerun1 | rerun2 | χαρακτήρας |
|---|---|---|---|---|---|---|
| `nchw_L2_V256` | conv2_2 | `g_m2_k4_p3_c1_sl` (m2, Uk4, Up3) | FAIL 0.183698773 | FAIL 0.183698773 | FAIL 0.183698773 | ντετερμινιστικό |
| `nchw_L4_V2048` | conv1_2 | `g_m1_k8_p2_c1_sl` (m1, Uk8, Up2) | FAIL 0.195730805 | FAIL 0.195730805 | — | ντετερμινιστικό |
| `nhwc_L2_V1024` | conv1_2 | `p_conv1_2_B32_p2q8_m1_db` | FAIL 0.037536263 | PASS 4.8e-06 | — | διαλείπον |

(τιμές: max |Δ| έναντι του fconv3d)

- **Flat:** κανένα FAIL σε κανένα bitstream. **L4_V512:** κανένα FAIL σε κανένα layout.
- **Δεν είναι ιδιότητα μόνο του kernel:**
  - το `vgg_nchw_L4_V2048.fpga.bin` είναι byte-identical με το `vgg_nchw_L2_V1024.fpga.bin`
    (md5 `0e91eb98c5348735b29083eeb0cc83fa`), και αυτό περνά στο L2_V1024;
  - το `p_conv1_2_B32_p2q8_m1_db` περνά στο L4_V2048;
  - το `g_m2_k4_p3_c1_sl` ως NCHW conv1_2 στο L4_V512 περνά, αλλά είναι άλλο layer, άρα
    άλλη εξειδίκευση.
- Στις απομονωμένες μετρήσεις FPGA (`fpga/results/`) τα ίδια kernels είχαν 0 FAIL.
  Εκεί τα δεδομένα ήταν ακέραια και το πλαίσιο διαφορετικό.
- Οι κύκλοι των runs με FAIL ταυτίζονται με τα reruns (≤0.1%).

## Μοτίβο των λαθών (JTAG dumps, `dump_layer.py`)

Μετά από `board.py run` ο πυρήνας είναι σε reset και η DDR κρατά την κατάσταση του run.
Το LLC έχει γίνει flush στο `pluto_fwd_report()`. Ο host διαβάζει μέσω PSU την είσοδο, την
έξοδο, τα βάρη και το bias του layer, καθώς και τους πίνακες του ίδιου του kernel, και
ξαναϋπολογίζει σε float64.

| δίκτυο | λάθος στοιχεία | εικόνα | k | y | x |
|---|---|---|---|---|---|
| `nchw_L4_V2048` conv1_2 | 112 / 65536 | μόνο 0 | 0–7 (πρώτο Uk) | 0–1 (πρώτο Up) | 24–30 από vl=32 (VLMAX m1 = 64) |
| `nchw_L2_V256` conv2_2 | 36 / 32768 | μόνο 0 | 0–3 (πρώτο Uk) | 0–2 (πρώτο Up) | 12–14 από vl=16 (VLMAX m2 = 16) |

- **Πρώτη κλήση, πρώτο output tile:** τα λάθη είναι μόνο στην πρώτη κλήση του kernel (εικόνα 0)
  και μόνο στο πρώτο output tile, δηλαδή σε όλους τους αθροιστές αυτού του tile. Αγγίζουν λίγα
  διαδοχικά στοιχεία του vector. Τα επόμενα tiles και η δεύτερη κλήση είναι σωστά.
- **Η δεύτερη κλήση υπολογίζεται σωστά από τους ίδιους πίνακες:** η έξοδος του kernel στην
  εικόνα 1 βγαίνει σωστή από τα δικά του `I`/`W`/`bias` (max |Δ| ~3e-6).
- **Το glue πακετάρει σωστά:** το `I` είναι ακριβώς η είσοδος του δικτύου και τα `W` είναι
  ακριβώς τα βάρη του.
- **Δεν προηγήθηκε SGD:** οι velocities είναι 0.
- **Τα bias είναι 0, άρα got − ref = η τιμή από την οποία ξεκίνησε ο αθροιστής:**
  - `nchw_L4_V2048`: **σταθερή ανά αθροιστή** σε όλα τα x 24–30. Π.χ. k0 y0 +0.036227,
    k0 y1 −0.028767, k1 y0 +0.042585, k1 y1 +0.035405 (`results/diagnosis/`).
  - `nchw_L2_V256`: μεταβλητή ανά x. Π.χ. k0 y0: +0.183699 +0.146465 +0.103539.
  - **Αυτές οι τιμές δεν υπάρχουν στα δεδομένα εισόδου**, που αντέγραψε το padding
    (`memcpy_vectorized_f32`, m8) αμέσως πριν: 0/112 και 1/36 συμπτώσεις. Η υπόθεση «οι
    αθροιστές κράτησαν τα δεδομένα του memcpy» απορρίπτεται.
- Και τα δύο kernels ξεκινούν κάθε tile με `vfmv.v.f` του bias σε κάθε αθροιστή:
  `v0..v15` στο m1, `v0,v2,…,v22` στο m2.

## Τι αποκλείστηκε

1. **Compiler:** οι 24/24 kernel functions έχουν ίδιο κώδικα μηχανής με τα μετρημένα ELF
   (`compare_code.py`, `results/code_compare.json`). Αλλάζει μόνο η τοποθέτηση.
2. **Κώδικας kernel και glue:** Spike με **ίδια δεδομένα** περνά και στα 3 δίκτυα, στα δύο layers
   και στις δύο εικόνες. Το Spike build παίρνει την ακολουθία `rand` του newlib
   (`src/kernel/rng_spike.c`). Η Σ|x| της εισόδου του conv2 είναι 54824.0135 στο Spike και
   54824.0428 στο board (5·10⁻⁷). Η διαφορά οφείλεται στη σειρά των reductions του BN.
   Αρχείο: `results/diagnosis/spike_same_data.txt`.
3. **Αναφορά ή δεδομένα:** στο ίδιο bitstream όλα τα layouts έχουν ίδια είσοδο (ίδιο seed, ίδιο conv1).
   Το Flat και το NHWC περνούν έναντι του ίδιου fconv3d.
4. **Μπαγιάτικη ανάγνωση από την LLC:** το console και οι buffers διαβάζονται μετά από flush
   όλων των ways (`pluto_fwd_flush_llc()`), και το console έρχεται με md5.
5. **Αναπαραγωγή binary:** ένα νέο FPGA build δίνει byte-identical `.bin`. Ελέγχθηκε στο
   `nchw_L4_V2048`.

## Τι μένει ανοιχτό (υποθέσεις, δεν έχουν αποδειχθεί)

- Συμπεριφορά του Ara στην **πρώτη εκτέλεση** του kernel μετά από άλλο vector κώδικα: ένα κομμάτι
  στοιχείων των αθροιστών δεν παίρνει το `vfmv.v.f`, ή τη συνεισφορά της πρώτης `vfmacc`, και κρατά
  προηγούμενη τιμή. Αμέσως πριν τρέχουν BN, ReLU, fconv3d και το padding με m8.
- Εξάρτηση από τοποθέτηση ή χρονισμό: ίδια bits περνούν σε άλλο bitstream, και το απομονωμένο
  harness περνά. Το NHWC L2_V1024 είναι διαλείπον.
- Άγνωστη η προέλευση των σταθερών του L4_V2048 (+0.036227, …). Ταιριάζει με splat (`vfmv.v.f`)
  από κώδικα που προηγήθηκε, π.χ. ανά κανάλι τιμές του BN.

## Πώς αναπαράγεται

```sh
cd /home/stavros/pluto_work/conv
fpga/run_board.sh check                              # console + mount SD
cd vggnet_fwd
python3 board.py deploy nchw_L4_V2048                # αν δεν είναι ήδη στο SD (md5 0e91eb98…)
../fpga/run_board.sh program L4_V2048
python3 board.py run L4_V2048 nchw_L4_V2048          # stop στο report, reset
python3 board.py fetch L4_V2048 nchw_L4_V2048        # results/L4_V2048_vgg_nchw_L4_V2048.txt
python3 dump_layer.py nchw_L4_V2048 conv1_2          # αμέσως μετά, χωρίς νέο programming
```

Αντίστοιχα για το `nchw_L2_V256` (L2_V256, conv2_2, md5 `4fcca143a395589e0fae10b818e409dd`)
και το `nhwc_L2_V1024` (L2_V1024, conv1_2, md5 `d33f50d6e23c5949615920962eb1bfd4`).
Spike με ίδια δεδομένα: `FLAVORS=spike ./build.sh <net>`, μετά `./run_spike.sh <net>`.

## Προτεινόμενα επόμενα βήματα

1. **Συχνότητα:** 2–3 ακόμη γύροι και των 12 δικτύων (~30 λεπτά ανά γύρο) με καταγραφή
   VERIFY ανά περίπτωση. Δείχνει αν υπάρχουν και άλλες διαλείπουσες.
2. **Έλεγχος «πρώτης κλήσης»:** μια κλήση warm-up του kernel πριν από την εικόνα 0 (χωρίς χρονομέτρηση,
   χωρίς χρήση του αποτελέσματος). Εναλλακτικά, μια `vmv.v.i` σε όλους τους αθροιστές πριν από το
   πρώτο tile. Αν το λάθος εξαφανιστεί, επιβεβαιώνεται το φαινόμενο πρώτης εκτέλεσης. Προσοχή: αλλάζει
   το binary, άρα και την τοποθέτηση.
3. **Προέλευση των σταθερών:** dump των buffers του BN1 (`bn1_avg_buf`, `bn1_var_buf`,
   `bn1_gamma`/`beta`, `bn1_x_norm_buf`) και των registers. Σύγκριση με τις σταθερές του
   `nchw_L4_V2048`.
4. **Ελάχιστο reproducer:** το απομονωμένο harness του `nchw/` με τον ίδιο κώδικα να προηγείται
   (BN-like splats, memcpy m8) πριν από την πρώτη κλήση του `g_m1_k8_p2_c1_sl`, στο L4_V2048.
5. ILA στο Ara για τις εγγραφές των αθροιστών του πρώτου tile.

## Αρχεία

- `results/round1/`, `results/rerun1/`, `results/rerun2/`: consoles (md5-verified).
- `results/diagnosis/nchw_L4_V2048_rerun1_dump.txt`, `nchw_L2_V256_rerun2_dump.txt`:
  ανάλυση των dumps. Τα raw `.bin` είναι στο `build/dumps/<net>/<layer>/`.
- `results/diagnosis/<net>_stale_values.csv`: got − ref (= αρχική τιμή του αθροιστή, bias = 0) ανά k, y, x.
- `results/diagnosis/spike_same_data.txt`: Spike με ίδια δεδομένα (INPUT checksums, VERIFY).
- `results/NETWORK_FWD.md`: όλοι οι πίνακες. `results/forward_cycles.csv`,
  `results/network_fwd_calls.csv`: κύκλοι.
