> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# MiniVGGNet: forward + ReLU + training batch normalization

> Ενημέρωση 2026-11-15: η παρακάτω αναφορά τεκμηριώνει την αρχική αφετηρία FC1/NCHW. Προστέθηκαν διορθωμένο NHWC, vector-order passes και η δοκιμή BN πάνω στο ήδη αναδιατεταγμένο forward+ReLU. Τα NCHW+BN παραμένουν εκκρεμή για MAC/ReLU vectorization. [Νεότερη πλήρης αναφορά](../vector_review_20261115/README.md).

2026-11-15. **Τρεις περιπτώσεις μόνο, FP32, batch 32.** Αφετηρία είναι το πραγματικό, ήδη ελεγμένο Pluto output του προηγούμενου forward+ReLU fusion. Προστέθηκε training BN στο ίδιο SCoP και έγινε νέο stock-Pluto maxfusion. Χωρίς tiling, unrolling ή RVV generation.

| Layer | BN | Reduction ανά feature/channel | Παραγόμενο C |
|---|---|---:|---|
| FC1 | BN5, matrix `[32][512]`, spatial_size=1 | 32 batch samples | [out.c](../../../fc/minivggnet/fc1/fwd_relu_bn/pluto_fusion_20261115/out.c) |
| conv1_2 | BN2, NCHW `[32][32][32][32]` | 32×32×32 = 32.768 | [out.c](../../../conv/minivggnet/conv1_2/fwd_relu_bn/NCHW/pluto_fusion_20261115/out.c) |
| conv2_2 | BN4, NCHW `[32][64][16][16]` | 32×16×16 = 8.192 | [out.c](../../../conv/minivggnet/conv2_2/fwd_relu_bn/NCHW/pluto_fusion_20261115/out.c) |

**Στο FC1 δεν εφαρμόστηκε spatial BN εικόνας:** mean/variance υπολογίζονται μόνο στον batch axis, χωριστά για καθένα από τα 512 features. Δεν υπάρχουν dummy spatial loops μιας επανάληψης.

## Πραγματικό αποτέλεσμα του fusion

Και στις τρεις περιπτώσεις το Pluto έφερε το channel/feature στον κοινό εξωτερικό βρόχο `t1`. Οι φάσεις ενός channel/feature εκτελούνται πριν από το επόμενο.

- **FC1:** στο ίδιο batch-sample loop υπάρχουν bias → ολοκληρωμένο dot product → ReLU → πρόσθεση στο BN mean sum. Μετά ακολουθούν mean scaling, variance pass, EMA και normalization/output.
- **conv2_2:** στο ίδιο output-point loop υπάρχουν bias → ολοκληρωμένη convolution reduction → ReLU → πρόσθεση στο BN mean sum. Μετά εκτελούνται variance και normalization του ίδιου καναλιού.
- **conv1_2:** κοινό channel loop, αλλά χωριστά bias pass, convolution pass και **fused ReLU + mean-sum pass**. Δεν προέκυψε ίδιο πλήρες output-point fusion όπως στα άλλα δύο. Το `--maxfuse` δεν παρουσιάζεται ως εγγύηση ότι εξαφανίζονται όλα τα εσωτερικά περάσματα.

Η variance χρειάζεται την ολοκληρωμένη mean και το normalization την ολοκληρωμένη variance. Παραμένουν αυτά τα απαραίτητα περάσματα· δεν μετατράπηκε το BN σε μονοπέραστο αλγόριθμο ή διαφορετικό variance estimator.

## Vector pragmas και scheduling

Στο conv1_2 το stock Pluto έβαλε τρία `#pragma vector always`: στο width loop του bias, στο batch loop του inverse-std πίνακα και στο width loop του normalization/output. Το inverse-std pragma δεν σημαίνει ότι έχουμε ήδη έτοιμο contiguous RVV kernel — περιλαμβάνει sqrtf και strided temporary-array accesses. Ο υπολογισμός inv_std παραμένει ανά `(n,k)`, όχι αυτόματα μία φορά ανά κανάλι.

Στα FC1 και conv2_2 **δεν έβαλε vector pragmas** σε αυτή την παραγωγή. Δεν προστέθηκαν χειροκίνητα. Τα reductions διατηρούν τις εξαρτήσεις τους. Στα convolution schedules υπάρχουν affine/skewed indices, μέρος των οποίων προέρχεται ήδη από την προηγούμενη fused είσοδο. Δεν δηλώνουμε συμβατότητα με τον υφιστάμενο permutation-only TileMind adapter ή με τους υπάρχοντες RVV unroll parsers.

## Τι διατηρείται

`O`: raw preactivation, `R`: ReLU output/BN input, `Xnorm`: αποθηκευμένη normalized είσοδος για backward, `Y`: τελικό BN output. Διατηρούνται επίσης mean, biased batch variance και running statistics. Η EMA χρησιμοποιεί momentum 0.1 και Bessel correction για το running variance· το normalization χρησιμοποιεί τη biased variance.

Οι ενδιάμεσοι πίνακες δεν αφαιρέθηκαν: δεν αλλάζουμε ακόμη το backward contract ή τη συνδεσμολογία του πλήρους δικτύου. Το BN έχει FP32 sum/squared-difference accumulators, χωρίς BN_ACC_DOUBLE branch. Το EPSILON διατηρεί το αρχικό literal `0.00001`, όπως στη χωριστή BN δοκιμή. Δεν έγινε inference/backward fusion ή αλλαγή των υφιστάμενων FPGA runs/kernels.

## Επαλήθευση

**6/6 native programs PASS στον coroni:** input και output κάθε case, τρία datasets. Ελέγχθηκαν bit προς bit όλα τα raw forward outputs, ReLU outputs, BN outputs, Xnorm, mean, variance και EMA running statistics.

Η reference ελέγχει πρώτα ανεξάρτητα το raw forward/ReLU και στη συνέχεια υπολογίζει FP32 training BN με την αρχική σειρά batch→spatial πάνω στο ελεγμένο R. Τα datasets περιλαμβάνουν αρνητικά partial sums πριν από θετικές προσθήκες, θετικά/αρνητικά/μηδενικά forward outputs, μη μηδενικά running statistics, και μηδενικές/μη μηδενικές BN variances. Η FP32 reference δεν χρησιμοποιεί τα υπολογισμένα bn_mean/bn_var του tested kernel.

Το extraction log πρέπει να αναφέρει **14 statements**· ελέγχθηκε και στις τρεις περιπτώσεις, ώστε να μη θεωρηθεί επιτυχία ένα exit 0 με χαμένους scalar υπολογισμούς. Διατηρήθηκαν τα source hashes της προηγούμενης fused εισόδου. Native flags: `-O2 -fno-fast-math -ffp-contract=off -fno-tree-vectorize -fno-unroll-loops`.

[Πλήρη native reports](../../../results/fusion/minivggnet_forward_relu_bn_20261115/CHECKS.json) · [Generator/Pluto command](generate.py) · [Checker](check.py) · [Case metadata](cases.json).

Τα input.c/out.c/pluto.log/command.json/AUDIT.json βρίσκονται δίπλα σε κάθε παραγόμενο C. Τα μεγάλα native binaries έμειναν στον coroni, στο `project/artifacts/fusion/minivggnet_forward_relu_bn_20261115`. Δεν έγινε Spike/FPGA run ή μέτρηση επιδόσεων· δεν παρουσιάζεται γενική απόδειξη bitwise ισοδυναμίας για οποιαδήποτε floating-point είσοδο ή NaN/Inf.
