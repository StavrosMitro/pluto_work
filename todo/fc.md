# FC1 του MiniVGGNet (4096 → 512, batch 32): flags του Pluto που μένουν

Φάκελος δουλειάς: [fc/](../fc/). Αποτελέσματα μέχρι τώρα: [fc/README.md](../fc/README.md). Γράφτηκε 2026-11-06.

## Τι έχει γίνει

- Inputs από τον κώδικα του vggnet: forward (`matrix_multiply_eps`) και dWeights (`fc_op_backward_full`, χωρίς
  threshold).
- Αυτόματο tiling (`--determine-tile-size --cache-size=2097152 --data-element-size=4`), μία έκδοση με `--pet` και μία
  με `--rar` (clan), για forward και dW.
- Απλό vectorization (`vectorize_simple.py`, χωρίς unroll, m1): και τα 4 PASS στο Spike σε V256/1024/4096.
- Ήδη δοκιμασμένα: `--notile`, `--rar`, `--rar --lastwriter` (μόνο forward), χειροκίνητο `tile.sizes`, batch 8192.

## Flags που αξίζουν δοκιμή (δεν έχουν τρέξει)

Για forward και dW, ένα τη φορά, με `--nounrolljam` και όριο 2 GiB.

1. **`--second-level-tile`:** δεύτερο επίπεδο tiling μέσα στο πρώτο, με μεγέθη από το `tile.sizes`. Το πρώτο επίπεδο για
   το LLC (π.χ. 512 στο `j`), το δεύτερο για μικρά blocks (π.χ. 4–16 γραμμές του batch). Έτσι τη δομή του register
   blocking τη δίνει το Pluto, και το script κάνει μόνο unroll το point loop. Πρώτα να επιβεβαιωθεί με ένα τρέξιμο
   ποια γραμμή του `tile.sizes` πάει σε ποιο επίπεδο.
2. **`--dfp`** (μόνο στο `~/pluto_glpk`): άλλος scheduler (Pluto-lp-dfp), που αποφασίζει fusion και permutation
   χωριστά, με LP. Ενεργοποιεί αυτόματα το `--lastwriter`. Μπορεί να βγάλει άλλη σειρά loops. Συνοδευτικά: `--lp`,
   `--ilp`, `--glpk`.
3. **`--rar --lastwriter` στο dW:** με αποστάσεις 1 ίσως επιστρέψει το `(k, p, i)` με vector 512, αντί για το
   `(i/32, p, k, i)` του `--rar`, όπου το VL κόβεται στα 32.
4. **`--cache-size` μικρότερο (π.χ. 1 MiB) με `--determine-tile-size`:** το μοντέλο γεμίζει όλη την cache με έναν πίνακα
   (forward: tile 1024 γραμμών = 2 MiB, δεν χωράει). Με μισό μέγεθος ίσως βγάλει μόνο του το 512, που χωράει (7/8 ways).

## Flags που δεν έχουν νόημα για το FC τώρα

- `--parallel`, `--multipar`, `--innerpar`, `--forceparallel`: OpenMP, ενώ έχουμε έναν πυρήνα.
- `--diamond-tile`, `--full-diamond-tile`: για stencils.
- `--iss`: index set splitting.
- `--candldep`/`--isldep`, `--pipsolve`/`--islsolve`, `--cloogsh`, `--nocloogbacktrack`: για affine κώδικα δίνουν ίδιες
  εξαρτήσεις και ίδια λύση.
- `--nointratileopt`: αφήνει το άθροισμα στο εσωτερικό, οπότε δεν μένει καλό vector loop.
- `--maxfuse`, `--smartfuse`, `--nofuse`, `--typedfuse`, `--hybridfuse`, `--delayedcut`, `--clusterscc`: έχουμε ένα
  statement. **Θα αποκτήσουν νόημα** αν το dW μπει στο ίδιο SCoP με το update των βαρών (`v = 0.9v − lr·dW`, clip,
  `w += v`). Κάθε γραμμή του dW θα πήγαινε κατευθείαν στο update, γλιτώνοντας 16 MiB κίνηση (γράψιμο και διάβασμα του dW).
- `--unrolljam`/`--ufactor`: απόφαση του χρήστη. Το unroll το κάνει το δικό μας script, ποτέ το Pluto.

## Άλλα που μένουν

- Script με unrolls: έγινε (`fc/unroll.py`, μόνο db, όλα τα U για m1–m8). Μένει ο έλεγχος στο Spike και η σύγκριση στο board. Bias με ένα `vle`
  ανά strip στη θέση του load του output, και `vmv.v.v` στα υπόλοιπα αθροίσματα.
- Κανόνας: το vector loop δεν κόβεται με tile μικρότερο από το μέγιστο VL. Το dW rar με αυτόματο tiling τον παραβιάζει
  (VL ≤ 32). Αν κρατηθεί rar έκδοση, να γίνει με χειροκίνητο `tile.sizes` `32 512 512` (`p, i, k`).
- Έλεγχος των sets του LLC με τις πραγματικές διευθύνσεις του ELF, FPGA build, και τα board runs από τον χρήστη.
- dInput (απόφαση: dot product, Wᵀ ή strided) και update των βαρών.
