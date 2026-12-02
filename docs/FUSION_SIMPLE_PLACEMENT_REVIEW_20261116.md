> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Έλεγχος τοποθέτησης RVV assembly στα 12 simple — 2026-11-16

## Αποτέλεσμα και έκταση

Ελέγχθηκαν και διορθώθηκαν τα **12 `rvv_asm/simple.c`**, H1–H4 σε
FLAT/NCHW/NHWC, χωρίς register unrolling, για το σταθερό profile VLEN512/m1.
Πέρασαν native oracle/bounds, compilation για δύο ABIs και πραγματικό Spike
σε τρία datasets. Επιθεωρήθηκε το compiler-emitted assembly και των δύο ABIs.
Δεν εκτελέστηκε FPGA και δεν μετρήθηκαν κύκλοι.

Οι **3.312 unrolled/control C κώδικες παρέμειναν byte-identical**, όπως
επιβεβαιώθηκε με τα προηγούμενα SHA256. Η νέα placement πολιτική αφορά τις
12 simple βάσεις. Το NHWC κρατά τον αρχικό inner-c reduction άξονα.
Τα Pluto/TileMind cache tiles και οι H1–H4 partitions διατηρούνται.

| ID | Ομάδες |
|---|---|
| H1 | Conv→ReLU→BN→Pool |
| H2 | Conv→ReLU / BN→Pool |
| H3 | Conv→ReLU / BN / Pool |
| H4 | Conv→ReLU→BN / Pool |

[Ευρετήριο και οι 12 simple κώδικες](../conv/minivggnet/conv2_2/fwd_relu_bn_pool/four_variants_20261116/README.md)
· [Σύνοψη αποδείξεων](../results/fusion/four_variants_20261116/simple_placement/SUMMARY.json)
· [Machine/source audit](../results/fusion/four_variants_20261116/simple_placement/PLACEMENT_AUDIT.json).

## Τι βρέθηκε και τι άλλαξε

1. **Επαναλαμβανόμενα vector configurations.** Σταθερά `vsetvli`/`vsetivli`
   κανονικοποιούνται, αφαιρούνται όταν το configuration είναι ήδη ενεργό και
   μεταφέρονται έξω από loops όταν όλο το body χρησιμοποιεί το ίδιο
   `(LMUL, VL, tail policy)`. Οι zero-trip διαδρομές και τα scalar function
   calls λαμβάνονται υπόψη· μετά από call δεν θεωρείται δεδομένο το VL.
2. **Bias store και επόμενο O load.** Όπου η ίδια Conv περιοχή ολοκληρώνει
   και τα 576 προϊόντα `(c,r,s)`, το bias αρχικοποιεί απευθείας τον accumulator.
   Αφαιρείται το αρχικό πέρασμα αποθήκευσης bias στο O και η επαναφόρτωσή του.
   Η γεννήτρια επαληθεύει ότι κάθε προϊόν επισκέπτεται ακριβώς μία φορά.
3. **Conv→ReLU.** Μετά την ολοκλήρωση της reduction αποθηκεύεται το raw O,
   εκτελείται `vfmax.vf` στον ίδιο accumulator και αποθηκεύεται το R.
   Μηδέν πρόσθετοι Conv vector registers. Αφαιρείται το χωριστό ReLU reload
   όπου η πλήρης Conv περιοχή επιτρέπει αυτό το epilogue.
4. **Peeled NHWC.** Ορισμένες περιοχές για το πρώτο output pixel υπολογίζουν
   μόνο τμήμα της Conv. Εκεί διατηρούνται τα partial O loads/stores ανά
   διαθέσιμη περιοχή. Αφαιρούνται τα ενδιάμεσα ReLU που δεν καταναλώνονται·
   το τελικό ReLU παραμένει μετά την ολοκλήρωση όλων των προϊόντων.
5. **Pooling.** Τα τέσσερα Y vectors χρησιμοποιούνται και για το `PoolIdx`
   και για την τιμή P, αντί να φορτώνονται δεύτερη φορά. Οι άσχετες stores
   στο PoolIdx δεν ακυρώνουν τα Y vectors. Εγγραφή στο ίδιο array ακυρώνει
   τις εξαρτώμενες cached εκφράσεις. Διατηρείται η πολιτική ισοπαλίας argmax.
6. **BN affine και fused mean.** Μέσα στο ίδιο packet το Y χρησιμοποιεί το
   ήδη υπολογισμένο Xnorm. Στα NCHW H1/H4 η mean reduction χρησιμοποιεί το
   ζωντανό ReLU vector και ένα νεκρό input register, αντί να ξαναφορτώνει R.
   Διατηρείται η αρχική ordered n/y/x άθροιση. Δεν εφαρμόστηκε η ίδια
   μετατροπή στα guarded/padded FLAT σημεία χωρίς αντίστοιχη απόδειξη.
7. **Επαναλαμβανόμενο sqrt.** Το invstd είναι κοινό ανά channel σε όλο το
   batch. Υπολογίζεται μία φορά ανά channel και αντιγράφεται στις υπόλοιπες
   θέσεις του υπάρχοντος `bn_invstd[n][k]`. Οι κλήσεις `sqrtf` μειώθηκαν από
   **2.048 σε 64**, με διατήρηση όλου του buffer.

Στα Conv channel-reduction loops όλων των layouts επαληθεύθηκε ότι δεν
υπάρχουν config changes, O/R memory accesses ή ReLU. Τα input/weight loads
και οι MAC/reduction εντολές παραμένουν μέσα στη reduction όπως απαιτείται.

## NHWC: κατάργηση VL16↔VL1 χωρίς αλλοίωση του c reduction

Το ordered c reduction παραμένει `vfredosum.vs`. Το scalar αποτέλεσμα
βρίσκεται στο element 0 του accumulator. Για τα πλήρη outputs:

- Αρχικοποιούνται και τα 16 ενεργά lanes με bias.
- Χρησιμοποιείται `tu` στην Conv, ώστε τα reduction tails 1–15 να διατηρούνται.
- Το ReLU εκτελείται με το ήδη ενεργό VL16, στον ίδιο accumulator.
- Αποθηκεύεται μόνο το scalar output element, όπως πριν.

Έτσι αφαιρείται η εναλλαγή VL16→VL1→VL16 ανά output. Τα επιπλέον lanes της
`vfmax` είναι αρχικοποιημένα και δεν διαβάζονται ως outputs. Δεν προστίθεται
vector register ούτε αλλάζει η σειρά των c προϊόντων.

Η προδιαγραφή ορίζει ότι τα στοιχεία πέρα από το element 0 του destination
μιας reduction αντιμετωπίζονται ως tails σύμφωνα με το `vta`:
[RISC-V Vector ISA, vector reduction operations](https://docs.riscv.org/reference/isa/unpriv/v-st-ext).
Αυτό ελέγχθηκε και με πραγματικό ISA microtest: ordered reduction με TU,
έλεγχος και των 15 διατηρημένων lanes, και full-VL ReLU.
[Αποτέλεσμα: PASS](../results/fusion/four_variants_20261116/simple_placement/TU_CHECK.json).

## Compiler: πρόσθετες vector εντολές σε scalar κώδικα

Στο microtest αποκαλύφθηκε ότι τα `-fno-vectorize -fno-slp-vectorize` μόνα
τους δεν αρκούσαν στον εγκατεστημένο LLVM: scalar έλεγχοι μετατράπηκαν σε
vector συγκρίσεις που άλλαζαν το vtype. Το αρχικό microtest απέτυχε και το
ίχνος διατηρήθηκε στο `simple_placement/tu_debug.log`.

Η τελική compilation πολιτική των simple περιλαμβάνει επιπλέον:

```text
-mllvm -scalable-vectorization=off
-mllvm -riscv-v-vector-bits-min=0
-mno-implicit-float
```

Με αυτά τα flags επαναλήφθηκαν και οι 12 τελικοί έλεγχοι. Στα 24 `.s`
επαληθεύθηκε ότι **καμία vector εντολή δεν βρίσκεται έξω από τα explicit
inline-assembly blocks**. Τα object disassemblies ελέγχθηκαν επίσης για
whole-register vector spills: μηδέν. Υπάρχουν scalar stack accesses από
register pressure/address arithmetic· δεν δηλώνονται ως vector spills.

## Πόσα vset εκτελούνται σύμφωνα με το source schedule

Οι αριθμοί είναι **δυναμική απογραφή των explicit inline-assembly εντολών**
για τη συγκεκριμένη γεωμετρία και VLEN512. Δεν είναι στατικά instruction sites,
Spike trace counts ή μετρήσεις κύκλων/DRAM traffic. Δεν περιλαμβάνουν
compiler-generated scalar instructions. Το πλήρες JSON περιλαμβάνει και
loads/stores, bytes και αριθμητικές εντολές, δεμένα στα before/after hashes.

| Layout | ID | vset πριν | vset μετά |
|---|---|---:|---:|
| NCHW | H1 | 149.984 | 4.504 |
| NCHW | H2 | 114.944 | 4.113 |
| NCHW | H3 | 131.264 | 74 |
| NCHW | H4 | 166.368 | 537 |
| FLAT | H1 | 109.016 | 64.530 |
| FLAT | H2 | 88.320 | 4.113 |
| FLAT | H3 | 104.640 | 74 |
| FLAT | H4 | 108.568 | 21 |
| NHWC | H1 | 1.101.288 | 4.520 |
| NHWC | H2 | 1.130.752 | 4.113 |
| NHWC | H3 | 1.122.496 | 74 |
| NHWC | H4 | 1.093.096 | 553 |

[Πλήρης απογραφή πριν/μετά](../experiments/fusion/four_variants_20261116/simple_placement_20261116/COUNTS.json).
Οι Conv MAC και ordered-reduction instruction counts δεν άλλαξαν.
Ενδεικτικά, στο NCHW/H2 αφαιρέθηκαν 32.768 bias vector stores και
32.768 αντίστοιχα O loads· τα pooling Y strided loads μειώθηκαν από
131.104 σε 65.568. Τα source-counted vector bytes μειώθηκαν κατά 6 MiB.

## Τι παραμένει και γιατί

Το **FLAT/H1 έχει ακόμη 64.530 vset**. Στο διατηρημένο fused schedule
το normalization strip VL15 ακολουθείται από το odd-position pooling strip
VL8. Όταν η εκτέλεση επιστρέφει στο επόμενο normalization strip πρέπει να
αποκατασταθεί VL15. Μια απλή μετακίνηση των configs θα ήταν λανθασμένη.
Μείωσή τους περαιτέρω χρειάζεται διαφορετικό schedule, masks ή διαφορετική
οργάνωση των packets και αποτελεί ξεχωριστό πείραμα.

Άλλες αλλαγές configuration παραμένουν στα διαφορετικά spans 4/8/15/16,
στις αλλαγές tail policy, στις peeled περιοχές και στα call barriers.
Δεν δηλώνεται ότι κάθε instruction όλων των schedules είναι παγκοσμίως
βέλτιστο· ελέγχθηκε η ασφαλής placement βελτίωση του υπάρχοντος flow.

Οι τελικές stores των **O, R, Xnorm, Y, P και PoolIdx** διατηρούνται επειδή
είναι παρατηρήσιμα αποτελέσματα/δεδομένα για backward. Η αφαίρεσή τους θα
αποτελούσε διαφορετική σύμβαση kernel. Επίσης διατηρούνται τα απαραίτητα
partial O stores του peeled NHWC και reloads μεταξύ χωριστών περιοχών.

Το NHWC εξακολουθεί να έχει το κόστος του strided W access και των ordered
c reductions. Η διόρθωση των vset δεν το μετατρέπει σε output-k SIMD.
Η πλήρης training BN εξακολουθεί να χρειάζεται τα global channel statistics
πριν από το affine/pooling· H1 δεν σημαίνει μία μοναδική streaming διέλευση.

## Επαληθεύσεις και αρχεία για επιθεώρηση

- **12/12 native host models:** ανεξάρτητος oracle, bounds, τρία datasets.
- **24/24 ABI compilations:** FPGA `rv64imafc_zve64f/lp64` και
  Spike `rv64gcv_zfh_zvfh/lp64d`.
- **12/12 πραγματικό Spike VLEN512:** τρία datasets, byte-exact σύγκριση
  13 buffers: O, R, Xnorm, Y, P, PoolIdx, mean, var, running mean/var,
  sum, sqsum και invstd. Η επιτυχία στα datasets δεν αποδεικνύει γενική
  bitwise ισότητα planar FMA με unfused scalar MAC για όλα τα FP32 inputs.
- **24/24 machine assembly audits:** καμία implicit compiler vector εντολή,
  μηδέν whole-register vector spills.
- **7/7 τοπικά regression tests:** configuration motion, zero-trip/call
  barriers, TA/TU, αρχικοποίηση NHWC lanes, fused mean, pooling reuse,
  ακύρωση cached εκφράσεων μετά από array write.
- **TU ISA microtest PASS** και **3.312 αμετάβλητα unroll source hashes**.

Τα τρία datasets περιλαμβάνουν μικτές θετικές/αρνητικές τιμές και pooling
ισοπαλίες. Το baseline profile παραμένει VLEN512/m1· δεν μετρήθηκε νέο
VLEN sweep ή FPGA speedup.

Τα [CHECKS.json](../results/fusion/four_variants_20261116/simple_placement/CHECKS.json),
[OBJECTS.json](../results/fusion/four_variants_20261116/simple_placement/OBJECTS.json)
και το machine audit συνδέουν τα ακριβή C hashes με compilations και artifacts.
Κάθε `simple_placement/LAYOUT_Hx_simple/` περιέχει `spike.s`, `fpga.s`,
`spike_asm.txt`, `fpga_asm.txt`, logs και το επιμέρους CHECK.json.
Παράδειγμα: [NCHW/H2 FPGA disassembly](../results/fusion/four_variants_20261116/simple_placement/NCHW_H2_simple/fpga_asm.txt).
Τα objects/ELFs βρίσκονται στον coroni, στο
`project/experiments/fusion/four_variants_20261116/validation_simple_placement/`,
με SHA256 στο OBJECTS.json.

Τα αρχικά 12 simple και εργαλεία διατηρήθηκαν στο
[simple_placement_20261116](../experiments/fusion/four_variants_20261116/simple_placement_20261116/).
Τα παλιά combined compilation/numerical reports αποθηκεύτηκαν ως
`POOL_COMPILE_BEFORE.json` και `POOL_NUMERICAL_BEFORE.json`. Τα ενεργά
combined reports αντικαθιστούν μόνο τις 12 baseline εγγραφές με τη νέα απόδειξη.
Οι υπόλοιπες εγγραφές κρατούν την ιστορική compiler πολιτική τους.

## Επόμενο βήμα για συγκρίσιμα FPGA πειράματα

Πρώτα μετράμε τις 12 διορθωμένες simple βάσεις με την ίδια αρχιτεκτονική,
flags, inputs και observables. Καταγράφουμε end-to-end cycles και, εφόσον
υπάρχει αξιόπιστο instrumentation, cycles ανά ομάδα, instruction counters
και bytes ανά memory interface. Τα vset source counts είναι διαγνωστικό
στοιχείο και δεν υποκαθιστούν τους κύκλους.

Πριν συγκρίνουμε τους παλιούς unrolled kernels με τις νέες βάσεις,
χρειάζεται η ίδια placement/compiler πολιτική και στα δύο μέρη. Διαφορετικά
το αποτέλεσμα συγχέει το register blocking με τις σημερινές βελτιώσεις.
Αυτό δεν εκτελέστηκε στο παρόν simple audit. Ξεχωριστό επόμενο πείραμα
είναι η αλλαγή schedule του FLAT/H1 και η σύγκρισή του με το σημερινό
VL15/VL8 baseline, με επανάληψη των numerical και machine checks.
