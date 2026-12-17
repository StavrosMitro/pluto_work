# Ολοκλήρωση μετρήσεων FPGA — 16/10/2026

- Conv2_2:100 Flat + 100 NCHW σε καθένα από 6 bitstreams: **1.200 PASS, 0 FAIL, 0 νέα timeout**.
- V2048 ολοκληρώθηκε πριν τη νέα οδηγία και διατηρεί τις 2 πραγματικές μετρήσεις του.
  Τα υπόλοιπα 5 bitstreams εκτελέστηκαν με **ένα dataset (data0)**:1.000 αποτελέσματα.
  `datasets=1`, `cycles_data1=-1` σημαίνει δεν μετρήθηκε, με παύλα στις αναφορές.
- NCHWc bias-copy reruns ολοκληρώθηκαν:333 PASS και 437 VL-policy SKIP.
  Όλα τα db καλύφθηκαν. Διατηρήθηκαν οι ήδη μετρημένες ld· 406 υπόλοιπες ld παραλείφθηκαν κατόπιν επιλογής χρήστη.
- Η αντιστοιχισμένη baseline σύγκριση db/ld έδωσε 249/260 νίκες db, διάμεσο 14,77% λιγότερους κύκλους.
  Η αποφυγή επαναλαμβανόμενων bias loads έδωσε μικρότερο διάμεσο κέρδος 0,150% σε 333 ίδια PASS kernels.
- Συνολική τρέχουσα κάλυψη: **3.897 PASS, 0 FAIL, 441 SKIP, 32 παλιά timeout, 406 σκόπιμες παραλείψεις**.
  Αθροίζουν 4.776 περιπτώσεις. Έλεγχος 66 συνόλων: 35 πλήρη, 29 πλήρη με επιλογή db, 2 μερικά με όλα τα timeout μεμονωμένα τεκμηριωμένα.
  Κανένα pending, κανένα audit error. Τα 32 timeout παραμένουν από το conv1_2 Flat, όχι από τις νέες μετρήσεις.
- Και οι 13 επιλεγμένες Flat m8 loads του conv2_2 πέρασαν τόσο στο L2_V4096 όσο και στο L4_V8192.
- Scheduler NCHWc χωρίς χειροκίνητο spatial blocking: 2.394 kernels, 16 απομονωμένα binaries,
  προεπιλογή FPGA 1 dataset, host validation 2 datasets × 2 VLEN. Παραμένουν στον host ως προετοιμασία.
- Core σε reset, sync και **SD unmounted**, επιβεβαιωμένα στο τελικό log.

[Όλες οι μετρήσεις](MEASUREMENTS_TO_DATE.md) · [Τελευταίες γραμμές CSV](latest_kernel_measurements.csv) ·
[Top5 και συγκρίσεις](TOP5_AND_COMPARISONS.md) · [Bias πριν/μετά](BIAS_COPY_COMPARISON.md) ·
[Σχήμα PNG](BEST_CYCLES_BY_BITSTREAM.png) · [Σχήμα PDF](BEST_CYCLES_BY_BITSTREAM.pdf) ·
[Κάλυψη](dose_coverage.csv) · [Audit](dose_audit.json).
