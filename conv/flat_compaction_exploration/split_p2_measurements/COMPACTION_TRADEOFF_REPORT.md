# Separate έναντι corrected split: επίδοση και κόστος μνήμης

## Συμπέρασμα

Το separate ανταλλάσσει μεγαλύτερη χωρητικότητα output buffers με απλούστερη και συχνά ταχύτερη παραγωγή dense output. Στα διαθέσιμα ολοκληρωμένα full-layer runs κερδίζει στις 7/10 περιπτώσεις: 7/8 Forward, αλλά 0/2 dInput. Στο Forward το κέρδος συνολικού χρόνου είναι συνήθως περίπου 1–2%, με εξαιρέσεις. Δεν τεκμηριώνεται καθολικό κέρδος του separate ή στατιστική σημαντικότητα των μικρών διαφορών.

Η πρόσθετη χωρητικότητα αφορά **output buffers**, όχι όλη τη μνήμη του layer. Το split δεσμεύει μόνο dense output, ενώ το separate δεσμεύει dense output μαζί με τον FLAT stream. Δεν σημαίνει διπλάσια DRAM κίνηση ή διπλάσιο συνολικό memory footprint.

## Ελεγχόμενες περιπτώσεις και αξιοπιστία

FP32, conv1_2/conv2_2, Forward N=1 και dInput N=32. Bitstreams L4_V512, L2_V1024, L4_V2048 και L2_V4096. Οι δύο μέθοδοι χρησιμοποιούν ίδιους επιλεγμένους unroll/LMUL συνδυασμούς. Η split εδώ είναι η διορθωμένη power-of-two υλοποίηση, όχι η αρχειοθετημένη NP2 εκδοχή.

Για τη νέα split ολοκληρώθηκαν 32 μοναδικές περιπτώσεις και 7 επαναλήψεις ελλιπών captures: 22 PASS, 10 timeouts, κανένα αριθμητικό FAIL ή καταγεγραμμένο trap. Τα timeouts αφορούν μόνο dInput. Δεν εισάγονται ως κύκλοι και δεν προσμετρώνται ως κέρδη επίδοσης του separate. Στα παρακάτω περιλαμβάνονται μόνο ολοκληρωμένα PASS runs.

## Πλήρες layer

Χρονόμετρο: padding + compute + παραγωγή dense output, με fences μόνο στα όρια. Mean των δύο datasets ανά περίπτωση· πρόκειται για διαφορετικά datasets, όχι repeated-run στατιστική. Initialization/poison/reference validation εκτός timing.

Ορίζουμε Δ = 100 × (Tsplit − Tseparate) / Tseparate. Θετικό Δ σημαίνει μεγαλύτερο χρόνο του split, συνεπώς νίκη του separate. Το Δ εκφράζει μεταβολή ως προς το separate, όχι ποσοστό εξοικονόμησης ως προς το split.

| Bitstream | Pass / layer | Separate κύκλοι | Split κύκλοι | Δ | Νικητής |
|---|---|---:|---:|---:|---|
| L4_V512 | fwd / conv1_2 | 1,894,642.0 | 1,869,339.0 | -1.34% | split |
| L4_V512 | fwd / conv2_2 | 2,158,165.5 | 2,175,170.0 | +0.79% | separate |
| L2_V1024 | fwd / conv1_2 | 2,938,158.5 | 2,986,122.0 | +1.63% | separate |
| L2_V1024 | fwd / conv2_2 | 3,122,685.5 | 3,139,242.0 | +0.53% | separate |
| L2_V1024 | dinput / conv2_2 | 109,504,108.0 | 109,034,326.5 | -0.43% | split |
| L4_V2048 | fwd / conv1_2 | 1,537,566.5 | 1,562,352.5 | +1.61% | separate |
| L4_V2048 | fwd / conv2_2 | 1,691,588.0 | 1,730,939.5 | +2.33% | separate |
| L2_V4096 | fwd / conv1_2 | 2,782,690.5 | 2,841,523.0 | +2.11% | separate |
| L2_V4096 | fwd / conv2_2 | 2,943,776.5 | 3,102,192.0 | +5.38% | separate |
| L2_V4096 | dinput / conv2_2 | 101,384,139.5 | 100,904,237.0 | -0.47% | split |

Στο Forward το separate κερδίζει κατά Δ=0,53–5,38% σε 7 περιπτώσεις, κυρίως κοντά στο 1–2%. Στο L4_V512/conv1_2 κερδίζει το split κατά 1,34% ως προς τον χρόνο του separate. Στα δύο επιτυχημένα dInput full runs (conv2_2, L2_V1024 και L2_V4096), το split είναι κατά 0,43% και 0,47% μικρότερο αντίστοιχα. Αυτές οι υποποσοστιαίες διαφορές χρειάζονται επαναλήψεις για ασφαλές συμπέρασμα.

## Απομονωμένη παραγωγή dense output χωρίς convolution

Separate: πραγματικό vectorized compact_output μετά από τον πραγματικό producer, με δύο datasets και μέσο όρο. Split store-only: ένα synthetic dataset, φόρτωση γνωστών μη μηδενικών τιμών στους accumulators, και ίδια split slides/stores, loop bounds και unrolls, χωρίς convolution MACs ή padding στο timing.

Και οι δύο διαδρομές περιλαμβάνουν vector loads και dense stores. Η split μετρά επίσης τη συνθετική επαναφόρτωση των accumulators, strip control και slides. Η κατάσταση cache, ο producer και ο αριθμός datasets διαφέρουν. Είναι χρήσιμο diagnostic της διαδρομής dense output, **όχι ισοδύναμη απομόνωση του πρόσθετου κόστους των δύο επιλογών μέσα στο convolution**. Η ισχυρότερη πρακτική σύγκριση είναι τα full-layer timings παραπάνω.

| Bitstream | Pass / layer | Separate κύκλοι | Split store-only κύκλοι | Split / separate | Νικητής |
|---|---|---:|---:|---:|---|
| L4_V512 | fwd / conv1_2 | 49,225.5 | 86,873.0 | 1.765× | separate |
| L4_V512 | fwd / conv2_2 | 40,138.5 | 74,869.0 | 1.865× | separate |
| L4_V512 | dinput / conv1_2 | 4,456,304.5 | 4,358,189.0 | 0.978× | split |
| L2_V1024 | fwd / conv1_2 | 63,460.0 | 157,070.0 | 2.475× | separate |
| L2_V1024 | fwd / conv2_2 | 47,323.5 | 91,408.0 | 1.932× | separate |
| L2_V1024 | dinput / conv2_2 | 4,473,925.5 | 5,315,862.0 | 1.188× | separate |
| L4_V2048 | fwd / conv1_2 | 49,247.5 | 106,380.0 | 2.160× | separate |
| L4_V2048 | fwd / conv2_2 | 40,134.5 | 92,951.0 | 2.316× | separate |
| L4_V2048 | dinput / conv1_2 | 4,452,830.5 | 6,276,772.0 | 1.410× | separate |
| L2_V4096 | fwd / conv1_2 | 63,768.5 | 161,162.0 | 2.527× | separate |
| L2_V4096 | fwd / conv2_2 | 47,325.0 | 225,299.0 | 4.761× | separate |
| L2_V4096 | dinput / conv2_2 | 4,476,167.0 | 5,331,869.0 | 1.191× | separate |

Το separate κερδίζει στις 11/12 διαθέσιμες απομονωμένες συγκρίσεις. Στο Forward το split store-only κοστίζει 1,76–4,76× περισσότερους κύκλους. Η εξαίρεση είναι dInput conv1_2 / L4_V512, όπου το split store-only είναι περίπου 2,2% ταχύτερο. Αυτά τα ratios δεν μεταφέρονται ως ισόποσα speedups του πλήρους convolution.

## Χωρητικότητα output buffers

Για πλάτος Q, dense output D = N × channels × H × Q × 4 bytes. Το FLAT buffer B έχει μέγεθος D × (Q+2)/Q.

- Split: D.
- Separate: D+B = D × (2+2/Q).
- conv1_2, Q=32: **2,0625×** το dense output.
- conv2_2, Q=16: **2,125×** το dense output.

| Pass / layer | Split | Separate | Πρόσθετη μνήμη separate |
|---|---:|---:|---:|
| Forward conv1_2, N=1 | 128 KiB | 264 KiB | 136 KiB |
| Forward conv2_2, N=1 | 64 KiB | 136 KiB | 72 KiB |
| dInput conv1_2, N=32 | 4 MiB | 8,25 MiB | 4,25 MiB |
| dInput conv2_2, N=32 | 2 MiB | 4,25 MiB | 2,25 MiB |

Οι δύο buffers συνυπάρχουν στη σημερινή υλοποίηση. Δεν εξετάστηκαν buffer aliasing, in-place compaction, lifetime reuse ή συγχώνευση με επόμενο layer. Η δεσμευμένη χωρητικότητα δεν ισούται με μέτρηση cache residency ή DRAM bytes.

## Ερμηνεία για την παρουσίαση

«Στο συγκεκριμένο Flat convolution, το separate vectorized compaction χρειάζεται FLAT και dense output buffers, δηλαδή περίπου 2,06–2,13× τη χωρητικότητα του dense output. Στις περισσότερες επιτυχημένες Forward μετρήσεις αυτή η επιλογή δίνει μικρό πλεονέκτημα συνολικού χρόνου, συνήθως τάξης 1–2%, έναντι των split stores. Πρόκειται για tradeoff χωρητικότητας και επιπλοκής της διαδρομής stores· όχι για καθολικό speedup. Στο dInput τα λίγα ολοκληρωμένα full-layer ζεύγη δεν δείχνουν αντίστοιχο κέρδος, ενώ τα timeouts δεν επιτρέπουν εξαντλητική σύγκριση.»

Το separate κάνει μεγάλα, απλά unit-stride copies ανά χρήσιμη γραμμή. Το split αποφεύγει τον FLAT output buffer και τη δεύτερη φάση compaction, αλλά προσθέτει segmentation, slides, VL changes και περισσότερα μικρά stores. Αυτή είναι εύλογη εξήγηση του tradeoff, όχι αποδεδειγμένη ανάλυση bottleneck: δεν μετρήθηκαν εδώ hardware counters, DRAM traffic ή utilization μονάδων.

## Πηγές και αναπαραγωγιμότητα

- [Αριθμητικός πίνακας σύγκρισης](COMPACTION_COMPARISON.csv).
- [Τελικό status corrected split](FINAL_STATUS.json).
- [Αρχικά νέα split captures](board_runs/status.json) και [επανεκτελέσεις](retry_incomplete/status.json).
- [Separate full-layer captures](../board_runs/status.json).
- [Compaction-only separate μετρήσεις](../compaction_only/board_runs/summary.csv).
- [Output buffer υπολογισμοί](../OUTPUT_MEMORY.md).

Δεν εκτελέστηκαν νέα FPGA runs για αυτήν την αναφορά.
