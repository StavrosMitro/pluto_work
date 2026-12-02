> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Διάγνωση split FAIL / timeout — 2026-11-12

## Νεότερη FPGA επιβεβαίωση της power-of-two έκδοσης

Η [τελική αναφορά](../../conv/flat_correction/split_p2_measurements/TOTAL.md)
καλύπτει 32 περιπτώσεις και 39 physical attempts, μαζί με 7 retries:

| Διορθωμένη έκδοση | PASS | Timeout | Αριθμητικό FAIL |
|---|---:|---:|---:|
| Full, 2 datasets | 10/16 | 6 | 0 |
| Store-only, 1 dataset | 12/16 | 4 | 0 |

Όλα τα forward πέρασαν και στα δύο modes. Όλα τα timeouts είναι dInput N=32.
Επαληθεύτηκαν τα binary hashes και τα hashes των τελικών captures από το
`split_p2_measurements/FINAL_STATUS.json`. Δεν έγινε νέο board run στην
ανάγνωση/διασταύρωση αυτών των αποτελεσμάτων.

Η αρχική αριθμητική αστοχία της NP2 διαδρομής δεν εμφανίστηκε στα ολοκληρωμένα
αποτελέσματα της νέας έκδοσης. Αυτό δεν πιστοποιεί όλα τα timed-out cases και
δεν αρκεί για να θεωρηθεί λυμένο ολόκληρο το πρόβλημα split στο FPGA.
Τα νέα timeouts δεν αποδίδονται αυτομάτως στην προηγούμενη NP2 αιτία: η
διορθωμένη έκδοση χρησιμοποιεί αποκλειστικά power-of-two offsets.

Το store-only αφαιρεί padding/MACs του convolution, αλλά εξακολουθεί να
εκτελεί BSS clearing, scalar δημιουργία/poison δεδομένων, synthetic vector
loads, split stores και πλήρη έλεγχο output. Τα τέσσερα timeouts δείχνουν ότι
το convolution δεν είναι αναγκαίο για το σύμπτωμα· δεν απομονώνουν τη βλάβη
στη slide/store εντολή. Επίσης full και store-only έχουν διαφορετικά buffers
και αριθμό datasets, άρα δεν αφαιρούμε τους χρόνους τους ως ίσα επιμέρους κόστη.

Στο **νέο run 21** (full dInput conv1_2, L4_V2048), το τελικό capture περιέχει
`RESULT data=0 total=57508800 outputs=1048576 bad=0` πριν από το timeout.
Αυτό αποδεικνύει πρόοδο μέχρι το τέλος του πρώτου dataset. Η θέση διακοπής
στο δεύτερο dataset ή μεταξύ των datasets παραμένει άγνωστη. Οι partial
γραμμές διατηρούνται ως diagnostic evidence, όχι ως τελική επίδοση του run.

**Επόμενος στοχευμένος έλεγχος:** ξεχωριστό diagnostic build με checkpoints
ανά dataset πριν/μετά BSS clearing, initialize/poison, padding, run_case και
validation, και αραιό μετρητή προόδου batch/strip αν η στάση απομονωθεί στο
run_case. Οι εκτυπώσεις του diagnostic build δεν χρησιμοποιούνται ως timing.
Πρώτα χρειάζεται ένα failing store-only και το αντίστοιχο passing control,
όχι επανάληψη όλου του sweep. Το όριο των 20 s αφορά όλο το executable·
χωρίς τα checkpoints δεν διακρίνουμε ακόμη budget exhaustion από stall.

Η παρακάτω διάγνωση αφορά τα **αρχικά**, πριν από το workaround, NP2 failures
και παραμένει τεκμηριωμένη ανεξάρτητα από τη νέα, ανοικτή εκκρεμότητα.

### Ελεγχόμενη μεταφορά scratch groups — αποτελέσματα FPGA

Τα PASS/timeout αντιπαραδείγματα με ίδια LMUL/scratch groups δεν στηρίζουν
μονοπαραγοντική διάγνωση βάσει register grouping. Το N=32 επίσης παραμένει
συσχέτιση: τα forward έχουν N=1 και διαφορετικό συνολικό workload/footprint.

Ετοιμάστηκε [ζεύγος binaries](../../conv/flat_correction/scratch_relocation/README.md)
για το failing store-only dInput conv2_2 / L4_V512, m4, VLMAX=64: το αρχικό
binary και ένα με v28–v31 → v20–v23, v24–v27 → v16–v19. Έγινε binary patch
μόνο των vector register fields 23 instructions της `compute`, όχι recompile
ή relink. Οι PCs, τα data addresses, τα VL και όλα τα υπόλοιπα bytes είναι
ίδια. Οι accumulators παραμένουν στα v0–v15 και τα νέα scratch groups ήταν
ελεύθερα. Τα hashes/layouts επαληθεύτηκαν.

Τα μεταγενέστερα [τέσσερα FPGA runs](../../conv/flat_correction/scratch_relocation/RESULTS.md)
έγιναν σε σειρά baseline → relocated → relocated → baseline, με fresh PL
και πλήρες DDR readback/hash check πριν από κάθε εκτέλεση:

| Εκδοχή | Αποτέλεσμα | Κύκλοι επιτυχούς run_case |
|---|---|---|
| Baseline, αρχικά scratch v24–v31 | 2/2 PASS | 3.038.022 και 3.035.430 |
| Relocated, scratch v16–v23 | 2/2 TIMEOUT ολόκληρου executable | — |

Δεν καταγράφηκε trap. Επαληθεύτηκαν ξανά τα hashes των δύο binaries, ότι το
byte diff περιορίζεται στα 23 επιτρεπόμενα vector-register fields και τα
τέσσερα raw-capture hashes. Αυτή η διασταύρωση δεν περιέλαβε νέο board run.

Το αποτέλεσμα στηρίζει εξάρτηση της συμπεριφοράς από το register placement
στη συγκεκριμένη ακολουθία, συμπεριλαμβανομένης πιθανής επίδρασης σε hazards,
VRF προσπελάσεις ή timing. Δεν διαχωρίζει ακόμη αυτές τις υποθέσεις και
δεν τεκμηριώνει ότι κάποιο group ή VRF bank είναι γενικά ελαττωματικό.
Η relocation δεν είναι διόρθωση: η relocated εκδοχή είναι αυτή που δεν
ολοκληρώνεται στο νέο πείραμα. Το παλιό baseline timeout δεν αναπαράχθηκε,
άρα παραμένει ανοιχτή επιπλέον εξάρτηση από κατάσταση/διαδοχή ή άλλη συνθήκη.
Τέσσερις δοκιμές δεν αποδεικνύουν ντετερμινισμό ή την αιτία όλων των παλιών runs.

**Διευκρίνιση για το παλιό run 08:** το programming log επιβεβαιώνει fresh PL
και τότε, μετά το timeout του run 07. Επομένως το fresh PL δεν αποτελεί
εξήγηση της αλλαγής baseline TIMEOUT → PASS. Το SHA256 του baseline είναι
ακριβώς ίδιο και στις δύο φάσεις. Βρέθηκε ωστόσο συγκεκριμένη διαφορά των
runners: το νεότερο `scratch_relocation/run_pair.py` προσθέτει πλήρες εξωτερικό
DDR readback/MD5 μετά το load και πριν από το start, ενώ ο παλιός
`run_split_p2_board.py` δεν έχει αυτό το πρόσθετο βήμα. Αυτό καταγράφει διαφορά
πρωτοκόλλου, όχι απόδειξη ότι το παλιό image ήταν λάθος ή ότι το readback
θεράπευσε το timeout. Τυχόν εσωτερική επαλήθευση του loader είναι διαφορετικό
βήμα. Δεν αποδίδουμε αυθαίρετα την αιτία σε cache, φόρτωση ή συγκεκριμένο bank.

Δεν εκτελέστηκε ακόμη Verilator test αυτού του ζεύγους. Χρειάζονται αρχικά
checkpoints ή PC/progress trace για τη φάση της μη ολοκλήρωσης. Αν προστεθεί
instrumentation, πρέπει πρώτα να παραχθεί **ένα** κοινό diagnostic binary και
μετά να γίνει η ίδια register-field relocation επάνω του· δύο ανεξάρτητες
μεταγλωττίσεις θα άλλαζαν και άλλους παράγοντες. Η αντιστοίχιση των δύο ELF
στο RTL απαιτεί σωστό runtime/memory map και διαμόρφωση lanes/VLEN· ένα
αποτέλεσμα σε διαφορετικό μοντέλο έχει περιορισμένη ισχύ για το FPGA ζεύγος.

**Βρέθηκε πρόβλημα στη διαδρομή μη power-of-two offsets (NP2) της slide unit
του Ara.** Η αρχική split υλοποίηση χρησιμοποιεί τέτοια offsets. Υπάρχει πλέον
απομονωμένη αναπαραγωγή αριθμητικού λάθους και πραγματικής απώλειας προόδου
στο ήδη χτισμένο RTL μοντέλο, και χωριστή υποψήφια software διόρθωση.
**Δεν εκτελέστηκε νέο FPGA run, δεν άλλαξε RTL ή bitstream.**

**Spike: δεν αναπαρήγαγε το σφάλμα. Verilator/Ara RTL: το αναπαρήγαγε.**
Ο Spike ελέγχει την αρχιτεκτονική σημασιολογία RVV, όχι τη συγκεκριμένη SLDU
υλοποίηση. Το αρχικό split πέρασε 16 kernel/VLEN profiles (32 datasets), ενώ
η ίδια μέθοδος απέτυχε στο FPGA. Η νέα υλοποίηση πέρασε επίσης 16 profiles
στον Spike· αυτό δεν αντικαθιστά τον εκκρεμή νέο FPGA έλεγχο.

**Προαγωγή της διόρθωσης:** η power-of-two υλοποίηση είναι πλέον το κανονικό
`cases/.../split.c`, παράγεται από το `prepare.py`, και τα κανονικά build paths
και run plan δείχνουν στα διορθωμένα binaries. Η προηγούμενη αποτυχημένη
υλοποίηση και τα binaries βρίσκονται στο `archive/20261112_np2_failure/`.
Τα αρχεία `candidate_p2/` διατηρούνται ως ιστορικά τεκμήρια των checks,
όχι ως επιπλέον ενεργό σύνολο kernels. Η προαγωγή έγινε με έλεγχο ισότητας
bytes των sources και binaries, χωρίς να επαναχαρακτηριστούν παλιά FPGA
αποτελέσματα ως αποτελέσματα της διόρθωσης.

## Πώς ανακαλύφθηκε το πρόβλημα — σειρά διάγνωσης

1. **Ταυτοποίηση του πειράματος.** Διάβασα αναφορά, status, CSV, raw console
   και disassembly. Διασταύρωσα τα hashes των πραγματικών binaries/logs.
   Η επιτυχία του separate με τους ίδιους νικητές περιόρισε την έρευνα στη
   νέα διαδρομή εξόδου του split, χωρίς να αποδεικνύει από μόνη της την αιτία.
2. **Έλεγχος lowering και ISA bounds.** Έλεγξα τους δείκτες FLAT/dense,
   την επαναφορά VL και την αποφυγή επικάλυψης accumulator/scratch.
   Τα χρησιμοποιούμενα indices του `vslidedown` ήταν εντός του αρχικού strip
   και του VLMAX. Έτσι δεν αρκούσε ως εξήγηση το γνωστό past-VLMAX issue #533.
3. **Μικρός ανεξάρτητος reproducer.** Αφαίρεσα convolution, FP πράξεις,
   bias, unrolls και masks. Φόρτωσα integer bit patterns από RAM και έλεγξα
   scalar τα αποτελέσματα ενός slide/store. Το προβληματικό offset 34
   προκύπτει φυσικά από το FLAT πλάτους 32 με δύο επιπλέον στήλες.
4. **Πρώτο απομονωμένο failure.** Με e32,m4 και VLMAX=256, το offset 0
   πέρασε αλλά το 34, μήκους 32, έδωσε 32 λανθασμένα στοιχεία, αρχίζοντας
   από 1036 αντί 1034. Το mismatch υπάρχει χωρίς τον convolution generator.
5. **Απόρριψη της υπόθεσης «φταίει μόνο το μικρό VL».** Έκανα το slide με
   πλήρες VL και μείωσα το VL μόνο πριν από το store. Το ίδιο test απέτυχε.
6. **Απομόνωση NP2.** Τα offsets 2 και 32 χωριστά πέρασαν. Η αντικατάσταση
   του 34 από 2+32 πέρασε, με επαρκές intermediate VL. Το 18 ως 2+16 επίσης
   πέρασε. Έτσι προέκυψε συγκεκριμένη κατεύθυνση software workaround.
7. **Ανάγνωση της RTL FSM.** Η NP2 διαδρομή τροφοδοτεί μια γεννήτρια με
   truncated stride. Ένα μεγάλο NP2 offset μπορεί να γίνει μηδέν εκεί,
   ενώ η FSM έχει ήδη επιλέξει NP2 RUN και περιμένει popcount=1 για commit.
   Πρόκειται για εσωτερικό popcount του stride generator, όχι για `vcpop.m`.
8. **Σύνδεση με τα timeouts.** Σάρωσα τα offsets των 16 αρχικών split
   schedules. Η συνθήκη βρέθηκε ακριβώς στα πέντε timeout runs. Έπειτα
   αναπαρήγαγα ανεξάρτητα το ίδιο είδος συνθήκης με offset 96 στο τετρακάναλο
   μοντέλο. Ο read-only observer βρήκε state NP2 RUN, popcount=0 και στάσιμα
   issue/commit counters σε δύο χρονικά σημεία. Το 96 ως 32+64 πέρασε.
9. **Γενίκευση και επαλήθευση της διόρθωσης.** Ο νέος lowering διασπά κάθε
   offset σε powers of two, με δύο προσωρινά groups και σωστά intermediate
   VL. Έλεγξα τη θέση/τα bounds κάθε στοιχείου σε όλα τα επιλεγμένα schedules,
   έκανα compile/link και πέρασα full-output Spike checks. Δεν εκτέλεσα
   κάποιον νέο κώδικα στην πλακέτα.

Συνολικά τα τελικά RTL τεκμήρια καλύπτουν **9 διαφορετικές συνθήκες** στον
παρακάτω πίνακα. Το offset-96 stall επαναλήφθηκε επιπλέον με observer.
Οι πρώτες αποτυχημένες προσπάθειες CLI/startup δεν μετρούν ως RTL tests
με ετυμηγορία για τη hardware λειτουργία. Ο Spike δεν μοντελοποιεί lanes,
LLC ή τη συγκεκριμένη μικροαρχιτεκτονική των FPGA bitstreams.

## Τι επαληθεύτηκε στα αρχεία των FPGA runs

- Ελέγχθηκαν και τα 32 binary SHA256 έναντι του `ordered_plan.json`, και τα
  32 raw-console hashes του `failure_report_evidence.json`.
- Επιβεβαιώθηκαν 16 separate PASS, 11 split αριθμητικά FAIL και 5 split timeouts.
  Υπάρχουν 54 dataset αποτελέσματα: 32 PASS, 22 FAIL. Τα υπόλοιπα runs δεν
  παρήγαγαν ολοκληρωμένο dataset αποτέλεσμα. Δεν υπάρχει καταγεγραμμένο trap.
- Η νέα διαδρομή στο ακριβές failing disassembly είναι `vsetvli` με μικρό VL,
  `vslidedown.vx` με μεταβλητό offset και store προς το dense output.
- Οι accumulators δεν επικαλύπτονται με το scratch group και τα υπολογιζόμενα
  χρησιμοποιούμενα source indices παραμένουν εντός του αρχικού ενεργού strip.
  Δεν εντοπίστηκε μαθηματικό λάθος στην αντιστοίχιση FLAT → dense.

Η αρχική [αναφορά board](../../conv/flat_correction/board_runs/FAILURES_AND_TIMEOUTS.md) παραμένει
αμετάβλητη. Τα αρχικά sources, binaries και logs επίσης διατηρήθηκαν.

## Αναπαραγωγή στο RTL, χωρίς convolution

Χρησιμοποιήθηκαν τα υπάρχοντα compiled RTL archives του
`/home/smitropoulos/ara_alnet/hardware/build/verilator`, με C++ driver που
περιορίζει τους host threads σε 8 ανά simulator. Δεν ανακατασκευάστηκε RTL.
Τρέχουν έως 3 simulators μαζί, δηλαδή έως 24 simulator threads.
Το runtime διαβάζει VLMAX=256 σε e32,m4: NrLanes=4, VLEN=2048 για το μοντέλο.

Το [probe](../../conv/flat_correction/diagnostics/20261112_split/slide_probe.c) φορτώνει `source[i]=1000+i` από RAM, χωρίς VID,
μάσκες ή πράξεις FP/convolution. Μετά εκτελεί slide/store και ελέγχει scalar
όλα τα αποτελέσματα. Τα source indices των mode0 probes είναι εντός VLMAX.

| Πράξη, e32,m4 | RTL αποτέλεσμα |
|---|---|
| Offset 0, μήκος 32 | PASS control |
| Offset 2, μήκος 30 | PASS |
| Offset 32, μήκος 32 | PASS |
| Offset 34, μήκος 32 | FAIL: 32/32 λάθος, πρώτο 1036 αντί 1034 |
| Offset 34, slide με πλήρες VL και μετά μικρό store | Ίδιο FAIL |
| Offset 34 ως δύο slides 2 + 32, με σωστά intermediate VL | PASS |
| Offset 18 ως δύο slides 2 + 16 | PASS |
| Offset 96, μήκος 16 | Στάση στη NP2 FSM, cycle limit 40.000 |
| Offset 96 ως δύο slides 32 + 64 | PASS |

Τεκμήρια: [αριθμητικά probes](../../conv/flat_correction/diagnostics/20261112_split/results.json), [stall/control](../../conv/flat_correction/diagnostics/20261112_split/results_hang.json),
[πρώτο αριθμητικό FAIL](../../conv/flat_correction/diagnostics/20261112_split/m4_o34_l32_mode0/rtl.log),
[passing 2+32](../../conv/flat_correction/diagnostics/20261112_split/m4_o34_l32_mode2/rtl.log),
[passing 32+64](../../conv/flat_correction/diagnostics/20261112_split/m4_o96_l16_mode2/rtl.log).
Το offset-0 control καταγράφηκε στην πρώτη επιτυχή σειρά probes· δεν αποτελεί
επιπλέον case στο τελικό `results.json` των έξι διαφοροποιητικών probes.

Ένας πρόσθετος C++ observer διαβάζει μόνο εσωτερικά counters, χωρίς να γράφει
σε RTL signals. Στο offset-96 reproducer παρατηρούνται:

```text
SLDU t=20000 state=6 issue=64 commit=64 popc=0 spare=0
SLDU t=30000 state=6 issue=64 commit=64 popc=0 spare=0
```

Το state 6 είναι `SLIDE_NP2_RUN`. Δεν υπάρχει πρόοδος των counters.
Ο simulator τερματίζει με το cycle limit, όχι με επιτυχία του probe.
Το `process_rc=0` αυτής της περίπτωσης **δεν είναι PASS**.
[Observer log](../../conv/flat_correction/diagnostics/20261112_split/m4_o96_l16_mode0/rtl.log) · [Observer result](../../conv/flat_correction/diagnostics/20261112_split/results_observe.json).

## Γιατί συνδέεται με τα πέντε timeouts

Η SLDU δηλώνει `stride_t` με πλάτος `idx_width(8*NrLanes)` και περνά στον
power-of-two stride generator το truncated element offset. Ο dispatcher
επιλέγει τη NP2 διαδρομή βάσει του πλήρους offset. Εάν το πλήρες offset έχει
πολλά bits αλλά το truncated offset είναι μηδέν, η FSM μπαίνει στη NP2 RUN
με popcount μηδέν. Η μετάβαση προς commit ελέγχει popcount ίσο με **1**·
δεν καλύπτει τη μηδενική περίπτωση. Αυτό επιβεβαιώθηκε από τον observer.

Στο μοντέλο των 4 lanes το offset 96 έχει δύο bits αλλά `96 mod 32 = 0`.
Για 2 lanes, αντίστοιχες περιπτώσεις είναι τα offsets 48 και 144, διότι
`48 mod 16 = 144 mod 16 = 0`.

Ανακατασκευάστηκε το split schedule για όλες τις 16 αρχικές περιπτώσεις,
με VL=min(AVL,VLMAX), όπως στον εξετασμένο Ara dispatcher. Η συνθήκη προβλέπει
**ακριβώς** το παρακάτω σύνολο, χωρίς άλλο run:

| Αρχικό run | Bitstream | Pass/layer | Strip origin | Offset | Μήκος store |
|---:|---|---|---:|---:|---:|
| 10 | L2_V1024 | forward conv1_2 | 768 | 48 | 32 |
| 14 | L2_V1024 | dInput conv1_2 | 768 | 48 | 32 |
| 26 | L2_V4096 | forward conv1_2 | 768 | 48 | 32 |
| 28 | L2_V4096 | forward conv2_2 | 0 | 144 | 16 |
| 30 | L2_V4096 | dInput conv1_2 | 768 | 48 | 32 |

[Machine-readable analysis](../../conv/flat_correction/diagnostics/20261112_split/board_analysis.json) · [αναπαραγώγιμος έλεγχος](../../conv/flat_correction/diagnostics/20261112_split/analyze_board.py).
Η ακριβής συμφωνία του συνόλου είναι ισχυρό τεκμήριο σύνδεσης. Δεν είναι PC
trace της πλακέτας: στα runs με κενή κονσόλα δεν αποδείχθηκε το σημείο στάσης.
Το simulation SoC/FP support και η memory integration διαφέρουν από το FPGA.
Δεν ισχυριζόμαστε ότι εξηγήθηκαν χωρικά όλα τα 22 FAIL datasets.

## Τι διορθώθηκε στον δικό μας κώδικα

Ο [κανονικός generator](../../conv/flat_correction/prepare.py) παράγει πλέον τη διορθωμένη
υλοποίηση στα `split.c`. Η αρχική πειραματική παραγωγή ως `split_p2.c`
διατηρείται ως [ιστορικό τεκμήριο](../../conv/flat_correction/candidate_p2/README.md).
Οι αποτυχημένες εκδόσεις έχουν αρχειοθετηθεί πριν από την αντικατάσταση.

Κάθε offset διασπάται σε δυνάμεις του δύο. Για παράδειγμα 34 → 2+32,
48 → 16+32, 144 → 16+128. Το offset 0 γίνεται απευθείας store από τον
accumulator, χωρίς slide. Κάθε slide έχει offset με ακριβώς ένα bit,
ώστε να παρακάμπτεται ολόκληρη η προβληματική NP2 διαδρομή.

Τα intermediate VL είναι `τελικό μήκος + άθροισμα υπολειπόμενων shifts`.
Έτσι το επόμενο slide βρίσκει όλα τα στοιχεία που χρειάζεται, ακόμη και όταν
το τελικό store είναι μικρό. Η απλή διάσπαση με το τελικό μικρό VL σε κάθε
βήμα θα ήταν λανθασμένη. Εναλλάσσονται δύο νεκρά operand groups· οι αρχικοί
accumulators διατηρούνται και το συνολικό budget παραμένει 32 registers.
Δεν αλλάζουν unrolls, cache tiling, batch, bias ή MAC order.

Ανεξάρτητο position/bounds oracle πέρασε για 478 χρήσιμα segments και 1.120
shifts των επιλεγμένων schedules. Και οι 10 candidates έκαναν compile/link
για Spike/FPGA, και οι 16 επιλεγμένοι kernel/VLEN συνδυασμοί πέρασαν πλήρη
Spike έλεγχο δύο datasets. **Δεν έχουν ακόμη FPGA PASS.** Δεν έγινε patch σε
Pluto, TileMind ή Ara RTL.

## Επόμενη επιβεβαίωση

1. Πρώτα correctness pilots των candidates που αντιστοιχούν στα αρχικά runs
   **04** (αριθμητικό FAIL, L4_V512 forward conv2_2) και **10** (timeout,
   L2_V1024 forward conv1_2), με πλήρη dense-output check.
2. Αν δεν ολοκληρωθεί pilot, χρειάζονται checkpoints πριν/μετά initialize,
   padding και compute. Αν αποτύχει αριθμητικά, χρειάζονται πρώτοι λάθος
   dense indices και actual/expected bits· αυτά λείπουν από τα αρχικά logs.
3. Αν περάσουν, επιβεβαίωση των υπόλοιπων candidates και μετά σύγκριση
   συνολικού κόστους με τα separate. Τα επιπλέον slides/VL changes έχουν
   κόστος· δεν υπάρχει ακόμη τεκμήριο ότι ο διορθωμένος split είναι ταχύτερος.

Τα γνωστά mask/VID defects της προηγούμενης διάγνωσης αποφεύγονται και από
τον αρχικό split. Εδώ εντοπίστηκε διαφορετική διαδρομή, στη SLDU.
Το upstream [SLDU documentation](https://github.com/pulp-platform/ara/blob/main/docs/source/modules/sldu/sldu.md)
περιγράφει τη διάσπαση NP2 offsets σε εσωτερικά micro-operations. Το επίσης
γνωστό [issue #533](https://github.com/pulp-platform/ara/issues/533) αφορά
ανάγνωση πέρα από VLMAX· δεν αρκεί για την παρούσα in-bounds αναπαραγωγή.

## Όρια και αρχικές αποτυχημένες δοκιμές του runner

Τα πρώτα diagnostic attempts είχαν CLI/startup/host-timeout προβλήματα και
δεν χρησιμοποιήθηκαν ως hardware findings. Ο debugger εντόπισε μεγάλο
κόστος στην αρχικοποίηση της RAM του testbench πριν καν αρχίσει η simulation.
Ο C++ driver περιορίστηκε σε 8 host threads και δόθηκε επαρκές startup budget.
Τα τελικά findings απαιτούν BEGIN, self-check ή observer και καθαρό cycle
limit/Core Test αποτέλεσμα. Η απλή απουσία stdout ή rc=0 δεν αρκεί.
