# MiniVGGNet: Pluto tiles και multidimensional RVV register blocking

**Τρέχουσα πολιτική: υποχρεωτικό double buffering.**
Η νέα [συλλογή και οι έλεγχοι](../../../../experiments/tilemind/minivgg_double_buffer_20261112/INDEX.md)
έχει δύο input buffers σε όλες τις18 περιπτώσεις, με slides στα planar
stencils όπου υπάρχουν γειτονικά shifted inputs. Τα maximal blocks
υπολογίστηκαν ξανά με το νέο budget και ίδια cache tiles.
Το `run.py` το εφαρμόζει εξ ορισμού· `--legacy-buffering` αναπαράγει την
προηγούμενη πολιτική. Οι παρακάτω παλιότεροι αριθμοί/εκδοχές είναι ιστορικά snapshots.
Το `sp` δηλώνει δύο εναλλασσόμενα input streams με in-place slides και
προφόρτωση της επόμενης γραμμής· το `db` είναι η NHWC εκδοχή.
Στο planar dWeights εκτίθενται δύο reduction iterations (`uph2` ή `upn2`)
και το zero seed επαναχρησιμοποιεί input group μετά τις MACs.
Η τελική επιλογή μεταξύ αρχικού και spill-reduced unroll γίνεται με FPGA
κύκλους, διατηρώντας και τους δύο ως υποψηφίους.

**Νεότερη διόρθωση generator:** τα πλήρη strips και η μερική ουρά παράγονται
σε χωριστές φάσεις, χωρίς vsetvli μέσα στο strip unroll. Στο planar dWeights
ολόκληρη η reduction εκτελείται πρώτα για τα πλήρη strips, μετά για τη μικρή
ουρά, και επαναφέρεται το πλήρες VL πριν από το horizontal sum.
Έξι [review kernels](../../../../results/tilemind/vsetvli_hoist_review/INDEX.md), forward/dInput/dWeights
και των δύο layers, πέρασαν compilation/native/Spike στον coroni.
Η παραγωγή για VLEN512/1024/2048/4096 αναγεννήθηκε χωριστά:
[νέα αρχεία και έλεγχοι](../../../../experiments/tilemind/minivgg_vsetvli_20261112/INDEX.md).
Η παλιά συλλογή διατηρείται ως προηγούμενο snapshot· οι αριθμοί παρακάτω
περιγράφουν εκείνο το snapshot, όχι τη νέα παραγωγή των τεσσάρων VLEN.
Ο αντίστοιχος παλιός generator διατηρείται στο generated `generation_sources/`
για να παραμένει ακριβές το provenance της υπάρχουσας συλλογής.

Η τρέχουσα έκδοση αφορά conv1_1/conv2_1, forward/dInput/dWeights,
NCHW/FLAT/NHWC, FP32 και N=32: 18 περιπτώσεις. Δεν περιλαμβάνει fc2.
Ο [δείκτης αρχείων](../../../../results/tilemind/minivgg_conv1_1_conv2_1_n32/INDEX.md)
και τα manifests κάθε περίπτωσης δείχνουν τα παραγόμενα sources και τους ελέγχους.
Η προηγούμενη συλλογή με έναν output-unroll άξονα διαγράφηκε κατόπιν εντολής.

**Οργάνωση agnostic/dependent:** υπάρχουν128 μοναδικοί κοινοί kernels χωρίς
πρόθεμα `vXXX` και4.446 εξειδικευμένα folders με το προηγούμενο όνομα.
Διαγράφηκαν170 επιπλέον αντίγραφα των κοινών kernels, χωρίς αλλαγή RVV C bytes.
Ο όρος agnostic εδώ αφορά ολόκληρο το υποστηριζόμενο grid256–8192 για σταθερό
LMUL: όλος ο vector άξονας χωρά ήδη στο μικρότερο VLMAX. Δεν πρόκειται για νέο
γενικό runtime-VLMAX generator. Το ×1 από μόνο του δεν επαρκεί για αυτή την
ιδιότητα. Πανομοιότυπες εκδόσεις που ισχύουν μόνο για υποσύνολο του grid
διατηρούνται ως dependent με τα αρχικά τους ονόματα, όπως ζητήθηκε.

Κάθε case έχει `unrolls/kernels.json`, μία εγγραφή ανά πραγματικό kernel folder,
και clickable `unrolls/INDEX.md`. Το `manifest.json` διατηρεί τις4.744 αρχικές
αρχιτεκτονικές καταχωρίσεις για provenance και έλεγχο της πλήρους απαρίθμησης.
Τα κοινά metadata έχουν `vlen=null`, `compatible_vlens` και χωριστό
`useful_lmul_vlens`. Η πολιτική «όλα τα VLEN για agnostic» χρειάζεται να
συμφωνεί με τον προηγούμενο κανόνα χρήσιμου LMUL πριν δημιουργηθεί FPGA run plan.
Το `layout_migration.json` συνδέει τα παλιά ονόματα των validation logs με
τους νέους φακέλους· οι προηγούμενοι αριθμητικοί έλεγχοι διατηρούνται ως evidence.

Η νέα πλήρης παραγωγή περιέχει **4.744 variants / 4.006 διαφορετικά RVV C
sources**. Όλα πέρασαν compilation στον coroni. Πέρασαν69 full-output native
και69 πραγματικά Spike checks σε δείγματα από όλες τις18 περιπτώσεις.
Ελέγχθηκαν η πληρότητα των maximal συνδυασμών, όλα τα source hashes και η
διατήρηση των scalar tile sources/`tile.sizes`. Το φίλτρο επιλογής για εκτέλεση
δεν εφαρμόστηκε στην παραγωγή. [Αναλυτική σύνοψη](../../../../results/tilemind/minivgg_conv1_1_conv2_1_n32/validation_summary.json).

## Τα scripts και τα upstream εργαλεία

| Αρχείο | Ρόλος |
|---|---|
| [kernels.py](kernels.py) | 18 συγκεκριμένα kernel contracts, αρχικό C και ανεξάρτητοι convolution/adjoint checkers |
| [blocking.py](blocking.py) | Όλοι οι feasible και componentwise-maximal συνδυασμοί point-loop και SIMD-strip blocking |
| [unroll_rvv.py](unroll_rvv.py) | Μετασχηματισμός του πραγματικού Pluto AST, SIMD strips, accumulators, slides και loads/MACs/stores |
| [run.py](run.py) | Σύνδεση με τα υπάρχοντα scalar flows, catalogue, pilot και πλήρης παραγωγή |
| [validate.py](validate.py) | Native models, πραγματικό RVV compilation και δειγματοληπτικό Spike |
| [summarize.py](summarize.py) | Έλεγχος πληρότητας της παραγωγής/hashes και clickable indexes ανά περίπτωση |
| [organize.py](organize.py) | Συντηρητική απόδειξη κοινών kernels, ενοποίηση και μετονομασία χωρίς αλλαγή RVV εντολών |
| [check_portable.py](check_portable.py) | Ένα binary ανά επιλεγμένο κοινό kernel σε διαφορετικά VLEN στον Spike |
| [test_blocking.py](test_blocking.py) | Εξαντλητικό μικρό oracle maximality, LMUL, slides fallback και regression για τη σειρά shifted accesses |

Stock Pluto και TileMind παραμένουν αμετάβλητα. Ο δικός μας κώδικας χρησιμοποιεί
την υπάρχουσα [flow.py](../../../../tools/tilemind/flow.py) και αναλύει το πραγματικό τελικό schedule.
**Το cache tiling δεν αλλάζει για χάρη του register blocking.** Οι παραγόμενες
εντολές βασίζονται στις τεχνικές των παλιών batch-tiled generators:

- [dInput select_pool.py](../dinput/select_pool.py),
  [rvv_schedule.py](../dinput/rvv_schedule.py) και
  [pool_emit.py](../dinput/pool_emit.py): πολλοί output άξονες,
  cached slides, load/MAC ordering και γρήγορο AST cloning.
- [dWeights unroll_kernels.py](../dweights/unroll_kernels.py):
  independent output blocks, gradient reuse και forward slide pipeline.
- [input_stationary/ir.py](../../../../lib/conv/ir.py): κοινά AST/affine
  helpers που εισάγονται ως βιβλιοθήκη. Οι παλιοί generators δεν άλλαξαν.

## Κανόνες παραγωγής και επιλογής για εκτέλεση

1. Για κάθε VLEN 256/512/1024/2048/4096/8192 και LMUL 1/2/4/8, το m1 είναι
   επιλέξιμο. Για m>1 απαιτείται `VLMAX(m/2) < πραγματικό vector span`.
2. Σαρώνουμε όλους τους ανεξάρτητους output point loops που δημιουργούν
   επιπλέον accumulators, μαζί με τον αριθμό ταυτόχρονων SIMD strips.
3. Παράγουμε **όλα** τα componentwise-maximal feasible blocks για κάθε
   VLEN/LMUL/access schedule: δεν υπάρχει μεγαλύτερο block που να τα περιέχει
   σε όλους τους άξονες και να χωρά στους 32 physical vector registers.
4. Στο budget μετρούν accumulators, operand buffers, seed και LMUL alignment.
   Το ότι δεν χωρά καμία επέκταση δεν σημαίνει ότι χρησιμοποιούνται ακριβώς32
   registers. Δεν εφαρμόζεται ελάχιστο28 ούτε ελάχιστη κάλυψη75%.
5. Το «μικρότερο factor ανά ίδιο ceil(dimension/factor)» **δεν περιορίζει την
   παραγωγή**. Αφορά μελλοντική επιλογή για εκτέλεση. Τα manifests κρατούν όλους
   τους maximal συνδυασμούς και τα pass counts τους· δεν εκκινείται FPGA sweep.

Οι διαστάσεις είναι εκείνες των point loops μέσα στα υπάρχοντα cache tiles.
Με batch cache tile8, Un<=8, ακόμη και αν το πλήρες N είναι32. Δεν γίνεται
unroll ανάμεσα σε cache tiles. Δεν σαρώνονται reduction factors που μπορούν
να εκτελεστούν με τα ίδια ζωντανά vector groups.

| Layout / pass | Ανεξάρτητοι output point άξονες | SIMD άξονας |
|---|---|---|
| NCHW forward/dInput | n,k,h | w |
| FLAT forward/dInput | n,k | t |
| NHWC forward/dInput | n,h,w | k |
| NCHW/FLAT dWeights | k,c,r,s | w / t, reduction |
| NHWC dWeights | r,s,c | k |

Το SIMD-strip blocking αυξάνει τους accumulators και στις δύο περιπτώσεις:
στο output SIMD κρατά διαφορετικά output vectors, ενώ στο reduction SIMD
κρατά ανεξάρτητα partial vectors που συνδυάζονται στο τέλος.

## Πολλά SIMD strips και ουρές

Για strip unroll S και πλήρες VL=VLMAX, μία ομάδα επεξεργάζεται τις θέσεις
`base+j*VL`, j=0..S-1, με ξεχωριστούς accumulators και βήμα `S*VL`.
Ο S περιορίζεται από τον αριθμό των πραγματικών strips και το register budget.
Δεν παράγεται S>1 όταν ο vector άξονας χωρά ήδη σε ένα strip.

Το υπόλοιπο μπορεί να περιέχει λιγότερα strips ή ένα τελικό μερικό strip.
Το τελευταίο group εκπέμπεται με τις πραγματικές ενεργές lengths ανά strip,
όχι με προσπελάσεις πέρα από το τέλος των arrays. Όταν υπάρχει μόνο μία
ομάδα, εκπέμπεται μία φορά χωρίς περιττό runtime loop.

Στο spatial-reduction dWeights οι accumulators μηδενίζονται στο πλήρες
αρχικοποιημένο VL, τα μικρότερα strips χρησιμοποιούν `tu`, και πριν από κάθε
horizontal sum αποκαθίσταται το αρχικό VL. Το scalar αποτέλεσμα συνδυάζει
όλα τα partial groups. Αυτό αλλάζει τη σειρά FP32 αθροίσεων: τα γενικά float
δεδομένα δεν αναμένεται να είναι bitwise ίδια με sequential scalar reduction.

## Access schedule και θέση εντολών

Στα planar forward/dInput προτιμώνται τα slides με την πλήρη έκθεση των 3×3
filter taps, όπως στα παλιά dInput. Η έκθεση αυτή είναι σταθερή προϋπόθεση του
access schedule, όχι ξεχωριστή reduction-factor αναζήτηση. Αν δεν χωρά η
cached slides οικογένεια, χρησιμοποιούνται compact in-place slides (`sc`)
με ένα προσωρινό group, αντί για loads-only fallback. Στη νέα συλλογή αυτό
διορθώνει 40 FLAT forward/dInput παραλλαγές m8, με ίδια tiles/factors:
[αποτελέσματα](../../../../experiments/tilemind/minivgg_vsetvli_20261112/COMPACT_SLIDES.md).

Στο planar dWeights το output s blocking επιτρέπει slides. Κρατιούνται τα
διαφορετικά dY vectors του output k block και επαναχρησιμοποιούνται μεταξύ
των SIMD strips. Όπου χωρά, εφαρμόζεται forward pipeline με όσα input buffers
απαιτούν τα εκτεθειμένα taps και το επόμενο stream. Διαφορετικά χρησιμοποιούνται
compact in-place slides. Δεν παράγεται ανταγωνιστική loads-only οικογένεια
για LMUL όπου είναι διαθέσιμα τα slides. Οι scalar cleanup περιοχές μπορεί
αναγκαστικά να περιέχουν loads χωρίς slides.

Στο NHWC προτιμάται double buffering. Για να είναι πράγματι ζωντανά και τα δύο
operand groups εκτίθενται δύο διαδοχικές επαναλήψεις της εσωτερικής scalar
reduction, με cleanup. Αυτό δηλώνεται χωριστά ως pipeline unroll. Δεν αποτελεί
ανεξάρτητο sweep reduction factors που δεν αυξάνουν άλλο το vector budget.
Η σειρά είναι `load → πρώτο MAC → επόμενο load → υπόλοιπα MACs`, όταν το
επιτρέπουν οι εξαρτήσεις. Το spatial-reduction MAC χρειάζεται και τους δύο
operands φορτωμένους πριν από την πρώτη πράξη.

Οι accumulators κρατιούνται έξω από τις reductions που επιτρέπει η invariance
των διευθύνσεών τους. Μεταξύ χωριστών reduction cache tiles χρησιμοποιούνται
memory partial sums: bias/zero στην πρώτη, load O στις επόμενες, store στο τέλος
της περιοχής. Το `vsetvli` γίνεται μία φορά όπου το VL είναι σταθερό, αλλιώς
στις αναγκαίες αλλαγές strip length, έξω από την εσωτερική scalar reduction
όπου είναι εφικτό. Δεν έχει αποδειχθεί cycle-optimal placement στον Ara.

## Ονόματα και παραγόμενα αρχεία

Παράδειγμα ονόματος:

`v256_m1_un2_uh2_uw3_ur3_us3_upc2_uvk2_db`

- VLEN256, LMUL1, output factors Un2/Uh2/Uw3.
- Σταθερή έκθεση r3/s3.
- `upc2`: reduction c2 για το double-buffer pipeline.
- `uvk2`: δύο ταυτόχρονα SIMD strips στον k.
- `db`: double buffering. `sl`: cached/pipelined slides, `sc`: compact
  in-place slides για output SIMD, `ld`: loads-only fallback όπου απαιτείται.

Κάθε variant directory έχει `rvv.c`, `host.c` και `metadata.json`.
Το host.c είναι portable μοντέλο των vector πράξεων για ορθότητα, όχι scalar
performance kernel. Το metadata καταγράφει factors, point dimensions, pass
counts, κύριο register budget, peak reserved registers στις emitted περιοχές,
hashes και ξεχωριστή ένδειξη ελέγχου ανά source. Το manifest απαριθμεί όλες
τις παραλλαγές. Οι binaries στοχεύουν τον VLEN του ονόματος και του metadata.

## Διαστάσεις και δεδομένα

| Layer | N | C | K | H=W |
|---|---:|---:|---:|---:|
| conv1_1 | 32 | 3 | 32 | 32 |
| conv2_1 | 32 | 32 | 64 | 16 |

Filter3×3, stride1, padding1. Πηγή διαστάσεων: το MiniVGGNet στα
`/home/stavros/vggnet/kernel/alexnet.h` και Makefile.

Τα MAC arrays ονομάζονται I,W,O. Στο dWeights το W είναι το dY. Στο dInput ο
caller δίνει padded dY και ήδη spatially flipped/channel-transposed weights.
Τα c/k ονόματα στο dInput C είναι τα input/output κανάλια του ίδιου του dInput:
αντιστοιχούν στα K/C, αντίστοιχα, του αρχικού forward layer.
Το NHWC dWeights παράγει RSCK βάρη, τα planar παράγουν KCRS.
Το FLAT έχει padded stream T=H*(H+2), input plane (H+2)^2+2, και μηδενικές
τις δύο επιπλέον dY θέσεις ανά row στο dWeights. Τα packing/flipping και
ReLU/pooling/bias-gradient είναι εκτός αυτών των MAC kernels.

## Παραγωγή και επαλήθευση στον coroni

Οι βαριές εργασίες γίνονται στον coroni, σε χωριστό φάκελο:

`/home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/`

Περιέχει `project/`, απομονωμένο Python3.8 `venv/` (pycparser2.22, SymPy1.13.3),
και ιδιωτικό αντίγραφο των ήδη υπαρχόντων Spike runtime objects στο `runtime/`.
Δεν τροποποιούνται οι υπάρχουσες εγκαταστάσεις των εργαλείων.

Από το `project/`:

```sh
../venv/bin/python -B conv/minivggnet/_shared/tilemind_suite/run.py \
  --out-dir results/tilemind/minivgg_conv1_1_conv2_1_n32 \
  --emit-only --jobs 30
```

Το `--catalogue-only` παράγει μόνο τον κατάλογο παραμέτρων. Το `--pilot`
παράγει περιορισμένο δείγμα. Το `--only` περιορίζει τα cases. Για νέο πλήρες
scalar flow, στο αρχικό workspace με εγκατεστημένα Pluto/TileMind, χρησιμοποιείται
νέο output directory χωρίς `--emit-only`. Το αντίγραφο στον coroni περιέχει
τα ήδη παραγόμενα scalar flows και τα αρχεία που χρειάζεται το επόμενο στάδιο.

```sh
../venv/bin/python -B conv/minivggnet/_shared/tilemind_suite/validate.py \
  --out-dir results/tilemind/minivgg_conv1_1_conv2_1_n32 \
  --ara-root ~/ara_alnet --runtime-dir ../runtime \
  --compile --native --spike --jobs 30 --case-jobs 4 --samples 4 --memory-mib 2048
```

Το compilation καλύπτει όλα τα distinct RVV sources και συνδέεται με κάθε
variant μέσω hashes. Τα native/Spike checks είναι αντιπροσωπευτικά δείγματα,
όχι έλεγχος κάθε source. Ελέγχουν όλες τις εξόδους του πλήρους N=32 kernel
με ανεξάρτητο μαθηματικό checker και μικρά ακέραια FP32 δεδομένα. Το O
δηλητηριάζεται πριν από το native model. Το Spike χρησιμοποιεί τα ανεξάρτητα
ελεγμένα buffers, τον production RVV source και 128MiB simulated DRAM.
Το `--jobs` είναι συνολικό budget child processes. Το `--case-jobs` επιτρέπει
παράλληλα cases και τα δείγματα κάθε case τρέχουν επίσης παράλληλα μέσα στο
μερίδιό του. Με budget30 και4 cases υπάρχουν έως28 compiler processes ή έως16
ταυτόχρονα δείγματα, χωρίς υπέρβαση του συνολικού ορίου. Η προεπιλογή παραμένει1
ώστε να μην εκκινούν μαζικές δουλειές κατά λάθος στο laptop.

Δεν γίνεται εκτέλεση στο FPGA και δεν υπάρχουν cycle/performance αποτελέσματα
γι' αυτή τη νέα συλλογή. Η κατανομή του register budget μεταξύ output axes
και SIMD strips θα συγκριθεί με μετρήσεις σε επόμενο, χωριστό βήμα.

Πρόσθετος έλεγχος portability:4 κοινοί kernels (ένας ανά LMUL), ένα ίδιο
binary ανά kernel, πέρασαν στα VLEN256/512/1024/2048/4096:20 πραγματικοί Spike
έλεγχοι. Το8192 δεν ελέγχθηκε: και οι διαθέσιμες εκδόσεις Spike το απορρίπτουν
(μέγιστο4096). Η συμβατότητα8192 προκύπτει από τον έλεγχο σταθερού AVL,
όχι από εκτέλεση στο Spike. Δεν ελέγχθηκαν αριθμητικά όλοι οι128 κοινοί kernels.
