> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# FLAT correction: forward και dInput conv1_2/conv2_2

**Νεότερος έλεγχος της διορθωμένης P2 έκδοσης:** full 10/16 PASS και 6
timeouts, store-only 12/16 PASS και 4 timeouts, χωρίς αριθμητικό FAIL ή
καταγεγραμμένο trap. Όλα τα forward πέρασαν· όλα τα timeouts είναι dInput
N=32. [Τελική αναφορά](split_p2_measurements/TOTAL.md). Εκκρεμεί απομόνωση
της φάσης των timeouts με checkpoints, όχι νέα υπόθεση για την αιτία τους.

**Νεότερα αποτελέσματα FPGA:** separate 16/16 PASS, split 11 αριθμητικά FAIL
και 5 timeouts. [Board report](board_runs/FAILURES_AND_TIMEOUTS.md).
Η [αναλυτική διάγνωση](../../docs/conv/FLAT_SPLIT_NP2_BUG.md) εξηγεί τη σειρά
ανακάλυψης και τα tests: ο Spike δεν αναπαρήγαγε το σφάλμα, ο Verilator το
αναπαρήγαγε. Η συνθήκη NP2 stall προβλέπει ακριβώς τα πέντε timeouts.
Η **power-of-two υλοποίηση είναι πλέον το κανονικό `split.c`**, με 16 Spike
PASS και διορθωμένα binaries στα κανονικά build paths. Η επιβεβαίωση στο FPGA
εκκρεμεί. Η [παλιά έκδοση](archive/20261112_np2_failure/ARCHIVE.md) και τα
[candidate τεκμήρια](candidate_p2/README.md) είναι ιστορικά αρχεία.

[Κώδικες ανά unroll](INDEX.md) · [Επιλογές και τεκμήρια](selection.json) · [32 προγραμματισμένες μετρήσεις](run_plan.json)

[Σύγκριση μνήμης output: separate / split](OUTPUT_MEMORY.md).

Η επιλογή είναι ο νικητής ανά pass, layer και bitstream από τους τελευταίους
πίνακες `results/conv/fpga/results/plots/best_kernel_by_architecture.csv` (forward)
και `results/conv/fpga/dinput_n32_exhaustive/plots/winners.csv` (dInput).
Κρατάμε L4_V512, L2_V1024, L4_V2048, L2_V4096. V256/V8192 εξαιρούνται.
Το ιστορικό dInput με διαφορετικό harness δεν αποτελεί επιπλέον suite εδώ.

Υπάρχουν 16 επιλογές kernel/bitstream, 10 διαφορετικοί νικητές και 20 αρχεία
μεθόδων: ένας κώδικας ανά νικητή/μέθοδο, με επαναχρησιμοποίηση του ίδιου binary
στα bitstreams που τον επέλεξαν. **Forward N=1, dInput N=32**, όπως στις
αντίστοιχες μετρήσεις· όλα FP32. Δεν αλλάζουμε batch για να συγκρίνουμε passes.
Δεν περιλαμβάνονται dWeights ή τα νέα TileMind conv1_1/conv2_1.

## Κανονική παραγωγή μετά τη διόρθωση (2026-11-12)

- Και οι 20 εκδοχές έκαναν compile/link για Spike και για FPGA στον coroni,
  με έως 30 παράλληλες εργασίες.
- Πέρασαν και οι 32 επιλεγμένοι συνδυασμοί kernel/μέθοδος/VLEN στον Spike,
  δύο datasets ανά περίπτωση και σύγκριση ολόκληρου του dense output.
  [Spike report](build/spike/report.json).
- Τα 20 FPGA binaries και τα disassemblies είναι στο `build/fpga/`.
  [FPGA build report](build/fpga/report.json). Πέρασε ο στατικός έλεγχος για
  τις επίμαχες εντολές, whole-vector spills και ανεπιθύμητες D εντολές.
- Τα αρχικά board runs αφορούν το αρχειοθετημένο split. Οι χρόνοι των FAIL
  δεν είναι έγκυρες επιδόσεις. Δεν έγινε board run της power-of-two διόρθωσης.

## Οι δύο μέθοδοι

Σε κάθε φάκελο case:

- `original.c`: ακριβές αντίγραφο του επιλεγμένου αρχικού source, με SHA256.
- `separate.c`: ίδιος υπολογισμός και ίδια unrolls, με πλήρη FLAT stores.
  Το `run_case()` καλεί `compute(); compact_output();`. Το compaction βρίσκεται
  στο κοινό [driver.c](driver.c): μία διαμόρφωση e32,m8 και load/store των
  32 ή 16 χρήσιμων στοιχείων ανά γραμμή. Δεν χρειάζεται μάσκα ή vcompress.
- `split.c`: ίδιος υπολογισμός, με αντικατάσταση μόνο των τελικών stores.
  Χωρίζει το strip στις τομές χρήσιμων στηλών/δύο περιττών στηλών, αποσπά το
  χρήσιμο τμήμα με ακολουθία `vslidedown.vx` **μόνο κατά δυνάμεις του δύο**
  και το γράφει απευθείας στο dense `D`. Το offset 0 γράφεται χωρίς slide.
  Δύο νεκρά operand groups εναλλάσσονται ως scratch, με intermediate VL που
  διατηρεί όλα τα στοιχεία για τα επόμενα shifts. Δεν αλλάζουν οι accumulators,
  τα unrolls ή το όριο των 32 registers. Οι χρήσιμες γραμμές που
  τέμνουν strips γράφονται σε περισσότερα κομμάτια. Το αρχικό VL επανέρχεται
  μετά την ομάδα stores, ώστε να παραμένουν σωστά τα επόμενα strips και βήματα.
- `common.h`: διαστάσεις και κοινό συμβόλαιο buffer.
- `metadata.json`: προέλευση, hashes και bitstreams του συγκεκριμένου νικητή.

Τα αρχικά forward asm δεν δήλωναν όλα τα clobbers. Και στις δύο νέες μεθόδους
δηλώνονται οι εγγραφές vector registers και οι επιδράσεις στη μνήμη. Το κοινό
header, τα ονόματα συναρτήσεων/buffers και οι δηλώσεις προσαρμόζονται για το
νέο harness. Τα αρχικά sources διατηρούνται αμετάβλητα και δεν αλλάζουμε τη
σειρά των MACs. Οι επιλεγμένοι kernels ολοκληρώνουν το reduction πριν από τα
output stores και δεν ξαναφορτώνουν partial sums από το output· το prepare
απορρίπτει source που περιέχει τέτοια φορτώματα. Δεν πρόκειται για γενικό
lowering arbitrary partial-sum kernels.

## Timing και έλεγχος

Κάθε binary περιέχει **μία μέθοδο και έναν νικητή**. Μετράμε ένα ενιαίο
διάστημα `fence; cycle → padding → compute → dense output → fence; cycle`.
Στη separate το τελευταίο βήμα είναι το compaction, στη split είναι ενσωματωμένο
στα stores του compute. Δεν υπάρχουν ενδιάμεσες αναγνώσεις cycle.
Initialization, poison των buffers, printf και αριθμητικός έλεγχος είναι έξω
από το timing. Η προετοιμασία/αναστροφή των βαρών είναι επίσης εκτός timing,
όπως η προετοιμασία των βαρών στα παλιά kernels.

Και οι δύο μέθοδοι χρησιμοποιούν τα ίδια δύο deterministic integer-valued
FP32 datasets, πλήρεις διαστάσεις και ανεξάρτητο dense reference.
Το reference υπολογίζεται με native C, χωρίς FLAT indexing· στο dInput τα βάρη
έχουν transpose/flip και η πυκνή πράξη ισοδυναμεί με το adjoint gather.
Το expected buffer ενσωματώνεται στο binary και ελέγχονται **όλα** τα outputs
με ακριβή ισότητα (τα συγκεκριμένα ακέραια αθροίσματα αναπαρίστανται ακριβώς).
Δεν χρησιμοποιούνται οι παλιοί χρόνοι ως μετρήσεις του νέου harness.

Η τελική σύγκριση απαιτεί μετρήσεις στην πλακέτα. Οι κύκλοι του Spike είναι
μόνο διαγνωστικό του harness και δεν αποτελούν εκτίμηση επιτάχυνσης στον Ara.
Το `build.py --check` εκτελεί μόνο Spike. Τα board runs έγιναν χωριστά με
το `run_board.py` και διατηρούνται στο `board_runs/`. Η επόμενη εκτέλεση του
runner θα γράψει στο **`board_runs_p2/`**, με διαφορετικά remote ονόματα και
έλεγχο hashes, ώστε να μην επαναχρησιμοποιήσει παλιά cached αποτελέσματα.
Στη διάγνωση/προαγωγή δεν εκτελέστηκε κανένα board script. Για τις πραγματικές μετρήσεις πρέπει να
οριστούν ίδιες επαναλήψεις και ίδια κατάσταση cache στις δύο μεθόδους.

## Αναπαραγωγή

Από το workspace, `python3 conv/flat_correction/prepare.py` ξαναδημιουργεί τις
επιλογές/κώδικες από τα αρχικά sources και tables. Το `prepare.py` χρειάζεται
Python 3.8+. Το αυτοτελές `build.py` και οι παραγόμενοι κώδικες μεταφέρονται
στον coroni χωρίς ολόκληρο το repo.

```bash
# Στον coroni, έως 30 παράλληλες εργασίες. Καμία χρήση board.
python3 build.py --target spike --ara-root /home/smitropoulos/ara_alnet \
  --runtime-dir /home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/runtime \
  --jobs 30 --check

# Μόνο build για FPGA, με τα ήδη διαθέσιμα Cheshire runtime objects.
python3 build.py --target fpga --ara-root /home/stavros/ara --jobs 30
```

Στον coroni τα υπάρχοντα FPGA runtime objects και το υπάρχον Clang resource
directory αντιγράφηκαν μόνο στον φάκελο του πειράματος `support/`. Για αυτήν
τη μεταφορά, το FPGA build παίρνει επιπλέον `--runtime-dir support/fpga_runtime`
και `--resource-dir support/resource-dir`. Δεν έγιναν patches στον Ara ή στα
εργαλεία. Το `link.fpga.ld` είναι αντίγραφο του υπάρχοντος Cheshire script.
Τα builds/αναφορές αποθηκεύονται στα `build/spike/` και `build/fpga/`.

## Περιορισμοί από τη διάγνωση Ara

Η επιλογή των αλγορίθμων λαμβάνει υπόψη τη διάγνωση που παρέθεσε ο χρήστης:
αποφεύγουμε `vid`, `vcompress`, `vcpop`, `vfirst`, `vlm` και χρήση μασκών.
Το disassembly ελέγχεται για τις παραπάνω εντολές και whole-vector spills.
Το FPGA disassembly ελέγχεται επιπλέον για ανεπιθύμητες D εντολές.
Τα FPGA/RTL logs της διάγνωσης δεν επαληθεύτηκαν ανεξάρτητα εδώ, ούτε το Spike
πιστοποιεί την ορθότητα του πραγματικού hardware. Η συμπεριφορά των νέων
κωδίκων στο FPGA πρέπει να ελεγχθεί πριν χρησιμοποιηθούν οι χρόνοι τους.

## Νέες μετρήσεις full / store-only split

[Πρωτόκολλο και σημειώσεις](split_p2_measurements/README.md) · [Run plan](split_p2_measurements/run_plan.json) · [Live κατάσταση](split_p2_measurements/board_runs/status.json).

32 FPGA runs: 16 full (2 datasets) και 16 χωρίς convolution (1 synthetic dataset). Τα αποτελέσματα διατηρούνται χωριστά από τα παλιά NP2 failures.

[Απομονωμένο κόστος separate compaction και ποσοστά](compaction_only/board_runs/RESULTS.md).
