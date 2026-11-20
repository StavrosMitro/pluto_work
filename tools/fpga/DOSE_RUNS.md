# FPGA μετρήσεις σε δόσεις

Ο χρήστης επέλεξε στις 2026-10-16 δόσεις αντί για ενιαία μεγάλα runs, μετά
την επιτυχημένη κάλυψη των 468 flat kernels στο V512 σε ξεχωριστές ομάδες.
Η αιτία του αρχικού ενιαίου κολλήματος παραμένει άγνωστη.

## Ολοκλήρωση στις 2026-10-16

Ελέγχθηκαν όλες οι ζητούμενες παραλλαγές και στα έξι bitstreams:
**2884 PASS, 0 αριθμητικά FAIL, 660 SKIP, 32 μεμονωμένα timeout**.
Τα 32 είναι flat m8/loads: 16 στο L2/V4096 και 16 στο L4/V8192.
Κάθε μία δοκιμάστηκε χωριστά με όριο 20 s. Τα 52 σύνολα είναι πλήρη,
τα δύο παραπάνω flat σύνολα έχουν 184 PASS και 16 timeout το καθένα,
με `all_attempted=true`. Καμία παραλλαγή δεν έμεινε εκκρεμής.
Η αιτία των timeout δεν έχει αποδειχθεί. Δεν αλλάξαμε kernels για να τα κρύψουμε.
Η SD έγινε sync/unmount και ο πυρήνας παρέμεινε σε reset.

[Όλες οι μετρήσεις](../../results/conv/fpga/results/MEASUREMENTS_TO_DATE.md),
[Top 5 και συγκρίσεις](../../results/conv/fpga/results/TOP5_AND_COMPARISONS.md),
[timeout με αποδεικτικά](../../results/conv/fpga/results/kernel_timeouts.csv),
[έλεγχος κάλυψης](../../results/conv/fpga/results/dose_audit.json).

## Επανάληψη της διαδικασίας

```sh
python3 fpga/run_doses.py --plan
python3 fpga/run_doses.py --timeout 60
```

- 6 bitstreams, 9 binaries στο καθένα: 200 flat, 200 NCHW και 7 NCHWc
  binaries με 28 παραλλαγές το καθένα, πριν από τα SKIP ανά VLEN.
- Flat/NCHW: τέσσερις δόσεις των 50. NCHWc: μία δόση των 28.
- 90 δόσεις συνολικά, με παράλειψη όσων πλήρων συνόλων έχουν ήδη συλλεγεί
  επιτυχώς με το ίδιο MD5 binary. Το V2048 περιλαμβάνεται για τα νέα binaries.
- Κανονικό όριο εκτέλεσης εφαρμογής 60 s ανά δόση. Timeout δόσεις
  διασπώνται σε μικρότερες, με μικρότερα όρια. Μεμονωμένο kernel που παραμένει
  σε timeout καταγράφεται ως missing, όχι ως μέτρηση κύκλων ή kernel FAIL.
- Μετά την απομόνωση ενός single-kernel timeout, η αντίστοιχη κλάση
  LMUL/load-slide δοκιμάζεται μία-μία. Οι άλλες παραλλαγές ομαδοποιούνται
  χωριστά. Όλες παραμένουν στο πλάνο· αλλάζει η σειρά και όχι ο κώδικας.
- Ο runner επαναχρησιμοποιεί πλήρεις, disjoint, MD5-verified δόσεις προηγούμενων
  συνεδριών με το ίδιο binary και bitstream tag. Οι επιβεβαιωμένες αποτυχίες
  χρονικού ορίου διατηρούνται ως μη μετρημένες, χωρίς τεχνητούς κύκλους.
- Η SD πρέπει να είναι mounted στο board. Το τέλος του runner κρατά τον
  πυρήνα σε reset και εκτελεί sync/unmount. Το --keep-mounted προορίζεται
  για διαδοχικές φάσεις της ίδιας συνεδρίας.
- Τα παλιά run_batch.py/run_board.sh all εκτελούν ολόκληρα binaries· δεν
  είναι ο επιλεγμένος τρόπος για τη σημερινή συλλογή.

## Τι αλλάζει ανά δόση

Κάθε δόση προγραμματίζει ξανά το PL, ελέγχει το MD5 και φορτώνει το ίδιο
production binary. Με reset=1 επιλέγει τα αντίστοιχα entries στην αρχή των
DDR call tables και ενημερώνει τα counts. Οι εγγραφές αντιγράφονται αυτούσιες:
οι pointers προς kernels και δεδομένα παραμένουν οι αρχικοί. Όλες οι αλλαγές
διαβάζονται πίσω μέσω PSU JTAG και συγκρίνονται byte προς byte πριν το run.

Οι εντολές kernels, το linker layout και οι δύο datasets παραμένουν ίδια.
Δεν προστίθενται tracing, per-kernel flushes ή instrumentation στο timed
section. Η αλλαγή των ορίων δόσεων μπορεί να αλλάξει την κατάσταση cache
μεταξύ kernels· οι συγκρίσεις μέσα στο ίδιο πρωτόκολλο δόσεων είναι η
τρέχουσα βάση. Παλαιότερα ενιαία runs παραμένουν τεκμηριωμένα στο ιστορικό.

## Αποτελέσματα και προέλευση

- `fpga/logs/doses/<session>.json`: ζωντανή κατάσταση, επιτυχίες, timeouts,
  missing kernels και συνολικά ολοκληρωμένα σύνολα.
- `fpga/results/doses/<session>/<dose>/`: αρχική έξοδος, metadata, ακριβή
  patches/readbacks και logs programming/JTAG/board.
- `fpga/results/<tag>_<binary>.txt/.json`: πλήρες σύνολο μόνο όταν η ένωση
  επιτυχημένων δόσεων καλύπτει όλα τα αρχικά ονόματα ακριβώς μία φορά και
  με τη σωστή σειρά. Οι κύκλοι αντιγράφονται αυτούσιοι από τις αρχικές εξόδους.
- Το `MEASUREMENT_MODE=doses` και το `dose_count` αποσαφηνίζουν ότι η
  συλλογή έγινε σε δόσεις. Το άθροισμα των app runtimes δεν είναι ο χρόνος
  ενός αδιάκοπου ενιαίου run.
- Ο exporter χρησιμοποιεί `dose` για αρχικές δόσεις και `dose_aggregate`
  για τα πλήρη συλλεγμένα σύνολα. Οι parser fixtures μένουν στα logs, έξω
  από το results tree, και δεν εξάγονται ως μετρήσεις.
- Αν υπάρχουν single-kernel timeouts, `results/partial/<tag>_<binary>.json`
  αποθηκεύει τι μετρήθηκε, τι δεν ολοκληρώθηκε και αν δοκιμάστηκαν όλες οι
  ζητούμενες παραλλαγές. Οι έγκυρες αρχικές μετρήσεις προβάλλονται στο latest
  CSV ως `dose_partial`, με dedup ανά kernel και ταυτότητα του τρέχοντος binary.
  Δεν εκπέμπεται ψεύτικο πλήρες canonical αποτέλεσμα.
- `kernel_timeouts.csv` περιέχει τις μεμονωμένες παραλλαγές που δεν τερμάτισαν,
  το πραγματικό όριο και το source path. Δεν αναμειγνύονται με numeric FAIL
  ούτε με SKIP λόγω της πολιτικής VL. Το `dose_coverage.csv` ξεχωρίζει
  complete/partial/pending σύνολα.

```sh
python3 fpga/export_all_measurements.py
python3 fpga/compare_measurements.py
python3 make_results.py
```

## Μεταφορά νέων binaries χωρίς αφαίρεση SD

Το deploy_uart_jtag.py κρατά τον πυρήνα σε reset και ελέγχει τον πραγματικό
Linux RAM map πριν χρησιμοποιήσει την περιοχή 0x4e000000..0x4f000000.
Τα αρχεία μεταφέρονται με PSU JTAG στην αποκλειστική DDR και ένας μικρός
read-only AArch64 mmap helper τα αντιγράφει στη SD. Όλα τα incoming MD5
ελέγχονται πριν αντικατασταθούν τα παλιά αρχεία. Οι προηγούμενες εκδόσεις
αρχειοθετούνται στη SD και το νέο md5sums.txt εγκαθίσταται τελευταίο.

Ο helper δεν γράφει /dev/mem και δέχεται μόνο bounded reads στην περιοχή
του CVA6. Χτίζεται στον host:

```sh
aarch64-linux-gnu-gcc -Os -nostdlib -static -fno-stack-protector -fno-builtin \
  -fno-pie -no-pie -Wl,--build-id=none,-z,max-page-size=4096,-s \
  -o fpga/memread fpga/memread.c
```

Το παλιό BusyBox δεν έχει base64. Το GNU screen ερμηνεύει backslash escapes
και απορρίπτει μεγάλες stuff εντολές· ο bootstrap χρησιμοποιεί προστατευμένα
octal escapes και εντολές έως 500 χαρακτήρες. Το deployment της σημερινής
έκδοσης ολοκληρώθηκε και τα 12 MD5 συμφωνούν:
`fpga/logs/deploy/20261016_105622/manifest.json`.
