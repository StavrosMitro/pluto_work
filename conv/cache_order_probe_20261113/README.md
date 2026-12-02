> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Ίδιος kernel τέσσερις φορές στο ίδιο binary

Ένα έτοιμο binary για **L4_V2048**, conv1_1 FLAT forward, batch32, FP32. Η ίδια συνάρτηση καλείται τέσσερις φορές διαδοχικά. Πριν από κάθε κλήση εφαρμόζεται ακριβώς η προετοιμασία της κανονικής suite. Το αρχικό build ετοιμάστηκε χωρίς FPGA εκτέλεση. Στη συνέχεια ο χειριστής εκτέλεσε το forward probe: **4/4 PASS**, spread0,154%, χωρίς σαφή επιτάχυνση των επόμενων κλήσεων. [Πλήρες board log](board_run/result.txt).

## Αρχεία για έλεγχο και εκτέλεση

- [Έτοιμο raw FPGA binary](build/fpga/study.bin)
- [ELF για διευθύνσεις/debugging](build/fpga/study.elf)
- [Συμπιεσμένο binary](build/fpga/study.bin.gz)
- [Manifest με SHA256/MD5, bitstream και διευθύνσεις](build/fpga/manifest.json)
- [Ο κοινός driver](driver.c)
- [Ο kernel, χωρίς αλλαγές αριθμητικής ή unroll](kernel.c)
- [Οι τέσσερις κλήσεις προς την ίδια συνάρτηση](build/fpga/table.c)
- [Το dispatch μετά τη μεταγλώττιση](build/fpga/run_case.disasm.txt)
- [Επιλογή kernel και προέλευση](selection.json)
- [Offline αποτελέσματα](READY.json): [host](build/host/result.log), [Spike](build/spike/result.log)

Ο kernel είναι ο `v2048_m1_un1_uk4_ur3_us3_uvt7_sp`, ID888 στην κανονική suite. Tiles32,8,3· LMUL1· output-channel unroll4· strip unroll7. Υπάρχει προηγούμενο καταγεγραμμένο PASS για τον ίδιο πηγαίο kernel στο [παλιό πείραμα τετράδας](../flat_correction/four_v2048/RESULTS.md). Αυτό δεν αποτελεί PASS του καινούργιου binary.

## Τι γίνεται σε κάθε θέση

| Θέση | `kernel=` στο log | Dataset | Κώδικας | Buffers |
|---:|---:|---:|---|---|
| 1 | 0 | 0 | Ίδια συνάρτηση | Ίδιες διευθύνσεις |
| 2 | 1 | 0 | Ίδια συνάρτηση | Ίδιες διευθύνσεις |
| 3 | 2 | 0 | Ίδια συνάρτηση | Ίδιες διευθύνσεις |
| 4 | 3 | 0 | Ίδια συνάρτηση | Ίδιες διευθύνσεις |

Η ακολουθία του υπάρχοντος driver διατηρήθηκε byte προς byte:

```c
initialize(0);                // input, forward weights και bias
poison(I); poison(D); poison(B);
begin = cycles();
prepare();                   // zero padded input και αντιγραφή dense input
run_case();                  // ίδιο ακριβώς kernel body και διεύθυνση κώδικα
dense_output();              // vectorized FLAT compaction
elapsed = cycles() - begin;
validate_all_dense_outputs();
```

Το παραπάνω είναι περιγραφή της ακολουθίας· οι πραγματικές συναρτήσεις/ορίσματα βρίσκονται στο `driver.c`. Η αρχικοποίηση και το poison είναι εκτός total. Padding, convolution και compaction είναι μέσα. Δεν προστέθηκαν flush, reset, warm-up κλήσεις, αλλαγές dataset, επιπλέον timers ή ενδιάμεσα progress writes. Το validation και τα logs μεταξύ των κλήσεων παραμένουν όπως στην κανονική suite, ώστε να εξετάσουμε την πραγματική ακολουθία της.

Υπάρχει ένα μόνο linked kernel body και ένα kernel object. Οι τέσσερις θέσεις καλούν το ίδιο symbol, αποφεύγοντας διαφορετική τοποθέτηση τεσσάρων αντιγράφων κώδικα. Το manifest καταγράφει το symbol και τη διεύθυνσή του. Οι τέσσερις ίδιες εγγραφές είναι σκόπιμες μόνο σε αυτό το διαγνωστικό test· το test δεν προστέθηκε στην κανονική ουρά μετρήσεων.

## Ανάγνωση των μετρήσεων

Το binary είναι έτοιμο να φορτωθεί/τρέξει από τον χειριστή με το υπάρχον μονοπάτι του L4_V2048. Κρατάμε ολόκληρο το log. Αναμένονται τέσσερα `RESULT`, με `kernel=0..3`, `outputs=1048576`, `bad=0`, και τελικό `CHECK PASS`. Το wall-clock όριο αφορά όλο το executable, μαζί με initialization και validation.

Για ανάλυση ενός ήδη καταγεγραμμένου FPGA log, από το root του repo:

```bash
python3 conv/cache_order_probe_20261113/analyze.py /path/to/board_result.log
```

Για περισσότερες εκτελέσεις του ίδιου binary, ένα πλήρες log ανά εκτέλεση:

```bash
python3 conv/cache_order_probe_20261113/analyze.py /path/to/run1.log /path/to/run2.log /path/to/run3.log --json /tmp/cache_order_summary.json
```

Το script εμφανίζει τους τέσσερις χρόνους, ποσοστιαία μεταβολή κάθε θέσης ως προς την πρώτη, spread `(max−min)/min`, και μεταβολή του μέσου των θέσεων2–4 ως προς την πρώτη. Με πολλά logs δίνει και median ανά θέση. Απορρίπτει incomplete/FAIL logs και δεν παράγει πλασματικό χρόνο για timeout. Απαιτεί αντιστοίχιση των logs σε αυτό το binary μέσω των hashes που κρατά ο χειριστής.

Μία τετράδα είναι αρχική ένδειξη. Επαναλήψεις με σταθερή πολιτική PL/reset/load επιτρέπουν να διακρίνουμε επαναλαμβανόμενη επίδραση θέσης από διακύμανση. Δεν υπάρχει προεπιλεγμένο ποσοστό που να χαρακτηρίζεται αυτόματα «ασήμαντο».

Η διαφορά θέσεων αφορά τη συνολική ακολουθία του συγκεκριμένου layer/bitstream. Μπορεί να περιλαμβάνει επίδραση data cache, instruction cache και άλλης hardware κατάστασης. Από αυτό το test μόνο δεν αποδίδουμε αιτία αποκλειστικά στην LLC και δεν γενικεύουμε σε όλα τα layers/layouts.

## Τι ελέγχθηκε εκτός FPGA

- Host:4/4 PASS, έλεγχος και των1048576 dense outputs ανά κλήση.
- Spike V2048:4/4 PASS, έλεγχος όλων των outputs. Το Spike έχει διαφορετικό executable/ABI/runtime από το FPGA και δεν χρησιμοποιείται για συμπέρασμα cache timing του Ara.
- FPGA: compilation/linking, μία kernel definition, hashes binary/driver/source/reference και αντιστοίχιση με τα υπάρχοντα prepared inputs.
- Ο analyzer ελέγχθηκε με συνθετικά logs για τους υπολογισμούς και την απόρριψη ελλιπών/λανθασμένων αποτελεσμάτων. Τα συνθετικά logs δεν αποθηκεύτηκαν ως μετρήσεις.

Το [build.py](build.py) εκτελεί μόνο offline build/checks, με τρία παράλληλα jobs στον coroni. Εντολή αναπαραγωγής από το server project `/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project`:

```bash
/home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/venv/bin/python \
  conv/cache_order_probe_20261113/build.py \
  --ara-root /home/smitropoulos/ara_alnet \
  --spike-runtime /home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/runtime
```

Τα ίδια artifacts βρίσκονται στον coroni κάτω από `project/conv/cache_order_probe_20261113`. Η κανονική suite και τα upstream εργαλεία παραμένουν ανέπαφα.

## Πρόσθετα probes με το ίδιο πρωτόκολλο

- [conv1_1 FLAT dInput — νέο binary](dinput/README.md)
- [conv1_1 FLAT dWeights — νέο binary](dweights/README.md)

Και τα δύο είναι για L4_V2048, N32, τέσσερις ίδιες κλήσεις και offline host/Spike checks. Ο κοινός builder δέχεται `--probe-dir`, ενώ ο analyzer αναγνωρίζει τα τρία passes και ελέγχει το αντίστοιχο πλήθος outputs. Δεν έγινε rebuild του ήδη μετρημένου forward binary. Οι αρχικές εκδόσεις των build/analyze scripts, στις οποίες αναφέρεται το αρχικό OFFLINE_AUDIT.json, διατηρούνται στο `provenance/forward_original_build.py` και `provenance/forward_original_analyze.py`.
