# Prompt για παραγωγή RVV register blocks

Χρησιμοποίησε το δοσμένο `simple.c` ως βάση για νέο RVV register block. Διάβασε το `tiled.c` και το `schedule.json` για τα πραγματικά όρια των output και reduction tiles. Διατήρησε την υπογραφή του kernel και τη διάταξη των εξωτερικών πινάκων.

## Baseline

Το `simple.c` έχει παράγοντες unroll ίσους με 1 και ρητό LMUL. Στο output-stationary path χρησιμοποιεί ένα accumulator group και ένα operand group. Στο horizontal path χρησιμοποιεί ένα accumulator group και δύο operand groups για το `vfmacc.vv`.

## Κανόνες παραγωγής

- Κάνε register blocking **μέσα στα όρια κάθε Pluto tile**. Έλεγξε αυστηρά τα tile sizes και τη σειρά των ενεργών tile loops στο `schedule.json`. Ένα reduction με πολλά tiles διατηρεί τα όρια και τη σειρά του. Αν ένας διαχωρισμένος vector ή reduction άξονας απαιτεί lowering που λείπει, σταμάτα με σφάλμα και ανέφερε τη συντεταγμένη του schedule.
- Διάλεξε vector register groups ευθυγραμμισμένα στο LMUL. Δώσε σε κάθε ταυτόχρονα ζωντανό accumulator και operand χωριστό group. Το σύνολο των ζωντανών groups πρέπει να χωρά στους 32 φυσικούς vector registers. Κατάγραψε τη διάταξή τους.
- **Προτίμησε double buffering στα unrolls** όταν μπορείς να φορτώσεις το επόμενο operand ενώ εκτελείς FMA με το τρέχον. Χρησιμοποίησε δύο διακριτά operand groups μέσα στο όριο των 32 registers, χωρίς spills. Φόρτωσε το πρώτο operand πριν από τον κύριο βρόχο, προφόρτωσε το επόμενο στο ελεύθερο group και εναλλάσσε τα groups. Ο επίλογος καταναλώνει το τελευταίο operand. Κάθε προφόρτωση ελέγχει τα όρια του ίδιου tile, της γραμμής και του strip. Όπου χωρά μόνο ένα operand group, χρησιμοποίησε single buffering.
- Ρύθμισε το `vsetvli` πριν χρησιμοποιηθεί ένα διαφορετικό VL και κράτησέ το έξω από το reduction MAC όσο το ενεργό μήκος είναι σταθερό. Χρησιμοποίησε uniform VL όταν το πραγματικό ενεργό VL αποδεδειγμένα διαιρεί ακριβώς το span για τα υποστηριζόμενα VLEN. Κάλυψε χωριστά τα full strips και το partial tail. Στο `x=32*w+c`, κάθε strip περιορίζεται στο `c=0…31` της ίδιας θέσης `w`.
- Η επιλογή fusion γίνεται στα flags της κλήσης του Pluto. Ακολούθησε το παραγόμενο `tiled.c` και τα bands του `schedule.json`. Κράτησε χωριστό το zeroing ή bias pass όταν το S1 εκτελείται χωριστά. Χρησιμοποίησε in-register init όταν ο Pluto βάζει το S1 μαζί με το πρώτο MAC του S2 στο ίδιο tile, με πλήρες reduction και την ίδια σειρά εξόδων.
- Στο output-stationary path, φόρτωσε κάθε accumulator στην είσοδο του reduction tile. Κράτησέ τον σε register στον MAC και αποθήκευσέ τον στο τέλος του tile. Διατήρησε τη σειρά των FMA για κάθε output lane. Χρησιμοποίησε unit-stride vector loads και stores. Αν τα βάρη χρειάζονται άλλο stride, κάνε packing πριν από τον kernel και κατέγραψε χωριστά το κόστος. Στο `dInput/NHWC` (όπου υπάρχει), το rotated RSCK αποθηκεύεται προσωρινά ως RSKC για τις συνεχόμενες lanes του `c`.
- Στο horizontal path, μηδένισε τους vector accumulators στην αρχή του tile. Χρησιμοποίησε `tu` όταν το VL μικραίνει με ζωντανά partial sums. Κάνε τη μείωση με `vfredusum.vs` στον επίλογο του tile, έξω από τον κύριο MAC, και μία ενημέρωση του `dW` ανά έξοδο. Η αποδεκτή ανοχή του harness είναι `4e-6 × Σ|I × dO|`.
- Κράτησε κάθε paired load ή slide fill εντός του ίδιου νόμιμου interval. Στο Pluto-order dWeights NCHW, ένα slide κατά μήκος του `w` είναι νόμιμο για διαδοχικούς όρους στην ίδια γραμμή `n,h` και στο ίδιο tap `r`. Ο `k` είναι ο RVV άξονας στο NHWC dWeights, ο `s` στο Pluto-order NCHW και ο `w` στο horizontal NCHW.
- Υπολόγισε τους αποκωδικοποιημένους δείκτες, τα όρια `min/max` και τους base pointers μία φορά στο εξωτερικό scope όπου παραμένουν σταθερά. Για πλήρες reduction, χρησιμοποίησε τους αρχικούς nested βρόχους ή pointer increments ώστε ο εσωτερικός MAC να εκτελείται χωρίς `/` και `%`.
- Γράψε το RVV με `asm volatile` στο ίδιο ύφος με το `simple.c`. Δήλωσε όλα τα φυσικά registers καθενός από τα LMUL groups που γράφει η εντολή και το `"memory"` σε κάθε load ή store. Όρισε μέχρι οκτώ επαναχρησιμοποιούμενα scalar operands ανά block εντολών.

Επέστρεψε το πλήρες compilable αρχείο C για κάθε ζητημένο συνδυασμό LMUL και unroll factors, μαζί με τη διάταξη των register groups και τα όρια cleanup για VLEN 512, 1024, 2048 και 4096. Για το output-stationary path χρησιμοποίησε bitwise ισότητα με την υπάρχουσα scalar αναφορά.

[Κανόνες των υπάρχοντων RVV schedules](../../../pluto_flow/minivggnet/conv2_2/SCHEDULED_UNROLLS.md)
