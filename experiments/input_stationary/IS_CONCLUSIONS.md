# Input-stationary: συμπέρασμα και τεκμηρίωση για παρουσίαση

Ημερομηνία: 26/10/2026. Προκαταρκτική σύγκριση σε Spike, όχι μετρήσεις FPGA.

## Κεντρικό συμπέρασμα

Στη συγκεκριμένη οικογένεια παραγόμενων RVV kernels, η διατήρηση input για
επαναχρησιμοποίηση σε διαφορετικά output channels δεν ξεπέρασε τα προηγούμενα
καλύτερα unrolled OS kernels ως προς το πλήθος εκτελεσμένων instructions.
Το όφελος στις αναγνώσεις input συνοδεύεται από επιπλέον προσπελάσεις partial
outputs. Στο input-channel SIMD προστίθενται vector reductions και strided
weight loads. Τα προηγούμενα unrolled OS μπορούν ήδη να συνδυάζουν output
retention με input reuse, οπότε οι δύο ιδιότητες δεν είναι αμοιβαία αποκλειόμενες.

Δεν τεκμηριώνεται γενική κατωτερότητα του IS ή συγκεκριμένος FPGA slowdown.
Το αποτέλεσμα αφορά τα schedules, tiles, lowering και επιλογές που εξετάστηκαν.

## Τι συγκρίνουμε

- conv1_2: C=K=32, P=Q=32, φίλτρο3×3.
- conv2_2: C=K=64, P=Q=16, φίλτρο3×3.
- Spike VLEN256 και4096, ένα integer dataset, πλήρης elementwise reference.
- Η αρχική συλλογή έχει8.138 νέες πηγές, όλες PASS και στα δύο VLEN
  (16.276 numerical checks). Δεν είναι όλες τελικά IS:168 έγιναν πλήρες OS.
- Ο παρακάτω πίνακας επιλέγει μόνο την κατηγορία με αποδεδειγμένο input reuse
  μεταξύ output-channel iterations (`scope=input_reuse_proven`). Δεν χρησιμοποιεί
  ως IS τους γενικούς νικητές που έγιναν OS.
- OS baseline: καλύτερο προηγούμενο NCHW OS ή register-blocked NCHWc OS.
  Για NCHWc χρησιμοποιούνται db variants και το καταγεγραμμένο LMUL eligibility.
- Μετρήθηκαν δυναμικά loads/stores σε32 επιλεγμένα kernel/VLEN ζεύγη.

## Instructions των καλύτερων IS περιπτώσεων έναντι προηγούμενου OS

Οι τιμές είναι εκατομμύρια retired instructions μέσα στο kernel body,
στρογγυλοποιημένες σε3 δεκαδικά. Ο λόγος υπολογίζεται από τα ακριβή counts.
Δεν είναι λόγος χρόνων ή FPGA cycles. Η κατάταξη έγινε από το κύριο Spike
instruction study και τα επιλεγμένα σώματα επαναμετρήθηκαν με profiling.

| Διαδρομή | Layer | VLEN256: IS / OS | IS/OS | VLEN4096: IS / OS | IS/OS |
|---|---|---:|---:|---:|---:|
| NCHW, spatial SIMD | conv1_2 | 2.219 / 0.763 | 2.91× | 2.219 / 0.659 | 3.37× |
| NCHW, spatial SIMD | conv2_2 | 4.206 / 1.373 | 3.06× | 4.206 / 1.340 | 3.14× |
| NCHWc/NHWC, output-channel SIMD | conv1_2 | 1.647 / 0.846 | 1.95× | 1.647 / 0.662 | 2.49× |
| NCHWc/NHWC, output-channel SIMD | conv2_2 | 1.517 / 0.530 | 2.86× | 1.456 / 0.326 | 4.47× |
| NHWC, input-channel SIMD | conv1_2 | 3.164 / 0.846 | 3.74× | 2.937 / 0.662 | 4.44× |
| NHWC, input-channel SIMD | conv2_2 | 1.537 / 0.530 | 2.90× | 1.435 / 0.326 | 4.40× |

Συνολικά:1.95–4.47× περισσότερες instructions στις επιλεγμένες IS περιπτώσεις.
Τα ακριβή counts και kernel names υπάρχουν στο
[best_cases/comparisons.csv](../../results/conv/input_stationary/spike/best_cases/comparisons.csv).

**Layout:** με B=C=K το NCHWc είναι NHWC, όχι διαφορετικό layout. Όλες οι
NCHWc περιπτώσεις του πίνακα έχουν B=C=K, εκτός από το καλύτερο IS
output-channel SIMD του conv2_2 στο VLEN256: εκεί B=32 ενώ C=K=64.
Το OS baseline αυτής της περίπτωσης έχει B=64. Επομένως αυτή η γραμμή είναι
σύγκριση καλύτερων configurations της οικογένειας, όχι αυστηρά ίδιο layout.

## Ποιοτική εξήγηση από τις διαστάσεις και τον vector άξονα

Για FP32, batch1 και φίλτρο3×3, χωρίς padding στα C/K:

| Μέγεθος | conv1_2 | conv2_2 |
|---|---:|---:|
| Input, πραγματικά στοιχεία | 32×32×32 =32,768 | 64×16×16 =16,384 |
| Input χωρίς / με χωρικό padding | 128 /144.5 KiB | 64 /81 KiB |
| Output | 32×32×32 =128 KiB | 64×16×16 =64 KiB |
| Weights | 32×32×3×3 =36 KiB | 64×64×3×3 =144 KiB |
| Contributions ανά output, C×3×3 | 288 | 576 |
| Συνολικά MACs, K×P×Q×C×3×3 | 9,437,184 | 9,437,184 |

Στο conv2_2 ο output tensor έχει τα μισά στοιχεία, αλλά κάθε στοιχείο χρειάζεται
διπλάσιες contributions. Έτσι η συνολική αριθμητική εργασία παραμένει ίδια.
Τα weights εκεί είναι μεγαλύτερα από το input· δεν ισχύει γενικά ότι ο input
tensor είναι πολύ μεγαλύτερος και επομένως πρέπει να προτιμηθεί IS.

**Το output είναι κατάσταση που πρέπει να διατηρηθεί, όχι απλώς μια τελική
εγγραφή.** Κάθε output αθροίζει288 ή576 όρους. Το OS κρατά ένα μικρό output
tile σε registers σε όλο το reduction και γράφει το τελικό αποτέλεσμα μία φορά.
Δεν χρειάζεται να χωρά ολόκληρος ο output tensor στους registers.

**Το εξετασμένο IS επαναχρησιμοποιεί input μεταξύ K output channels για
σταθερό filter tap και θέση.** Στην πλήρως streaming εκδοχή, κάθε contribution
ενημερώνει partial outputs στη μνήμη. Αν όλες οι contributions γράφονται χωριστά,
οι output writes είναι36 MiB σε καθένα από τα layers, έναντι128 KiB και64 KiB
τελικών output writes για πλήρες OS. Προστίθενται partial output reads35.875
και35.9375 MiB αντίστοιχα. Αυτά είναι υπολογισμένα tensor-access payloads του
συγκεκριμένου streaming σχήματος, όχι μετρημένο DRAM traffic ή καθολικό κόστος IS.
Blocking/ομαδοποίηση contributions μπορεί να μειώσει αυτά τα ποσά.

**Οι registers περιορίζουν την ταυτόχρονη πλήρη επαναχρησιμοποίηση.** Στο
NCHW με spatial SIMD, η πλήρης input reuse σε όλα τα K channels μαζί με πλήρες
output retention θα απαιτούσε32 ή64 output vector accumulators ανά spatial
strip, συν input temporaries. Ακόμη και στο LMUL1, οι32 physical vector
registers δεν αρκούν για αυτό το πλήρες channel tile. Με μεγαλύτερο LMUL το
όριο είναι αυστηρότερο. Η πρακτική λύση είναι μικρότερα output-channel tiles:
κρατάμε μερικούς accumulators και επαναχρησιμοποιούμε κάθε input μεταξύ τους.
Αυτό είναι ο συνδυασμός που αξιοποιούν ήδη τα unrolled OS kernels, με τίμημα
ότι το input επαναφορτώνεται για επόμενα channel tiles.

**Στο NHWC output-channel SIMD το input reuse υπάρχει ήδη μέσα στην FMA.**
Για σταθερό input channel και filter tap, ένα scalar input πολλαπλασιάζεται με
vector weights και ενημερώνειVL διαφορετικά output channels με `vfmacc.vf`.
Το scalar input επομένως δεν σημαίνει ένα μόνο χρήσιμο MAC ανά load. Με
VLEN256 τα32/64 channels χωρούν σε ένα strip με LMUL4/8· με VLEN4096 χωρούν
με LMUL1, αφήνοντας περισσότερα vector groups για spatial accumulators.
Το dynamic strip-mining επιτρέπει και μικρότερα LMUL με περισσότερα strips.
Η καλύτερη πρακτική επιλογή εξαρτάται και από το διαθέσιμο register blocking.

**Στο input-channel SIMD τα vector elements είναι όροι του ίδιου output.**
Χρειάζεται reduction πριν προκύψει scalar output sum. Επιπλέον, με το υπάρχον
W[r][s][cc][kk], τα weights είναι συνεχόμενα κατά kk, ενώ η πρόσβαση κατά cc
έχει strideK×4 bytes όταν B=C=K (128/256 bytes στα δύο layers). Πρόκειται για
κόστος αυτής της επιλογής SIMD/layout, όχι εγγενές χαρακτηριστικό κάθε IS kernel.

Το συνολικό μέγεθος των tensors δεν αποδεικνύει μόνο του υπεροχή OS. Για
εσωτερικό input pixel, το μέγιστο reuse στο πλήρες convolution είναι έως9K,
ενώ το output συγκεντρώνει9C όρους. Εδώ C=K. Το εξετασμένο IS κρατά το input
για channels ενός συγκεκριμένου tap, όχι κατ' ανάγκη για όλα τα9 επικαλυπτόμενα
παράθυρα. Επομένως το αποτέλεσμα ερμηνεύεται από το πραγματικό reuse scope,
το SIMD mapping και το register budget, όχι μόνο από το μέγεθος input/output.

**Διατύπωση με διαστάσεις για παρουσίαση:**

> Κάθε output των δύο layers απαιτεί288 και576 contributions αντίστοιχα.
> Η διατήρηση ενός μικρού output tile σε registers αποφεύγει την επαναλαμβανόμενη
> αποθήκευση αυτής της κατάστασης. Αντίθετα, το streaming input-reuse σχήμα
> μειώνει τις input αναγνώσεις, αλλά μεταφέρει μέρος της συσσώρευσης στη μνήμη.
> Η πλήρης διατήρηση32 ή64 NCHW output-channel accumulators μαζί με το input
> δεν χωρά στο διαθέσιμο vector register file, οπότε απαιτείται συμβιβασμός
> μέσω blocking. Τα unrolled OS ήδη κρατούν μικρότερο output tile και
> επαναχρησιμοποιούν inputs μεταξύ των accumulators του. Στο NHWC,
> output-channel SIMD αξιοποιεί επιπλέον το ίδιο scalar input σεVL outputs
> μέσα σε μία FMA. Αυτές οι ιδιότητες αιτιολογούν το χαμηλότερο instruction
> cost των συγκεκριμένων OS υλοποιήσεων, χωρίς να αποκλείουν καλύτερα IS
> ή hybrid schedules και χωρίς να προβλέπουν άμεσα FPGA cycles.

## Γιατί η μείωση input reads δεν αρκεί

Για δύο νέες NCHW εκδοχές του conv1_2, VLEN256/LMUL4, ο ανεξάρτητος
semantic RVV model καταγράφει:

| Tensor operation, σε FP32 στοιχεία | IS με input reuse | OS με πλήρες output retention |
|---|---:|---:|
| Input reads | 294,912 | 9,437,184 |
| Partial output reads | 9,404,416 | 0 |
| Output writes | 9,437,184 | 32,768 |
| MAC elements | 9,437,184 | 9,437,184 |

Εδώ το IS μειώνει τα input reads κατά32×, αλλά αυξάνει τα output writes
κατά288× (=32 input channels ×9 taps) και χρειάζεται partial output reads.
Πρόκειται για σύγκριση συγκεκριμένων νέων variants, όχι του IS με το καλύτερο
παλιό unrolled OS. Τα τελευταία ήδη επαναχρησιμοποιούν inputs με register blocking.
Τα counts είναι model tensor accesses, όχι μετρημένα cache misses ή DRAM traffic.

Οι αντίστοιχες πηγές είναι `is_nchw_conv1_2_scheduled_full_u1_m4_ld`
και `is_nchw_conv1_2_scheduled_channel_u1_m4_ld`.
Πρωτογενή στοιχεία: [semantic_traffic.csv](../../results/conv/input_stationary/semantic_traffic.csv), VLEN256.

## Δυναμικά loads/stores: conv1_2, VLEN256

Ο παρακάτω πίνακας προέρχεται από πραγματική εκτέλεση Spike με PC histogram
και actual-VL counters, για το καλύτερο proven-input-reuse kernel ανά διαδρομή
και τα προηγούμενα καλύτερα OS. Κάθε scalar/vector memory instruction μετρά
ως μία· περιλαμβάνονται bias και stack accesses του kernel, όχι reference,
packing ή έλεγχος αποτελεσμάτων.

| Kernel category | Load instructions | Store instructions | Load bytes | Store bytes |
|---|---:|---:|---:|---:|
| NCHW IS | 605,421 | 299,123 | 40,032,104 | 37,782,424 |
| NCHW OS | 361,377 | 1,467 | 9,448,712 | 134,616 |
| NHWC IS, output-channel SIMD | 608,267 | 18,443 | 41,287,768 | 2,359,384 |
| NHWC IS, input-channel SIMD | 604,205 | 294,993 | 40,149,352 | 1,180,296 |
| NHWC OS, register blocking | 371,821 | 2,543 | 10,673,000 | 143,224 |

Το συνολικό store count δεν ισούται με tensor output writes, λόγω διαφορετικού
scalar/vector πλάτους και compiler spills. Bytes σημαίνει architectural payload
(actual active VL ×4 για vector accesses), όχι cache-line/AXI traffic.
Αναλυτικά και για τα δύο layers/VLEN:
[best_cases/measurements.csv](../../results/conv/input_stationary/spike/best_cases/measurements.csv).

## Περιορισμοί της ερμηνείας

### Δημοσιευμένο παράδειγμα όπου IS υπερτερεί OS

Το [CADOSys, GLSVLSI2025, Figure2](https://ut-sysml.ece.utexas.edu/publications/prints/glsvlsi2025_li.pdf)
συγκρίνει IS/OS/WS στο πρώτο convolution του ResNet-18 σε προσομοίωση spatial
accelerator με διαφορετικές caches. Με512KB LRU, το IS έχει μικρότερη latency
από το OS. Με πολύ μεγαλύτερη/ιδανική cache η κατάταξη αλλάζει. Το παράδειγμα
δείχνει εξάρτηση από hardware/memory hierarchy, όχι εγγυημένο IS πλεονέκτημα
στο RVV ή σε κάθε υλοποίηση αυτού του layer. Η Figure2 ελέγχθηκε οπτικά.

Η [τυπική ResNet υλοποίηση του TorchVision](https://github.com/pytorch/vision/blob/main/torchvision/models/resnet.py)
έχει πρώτο convolution C=3,K=64,7×7,stride2,padding3. Για input224×224,
output112×112 και147 contributions ανά output. Τα συγκεκριμένα μεγέθη δεν
αποτελούν από μόνα τους εξήγηση του νικητή του CADOSys χωρίς το cache mapping.

Για το δικό μας3×3 RVV πλαίσιο, υποψήφιο πείραμα είναι το VGG-16 conv1_1:
C=3,K=64,H=W=P=Q=224,3×3,stride1,padding1,27 contributions ανά output,
έναντι288/576 των τωρινών layers. Τα χαρακτηριστικά του τεκμηριώνονται στο
[VGG paper, Table1 και §2.1](https://arxiv.org/pdf/1409.1556).
Το μικρότερο reduction και K≫C αποτελούν αιτιολόγηση για δοκιμή, όχι
απόδειξη ότι IS θα κερδίσει: το unrolled OS εξακολουθεί να αξιοποιεί input reuse.
Αυτό το layer δεν έχει παραχθεί ή μετρηθεί στη συγκεκριμένη μελέτη.

### Όρια της τωρινής μελέτης

Το ελεύθερο Pluto scheduling και το δικό μας lowering επέτρεπαν OS convergence.
Οι γενικοί νέοι νικητές NCHW και output-channel SIMD είναι OS και εξαιρούνται
από την IS σύγκριση παραπάνω. Το unroll μόνο του δεν ορίζει stationarity.
Ξεχωριστά matched-tile controls έδειξαν πλήρες output retention ακόμη και με
actual spatial unroll4: πρόκειται για δυνατότητα συνδυασμού των reuse patterns.

Οι3.488 Pluto εντολές της νέας παραγωγής δεν είχαν `--rar`. Δεν έχει ελεγχθεί
αν η προσθήκη του αλλάζει τα schedules. Το `--rar` δεν είναι εγγύηση IS.
Εξετάστηκε συγκεκριμένο πεπερασμένο grid, όχι κάθε δυνατός IS/hybrid scheduler.

Υπάρχει και κόστος lowering: σε απομονωμένο control του conv1_2, LMUL1,
B16, actual P-unroll4, η κοινή χρήση ίδιου weight vector στο output-SIMD
μείωσε τις instructions περίπου15% και τα load bytes66–70%, με ίδιο αποτέλεσμα
και ίδιους dynamic vector-math counts. Αυτό είναι διάγνωση γεννήτριας,
όχι νέο βελτιστοποιημένο IS αποτέλεσμα ή μετρημένο FPGA speedup. Άρα οι
διαφορές των νικητών δεν αποδίδονται αποκλειστικά στην ονομασία του dataflow.
Πηγή: [matched_controls/RESULTS.md](spike/matched_controls/RESULTS.md).

Το Spike είναι functional simulator: retired instructions δεν μοντελοποιούν
Ara lanes, memory latency ή overlap. Δεν προκύπτουν FPGA speedups/slowdowns.
Η numerical validation αφορά τα καθιερωμένα integer benchmark inputs· το
input-channel SIMD αλλάζει τη δομή FP32 multiply/reduction, οπότε δεν
ισχυριζόμαστε bitwise ισότητα για αυθαίρετα floating-point δεδομένα.

## Προτεινόμενη διατύπωση για καθηγητή

> Διερευνήθηκε η επαναχρησιμοποίηση input μεταξύ output channels σε RVV
> convolution kernels για δύο layers και VLEN256/4096. Η ταξινόμηση IS/OS
> έγινε από την τελική διάρκεια ζωής των δεδομένων και τις προσπελάσεις,
> καθώς μέρος των schedules που ξεκίνησαν από IS πηγή μετατράπηκε σε OS.
> Μεταξύ των εξετασμένων kernels που διατηρούν αποδεδειγμένα input reuse,
> οι καλύτερες περιπτώσεις χρειάστηκαν1.95–4.47× περισσότερες retired
> instructions από τα προηγούμενα καλύτερα unrolled OS. Η διατήρηση input
> μείωσε τις input αναγνώσεις, αλλά στις συγκεκριμένες υλοποιήσεις συνοδεύτηκε
> από επαναλαμβανόμενες προσπελάσεις partial outputs και, για input-channel
> SIMD, επιπλέον reductions και strided weight loads. Τα αποτελέσματα ευνοούν
> την πλήρη διατήρηση outputs με παράλληλη αξιοποίηση input/weight reuse
> μέσω register blocking. Το συμπέρασμα αφορά τις εξετασμένες υλοποιήσεις
> και το instruction cost στο Spike, όχι καθολική υπεροχή του OS ούτε
> αντίστοιχο λόγο κύκλων ή χρόνου στο FPGA.
