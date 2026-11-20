# FLAT correction: forward και dInput conv1_2/conv2_2

**Νεότερα αποτελέσματα FPGA:** separate 16/16 PASS, split 11 αριθμητικά FAIL
και 5 timeouts. [Board report](board_runs/FAILURES_AND_TIMEOUTS.md).
Η [νέα διάγνωση](diagnostics/20261112_split/REPORT.md) αναπαράγει πρόβλημα
NP2 slides στο RTL και προβλέπει ακριβώς το σύνολο των πέντε timeouts.
Υπάρχουν χωριστοί [power-of-two candidates](candidate_p2/README.md), με 16
Spike PASS και νέα FPGA builds· η επιβεβαίωσή τους στην πλακέτα εκκρεμεί.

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

## Αρχική παραγωγή και checks πριν από τα board runs (2026-11-12)

- Και οι 20 εκδοχές έκαναν compile/link για Spike και για FPGA στον coroni,
  με έως 30 παράλληλες εργασίες.
- Πέρασαν και οι 32 επιλεγμένοι συνδυασμοί kernel/μέθοδος/VLEN στον Spike,
  δύο datasets ανά περίπτωση και σύγκριση ολόκληρου του dense output.
  [Spike report](build/spike/report.json).
- Τα 20 FPGA binaries και τα disassemblies είναι στο `build/fpga/`.
  [FPGA build report](build/fpga/report.json). Πέρασε ο στατικός έλεγχος για
  τις επίμαχες εντολές, whole-vector spills και ανεπιθύμητες D εντολές.
- Στην αρχική παραγωγή δεν έγινε board run. Ακολούθησαν τα board runs της
  νεότερης αναφοράς παραπάνω. Οι χρόνοι των split FAIL δεν είναι έγκυρες επιδόσεις.

## Οι δύο μέθοδοι

Σε κάθε φάκελο case:

- `original.c`: ακριβές αντίγραφο του επιλεγμένου αρχικού source, με SHA256.
- `separate.c`: ίδιος υπολογισμός και ίδια unrolls, με πλήρη FLAT stores.
  Το `run_case()` καλεί `compute(); compact_output();`. Το compaction βρίσκεται
  στο κοινό [driver.c](driver.c): μία διαμόρφωση e32,m8 και load/store των
  32 ή 16 χρήσιμων στοιχείων ανά γραμμή. Δεν χρειάζεται μάσκα ή vcompress.
- `split.c`: ίδιος υπολογισμός, με αντικατάσταση μόνο των τελικών stores.
  Χωρίζει το strip στις τομές χρήσιμων στηλών/δύο περιττών στηλών, αποσπά το
  χρήσιμο τμήμα με `vslidedown.vx` και το γράφει απευθείας στο dense `D`.
  Χρησιμοποιεί νεκρό operand register group ως scratch, χωρίς αλλαγή των
  accumulators/unrolls ή υπέρβαση των 32 registers. Οι χρήσιμες γραμμές που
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
το `run_board.py` και καταγράφονται στο `board_runs/`. Στη νέα διάγνωση και
παραγωγή candidates δεν εκτελέστηκε κανένα board script. Για τις πραγματικές μετρήσεις πρέπει να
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
