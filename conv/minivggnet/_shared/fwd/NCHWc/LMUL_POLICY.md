# NCHWc: LMUL, χρήση registers και περικοπή παραλλαγών

Ενημέρωση 2026-10-16. Μετά την προσθήκη LMUL 1/2/4/8, ο χρήστης ζήτησε
να αφαιρεθούν οι παραλλαγές που αφήνουν registers ανεκμετάλλευτους σε σχέση
με άλλες διαθέσιμες παραλλαγές του ίδιου LMUL και τρόπου φόρτωσης βαρών.

## Κανόνας παραγωγής

- Το block B των καναλιών εξόδου παραμένει ο vector άξονας. Η σειρά βρόχων και τα διαθέσιμα χωρικά blocks δεν αλλάζουν.
- Κάθε RBP × RBQ block δίνει αντίστοιχους ανεξάρτητους vector αθροιστές. Το ld έχει ένα weight group, το db δύο.
- Αρχικά ελέγχεται `(αθροιστές + weight_groups) × LMUL <= 32`.
- Από όσα χωρούν, κρατούνται μόνο όσα μεγιστοποιούν τη χρήση registers για κάθε `(layer, B, LMUL, ld/db)`.
- Σε ισοβαθμία κρατούνται όλες οι χωρικές διατάξεις. Τα ld/db εξετάζονται χωριστά για να διατηρούνται και οι δύο τρόποι φόρτωσης βαρών.
- Τα απορριφθέντα generated C αρχεία αφαιρούνται και δεν περιλαμβάνονται στα tables, στα objects ή στα νέα binaries. Η επανεκτέλεση της γεννήτριας εφαρμόζει ξανά τον ίδιο κανόνα.
- [selection.csv](../../../../../results/conv/nchwc/kernels/selection.csv): όλα τα 476 fitting candidates, χρήση registers, μέγιστο διαθέσιμο, kept/pruned και αιτία.
- [report.tsv](../../../../../results/conv/nchwc/kernels/report.tsv): επιπλέον τα register-overflow και μη υποστηριζόμενα candidates.

**476 → 196 kernels: διαγράφηκαν 280 generated C implementations (58,82%).**
Κάθε ένα από τα 7 binaries περιέχει 28 kernels αντί για 68.

| LMUL | Αθροιστές ανά block | Registers ld | Registers db | Χωρικές διατάξεις | Kernels ανά binary |
|---:|---:|---:|---:|---:|---:|
| 1 | 16 | 17/32 | 18/32 | 5 | 10 |
| 2 | 8 | 18/32 | 20/32 | 4 | 8 |
| 4 | 4 | 20/32 | 24/32 | 3 | 6 |
| 8 | 2 | 24/32 | 32/32 | 2 | 4 |

## Όριο των υπαρχόντων blocks

Αυτό είναι το μέγιστο **ανάμεσα στα υπάρχοντα έγκυρα blocks**, όχι ισχυρισμός ότι όλα φτάνουν 28–32 registers.
Οι RBP/RBQ πρέπει σήμερα να διαιρούν ακριβώς P/Q=16 ή 32. Είναι επομένως δυνάμεις του 2, όπως και το γινόμενό τους.
Στο m1, τα 32 αθροίσματα δεν χωρούν μαζί με weights, οπότε το μέγιστο διαθέσιμο block έχει 16 αθροίσματα.
Για 28–32 registers στα μικρά LMUL χρειάζονται νέα blocks που δεν διαιρούν τις διαστάσεις και σωστός χειρισμός άκρων.
Αυτή η αλλαγή περιορίζεται στην περικοπή των υφιστάμενων υλοποιήσεων.

## Κανόνας εκτέλεσης ανά VLEN

Παραμένει ο προηγούμενος κανόνας: εκτελούμε m1 και κάθε μεγαλύτερο LMUL μόνο αν το αμέσως μικρότερο έχει `VLMAX < B`.
Μόλις καλυφθεί το B, τα επόμενα LMUL καταγράφονται ως `SKIP 0 0`, πριν από timing, poison και compare.
`VL_main = min(B, VLEN / SEW × LMUL)`. Το τυπωμένο utilization είναι VL/VLMAX, όχι μετρημένη χρησιμοποίηση FPU.
Το πρώτο LMUL που καλύπτει το B παραμένει ακόμη και με μερικό utilization.

| VLEN | B8: LMUL | B16: LMUL | B32: LMUL | B64: LMUL |
|---:|---|---|---|---|
| 256 | 1 | 1, 2 | 1, 2, 4 | 1, 2, 4, 8 |
| 512 | 1 | 1 | 1, 2 | 1, 2, 4 |
| 1024 | 1 | 1 | 1 | 1, 2 |
| 2048 | 1 | 1 | 1 | 1 |
| 4096 | 1 | 1 | 1 | 1 |
| 8192 | 1 | 1 | 1 | 1 |

B64 υπάρχει μόνο στο conv2_2.

| Bitstream | NCHWc που εκτελούνται | NCHWc SKIP | Με τα 200 flat + 200 NCHW, πριν από fixed-VL NCHW SKIP |
|---|---:|---:|---:|
| L2_V256 | 132 | 64 | 532 |
| L2_V1024 | 78 | 118 | 478 |
| L2_V4096 | 70 | 126 | 470 |
| L4_V512 | 100 | 96 | 500 |
| L4_V2048 | 70 | 126 | 470 |
| L4_V8192 | 70 | 126 | 470 |

Κάθε variant εκτελείται σε δύο datasets. Επιπλέον αναμένονται 3 fixed-VL NCHW SKIP στο V256 και 1 στο V512.
Οι παλιές εκτιμήσεις 414 variants και οι προσωρινές 476 NCHWc παραλλαγές έχουν αντικατασταθεί από τα παραπάνω πλήθη.

## Έλεγχοι

- Και οι 196 retained sources και οι table entries τους είναι byte-identical με το προηγούμενο ελεγμένο σύνολο.
- Και οι 196 είχαν PASS σε δύο datasets στο scalar host model VLEN256 της προηγούμενης έκδοσης. Διατηρούνται όλοι οι αρχικοί 14 m8 kernels.
- Νέος host έλεγχος conv2_2/B64/VLEN256: 28 PASS, 0 FAIL, 0 SKIP, δύο datasets.
- Νέος host έλεγχος conv1_2/B32/VLEN8192: 10 PASS, 0 FAIL, 18 SKIP, δύο datasets.
- Οι δύο νέες έξοδοι ελέγχθηκαν και με τον FPGA result parser ως host-derived fixtures, όχι ως FPGA μετρήσεις.
- Οι 7 νέες FPGA builds περιέχουν 30 objects η καθεμία: 28 kernels + main + table. Τα παλιά επιπλέον objects αφαιρέθηκαν από τα FPGA build directories.
- Έως δύο compilers με όριο 2 GB. Καμία double instruction σε κανένα διαθέσιμο binary.
- Οι 200 flat και 200 NCHW επιλογές και τα hashes των πηγών τους παραμένουν αμετάβλητα.
- Ο runtime κανόνας LMUL δεν άλλαξε· οι προηγούμενοι 28 C policy checks παραμένουν εφαρμόσιμοι.
- Οι host έλεγχοι καλύπτουν scalarized semantics και bookkeeping, όχι RVV hardware/coherence ή κύκλους.
- [Validation manifest](../../../../../results/conv/fpga/validation/nchwc_register_pruning_20261016/manifest.json), [build log](../../../../../results/conv/fpga/build_nchwc_register_pruning.log).

## Τρέχοντα binaries και SD

| Binary | Bytes | MD5 |
|---|---:|---|
| `nchwc_conv1_2_B16.fpga.bin` | 599,544 | `3eef697456fe696e206c78c8d7422545` |
| `nchwc_conv1_2_B32.fpga.bin` | 559,384 | `bb962358a4060c05d7b9b8867fbde248` |
| `nchwc_conv1_2_B8.fpga.bin` | 585,592 | `579111693d9c010db237f75a139d93f6` |
| `nchwc_conv2_2_B16.fpga.bin` | 511,704 | `45327d74c4636194f280696f86c4f39e` |
| `nchwc_conv2_2_B32.fpga.bin` | 518,680 | `f2815d376025a17f2e314a0a686e623f` |
| `nchwc_conv2_2_B64.fpga.bin` | 477,144 | `78b1ea03191da2400f1f10e2fc9020e2` |
| `nchwc_conv2_2_B8.fpga.bin` | 500,600 | `dac60425b83a6c41062b1a7ea4ecdf61` |

Η μεταφορά στην SD ολοκληρώθηκε στις 2026-10-16 με έλεγχο MD5 και των 12 production binaries.
Και τα επτά NCHWc binaries μετρήθηκαν πλέον σε όλα τα έξι bitstreams, σε δόσεις:
**42 πλήρη σύνολα, 0 αριθμητικά FAIL**, με τα αναμενόμενα SKIP της παραπάνω πολιτικής.
Οι αρχικές έξοδοι και τα νέα αποτελέσματα διατηρούνται στο `fpga/results/`.
Δείτε [τις τρέχουσες μετρήσεις](../../../../../results/conv/fpga/results/MEASUREMENTS_TO_DATE.md)
και [τα Top 5 και τις συγκρίσεις](../../../../../results/conv/fpga/results/TOP5_AND_COMPARISONS.md).
Compressed snapshot πριν την περικοπή: `fpga/static_audit/20261016_103139_nchwc_before_register_pruning/`, έξω από το ενεργό NCHWc tree.
Η προηγούμενη διόρθωση LMUL είχε ελεγχθεί στο `fpga/validation/nchwc_lmul_20261016/`. Τα παλιά προβλήματα ενιαίων flat runs παραμένουν ανεξήγητα.
