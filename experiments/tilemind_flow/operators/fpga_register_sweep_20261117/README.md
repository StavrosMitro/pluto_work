> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Tiled standalone operators: register blocking και FPGA

Scope ενεργού generator: BN1–BN4 (NCHW/NHWC), BN5 (NC), Pool1/Pool2 (NCHW/NHWC).

Η Softmax αφαιρέθηκε από το cases(), το candidates.json και την αυτόματη
παραγωγή RVV. Η ενεργή scalar βάση είναι στο
[operators/minivggnet/softmax](../../../operators/minivggnet/softmax/README.md).
Το επόμενο RVV θα γραφτεί χειροκίνητα μαζί με τον χρήστη από το tiled.c.

Τα READY_softmax_ce*.json, BUILT_softmax_ce*.json και board_softmax_ce*
διατηρούνται ως ιστορικά αποτελέσματα της αποσυρμένης αυτόματης υλοποίησης.
Οι παλιές operator πηγές σώθηκαν εκτός operators στο
[softmax_cleanup_20261117](../softmax_cleanup_20261117/README.md), με SHA256 manifest.

Οι πηγές είναι στο `operators/minivggnet/register_sweep_20261117`. Σε κάθε profile το `simple/simple.c` είναι χωρίς unroll. Τα `unroll_*/kernel.c` είναι register-blocked vector assembly. Το `host_model.c` αποτελεί βοηθητικό μοντέλο της παραγόμενης ακολουθίας και χρησιμοποιείται μόνο για έλεγχο. Το `candidates.json` είναι ο κατάλογος των ενεργών επιλογών· παλαιότερα προσωρινά αρχεία που δεν αναφέρονται εκεί δεν συμμετέχουν.

## Διαδικασία

1. Διατηρούμε το επαληθευμένο tiled schedule του κάθε operator. BN: το stock Pluto maxfuse ανά διάσταση. Pool/Softmax: πρώτα loop reordering και axis discovery, μετά cache tiling. Δεν αλλάζουμε tiles για να χωρέσει unroll.
2. Καθαρίζουμε γνωστά lbv/ubv και το άχρηστο pooling `a>a?a:a`. Κρατάμε τη strict compare/select συμπεριφορά των MAX, το αρχικό tie order, το sentinel και το nonzero-DX += του backward.
3. Simple profiles για VLEN512/1024/2048/4096. VL από το πραγματικό point span, με μία γνωστή διαδρομή ή πραγματικά full/tail blocks. Width>31 χρησιμοποιεί register AVL `vsetvli`, καθώς δεν χωρά σε immediate AVL.
4. Unroll μόνο ανεξάρτητων point outputs ή ανεξάρτητων καναλιών reduction. Δεν unrollάρουμε σειριακές reduction επαναλήψεις δημιουργώντας διαφορετικά partial sums. Τα seeds μένουν σε registers μέχρι να τελειώσει το αντίστοιχο reduction scope.
5. Ανεξάρτητα αποτελέσματα διατηρούνται έως το τέλος του packet πριν τα stores, εφόσον αποδειχθεί ότι τα ενδιάμεσα loads δεν διαβάζουν κάποια εκκρεμή εγγραφή. Υπάρχει ακριβές forwarding Xnorm προς Y. Ο allocator ελέγχει όλες τις live τιμές, masks, seeds, exp scratch και LMUL alignment μέσα στις 32 φυσικές VR. Δεν υπάρχει ελάχιστος στόχος 28 registers ή απαίτηση 75% κάλυψης.
6. LMUL>1 επιλέγεται μόνο αν το προηγούμενο LMUL δεν καλύπτει το πραγματικό vector span. Για Pool/Softmax διατηρείται η componentwise maximal frontier των feasible independent factors. Τα complete SIMD strips και τα tails είναι χωριστά. Δεν υπάρχει τεχνητό overcomputation ή convolution-style double buffering σε pointwise operators.
7. Το BN χρησιμοποιεί μέχρι τρεις structural rays ανά profile: channels, fastest point outputs, balanced channels+points. Αναζητούμε τον μεγαλύτερο feasible βαθμό σε κάθε ray, χωρίς καρτεσιανό γινόμενο επιλογών ανά φάση. Πρόκειται για δηλωμένο pruning, όχι απόδειξη ότι οι άλλες επιλογές είναι πιο αργές. Byte-identical BN1/BN2 και BN3/BN4 κώδικες μοιράζονται sources/images και aliases.
8. Host models: τρία datasets έναντι ανεξάρτητων αρχικών references. Πραγματικό Spike με το κατάλληλο VLEN, δύο ABI builds, έλεγχος μηχανικής assembly για implicit compiler RVV και spills. Το ίδιο audited kernel object συνδέεται στα validation και measurement executables.

## FPGA πρωτόκολλο

Αρχιτεκτονικές: L4_V512, L2_V1024, L4_V2048, L2_V4096, L4_V4096. Το `worker.py` χρησιμοποιεί το πραγματικό `Board` από `fc/minivggnet/fpga_single_sweep/worker.py`, χωρίς αλλαγή του παλαιού worker/queue. Κρατά το κοινό `results/conv/fpga/logs/FPGA_CONTROLLER.lock`.

Ένα dataset0, μία kernel call ανά image. Fenced cycle timer γύρω από ολόκληρη την κλήση. Initialization, reference checking και εκτυπώσεις εκτός timer. Κανονικό startup/exit LLC flush και startup fence.i. Δεν δηλώνεται cold-cache κατάσταση, ούτε υπάρχει warmup. Νέα PL epoch στην πρώτη εκτέλεση κάθε invocation/bitstream, reset/load και πλήρης compressed/raw/DDR image verification σε κάθε image. Timeout 8 s για ολόκληρο το executable, χωρίς retry· reprogram μετά από πέντε συνεχόμενα timeouts. PASS, NUMERICAL_FAIL, TIMEOUT, TRAP χωριστά· INCOMPLETE σταματά τη σάρωση.

Η νέα Softmax+CE καλύπτει όλα τα 32×100 probabilities και logits gradients
και το mean loss. Χρησιμοποιεί approximate FP32 Cephes exp, με tolerance
2e-6 absolute+relative. Η μοναδική διαίρεση ανά sample εκτελείται scalar·
η vector κανονικοποίηση χρησιμοποιεί multiplication. Δεν υπάρχει επιπλέον
Softmax backward. Η παλιά partial-batch backward διατηρείται μόνο ως ιστορικό.

Πηγές πρωτοκόλλου που ελέγχθηκαν: το FC single-sweep README/worker, το πρόσφατο gather-dWeights single-sweep README/worker/prepare/measurement_driver, `docs/conv/FAIR_MEASUREMENTS.md`. Τα παλαιότερα multi-kernel/timeout-retry MD δεν υπερισχύουν του σημερινού πρωτοκόλλου.

## Artifacts και κατάσταση

Τα μεγάλα ELF/raw/compressed binaries παραμένουν στον coroni:
`/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/artifacts/operators/fpga_register_sweep_20261117/<source_sha256>/`.
Τοπικά κρατάμε sources, checks, hashes και raw board logs. Τα byte-identical expected/inputs αρχεία είναι hard links, έπειτα από έλεγχο SHA256.

- `board_pilot/`: ιστορικό πρώτου pilot (προηγούμενη seed-configuration έκδοση). BN και Pool PASS, Softmax TIMEOUT. Η ακριβής πηγή σώζεται στο hash-addressed `inputs/<hash>/source.c`. Δεν συγχέεται με την τελική simple σάρωση.
- `board_simple/`: πραγματική simple σάρωση, live `status.json`, `measurements.csv`, `gNNNN/FINAL.json`, raw `attempt1/result.txt`.
- `READY.json`: συγκεκριμένη pinned ουρά που έλεγξε/χρησιμοποιεί ο worker. Δεν αποτελεί αποτέλεσμα FPGA.
- `BUILT_simple.json`: πραγματικά remote build/Spike/runtime audits των simple images.
- `results/operators/fpga_register_sweep_20261117/HOST_CHECKS*.json`: native host checks.

Μια μέτρηση θεωρείται ολοκληρωμένη μόνο όταν υπάρχει FINAL.json με πραγματικό αποτέλεσμα. Spike PASS και READY δεν παρουσιάζονται ως FPGA PASS.
