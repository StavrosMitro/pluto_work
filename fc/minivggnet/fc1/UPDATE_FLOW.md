# FC1: standalone update και fused dWeights + update

2026-11-14. Η παρούσα αναφορά καταγράφει το scalar Pluto → αμετάβλητο TileMind → stock Pluto στάδιο. Δεν παράχθηκαν RVV unrolls ή FPGA executables σε αυτό το στάδιο.

Μεταγενέστερα, κατόπιν νέων εντολών, προστέθηκαν [δύο RVV policies μόνο του standalone update](update/rvv/README.md), με 21/21 Spike profiles PASS και χωρίς unrolling: cache-first `(4096,32)` και vector-aware `(256,512)` με συνεχόμενο πέρασμα μέσα στο tile. Το fused παραμένει scalar-only. Οι παρακάτω native έλεγχοι/audits αφορούν το αρχικό scalar στάδιο· οι νεότεροι έλεγχοι έχουν χωριστή αναφορά.

## Αρχεία

| Περίπτωση | Reference | Τελικό tiled scalar C | Audit |
|---|---|---|---|
| Update με έτοιμο gradient | [input](update/reference/pluto_fc_update_input.c) | [out.c](update/flow/scalar/tiles_256_512/out.c) | [AUDIT.json](update/AUDIT.json) |
| Fused dWeights + update | [input](dweights_update/reference/pluto_fc_dweights_update_input.c) | [out.c](dweights_update/flow/scalar/tiles_256_512_32/out.c) | [AUDIT.json](dweights_update/AUDIT.json) |

Κάθε φάκελος έχει `reference/`, `input.c`, `flow/`, `flow.log` και `AUDIT.json`. Δεν υπάρχει `unrolls/` και οι περιπτώσεις αυτές **δεν προστέθηκαν στο RVV run_plan** των forward/dWeights. Το νεότερο απλό standalone RVV βρίσκεται στο `update/rvv/`, με χωριστό run plan. Για το fused εξακολουθεί να χρειάζεται μελλοντικός RVV generator εφόσον ζητηθεί.

## Πράξη και προέλευση

Επαληθεύτηκαν τα [sgd_step_scalar και sgd_step_vec](../../../networks/minivggnet/src/kernel/train.c:305), οι παράμετροι momentum/weight decay και η [κλήση για FC1](../../../networks/minivggnet/src/kernel/train.c:404).

```text
velocity = 0.9 * old_velocity
           - learning_rate * (d_weights + 0.0005 * old_weights)
velocity = clip(velocity, -1, 1)
weights  = old_weights + velocity
```

Τα `weights`, `velocity`, `d_weights` είναι FP32 `[4096][512]`. Το learning rate παραμένει runtime scalar, αντί να παγώσει στην αρχική τιμή 0.01 του training. Η σειρά των πράξεων ακολουθεί το scalar SGD reference. Το clipping γράφεται ως C ternary αντί για data-dependent `if`, ώστε το SCoP να έχει affine domains. Η προσωρινή μη clipped τιμή γράφεται στο `velocity` και αμέσως μετά περιορίζεται, πριν χρησιμοποιηθεί στο weights update.

Το standalone διαβάζει έτοιμο `d_weights` και το διατηρεί αμετάβλητο. Το fused υπολογίζει πρώτα:

```text
d_weights[k][i] += Σp=0..31 d_output[p][i] * input[p][k]
```

Το μηδενισμό του gradient πριν από κάθε backward step τον κάνει ο caller, όπως στο προηγούμενο plain FC1 dWeights. Ο caller επίσης διατηρεί το velocity μεταξύ training steps. Η fused είσοδος έχει κοινά εξωτερικά `k,i` και εσωτερικό `p` μόνο στο gradient statement· μετά ακολουθούν τα τρία update statements για το ίδιο βάρος. Η μαθηματική fusion έχει δηλωθεί στην είσοδό μας, δεν αποδίδεται σε αυτόματη αναζήτηση fusion του Pluto (`automatic_fusion=false`).

Το scope είναι **ο πίνακας βαρών του FC1**: δεν περιλαμβάνει dBias/bias update, loss, LR scheduler ή SGD άλλων layers. Όπως στο υφιστάμενο plain dWeights, δεν εφαρμόζεται το threshold που παραλείπει πολύ μικρά upstream gradients. Το αρχικό bias update του δικτύου έχει μηδενικό weight decay και δεν συγχωνεύθηκε εδώ.

## Tile sizes και LLC

Budget **2.097.152 bytes**, reserve 0. Τέσσερα bitstreams: L4_V512, L2_V1024, L4_V2048, L2_V4096.

| Περίπτωση | Άξονες | Τελικά sizes | Footprint μοντέλου | Cache tiles |
|---|---|---|---:|---:|
| Standalone update | `(k,i)` | `(256,512)` | 1.572.864 bytes = 1,5 MiB | 16 |
| Fused | `(k,i,p)` | `(256,512,32)` | 1.671.168 bytes = 1,59375 MiB | 16 |

Standalone footprint: `3 × 4 × TK × TI`, για weights, velocity και gradient. Fused: `12×TK×TI + 4×TK×TP + 4×TI×TP`, με επιπλέον input και d_output. Είναι συντηρητικό μοντελοποιημένο working set, όχι μέτρηση LLC ή DRAM traffic. Ο ίδιος πίνακας μετράται μία φορά, ανεξάρτητα από τον αριθμό των reads/writes.

Ο raw upstream solver βρήκε `(4096,32)` στο standalone και `(2048,64,32)` στο fused, με 16 tiles. Ο δικός μας υπάρχων matrix selector εξέτασε τους upstream divisor domains και επέλεξε τα παραπάνω τελικά sizes, με μεγαλύτερο vector tile 512 και επίσης 16 tiles. **Η τελική επιλογή δεν αποδίδεται αυτούσια στον raw solver.** Υπήρχαν 120/119 εφικτοί υποψήφιοι αντίστοιχα. Και στα δύο cases οι 15 επιλέξιμες VLEN/LMUL αντιστοιχίσεις κατέληξαν στο ίδιο scalar C· m8 στο V4096 παραλείπεται επειδή δεν αυξάνει το ενεργό vector μήκος.

Στο fused το `p=32` κρατιέται ολόκληρο. Το update εκτελείται αφού ολοκληρωθεί η reduction του batch, όχι μετά από partial gradient. Το τελικό C έχει εξωτερικό tile loop 16 επαναλήψεων και εσωτερικά 256 rows × 512 columns. Το update γίνεται μία φορά ανά βάρος και ανά κλήση.

## Περιορισμός που αντιμετωπίστηκε στον δικό μας adapter

Το αρχικό flow απαιτούσε την ίδια loop variable σε κάθε statement μιας band και κοινό βάθος για το Pluto vector pragma. Το fused gradient/epilogue δεν έχει το batch loop στα update statements. Επιπλέον, το default intratile optimization μετέφερε το `i` εσωτερικά και προέκυπταν διαφορετικά vector depths μεταξύ reduction και epilogue.

Προστέθηκε η προαιρετική **`--vector-axis i`** στο δικό μας flow. Κρατά τη δοσμένη point-loop σειρά με `--nointratileopt` και χρησιμοποιεί ιδιωτικό marker `#pragma tilemind vector` στο retained C για τον parser. **Αυτός ο άξονας δηλώνεται από εμάς· δεν είναι SIMD νομιμότητα που απέδειξε ή vector pragma που επέλεξε το Pluto.** Εδώ η ανεξαρτησία διαφορετικών `i` προκύπτει από τις προσβάσεις του συγκεκριμένου kernel. Δεν παράγεται RVV.

Ο frontend δέχεται non-common band coordinates μόνο όταν το statement που δεν έχει τον άξονα διαθέτει padded zero coordinate. Τέτοιοι άξονες μπαίνουν αυτόματα στο `keep_whole`. Στην εφαρμογή των tiles ελέγχονται τα variable coordinates, τα zero-padded ολόκληρα extents και η αμετάβλητη point schedule. Τα `0/default` και `zT*` που εισάγει το Pluto για scalar schedule dimensions δεν παρερμηνεύονται ως επιπλέον loop axes.

Οι αλλαγές αφορούν αποκλειστικά [flow.py](../../../tools/tilemind/flow.py), [probe.py](../../../tools/tilemind/probe.py), [frontend.py](../../../tools/tilemind/frontend.py) και [input_parser.py](../../../tools/tilemind/input_parser.py), με regression tests. Δεν τροποποιήθηκε το upstream Pluto ή TileMind. Τα υπάρχοντα forward/dWeights RVV sources FC1 και FC2 ελέγχθηκαν ξανά ως προς τα hashes και παραμένουν ίδια.

## Τι επαληθεύτηκε

- **28/28 tool tests PASS**, περιλαμβανομένου πραγματικού μικρού fused flow από probe μέχρι solver/tiling και native αριθμητικό έλεγχο. Ελέγχεται επίσης η απόρριψη δήλωσης vector axis που λείπει από epilogue statements.
- **8/8 native programs PASS στον coroni**: ανά case ελέγχθηκαν input, effectively untiled Pluto C, normalized retained C και τελικό tiled C.
- Κάθε πρόγραμμα ελέγχθηκε σε τέσσερα datasets, με learning rates `0.01`, `0.25`, `0`, `0.001`, και δύο διαδοχικά steps με διατήρηση velocity.
- Bitwise FP32 σύγκριση όλων των 2.097.152 weights, velocities και gradients ανά step με ανεξάρτητη scalar υλοποίηση. Δεδομένα μη μηδενικά και κλασματικά· ελέγχονται θετικό/αρνητικό clipping και μη clipped αποτελέσματα. Η fused reference reduction υλοποιείται ανεξάρτητα από το generated C.
- Strict native compilation: `-O2 -fno-fast-math -ffp-contract=off -fno-tree-vectorize`.
- **Δεν ελέγχθηκε bitwise ισοδυναμία με το υπάρχον RVV SGD**, το οποίο χρησιμοποιεί fused arithmetic και μπορεί να στρογγυλοποιεί διαφορετικά από το scalar expression. Δεν καταγράφηκε performance αποτέλεσμα.

Ο [checker](../_shared/check_update.py), τα [native reports](../../../results/fc/fc1_update_20261114/CHECKS.json), τα [tool-test αποτελέσματα](../../../results/fc/fc1_update_20261114/tool_tests.log) και τα [source snapshots](provenance/update_flow_20261114/) συνοδεύουν την παραγωγή. Τα native binaries παρέμειναν στον coroni, στο `project/artifacts/fc/fc1_update_20261114`.

Οι τρεις αρχικές απορρίψεις/έλεγχοι που αποκάλυψαν τους περιορισμούς του adapter και η επόμενη διόρθωση ελέγχου scalar placeholders διατηρούνται στα [diagnostics](../../../results/fc/fc1_update_20261114/diagnostics/). Τα ενεργά cases έχουν μόνο την τελική επιτυχή παραγωγή.

## Αναπαραγωγή

Από το workspace root, χρησιμοποιώντας **καινούργιο** output directory:

```bash
/home/stavros/.venvs/tilemind/bin/python tools/tilemind/flow.py \
  --input fc/minivggnet/fc1/update/input.c \
  --function fc1_update_kernel --out-dir /tmp/fc1_update_reproduce \
  --matrix --vlens 512 1024 2048 4096

/home/stavros/.venvs/tilemind/bin/python tools/tilemind/flow.py \
  --input fc/minivggnet/fc1/dweights_update/input.c \
  --function fc1_dweights_update_kernel --vector-axis i \
  --out-dir /tmp/fc1_fused_update_reproduce \
  --matrix --vlens 512 1024 2048 4096
```

Native checker στον coroni, από το project root και με το Python 3.8 περιβάλλον:

```bash
/home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/venv/bin/python \
  fc/minivggnet/_shared/check_update.py --source fc/minivggnet/fc1 \
  --out-dir artifacts/fc/fc1_update_20261114 --jobs 8
```
