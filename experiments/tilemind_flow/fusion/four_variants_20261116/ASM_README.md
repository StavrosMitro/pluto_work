> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Ενεργό flow: vector assembly και multidimensional register blocking

**Νεότερος έλεγχος των 12 simple:** ασφαλές config motion, bias σε registers,
Conv/ReLU epilogue, pooling load reuse και invstd reuse. Και οι 12 πέρασαν
ξανά πραγματικό Spike VLEN512, τρία datasets/13 buffers, με 24 machine ABI
audits και flags που αποκλείουν implicit compiler vector εντολές.
[Αναλυτική αναφορά και before/after counts](../../../docs/FUSION_SIMPLE_PLACEMENT_REVIEW_20261116.md).
Αυτές οι αλλαγές εφαρμόζονται στα simple· τα 3.312 unrolled/control C
παραμένουν byte-identical και κρατούν τα ιστορικά compile/test στοιχεία τους.
Για σύγκριση unroll speedup χρειάζεται κοινή placement/compiler πολιτική.

**Ολοκληρωμένο αποτέλεσμα:** 12 simple, 3.288 maximal configurations και
24 historical controls, 3.324 συνολικά. Όλα compile PASS για τα δύο ABIs
(2.420 μοναδικά C, 4.840 objects), χωρίς whole-register vector spills.
Οι 84 host/bounds έλεγχοι πέρασαν· 80 πέρασαν και σε πραγματικό Spike,
με τρία datasets. Τα 4 VLEN8192 controls δεν εκτελέστηκαν στον Spike επειδή
η εγκατεστημένη έκδοση δέχεται έως4096. Οι 12 simple βάσεις έχουν actual Spike PASS.
Δεν έγινε numerical εκτέλεση όλων των3.288 configurations ή FPGA run.

[Όλοι οι κώδικες](../../../conv/minivggnet/conv2_2/fwd_relu_bn_pool/four_variants_20261116/README.md)
· [Αριθμητικά checks](../../../results/fusion/four_variants_20261116/asm/CHECKS.json)
· [Όλα τα compilations](../../../results/fusion/four_variants_20261116/asm/COMPILE.json)
· [Σύνοψη](../../../results/fusion/four_variants_20261116/asm/SUMMARY.json).

Οι ενεργοί κώδικες είναι στα `LAYOUT/Hx/rvv_asm/`. Όλες οι vector πράξεις
είναι inline RVV assembly. Δεν υπάρχουν RVV intrinsics, vector C types ή
wrappers στα παραγόμενα αρχεία. Το scalar control flow παραμένει C.
Το παλιό `rvv/` και τα U2/U4 διατηρούνται μόνο ως ιστορικό intrinsic pilot.

## Conv και ReLU

Κάθε accumulator μένει σε συγκεκριμένο register σε όλη την διαθέσιμη
c/r/s reduction περιοχή. Τα O loads/stores δεν εκτελούνται σε κάθε MAC.
Στο planar Conv εκπέμπονται `vfmacc.vf`, δύο input streams, slides και
προφόρτωση του επόμενου stream με τον ίδιο scheduler του `tilemind_suite`.

Το ReLU γίνεται **στον ίδιο accumulator**, μετά την ολοκλήρωση της Conv:

```c
asm volatile("vse32.v v0, (%0)" :: "r"(raw_O) : "memory");
asm volatile("vfmax.vf v0, v0, %0" :: "f"(0.0f) : "v0", "memory");
asm volatile("vse32.v v0, (%0)" :: "r"(relu_R) : "memory");
```

Το raw O διατηρείται για backward. Το ReLU χρειάζεται **μηδέν επιπλέον
vector registers** και δεν αλλάζει το Conv register block. Η γεννήτρια
κάνει την ίδια μετατροπή σε H1–H4. Στο ιστορικό unroll pool του peeled NHWC
παράγεται ξανά το R μετά από κάθε διαθέσιμη MAC περιοχή. Στα διορθωμένα
simple αφαιρούνται τα ενδιάμεσα R writes και μένει το τελικό ReLU αφού
ολοκληρωθούν όλες οι partial περιοχές. Οι καταναλωτές βλέπουν την τελική τιμή.

## Ποιους κανόνες εφαρμόζει

Πηγή είναι η τρέχουσα [πολιτική tilemind_suite](../../../conv/minivggnet/_shared/tilemind_suite/README.md)
και οι υπάρχοντες `blocking.py` / `unroll_rvv.py`. Η παλιά πολιτική
28–32 registers / 75% coverage / Un1–2 δεν χρησιμοποιείται για την παραγωγή.

- Όλα τα integer factors, όχι μόνο 2 και 4 ή δυνάμεις του δύο.
- Όλοι οι componentwise-maximal feasible συνδυασμοί, χωρίς pass-count filtering.
- 32 physical vector registers, με LMUL alignment και όλα τα live operand groups.
- Useful LMUL 1/2/4/8: m1 πάντα, μεγαλύτερο m μόνο αν το m/2 δεν καλύπτει το span.
- VLEN 256/512/1024/2048/4096/8192.
- Απαράλλακτα Pluto/TileMind cache tiles. Point factors περιορίζονται στα
  πραγματικά tile extents, με main/cleanup και πλήρη κάλυψη των outputs.
- Χωριστές full-strip και partial-tail φάσεις. Το tail δεν μετρά ως πρόσθετος
  ταυτόχρονος accumulator σε group πλήρων strips. Κανένα vsetvli ανά unrolled strand.
- Δεν σαρώνονται scalar reduction factors που δεν προσθέτουν live accumulators.

| Layout | Output point blocking | SIMD | Conv budget |
|---|---|---|---|
| NCHW | Un × Uk × Uh × Uv | w | LMUL × (Un·Uk·Uh·Uv + 2 input groups) |
| FLAT | Un × Uk × Uv | t | LMUL × (Un·Uk·Uv + 2 input groups) |
| NHWC, retained schedule | Un × Uh × Uw × Uk | ordered c reduction | LMUL × (Un·Uh·Uw·Uk + 4 input groups + 1 product) |

Στο NHWC δεν έγινε interchange σε inner k. Αμφότερα I και W είναι vectors,
άρα χρειάζονται δύο **ζεύγη** buffers για double buffering. Το c strip
χρησιμοποιεί ordered scalar seed· Uv>1 δεν προσθέτει ανεξάρτητο output
accumulator και δεν σαρώθηκε ως ξεχωριστός παράγοντας. Δεν εφαρμόζεται
λανθασμένα ο τύπος A+2 του παλιού output-k SIMD.

## BN και pooling

Τα BN mean/variance έχουν πραγματικά retained scalar seeds σε vector
registers, έναν ανά ανεξάρτητο channel. Η γεννήτρια κρατά την αρχική
n/y/x σειρά με `vfredosum.vs`. Η χωριστή channel περιοχή περιορίζεται από
το cache tile και από A+2 buffers για mean, A+2 buffers+1 scratch για variance.
Στα H2/H3 τα channel tiles 4/8 δίνουν αντίστοιχα μέγιστο channel blocking.
Η fused mean κληρονομεί το διαθέσιμο Conv channel block.

Για να γίνουν κοινά τα ανεξάρτητα Conv output loops χωρίς αλλαγή της BN
άθροισης, οι shared `bn_sum += R` updates μεταφέρονται μετά τους παραγωγούς
του ίδιου register block και εκτελούνται copy-by-copy στην αρχική σειρά.
Οι έλεγχοι περιλαμβάνουν tails και συνδυασμούς n/k/h, όχι μόνο έναν άξονα.

ReLU, BN affine transform και pool/argmax εκπέμπονται επίσης σε assembly.
Τα pointwise loops χωρίς retained partial accumulators δεν προστίθενται
ως πλασματικές accumulator-blocking διαστάσεις. Η ταυτόχρονη χρήση των
προσωρινών τους υπολογίζεται με SSA liveness, ανεξάρτητα από τα Conv/BN
lifetimes. Χρησιμοποιούν auxiliary m1, με masks και δεσμευμένο v0 για merge.
Το sqrtf/finalization παραμένει scalar C, με την υπάρχουσα epsilon αριθμητική.

## Ιστορικοί winners ως controls

Το [ASM_HISTORICAL_CONTROLS.json](ASM_HISTORICAL_CONTROLS.json) κρατά hashes
του measurement CSV, architecture/kernel IDs, factors και παλιούς κύκλους.
Μεταφέρονται στα H2/H3 οι output factors και το σταθερό c exposure:

- NCHW κυρίως Uk7 × Uh4 / m1, και Uk4 × Uh3 / m2 στο V256.
- FLAT Uk8 / m2 και Uk4 / m4, ανά αρχιτεκτονική.
- Το παλιό Pluto FLAT V256 ελέγχεται και από το αρχικό results.tsv.

Αυτά είναι controls ακόμη και όταν δεν είναι maximal στο νέο DB budget.
Ο νέος scheduler έχει δύο streams αντί του παλιού cached-slide budget4.
Οι παλιοί κύκλοι δεν αντιγράφονται ως αποτελέσματα της νέας fused υλοποίησης.
Οι NCHWc/B64 winners έχουν inner k και δεν μεταφέρονται ως δήθεν ισοδύναμοι
στο σημερινό NHWC inner-c schedule.

## Flow και έλεγχοι

```bash
python3 -B experiments/fusion/four_variants_20261116/vectorize.py
python3 -B experiments/fusion/four_variants_20261116/unroll.py --jobs 8
python3 -B experiments/fusion/four_variants_20261116/asm_flow.py controls
python3 -B experiments/fusion/four_variants_20261116/asm_flow.py pilot
python3 -B experiments/fusion/four_variants_20261116/rvv_validate.py prepare --stage asm
```

Οι δύο πρώτες εντολές παράγουν πλέον assembly εξ ορισμού. Το
`--legacy-intrinsics` απαιτείται μόνο για αναπαραγωγή του αποσυρμένου pilot.

Η πλήρης παραγωγή καταγράφεται στο [ASM_ALL.json](ASM_ALL.json) και η
πληρότητα του χώρου στο [ASM_CATALOGUE.json](ASM_CATALOGUE.json).
Το `asm_compile.py` ελέγχει όλα τα πραγματικά C hashes και κάνει compilation
για FPGA lp64/Zve64f και Spike lp64d στον coroni, με dedup μόνο ακριβών C bytes.
Καταγράφει vector spills και scalar stack-access sites χωρίς performance pruning.

Το `rvv_validate.py --stage asm` ελέγχει τις 12 simple βάσεις, πολυδιάστατα
δείγματα και όλα τα historical controls με ανεξάρτητο host oracle/bounds,
δύο ABI compilations και πραγματικό Spike, τρία datasets ανά εκτέλεση.
Host models είναι χωριστά validation artifacts· δεν επιλέγονται για FPGA.
Το compile PASS του πλήρους συνόλου δεν δηλώνεται ως numerical PASS όλων.

Η planar Conv χρησιμοποιεί FMA όπως οι παλιοί kernels. Η BN κρατά ordered
FP32 reductions και χωριστή affine αριθμητική. Η byte-exact επιτυχία στα
τρία datasets δεν υπονοεί γενική bitwise ισότητα FMA με unfused scalar MAC.
Δεν έγινε FPGA execution ή νέα μέτρηση κύκλων.
