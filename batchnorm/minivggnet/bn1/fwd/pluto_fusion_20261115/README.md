# Spatial BN forward: stock Pluto maxfusion και vector pragmas

2026-11-15. Είσοδος από τη scalar συνάρτηση που έστειλε ο χρήστης, με αφαιρεμένο το `BN_ACC_DOUBLE` branch. Αντιπροσωπευτική MiniVGGNet BN1/BN2 διάσταση: **B=32, C=32, S=1024**, NCHW `[batch][channel][spatial]`. Δεν εκτελέστηκαν τα BN3/BN4/BN5 shapes.

## Τελικός κώδικας για έλεγχο

- **[Training: πραγματικό παραγόμενο out.c](training/out.c)** · [είσοδος](training/input.c) · [Pluto log](training/pluto.log) · [εντολή](training/command.json).
- [Inference: πραγματικό παραγόμενο out.c](inference/out.c) · [είσοδος](inference/input.c) · [Pluto log](inference/pluto.log).
- [Native πλήρης έλεγχος](CHECKS.json) · [training output check](training/out.c.check.log) · [inference output check](inference/out.c.check.log).

Και στις δύο περιπτώσεις χρησιμοποιήθηκε:

```bash
/home/stavros/pluto/polycc input.c --pet --maxfuse --notile \
  --prevector --noparallel --nounrolljam --debug -o out.c
```

**Χωρίς `--identity`**, ώστε να εκτελεστεί scheduling/fusion. Χωρίς cache tiling, TileMind, unrolling ή RVV generation. Το `#pragma vector always` στο output είναι πραγματικό αποτέλεσμα του stock Pluto, όχι χειροκίνητη προσθήκη. Τα OpenMP pragmas της εισόδου δεν περιλαμβάνονται στο probe.

## Τι έκανε το training fusion

Το `t1` είναι το κανάλι. Το Pluto οργάνωσε σε ένα κοινό εξωτερικό channel loop:

1. Mean reduction, με την αρχική σειρά batch → spatial.
2. Mean scaling και running-mean update.
3. Variance reduction, με την αρχική σειρά batch → spatial, χρησιμοποιώντας την ολοκληρωμένη mean.
4. Variance scaling, normalization/output και running-variance update.

Η σειρά δεν είναι ακριβώς η παραπάνω γραμμική περιγραφή: στο πραγματικό C το sample0 normalization προηγείται του running-variance update, και ακολουθούν τα samples1–31. Είναι νόμιμο εδώ, επειδή το normalization χρησιμοποιεί batch variance και όχι το νέο running variance. Όλα τα τελικά αποτελέσματα ελέγχθηκαν αριθμητικά.

Οι βρόχοι `t2=31..62` και `t2=63..93` είναι shifted schedule coordinates: αντιστοιχούν σε batch indices `t2-31` και `t2-62`. **Δεν είναι cache tiles.** Τα mean/variance παραμένουν δύο διαφορετικά περάσματα· δεν έγινε αλλαγή σε μονοπέραστο αλγόριθμο στατιστικών.

Τα vector pragmas βρίσκονται στους spatial βρόχους του normalization/output. Δεν σημειώθηκαν ως απλά parallel SIMD loops οι floating-point reductions. Τα `x_norm` και output γράφονται στον ίδιο spatial loop, και το `x_norm` διατηρείται για backward.

Το Pluto **δεν** μετέφερε το `inv_std` σε μία μόνο πράξη ανά κανάλι. Η διασκευή διατηρεί τον αρχικό υπολογισμό ανά `(n,c)` και το παραγόμενο C εξακολουθεί να έχει αυτούς τους υπολογισμούς. Δεν τροποποιήθηκε χειροκίνητα το παραγόμενο output για να φαίνεται διαφορετικό.

Στο inference παραμένει το ήδη υπάρχον nest batch → channel → spatial, με vector pragma στο spatial loop. Δεν γράφονται x_norm ή batch/running statistics.

## Απαραίτητη προσαρμογή εισόδου — και η πρώτη απόρριψη

Το υπάρχον `networks/minivggnet/src/kernel/batchnorm_layer.c` περιέχει ήδη χειρόγραφο RVV και δεν είναι η scalar έκδοση που έστειλε ο χρήστης. Δεν τροποποιήθηκε. Χρησιμοποιήθηκε νέα standalone είσοδος με τη μαθηματική πράξη του pasted scalar κώδικα.

Τα `op->` pointers έγιναν ρητοί πίνακες γνωστών διαστάσεων, και η επιλογή training/inference χωρίστηκε σε δύο ανεξάρτητα SCoPs. Η gamma ονομάστηκε `bn_gamma` για να μη συγκρούεται με τη συνάρτηση `gamma` του `<math.h>`.

Η πρώτη δοκιμή κράτησε block-local `a`, `v`, `factor`, `bessel` και `inv_std`. Το polycc επέστρεψε **exit 0**, αλλά η συγκεκριμένη διαδρομή extraction/code generation παρέλειψε υπολογισμούς: στο training εμφανίστηκαν μόνο 6 statements και το output αναφερόταν σε αδήλωτα ονόματα. Το αποτέλεσμα δεν μεταγλωττιζόταν και **δεν χρησιμοποιήθηκε ως έγκυρος kernel**. Διατηρείται στο [diagnostics](diagnostics/) μαζί με compile logs.

Στην επιτυχημένη διασκευή, τα προσωρινά reductions έγιναν `sum[c]`, `variance_sum[c]` και η inverse std `inv_std[n][c]`. Το diff γράφεται ως επαναλαμβανόμενη FP32 έκφραση αντί block-local scalar. Το scaling και η Bessel correction περιλαμβάνουν ρητές σταθερές εκφράσεις. Έτσι το Pluto βλέπει **11 training statements** και **2 inference statements**, χωρίς χαμένους υπολογισμούς. Δεν εφαρμόστηκε patch στο Pluto/PET.

Αυτή η είσοδος είναι προσαρμογή για polyhedral extraction, όχι byte-identical αντίγραφο του αρχικού function body. Τα επιπλέον temporary arrays κάνουν τις εξαρτήσεις ρητές· δεν υποστηρίζεται ότι αποτελούν ήδη βέλτιστη υλοποίηση ως προς register traffic.

Το explicit double-accumulation branch αφαιρέθηκε. Διατηρήθηκε όμως το ακριβές `EPSILON=0.00001` του υπάρχοντος header, χωρίς αλλαγή σε `1e-5f`: η σταθερά αυτή έχει τον ίδιο C τύπο/μετατροπή όπως στο αρχικό expression. Οι mean/variance accumulators είναι float. Δεν ισχυριζόμαστε ότι αφαιρέθηκαν όλες οι implicit double promotions της C έκφρασης.

## Τι ελέγχθηκε

Ο [ανεξάρτητος oracle driver](check_driver.c) ακολουθεί το scalar FP32 branch του pasted κώδικα, με private float accumulators και την αρχική σειρά reduction. Μεταγλωττίστηκαν και εκτελέστηκαν η είσοδος και το Pluto output κάθε mode: **4/4 προγράμματα PASS**.

Τρία datasets: constant input/μηδενική variance, μη εκφυλισμένες κλασματικές τιμές, και μεγάλο mean με μικρές αποκλίσεις. Ελέγχθηκαν bit προς bit όλα τα **1.048.576 outputs** και τα x_norm, καθώς και avg/variance/running_mean/running_var. Στο inference ελέγχθηκε ότι τα x_norm και statistics δεν αλλάζουν.

Native flags: `-O2 -fno-fast-math -ffp-contract=off -fno-tree-vectorize`. Η παρουσία pragma αποδεικνύει την πρόταση του Pluto, όχι ότι δημιουργήθηκε RVV ή εκτελέστηκε vectorized kernel στο FPGA. Δεν έγινε board ή Spike run και δεν δηλώνεται αποτέλεσμα επιδόσεων.
