# Κοινό channel tile TK=16 πριν από maxfusion, χωρίς TileMind

2026-11-15. NHWC conv1_2, FP32, N=32,C=K=32,H=W=32, 3×3 stride1 με ήδη padded input. Forward → ReLU → training spatial BN. Diagnostic channel tile **TK=16**, επιλεγμένο από εμάς, όχι από cache model. Stock `~/pluto/polycc`, χωρίς patches, `.precut`, `.fst`, RVV generation ή FPGA runs.

## Τι δώσαμε

Το [input.c](fusion/input.c) περιέχει χωριστούς `kb=0..1` loops στις φάσεις, με κοινά channel bounds `k=16*kb..16*kb+15`. Στο convolution οι bias/MAC/ReLU έχουν ήδη εσωτερικό k, ενώ το BN αθροίζει με την ίδια σειρά n,y,x ανά κανάλι. Δεν υπάρχει δικός μας κοινός εξωτερικός kb που να περιλαμβάνει όλες τις φάσεις· αυτή τη συγχώνευση τη ζητάμε από το Pluto.

Δεν προστέθηκαν N/Y tiles σε αυτό το διαγνωστικό: εξετάζεται μόνο η επίδραση του κοινού channel tile. Δεν έγινε αλλαγή layout, buffer contract ή αριθμητικής των references. Το `run.py` παράγει αυτή την είσοδο, επαναχρησιμοποιώντας helpers για το μεταγενέστερο SCoP wrapping/audit. Δεν εκτελείται TileMind.

## Τι παρήγαγε το Pluto

### 1. Maxfusion

```text
--pet --lastwriter --maxfuse --notile --nointratileopt --prevector
--noparallel --nounrolljam --debug
```

Το [fusion/out.c](fusion/out.c) έχει:

```c
for (t1=0; t1<=1; t1++) {                 // kb
  for (t2=16*t1; t2<=16*t1+15; t2++) {    // k
    // bias: n,y,x
    // MAC: n,y,x,r,s',c
    // ReLU: n,y,x
    // mean/variance/normalization για αυτό το k
  }
}
```

**Συγχώνευσε αυτόματα τα channel-block loops, αλλά συγχώνευσε και το εσωτερικό k πριν από τις φάσεις.** Ο MAC δεν έχει εσωτερικό k ούτε vector pragma. Τα τέσσερα pragmas είναι σε spatial x ή batch n, με σταθερό k, άρα strided NHWC προσβάσεις. Τα mean/variance εξακολουθούν να καλύπτουν όλο το N,H,W για κάθε κανάλι, όπως απαιτεί η training BN.

Το log καταγράφει MAC schedule `(k/16, k, 2, n, y, x, r, 2r+s, c, ...)`. Επομένως δεν προέκυψε το επιθυμητό `kb → φάσεις → ... → k`.

Η πρώτη προσπάθεια διακόπηκε από το όριο CPU60s χωρίς output· κρατήθηκε στο `fusion_cpu60/`. Η ίδια είσοδος και ίδια flags, με όριο CPU180s και AS1GiB, ολοκληρώθηκαν σε 85,38s wall, περίπου 102MiB μέγιστο RSS. Η πρώτη διακοπή δεν αποτελεί απόδειξη αδυναμίας fusion. Ακριβή logs/limits στα `resources.log` και `FAILURE.json` της πρώτης προσπάθειας.

### 2. Ξεχωριστό vector-order pass χωρίς νέο tiling

Το πραγματικό fusion output τυλίχθηκε σε νέο SCoP, με alpha-renaming και αφαίρεση των παλιών vector pragmas. Flags:

```text
--pet --lastwriter --identity --notile --intratileopt --prevector
--noparallel --nounrolljam --debug
```

[vector_notile/out.c](vector_notile/out.c): παραμένει η δομή `kb → k → φάσεις`, με τέσσερα strided pragmas και κανένα MAC pragma. Το δεύτερο πέρασμα δεν διορθώνει τη θέση του k.

### 3. Σύγκριση με envelope tile για ενεργοποίηση του tiled optimizer

Από το ίδιο fusion output, flags όπως παραπάνω, με `--tile --nodiamond-tile` αντί για `--notile`, και 1048576 σε κάθε γραμμή του `tile.sizes`. Δεν είναι νέο LLC tile και δεν το επέλεξε το TileMind.

[vector_envelope/out.c](vector_envelope/out.c): **μηδέν vector pragmas**. Το log βαθμολογεί τον channel loop με 1176 και τον block loop με 2184, και επιλέγει τον δεύτερο για μετακίνηση εσωτερικά (`pluto.log` στο συγκεκριμένο directory, γραμμές 240–244). Στο τελικό C η πληροφορία του kb εκφράζεται ως scalar `t21=floord(t8,16)` και ο πραγματικός εξωτερικός loop είναι πάλι το μεμονωμένο k:

```c
for (t8=0; t8<=31; t8++) {               // k
  t21 = floord(t8,16);                   // kb, ως παράγωγη scalar τιμή
  // όλες οι φάσεις για το k
}
```

Το log αποδεικνύει την επιλογή του block coordinate· το C αποδεικνύει ότι δεν παραμένει χρήσιμο κοινό block loop με εσωτερικούς channel vectors. Δεν αποδίδουμε τις βαθμολογίες σε γενικό bug του Pluto από μία μόνο δοκιμή.

## Επαλήθευση

**4/4 C PASS**: blocked input, maxfusion output και τα δύο vector-order outputs. Κάθε αρχείο ελέγχθηκε στον coroni σε τρία datasets, με bitwise σύγκριση όλων των O/R/Xnorm/Y/mean/variance/running statistics και GCC bounds sanitizer. Περιλαμβάνεται dataset που ανιχνεύει πρόωρη ReLU σε partial sums. Κοινά flags: `-O2 -fno-fast-math -ffp-contract=off -fno-tree-vectorize -fno-unroll-loops -fsanitize=bounds -fno-sanitize-recover=bounds`.

[Συγκεντρωτική αναφορά και hashes](../../../results/fusion/shared_channel_tile_20261115/CHECKS.json). Χρησιμοποιήθηκε ο υπάρχων checker `../fusion_then_vector_20261115/verify.py`, με `--experiment-dir experiments/fusion/shared_channel_tile_20261115`. Το input ελέγχθηκε μία φορά χωριστά με `--include-fusion-input`, πριν υπάρξουν outputs. Έπειτα ελέγχθηκαν τα τρία outputs παράλληλα. Native binaries έμειναν στον server· τοπικά ανακτήθηκαν μόνο logs/JSON.

## Συμπέρασμα και επόμενο ενδεχόμενο

Το κοινό TK είναι συμβατό με τη σωστή αριθμητική και το maxfuse βρίσκει κοινό kb. **Δεν αρκεί από μόνο του για να περιορίσει το fusion στο kb και να διατηρήσει το k εσωτερικό.** Αυτό είναι το όριο που επαληθεύτηκε στο συγκεκριμένο NHWC layer/flags/input.

Αν συνεχίσουμε με αυτή την κατεύθυνση, χρειάζεται ελεγχόμενη καθοδήγηση που να κρατά το kb ως όριο του κοινού pipeline και να επιτρέπει εσωτερικό k ανά φάση, ή ξεχωριστή βελτιστοποίηση του σώματος κάθε block. Αυτό δεν έχει υλοποιηθεί σε αυτή τη δοκιμή. Δεν αποδεικνύεται αδυναμία της δομής, ούτε ότι χρειάζεται αλλαγή layout. Δεν έγινε FPGA timing ή επαλήθευση τελικού LLC footprint.
