# NCHWc με scheduler Pluto, χωρίς χειροκίνητο register blocking

Νέα, χωριστή έκδοση της 16/10/2026. Ο χρήστης ζήτησε να ετοιμαστούν πρώτα
οι υλοποιήσεις και **να μην εκτελεστούν ακόμη στο FPGA**.
Οι προηγούμενες πηγές, binaries και μετρήσεις παραμένουν διαθέσιμα για σύγκριση.

Κατάσταση 16/10/2026: **2.394 kernels**, όλα PASS σε δύο datasets και host VLEN128/8192
(4.788 έλεγχοι kernel/VLEN). Χτίστηκαν **16 απομονωμένα FPGA binaries**,
έως200 kernels το καθένα, χωρίς D. **Δεν έχουν μεταφερθεί ή εκτελεστεί στο FPGA.**
Τεκμηρίωση: `host_validation.json`, `build.log`, `bin/catalog.json`, `bin/md5sums.txt`.

## Τι αλλάζει

- Το `conv_nchwc.c` έχει απλούς βρόχους `kb, oj, oi, cb, r, s, cc, kk`.
  Δεν υπάρχουν `RBP/RBQ`, βρόχοι `p/q`, ή χειροκίνητα pixel blocks.
- Το B παραμένει παράμετρος του **layout καναλιών**, όχι χωρικό register block.
- Το Pluto εκτελείται με τον δικό του scheduler: `--pet --noparallel`,
  χωρίς `--identity`. Η tiling και η intra-tile βελτιστοποίηση είναι ενεργές.
- Η αρχικοποίηση bias είναι έξω από το SCoP, αλλά **μέσα στο timed kernel**.
  Με δύο statements στο SCoP, το πιλοτικό Pluto έκανε unroll μόνο στο bias
  και τύπωνε `Unroll-jam poly loop not found in AST` για το convolution.
  Τα αρχικά πειράματα διατηρούνται στα `pluto/*_default_u*/`.
- Ο vectorizer διατηρεί τη σειρά και τα όρια των βρόχων που παράγει το Pluto.
  Δεν γράφει έξω τους χωρικούς βρόχους, ούτε προσθέτει δικό του spatial unroll.
  Πολλαπλοί αθροιστές προκύπτουν μόνο όταν τους δημιουργεί το unroll του Pluto.
- Vector άξονας είναι το `kk`: weight vectors και scalar input σε `vfmacc.vf`.
  Δεν χρησιμοποιούνται slides. LMUL 1/2/4/8, με `ld` ή `db` των weights.
- Το `db` εναλλάσσει δύο weight groups στα ήδη ανοιγμένα statements του Pluto.
  Δεν προσθέτει το παλιό χειροκίνητο unroll του `cc` κατά δύο.
- Σε κάθε περιοχή αποδεικνύεται, όπου είναι δυνατόν, ότι όλα τα reduction
  tuples καλύπτονται ακριβώς μία φορά για κάθε output. Τότε ο αθροιστής
  ξεκινά απευθείας από το bias, χωρίς αρχικό bias store/load μέσω O. Ίδιο
  bias vector φορτώνεται μία φορά και αντιγράφεται με `vmv.v.v` στους
  υπόλοιπους αθροιστές. Όπου δεν αποδεικνύεται πλήρης αναγωγή, παραμένει
  η αρχικοποίηση O και η χρήση partial sums. Δεν αλλάζει η σειρά Pluto.

## Ακριβές εύρος σάρωσης

Καλύπτονται conv1_2: C=K=32, P=Q=32, B8/B16/B32 και conv2_2:
C=K=64, P=Q=16, B8/B16/B32/B64.

- Όλοι οι ακέραιοι `--ufactor=1..32`, και `1..64` για B64.
- Για κάθε factor, ανεξάρτητοι διακόπτες tiles εκθέτουν `kb`, `oj`, `oi`,
  `cc` στο unroll: tile 1 ή tile ίσο με τον factor. Το `kb` εξετάζεται
  όταν υπάρχουν πολλά channel blocks. Συνδυασμοί με ίδια tiles συγχωνεύονται.
- Το tile `kk` καλύπτει όλο το B, ώστε να παραμένει ο συνεχόμενος vector άξονας.
  Τα tiles των skewed reduction axes r/s κρατούνται μεγάλα (65/193).
- Factor μεγαλύτερος από την έκταση ενός άξονα δεν δημιουργεί πλήρες unroll
  σε αυτόν τον άξονα. Ο αντίστοιχος διακόπτης παραλείπεται ως μη ωφέλιμος.
- Ζητούμενα πλήρη blocks με πάνω από 31 ανεξάρτητα output vectors δεν
  χωρούν ούτε σε m1 με ένα weight group και καταγράφονται ως grid exclusions.
- Έπειτα ελέγχεται ο **πραγματικός** αριθμός αθροιστών του παραγόμενου κώδικα:
  `(sums + 1)*LMUL <= 32` για ld, `(sums + 2)*LMUL <= 32` για db.
- Κρατούνται όλες οι εφικτές διαφορετικές εκδόσεις, χωρίς το παλιό φίλτρο
  `maximum_available` των χειροκίνητων register blocks. Ίδιος ακριβώς
  εκπεμπόμενος κώδικας στο ίδιο group/LMUL/mode διατηρείται μία φορά,
  με παραπομπή από τα duplicates στον αντιπρόσωπό τους.

Το συγκεκριμένο πεπερασμένο πλέγμα έχει 1083 κλήσεις Pluto, συν επτά
baselines. **Πλήρες εύρος factors δεν σημαίνει όλους τους αυθαίρετους
ανεξάρτητους συνδυασμούς διαφορετικών factors ή κάθε δυνατό tile size.**
Όπως στις προηγούμενες εκδόσεις Pluto, ένα `ufactor` εφαρμόζεται στους
βρόχους που επιλέγει ο compiler· δεν επιβάλλουμε εμείς unroll σε κάθε βρόχο.

## Παραγωγή και έλεγχοι — μόνο στον host

```sh
python3 nchwc/scheduled/prepare.py
python3 nchwc/scheduled/prepare.py --generate-only
python3 nchwc/scheduled/check.py
python3 nchwc/scheduled/build.py
```

Οι βαριές φάσεις τρέχουν διαδοχικά. Κάθε φάση έχει έως δύο workers,
με όριο 2 GiB ανά υποδιεργασία. Δεν τρέχουμε Spike.

Ο πρώτος έλεγχος εκτελεί το scalar output του Pluto και απαιτεί το checksum
του layer. Ο δεύτερος μεταφράζει τις RVV πράξεις σε scalar host model και
ελέγχει κάθε διαφορετικό kernel σε **δύο datasets, VLEN 128 και 8192**,
ακόμη και στα LMUL που αργότερα η πολιτική benchmark θα έκανε SKIP.
Αυτό ελέγχει generated semantics, indexes και tails· δεν μετρά FPGA κύκλους.

Το build χρησιμοποιεί το υπάρχον FPGA runtime/linker, FP32 χωρίς D,
`-march=rv64imafc_zve64f`, ABI lp64 και stack στο `0x5FF00000`.
Τα binaries χωρίζονται σε παρτίδες έως 200 kernels ανά layer/B.
Δεν αντικαθίστανται τα παλιά `fpga/bin/`, manifests ή αποτελέσματα.
Δεν γίνεται deployment, programming ή εκτέλεση στο board.

## Αρχεία

- `grid.json`: όλες οι κλήσεις του πλέγματος.
- `grid_exclusions.json`: συνδυασμοί που αποκλείστηκαν πριν την παραγωγή.
- `pluto/<run>/`: input, tile sizes, πραγματική εντολή JSON, output,
  logs, checksum check και metadata με fingerprint για resume.
- `pluto_summary.json`: καταστάσεις των scalar runs.
- `vectorization_report.json`: generated/duplicate/NoFit/Unsupported ανά LMUL/mode.
- `kernels/<layer>_B<b>/`: νέοι RVV κώδικες και table.
- `manifest.json`: ταυτότητα κάθε παραγόμενου kernel και χρήση registers.
- `checks/`, `host_validation.json`: ανεξάρτητοι έλεγχοι στον host.
- `bin/catalog.json`, `bin/md5sums.txt`: νέες απομονωμένες FPGA παρτίδες.

Οι νέοι φάκελοι είναι **προετοιμασία**, όχι αποτελέσματα FPGA. Τα υπάρχοντα
reports στο `fpga/results/` εξακολουθούν να αφορούν τις προηγούμενες μετρήσεις.
Η σύνδεση των νέων παρτίδων με deployment/runner/reports θα ελεγχθεί πριν
από τη μελλοντική εκτέλεση που θα ζητήσει ο χρήστης.

Νέα προεπιλογή χρήστη: **ένα dataset στα FPGA benchmarks**.
Τα16 binaries ξαναχτίστηκαν με αυτή τη ρύθμιση (`build_one_dataset.log`).
Το `bin/catalog.json` δηλώνει datasets=1, hash του main και FPGA-run=false.
Οι προηγούμενοι host έλεγχοι δύο datasets και δύο VLEN διατηρούνται.
Η αλλαγή αφορά το harness· οι2394 generated kernels δεν άλλαξαν.
