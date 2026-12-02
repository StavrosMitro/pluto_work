> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# MiniVGGNet forward + ReLU: scalar Pluto fusion

> Ενημέρωση 2026-11-15: τα αρχικά out.c παρακάτω είναι fusion-only και δεν είχαν vector pragmas. Η ολοκληρωμένη προετοιμασία vector loop order βρίσκεται στα αντίστοιχα vectorization/out.c. [Αναλυτικός έλεγχος και paths](../vector_review_20261115/README.md).

FC1 και conv1_2/conv2_2, FP32 batch 32. **Fusion μόνο, χωρίς tiling ή unrolling. Δεν περιλαμβάνεται batch normalization.**

| Layer | Layout | Pluto C | Είσοδος | Log |
|---|---|---|---|---|
| fc1 | matrix | [out.c](../../../fc/minivggnet/fc1/fwd_relu/pluto_fusion_20261115/out.c) | [input.c](../../../fc/minivggnet/fc1/fwd_relu/pluto_fusion_20261115/input.c) | [log](../../../fc/minivggnet/fc1/fwd_relu/pluto_fusion_20261115/pluto.log) |
| conv1_2 | NCHW | [out.c](../../../conv/minivggnet/conv1_2/fwd_relu/NCHW/pluto_fusion_20261115/out.c) | [input.c](../../../conv/minivggnet/conv1_2/fwd_relu/NCHW/pluto_fusion_20261115/input.c) | [log](../../../conv/minivggnet/conv1_2/fwd_relu/NCHW/pluto_fusion_20261115/pluto.log) |
| conv1_2 | NHWC | [out.c](../../../conv/minivggnet/conv1_2/fwd_relu/NHWC/pluto_fusion_20261115/out.c) | [input.c](../../../conv/minivggnet/conv1_2/fwd_relu/NHWC/pluto_fusion_20261115/input.c) | [log](../../../conv/minivggnet/conv1_2/fwd_relu/NHWC/pluto_fusion_20261115/pluto.log) |
| conv1_2 | FLAT | [out.c](../../../conv/minivggnet/conv1_2/fwd_relu/FLAT/pluto_fusion_20261115/out.c) | [input.c](../../../conv/minivggnet/conv1_2/fwd_relu/FLAT/pluto_fusion_20261115/input.c) | [log](../../../conv/minivggnet/conv1_2/fwd_relu/FLAT/pluto_fusion_20261115/pluto.log) |
| conv2_2 | NCHW | [out.c](../../../conv/minivggnet/conv2_2/fwd_relu/NCHW/pluto_fusion_20261115/out.c) | [input.c](../../../conv/minivggnet/conv2_2/fwd_relu/NCHW/pluto_fusion_20261115/input.c) | [log](../../../conv/minivggnet/conv2_2/fwd_relu/NCHW/pluto_fusion_20261115/pluto.log) |
| conv2_2 | NHWC | [out.c](../../../conv/minivggnet/conv2_2/fwd_relu/NHWC/pluto_fusion_20261115/out.c) | [input.c](../../../conv/minivggnet/conv2_2/fwd_relu/NHWC/pluto_fusion_20261115/input.c) | [log](../../../conv/minivggnet/conv2_2/fwd_relu/NHWC/pluto_fusion_20261115/pluto.log) |
| conv2_2 | FLAT | [out.c](../../../conv/minivggnet/conv2_2/fwd_relu/FLAT/pluto_fusion_20261115/out.c) | [input.c](../../../conv/minivggnet/conv2_2/fwd_relu/FLAT/pluto_fusion_20261115/input.c) | [log](../../../conv/minivggnet/conv2_2/fwd_relu/FLAT/pluto_fusion_20261115/pluto.log) |

## Τι έγινε

Η είσοδος έχει τρία χωριστά loop nests στο ίδιο SCoP: bias seed, πλήρες forward reduction και τέλος `R = O > 0 ? O : 0`. Το stock Pluto εφαρμόζει scheduling με `--pet --maxfuse --notile --prevector --noparallel --nounrolljam --debug`. Δεν χρησιμοποιήθηκε `--identity`, TileMind ή χειροκίνητη εισαγωγή vector pragma. Οι εντολές διατηρούνται ανά case στο command.json.

Το raw preactivation `O` διατηρείται χωριστά από το post-ReLU `R`, ώστε να μην καταστρέφεται η είσοδος του υπάρχοντος ReLU backward. Η ReLU ακολουθεί την ολοκληρωμένη reduction και το bias. Το FC1 χρησιμοποιεί bias seed όπως οι υφιστάμενοι FC RVV kernels· δεν αλλάζει αυθαίρετα σε bias-after-GEMM.

Στα NCHW/NHWC το R είναι dense/native output. Στο FLAT τα O και R παραμένουν streams με τις δύο επιπλέον θέσεις κάθε row. Η compaction παραμένει επόμενο βήμα, δεν καταργήθηκε ούτε χρεώθηκε ως δήθεν ήδη fused. Το input έχει τα υπάρχοντα δύο guard στοιχεία ανά κανάλι.

## Πραγματικό αποτέλεσμα και περιορισμοί

Το fusion πέτυχε, αλλά **κανένα από τα επτά outputs δεν περιέχει vector pragma**, παρότι το --prevector είναι ενεργό. Το Pluto έφερε output-point loops έξω από τις reductions ώστε το ReLU epilogue να ακολουθεί το τελικό άθροισμα. Στο FC1 η μορφή είναι n → output neuron p → [bias; reduction j; ReLU]. Το p είναι παράλληλο output axis, αλλά όχι innermost loop, και το Pluto δεν το σημείωσε αυτόματα.

Στις convolutions εμφανίζεται επίσης πραγματικό skewing των reduction coordinates, π.χ. `c, 2c+r, 6c+2r+s` για NCHW. Τα πραγματικά schedules είναι στα logs/AUDIT.json. Δεν πρόκειται για cache tiling. Δεν παρουσιάζουμε αυτά τα αρχεία ως άμεσα αποδεκτά από τον σημερινό permutation-only/constant-bound TileMind adapter ή από τα υπάρχοντα RVV unroll parsers. Η συμβατότητα του επόμενου σταδίου απομένει να λυθεί ξεχωριστά.

Δεν αλλάξαμε register blocking: **δεν δημιουργήθηκαν register-blocked kernels σε αυτό το βήμα**. Η επιθυμητή ReLU μπορεί μελλοντικά να εφαρμοστεί ως epilogue στους ολοκληρωμένους accumulators, αλλά αυτή η μελλοντική παραγωγή δεν υλοποιήθηκε εδώ.

Τα υφιστάμενα forward/dWeights/update RVV sources και FPGA run plans δεν τροποποιήθηκαν. Τα νέα prototypes δεν έχουν συνδεθεί στο πλήρες δίκτυο. Για το μελλοντικό BN μετά το FC1 η μορφή είναι [batch,512], με spatial_size=1· δεν εφαρμόστηκε spatial BN σε FC ούτε περιλαμβάνεται BN σε κανένα από αυτά τα cases.

## Επαλήθευση

**14/14 native προγράμματα PASS στον coroni**: input.c και out.c κάθε case, τρία datasets και bitwise έλεγχος όλων των raw O και post-ReLU R. Η reference υπολογίζει ανεξάρτητα τη μαθηματική πράξη. Υπάρχουν θετικά, αρνητικά και μηδενικά outputs, dataset με αρνητικά partial sums πριν από θετικές προσθήκες και dataset μηδενικού input για τον έλεγχο bias/ReLU. Οι κλασματικές τιμές των datasets είναι ακριβώς αναπαραστάσιμες· δεν υποστηρίζεται γενική απόδειξη bitwise ισοδυναμίας για αυθαίρετα floating-point δεδομένα ή NaN/Inf.

Στο FLAT ελέγχθηκαν και οι επιπλέον stream θέσεις, όχι μόνο τα χρήσιμα pixels. Δεν έγινε Spike/FPGA εκτέλεση ή μέτρηση επιδόσεων.

[Native reports](../../../results/fusion/minivggnet_forward_relu_20261115/CHECKS.json) · [Generator](generate.py) · [Native checker](check.py). Τα native executables παρέμειναν στον coroni, στο project/artifacts/fusion/minivggnet_forward_relu_20261115. Τοπικά υπάρχουν μόνο scalar sources, logs και metadata.
