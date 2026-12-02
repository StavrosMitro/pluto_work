# Flat και NCHW για conv2_2 — μεταφορά100 συνταγών ανά dataflow

C=K=64, P=Q=16, kernel3×3, stride1, pad1, FP32. Επιλογή100 από conv1_2,
με ισόρροπη μεταφορά κατάταξης των έξι bitstreams (μέσος δύο datasets).
Δεν πρόκειται για επιλογή βάσει μετρήσεων του conv2_2.

- Flat:83 Pluto +17 script. NCHW:45 Pluto +55 script.
- `selection.json` ανά family: αρχική συνταγή και στοιχεία επιλογής.
- `prepare.py`: φρέσκο preprocessing/Pluto στο νέο shape, χωρίς αλλαγή ορίων παλιών generated kernels.
- `simplify_scalar.py`: ακριβής απλοποίηση μη προσπελάσιμων Pluto branches όταν ο αρχικός κώδικας ξεπερνά το όριο μνήμης.
- `nchw/exact_sum.py`: πλήρης έλεγχος των64×3×3 reduction terms πριν αρχικοποιηθούν sums από bias.
  Partial regions κρατούν το partial O. Αποτρέπει bias reset σε δεύτερο channel tile.
- `check.py`: όλα100+100 PASS σε δύο datasets, host VLEN128/8192. Strict FP, scalarized RVV model, όχι FPGA timing.
- `host_validation.json`: τα hashes των manifests που ελέγχθηκαν.
- `build.log`: FPGA binaries, χωρίς D, stack0x5FF00000. Production output στο `fpga/bin/`.

Τα FPGA timings και η πραγματική κάλυψη αποθηκεύονται στο `fpga/results/`.
Τα raw scalar Pluto outputs και τα πραγματικά command/metadata διατηρούνται στα `pluto/`.

Από τη νέα οδηγία χρήστη στις16/10, τα επόμενα FPGA benchmarks εκτελούν μόνο dataset0.
`DATASETS=1`, `cycles_data1=-1` σημαίνει δεν μετρήθηκε (παύλα στις αναφορές).
Τα ολοκληρωμένα V2048 των δύο datasets διατηρούνται με τα αρχικά τους MD5,
μέσω `fpga/results/accepted_binary_versions.json` και αρχειοθετημένων ELF/binaries.
Ο πρόσθετος host έλεγχος ενός dataset πέρασε100+100 στο VLEN8192
(`check_one_dataset.log`, `host_validation_one_dataset.json`).
