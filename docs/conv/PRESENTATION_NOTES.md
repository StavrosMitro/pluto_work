> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Σημειώσεις παρουσίασης — FPGA convolution

Βάση: μετρήσεις της 16/10/2026, FP32, έξι bitstreams, δύο datasets ανά
επιτυχή παραλλαγή. Οι παρακάτω παρατηρήσεις για flat αφορούν το conv1_2
και την παγωμένη επιλογή των 200 kernels.

## Layout: η περίπτωση NCHWc με B=C=K είναι NHWC

Σημείωση συζήτησης 26/10/2026: στις εξεταζόμενες περιπτώσεις όπου κερδίζει
το πλήρες channel block, δεν συγκρίνουμε διαφορετικό layout από το NHWC.
Στα δικά μας layers ισχύει `C=K`: conv1_2 έχει C=K=32 και conv2_2 C=K=64.
Με `B=C=K`, τα `CB=KB=1` και οι singleton διαστάσεις αφαιρούνται:

```text
Input:   [N][CB=1][H][W][B=C]       -> [N][H][W][C]
Output:  [N][KB=1][P][Q][B=K]       -> [N][P][Q][K]
Weights: [KB=1][CB=1][R][S][C][K]  -> [R][S][C][K]
```

Το dynamic strip-mining με `vsetvli` διασχίζει τα channels με το ενεργό VL.
Δεν απαιτείται μικρότερο φυσικό channel block μόνο για προσαρμογή στο
VLEN/LMUL. Αυτό δεν αποκλείει ενδεχόμενα οφέλη άλλου blocking για locality·
η προτίμηση B=C αφορά τις συγκεκριμένες μετρημένες περιπτώσεις.

**Ονομασία για παρουσίαση/plots:** `NHWC (NCHWc, B=C=K)`.
Οι περιπτώσεις αυτές δεν πρέπει να παρουσιάζονται ως ανεξάρτητα layouts
NHWC και NCHWc. Τα ιστορικά ονόματα αρχείων/kernels διατηρούν το `nchwc`.
Αν C και K διαφέρουν, το B=C μόνο του δεν αρκεί για να εξαφανιστεί και το KB.

Να διακρίνονται τρεις ανεξάρτητες επιλογές: φυσικό layout, vectorization axis
(spatial / input channels / output channels) και dataflow/διάρκεια ζωής
δεδομένων στους registers (IS / OS / συνδυασμός). Το channel blocking του
layout δεν είναι register blocking: NHWC μπορεί να χρησιμοποιεί πολλούς
output accumulators σε registers.

## Συμπέρασμα input stationary με αριθμούς

Η τεκμηρίωση και έτοιμη διατύπωση για παρουσίαση βρίσκονται στο
[IS_CONCLUSIONS.md](../../experiments/input_stationary/IS_CONCLUSIONS.md). Χρησιμοποιούνται
μόνο οι νικητές με αποδεδειγμένο input reuse, όχι οι γενικοί νέοι νικητές
που έγιναν OS. Για conv1_2/conv2_2 και Spike VLEN256/4096, οι καλύτερες
εξετασμένες IS περιπτώσεις απαιτούν1.95–4.47× περισσότερες instructions
από τα προηγούμενα καλύτερα unrolled OS. Αυτό δεν είναι FPGA slowdown.
Συγκεκριμένο NCHW παράδειγμα μειώνει input reads32× αλλά αυξάνει output
writes288×. Να αναφέρονται οι περιορισμοί schedules/lowering και η δυνατότητα
συνδυασμού input reuse με output retention σε register-blocked OS.

## Κρίσιμο στοιχείο: γιατί δεν υπάρχουν flat m8/slides

Το LMUL αυξάνει το μέγεθος κάθε vector group, αλλά μειώνει πόσα ανεξάρτητα
groups χωρούν στους 32 αρχιτεκτονικούς vector registers.
Με LMUL=8 χωρούν μόνο τέσσερα groups, από οκτώ registers το καθένα.

Το σημερινό flat slide scheduling κρατά τέσσερα προσωρινά input vectors:
το αρχικό vector, τα δύο μετατοπισμένα vectors για τα επόμενα οριζόντια
taps και την προφόρτωση της επόμενης γραμμής. Χρειάζεται επιπλέον
τουλάχιστον έναν vector αθροιστή.

Ο κανόνας της γεννήτριας είναι:

```text
loads:  (αθροιστές + 1) × LMUL ≤ 32
slides: (αθροιστές + 4) × LMUL ≤ 32
```

| LMUL | Μέγιστοι vector αθροιστές με loads | Μέγιστοι με το υπάρχον slide scheduling |
|---:|---:|---:|
| 1 | 31 | 28 |
| 2 | 15 | 12 |
| 4 | 7 | 4 |
| 8 | 3 | 0 — δεν χωρά υλοποίηση |

Τα παραπάνω είναι όρια χωρητικότητας registers, όχι πλήθος παραλλαγών
που παράχθηκαν ή μετρήθηκαν.

Στο m8 ακόμη και ένας αθροιστής απαιτεί `(1 + 4) × 8 = 40` registers.
Επομένως οι m8/slides αποκλείονται κατά την παραγωγή κώδικα· δεν είναι
περιπτώσεις που εκτελέστηκαν και απέτυχαν.

**Διατύπωση για τη διαφάνεια:**

> Η αύξηση του LMUL έχει κόστος σε register blocking. Στο υπάρχον flat
> scheduling, το m8 δεν αφήνει χώρο για αθροιστή μαζί με τα τέσσερα input
> temporaries των slides.

Αυτό είναι περιορισμός του συγκεκριμένου scheduling, όχι απαγόρευση της
RVV. Διαφορετικό scheduling με λιγότερα ταυτόχρονα ζωντανά temporaries
θα μπορούσε να επιτρέψει m8/slides. Δεν έχει υλοποιηθεί ή μετρηθεί, οπότε
δεν γνωρίζουμε αν θα ήταν ταχύτερο.

Τεκμηρίωση: [dse/rvv_emit.py](../../conv/minivggnet/_shared/fwd/FLAT/rvv_emit.py), `INPUT_REGS`, `fits()`
και `emit_rows()`.

## Σε ποια bitstreams κόλλησαν οι flat m8/loads

| Bitstream | Lanes | VLEN (bits) | Επιλεγμένα flat m8/loads PASS | Μεμονωμένα timeout |
|---|---:|---:|---:|---:|
| L2_V256 | 2 | 256 | 16 | 0 |
| L2_V1024 | 2 | 1024 | 16 | 0 |
| **L2_V4096** | **2** | **4096** | **0** | **16** |
| L4_V512 | 4 | 512 | 16 | 0 |
| L4_V2048 | 4 | 2048 | 16 | 0 |
| **L4_V8192** | **4** | **8192** | **0** | **16** |

Άρα 32 μεμονωμένα timeout: 16 παραλλαγές × 2 bitstreams. Περιλαμβάνονται
και Pluto-derived και script-generated kernels. Κάθε ύποπτη παραλλαγή
δοκιμάστηκε χωριστά, με νέο programming του PL πριν από τη δοκιμή και
όριο εκτέλεσης εφαρμογής 20 s. Το programming/staging είναι επιπλέον χρόνος.

Στα ίδια δύο bitstreams οι άλλες 184 επιλεγμένες flat παραλλαγές πέρασαν
και στα δύο datasets: 93 με loads και 91 με slides, με LMUL=1/2/4.
Δεν υπήρξε m8/slides ώστε να κάνουμε άμεση σύγκριση loads/slides στο m8.

**Διατύπωση για τη διαφάνεια:**

> Οι επιλεγμένες flat m8/loads ολοκληρώθηκαν στα τέσσερα μικρότερα
> bitstreams, αλλά έδωσαν μεμονωμένα timeout στα L2/V4096 και L4/V8192.
> Η αιτία παραμένει υπό διερεύνηση.

Και τα δύο προβληματικά bitstreams έχουν VLEN/lanes = 2048 bits ανά lane.
Αυτή είναι κοινή παράμετρος προς διερεύνηση, όχι αποδεδειγμένη αιτία.
Ο ξεχωριστός έλεγχος μόνο του `vsetvl` έδωσε νόμιμες τιμές VL και στα δύο,
αλλά δεν εκτελούσε τις vector loads/FMA των πραγματικών kernels.
Δεν αποδείχθηκε επίσης ότι αυτά τα timeout εξηγούν το παλιότερο κόλλημα
των μεγάλων ενιαίων runs.

### Έλεγχος exception / trap

Και στις 32 αρχικές εξόδους των μεμονωμένων timeout καταγράφηκαν:

```text
sentinel  0xDEADDEAD   (δεν ολοκληρώθηκε)
bytes     0
trap_flag 0x00000000
mcause    0x00000000
mepc      0x00000000
mtval     0x00000000
```

Το `trap_flag` θα ήταν `0x7A7A7A7A` αν είχε καταγραφεί fatal trap από τον
handler του runtime. Τα `mcause/mepc/mtval` εδώ είναι οι αποθηκευμένες
τιμές του trap mailbox, όχι ζωντανή ανάγνωση των CSRs του κολλημένου core.
Άρα δεν καταγράφηκε trap· δεν αποδεικνύεται ότι ο core θα μπορούσε να
ολοκληρώσει τον handler και τις εγγραφές του mailbox αν είχε ήδη κολλήσει.
Δεν υπάρχει ακόμη τεκμηριωμένο faulting PC ή exception cause.

Τεκμηρίωση μορφής καταγραφής: [fpga/condump.c](../../tools/fpga/condump.c).

## Ακριβής σημασία του «0 FAIL»

- **PASS:** ολοκλήρωση και σωστά αποτελέσματα και στα δύο datasets.
- **FAIL:** αριθμητική ασυμφωνία με τη reference.
- **SKIP:** προβλεπόμενη παράλειψη βάσει της πολιτικής VL/LMUL.
- **Timeout:** δεν ολοκληρώθηκε εντός ορίου· δεν υπάρχει έγκυρο αποτέλεσμα
  ορθότητας ή μέτρηση κύκλων για το kernel.

Το τελικό σύνολο της συγκεκριμένης επιλογής ήταν **2884 PASS, 0 αριθμητικά
FAIL, 660 SKIP και 32 timeout**. Το «0 FAIL» δεν σημαίνει ότι όλα τερμάτισαν.
Οι 3576 γραμμές επιλογής καλύφθηκαν όλες με μία από αυτές τις καταστάσεις.

## Bias και σύγκριση των dataflows

Στο Flat/NCHW, κάθε vector αντιστοιχεί σε πολλές χωρικές θέσεις του ίδιου
output channel. Το `vfmv.v.f` κάνει broadcast ενός scalar bias. Η έκφραση
`"f"(bias[k])` απαιτεί scalar φόρτωση όταν η τιμή δεν υπάρχει ήδη σε FP
register· το `vfmv.v.f` από μόνο του δεν διαβάζει το array bias.

Στο NCHWc, τα στοιχεία του vector αντιστοιχούν σε διαφορετικά output
channels: απαιτείται `[bias[k], bias[k+1], ...]`, όχι broadcast μιας τιμής.
Επομένως το vector load του bias είναι φυσικό για τον vector άξονα και δεν
αντικαθίσταται από ένα scalar broadcast χωρίς να αλλάξει το αποτέλεσμα.

Υπάρχει όμως βελτιστοποίηση στις επαναλαμβανόμενες φορτώσεις: στο μετρημένο
`p_conv1_2_B32_p2q8_m1_db` φορτώνεται το ίδιο bias vector 16 φορές για τους
16 αθροιστές. Μπορεί να γίνει ένα load και 15 `vmv.v.v` copies. Το αν αυτό
κερδίζει κύκλους και πόσους χρειάζεται νέα, ελεγχόμενη μέτρηση.

Ενδεικτικά, στο conv1_2/B32 με ενεργό VL=32, τόσο το παλιό p2q1/m8 όσο
και το p2q8/m1 εκτελούν 1024 bias vector loads ανά dataset, έναντι 294912
vector FMA. Αυτοί είναι υπολογισμένοι από τη δομή του source αριθμοί εντολών,
όχι hardware counters ή ποσοστά χρόνου. Δεν τεκμηριώνουν ότι το bias
εξηγεί τη μεγάλη διαφορά κύκλων. Η επαναχρησιμοποίηση weights επίσης
διαφέρει μεταξύ των δύο blocks.

Στη νέα προετοιμασία `nchwc/scheduled/` εφαρμόζεται direct bias initialization
μόνο όταν αποδεικνύεται η πλήρης, μοναδική κάλυψη όλων των reduction terms
της περιοχής. Ίδια bias vectors αντιγράφονται μεταξύ αθροιστών με `vmv.v.v`.
Όπου η περιοχή κρατά partial sums, παραμένουν οι αναγκαίες εγγραφές/φορτώσεις
O της συγκεκριμένης σειράς Pluto. Τα νέα kernels δεν έχουν ακόμη μετρηθεί
στο FPGA και δεν αντικαθιστούν τις παλιές μετρήσεις.

## Όρια κάλυψης των layers

| Dataflow | conv1_2: C=K=32, P=Q=32 | conv2_2: C=K=64, P=Q=16 |
|---|---|---|
| Flat | 200 παραλλαγές ανά bitstream | Εκκρεμεί προσθήκη και μέτρηση |
| NCHW | 200 παραλλαγές ανά bitstream | Εκκρεμεί προσθήκη και μέτρηση |
| NCHWc | B8/B16/B32, 28 ανά B | B8/B16/B32/B64, 28 ανά B |

Έχει ζητηθεί η επέκταση Flat και NCHW στο conv2_2, περίπου 200 παραλλαγές
στο καθένα. Δεν παρουσιάζουμε ακόμη αποτελέσματα αυτής της επέκτασης.

Οι κύκλοι αφορούν το kernel και εξαιρούν flat compaction και NCHWc
pack/unpack. Η συλλογή έγινε σε δόσεις, όχι ως μία αδιάκοπη εκτέλεση.

## Αρχεία τεκμηρίωσης

- [Μεμονωμένα timeout και αρχικές έξοδοι](../../results/conv/fpga/results/kernel_timeouts.csv)
- [Τελευταίες μετρήσεις kernels](../../results/conv/fpga/results/latest_kernel_measurements.csv)
- [Έλεγχος κάλυψης](../../results/conv/fpga/results/dose_audit.json)
- [Top 5 και συγκρίσεις](../../results/conv/fpga/results/TOP5_AND_COMPARISONS.md)
- [Συγκριτικό γράφημα](../../results/conv/fpga/results/BEST_CYCLES_BY_BITSTREAM.png)
- [Πρωτόκολλο συλλογής σε δόσεις](../../tools/fpga/DOSE_RUNS.md)

## Επιλογή μόνο double buffering στα επόμενα NCHWc runs (16/10/2026)

Στο baseline πριν τη βελτιστοποίηση bias, υπάρχουν 260 ζεύγη PASS με ίδιο bitstream, layer, B, LMUL και p/q block.
Με βάση τον μέσο των δύο datasets, db κερδίζει249 και ld11. Διάμεσο ld/db=1.1733, δηλαδή ~14.77% λιγότεροι κύκλοι.
Αρχείο: `fpga/results/nchwc_ld_db_matched.csv`. Δεν είναι καθολική κυριαρχία: υπάρχουν11 αντίθετα ζεύγη.
Κατόπιν επιλογής χρήστη, οι επόμενες μετρήσεις NCHWc περιορίζονται σε db. Οι ήδη μετρημένες ld διατηρούνται.
Οι υπόλοιπες ld καταγράφονται ως policy_excluded_kernels, χωριστά από VL-policy SKIP και πραγματικά timeout.

Η επιλογή είναι πλέον η προεπιλογή του `fpga/run_doses.py` (`--nchwc-modes db`).
Το `--nchwc-modes all` παραμένει διαθέσιμο για ρητό μελλοντικό πλήρη έλεγχο.
Δεν διαγράφονται πηγές ή παλιές μετρήσεις ld.

## Ένα dataset για τα επόμενα FPGA benchmarks (16/10/2026)

Τα δύο datasets χρησιμοποιούνταν για έλεγχο ορθότητας: περιοδικά δεδομένα Pluto και
μη περιοδικές ψευδοτυχαίες τιμές, ώστε λάθη σε δείκτες να μην κρύβονται από την περιοδικότητα.
Με νέα οδηγία χρήστη, οι επόμενες μετρήσεις FPGA εκτελούν μόνο dataset0.
Η κατάταξη βασίζεται ήδη στους κύκλους dataset0. Το DATASETS=1 αποθηκεύεται στην έξοδο,
και cycles_data1=-1 σημαίνει «δεν μετρήθηκε», με παύλα στις αναφορές.
Δεν αντιγράφονται κύκλοι του dataset0 στο δεύτερο πεδίο.
Τα ολοκληρωμένα Flat/NCHWconv2_2 στο V2048 διατηρούνται με τις πραγματικές δύο μετρήσεις τους.
Οι προηγούμενοι host έλεγχοι όλων των νέων kernels σε δύο datasets παραμένουν τεκμηριωμένοι.

## Νέα αποτελέσματα conv2_2 και m8 loads (16/10/2026)

Και οι100Flat και100NCHW πέρασαν σε καθένα από τα6bitstreams:1.200PASS,0FAIL,0νέο timeout.
Οι13επιλεγμένες m8loads του Flat πέρασαν σεL2_V4096 καιL4_V8192. Αυτό αποκλείει τη γενίκευση
ότι κάθεm8load αποτυγχάνει στα δύο bitstreams. Δεν αποδεικνύει διόρθωση των παλιών32conv1_2timeouts.
Στο νέο layer S=16×18=288, ενώ στοπαλιό S=32×34=1088. Οι συγκεκριμένοι dynamic-strip kernels
ζητούν VL288 στα δύο μεγάλα bitstreams, έναντι1024/1088 στοconv1_2.
Έχουν αλλάξει επίσης shape και binary· χρειάζεται ξεχωριστή ελεγχόμενη δοκιμή για αιτιώδη απόδειξη.
Δεν έγιναν πρόσθετες hardware δοκιμές εκτός της εγκεκριμένης επιλογής100.
Τελικές συγκρίσεις και κάλυψη: `fpga/results/FINAL_SWEEP_20261016.md`.


## Input-stationary alternatives — preparation 2026-10-25

Τα νέα kernels προετοιμάζονται χωριστά από τις ήδη συλλεγμένες FPGA μετρήσεις.
Η αναλυτική διαδικασία και η τελική αποδοχή βρίσκονται στα
[input-stationary notes](../../experiments/input_stationary/README.md) και
[preparation results](../../experiments/input_stationary/RESULTS.md).

- **NCHW / Spatial SIMD:** input vectors στον q, επαναχρησιμοποίηση σε output channels.
- **NCHWc / Output-channel SIMD:** scalar input σε FP register, βάρη/έξοδοι σε vector registers.
- **NCHWc / Input-channel SIMD:** input vectors στον cc, strided weight loads στο υπάρχον
  W layout και ordered reduction. Όταν χωρά, τα γινόμενα συγκεντρώνονται σε vector
  accumulator πριν το reduction.

Το IS εδώ αφορά επαναχρησιμοποίηση μεταξύ output channels για δεδομένο filter tap
και χωρική θέση. Δεν συνεπάγεται ότι κάθε pixel διαβάζεται μόνο μία φορά σε όλα τα
3×3 taps. Ο scheduler και το tiling μπορούν να επαναφέρουν OS σειρά· το register
blocking που προκύπτει από unroll μπορεί να συνδυάζει και τις δύο επαναχρησιμοποιήσεις.
Οι κατηγορίες τεκμηριώνονται από lifetimes και native access counts, όχι από το όνομα
του source ή από το command-line ufactor.

**Επαληθευμένο παράδειγμα στον host, conv1_2, NCHW, LMUL1, VLEN128:**

| Generated schedule | Input elements read | Output elements read | Output elements written | MAC elements |
|---|---:|---:|---:|---:|
| Channel input reuse | 294,912 | 9,404,416 | 9,437,184 | 9,437,184 |
| Complete output retention | 9,437,184 | 0 | 32,768 | 9,437,184 |

Το πρώτο μειώνει τις αναγνώσεις input κατά 32×, ενώ το δεύτερο αποφεύγει
τις επαναλαμβανόμενες εγγραφές partial outputs. Πρόκειται για semantic counts,
όχι cache misses, AXI transactions ή FPGA cycles. Δεν προκύπτει νικητής χρόνου
μόνο από αυτόν τον πίνακα. Τα source hashes και τα πλήρη counts θα αναφέρονται στο
[semantic traffic table](../../results/conv/input_stationary/semantic_traffic.csv).

Το input-channel SIMD έχει επιπλέον κόστος reductions και strided weight loads.
Multiply/FMA και ordered reduction αλλάζουν τη σειρά και τις στρογγυλοποιήσεις
σε σχέση με scalar-seeded FMA· η ακριβής ισότητα των benchmark integer datasets
δεν αποδεικνύει bitwise ισότητα για αυθαίρετα FP32 inputs.

Το NCHWc χρειάζεται διαφορετικό bias ανά output channel. Το vector bias load
είναι μέρος αυτής της αναπαράστασης. Για πολλές χωρικές εξόδους με ίδιο channel
vector χρησιμοποιούνται register copies αντί για επαναλαμβανόμενα ίδια loads.

Με το σημερινό allocation του dot path, ο seed στο v31 αφήνει 31/15/7/3 πλήρη
groups για LMUL1/2/4/8. Έτσι στο m8 η μέγιστη χρήση μπορεί να είναι 25 physical
registers (3×8 + 1 seed), παρότι όλα τα διαθέσιμα source groups είναι κατειλημμένα.
Αυτό αφορά το συγκεκριμένο lifetime/allocation, όχι καθολικό περιορισμό κάθε dot kernel.

## Stride2 και slides — θεωρητική παρατήρηση27/10/2026

**Να μη διατυπωθεί ότι stride2 σημαίνει «δεν μπορούμε να κάνουμε slides».**
Για forward3×3/dilation1, μια input row δίνει:

```text
s=0: [x0,x2,x4,x6,...]   even phase
s=1: [x1,x3,x5,x7,...]   odd phase
s=2: [x2,x4,x6,x8,...]   slide1down(s=0, next even element)
```

Άρα παραμένει ένα slide μεταξύ s=0 και s=2. Χρειάζονται όμως δύο αρχικές
φάσεις, αντί για το stride1 pattern ενός contiguous load και δύο slides.
Οι even/odd βάσεις δεν προκύπτουν απλώς από δύο συνηθισμένα contiguous
loads· απαιτείται κατάλληλο load/deinterleaving pattern.

Στο dInput stride2 υπάρχουν επιπλέον spatial parity/validity conditions.
Το forward παράδειγμα δεν αποτελεί έτοιμο backward lowering. Το channel
SIMD/NHWC κάνει αυτές τις spatial συνθήκες κοινές σε όλα τα lanes ενός
pixel, αλλά τα unit-stride weight loads απαιτούν και συμβατό weight layout.
Αυτό ενισχύει την υπόθεση υπέρ του NHWC, χωρίς να αποδεικνύει γενική υπεροχή.

Αναλυτικά: [Stride2 sliding notes](dinput/STRIDE2_SLIDING_NOTES.md).
Δεν έχει υλοποιηθεί/μετρηθεί stride2 παραλλαγή σε αυτήν τη φάση.
