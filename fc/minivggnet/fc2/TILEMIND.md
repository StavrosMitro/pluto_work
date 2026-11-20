# FC2 MiniVGGNet: Pluto → TileMind → Pluto → RVV

**Νεότερη κατάσταση:** [ολοκληρώθηκε το build των τελικών FPGA measurement binaries και ο worker](../fpga_single_sweep/READINESS.md). Η παρακάτω αναφορά καταγράφει το προγενέστερο στάδιο παραγωγής kernels/offline checks. Η σάρωση στο FPGA δεν έχει ξεκινήσει.

2026-11-14. Forward και dWeights, **512→100, batch32, FP32**, για την full / CIFAR-100 διαμόρφωση.

**Έτοιμα:** 26 διαφορετικοί RVV kernels και 38 αντιστοιχίσεις στα τέσσερα bitstreams. Όλες οι 38 αντιστοιχίσεις πέρασαν host και Spike, με δύο datasets και όλα τα outputs. Όλα τα 26 sources μεταγλωττίστηκαν με FPGA ABI. **Δεν έγινε FPGA εκτέλεση, νέα μέτρηση χρόνων ή παραγωγή FPGA measurement binaries.**

## 1. Πού είναι οι κώδικες

| Pass | Reference input | Τελικό Pluto C | Όλα τα unrolls |
|---|---|---|---|
| Forward | [pluto_fc_forward_input.c](fwd/reference/pluto_fc_forward_input.c) | [out.c](fwd/flow/scalar/tiles_32_512_100/out.c) | [13 RVV kernels](fwd/unrolls/INDEX.md) |
| dWeights | [pluto_fc_dweights_input.c](dweights/reference/pluto_fc_dweights_input.c) | [out.c](dweights/flow/scalar/tiles_512_32_100/out.c) | [13 RVV kernels](dweights/unrolls/INDEX.md) |

Παραδείγματα με row×6, SIMD-strip×5, reduction pipeline×2, LMUL1, VLEN512:

- [Forward RVV](fwd/unrolls/v512_m1_ui6_uvp5_uj2_db/rvv.c)
- [dWeights RVV](dweights/unrolls/v512_m1_uk6_uvi5_up2_db/rvv.c)
- [VLEN-agnostic forward, row×30, ένα strip](fwd/unrolls/m1_ui30_uvp1_uj2_db/rvv.c)

Το [κοινό unroll.py](../_shared/unroll.py) χρησιμοποιείται με `--layer fc2`. Τα [run_plan.csv](run_plan.csv) και [run_plan.json](run_plan.json) καταγράφουν όλες τις αντιστοιχίσεις και τα source hashes.

## 2. Πώς επιβεβαιώθηκαν οι διαστάσεις και τι υπολογίζεται

Το [τρέχον network build](../../../networks/minivggnet/build.sh) ορίζει `FC1_LAYER=512` και `OUT_LAYER=100`. Η [δημιουργία του δικτύου](../../../networks/minivggnet/src/main.c) αντιστοιχίζει `fc2.in_units=FC1_LAYER` και `fc2.out_units=OUT_LAYER`. Το 100 προέρχεται από CIFAR-100· δεν χρησιμοποιήθηκε η εναλλακτική CIFAR-10 διάσταση 10. Το batch32 διατηρεί το scope της standalone FC1 μελέτης.

Οι reference wrappers επαναχρησιμοποιούν την ίδια υπάρχουσα FC μαθηματική πράξη, με νέες διαστάσεις και ονόματα συναρτήσεων:

```text
forward: c[n][p] = bias[p] + Σj a[n][j] * b[j][p]
         a[32][512], b[512][100], c[32][100]

dWeights: d_weights[k][p] = Σn input[n][k] * d_output[n][p]
          input[32][512], d_output[32][100], d_weights[512][100]
```

Τα weights και dWeights έχουν layout `[in][out]`, με contiguous vector άξονα 100. Δεν γίνεται transpose του input σε ξεχωριστό buffer. Δεν περιλαμβάνονται softmax/loss, dBias, threshold μικρών gradients, clipping ή SGD/momentum update. Το forward διατηρεί την υπάρχουσα bias-seeding πολιτική του FC1, με την ίδια επισήμανση για διαφορετική σειρά στρογγυλοποίησης από bias-add μετά το GEMM σε γενικά πραγματικά δεδομένα.

## 3. Η ίδια πραγματική ροή

Έγινε preprocessing των wrappers και ακολουθήθηκε το ίδιο [FC1 flow](../fc1/TILEMIND.md): full-extent Pluto probe, retained C/vector pragma, νέα band discovery, δικό μας LLC-byte config, αμετάβλητος TileMind, επιλογή ανά VLEN/LMUL και τελικό stock Pluto με `tile.sizes`.

Χρησιμοποιήθηκαν **2.097.152 bytes LLC budget**, reserve fraction0, μόνο VLEN512/1024/2048/4096. Δεν εφαρμόστηκαν upstream patches ούτε νέο αυτόματο tiling μοντέλο μέσα στο Pluto.

| Pass | Original band axes | Sizes στην ίδια σειρά | Vector tile | Model footprint | Cache tiles |
|---|---|---|---:|---:|---:|
| Forward | `(i,j,p)` | `(32,512,100)` | 100 | 283.136 bytes | 1 |
| dWeights | `(k,p,i)` | `(512,32,100)` | 100 | 283.136 bytes | 1 |

Και στα δύο προβλήματα υπήρχαν 540 εφικτοί συνδυασμοί από τους upstream divisor domains. Ο solver έδωσε Optimal, με ένα cache tile. Η εφαρμογή των sizes, η band και ο vector άξονας ελέγχθηκαν στα τελικά Pluto logs.

### Γιατί δεν βλέπουμε εξωτερικά tile loops

Ολόκληρη η κύρια πράξη χωρά στο μοντέλο της LLC:

```text
input 32×512×4   =  65.536 bytes
weights 512×100×4= 204.800 bytes
output 32×100×4  =  12.800 bytes
σύνολο             283.136 bytes = 276,5 KiB
```

Στο dWeights αλλάζουν οι ρόλοι των πινάκων, αλλά το άθροισμα είναι ίδιο. Το bias400 bytes δεν περιλαμβάνεται στο affine MAC footprint του μοντέλου. Τα bytes είναι μοντελοποιημένο footprint, όχι hardware μέτρηση LLC residency ή DRAM traffic.

Το TileMind επέλεξε πλήρη extents, άρα τα εξωτερικά tile loops θα είχαν μία μόνο επανάληψη και το stock Pluto τα αφαιρεί. **Το effectively untiled τελικό scalar C είναι εδώ το αναμενόμενο αποτέλεσμα του flow.** Δεν επιβλήθηκε μικρότερο tile μόνο για να φαίνονται `tile` loops.

Παραμένει register blocking στα point loops. Δεν αλλάζει το cache budget ή τα επιλεγμένα sizes.

## 4. VLEN/LMUL και ο vector άξονας 100

Η επιλογή εξετάζει ξανά όλο το εφικτό pool. Το vector tile100 είναι το πραγματικό extent του FC2· δεν αντιγράφεται το 512 του FC1 και δεν γίνεται τεχνητό padding στα 128/512 για ευκολότερο vectorization.

| Bitstream | Επιλέξιμα LMUL | Ονομαστικό main VL και υπόλοιπα στοιχεία |
|---|---|---|
| L4_V512 | m1,m2,m4,m8 | 16+tail4,32+tail4,64+tail36,100 ολόκληρος άξονας |
| L2_V1024 | m1,m2,m4 | 32+tail4,64+tail36,100 ολόκληρος άξονας |
| L4_V2048 | m1,m2 | 64+tail36,100 ολόκληρος άξονας |
| L2_V4096 | m1 | 100 ολόκληρος άξονας |

Οι τιμές main VL είναι `min(100,VLMAX)` του μοντέλου, όχι μετρημένοι CSR αριθμοί από FPGA. Το agnostic source χρησιμοποιεί το πραγματικό VL που επιστρέφει το `vsetvli` και υπολογίζει δυναμικά το υπόλοιπο.

Ένα ολόκληρο vector100 στοιχείων μπορεί να χρησιμοποιεί group με VLMAX128. Αυτό δεν σημαίνει 100% χρήση της element capacity του group. Παραμένει επιλέξιμο όταν το μισό LMUL δεν καλύπτει ακόμη τον άξονα, ενώ μεγαλύτερα LMUL που δεν προσφέρουν αύξηση ενεργού μήκους παραλείπονται. Το m1 παραμένει πάντα επιλέξιμο.

Η matrix επιλογή έδωσε 10 selected profiles και 6 skipped ανά pass. Δεν εφαρμόστηκε φίλτρο 75% κάλυψης ή ελάχιστων 28 registers.

## 5. Επέκταση του υπάρχοντος unroll script για τις ουρές

Το κοινό [unroll.py](../_shared/unroll.py) εξακολουθεί να διαβάζει τα πραγματικά τελικά Pluto loops και να παράγει output-stationary row×strip blocking, με δύο shared operand buffers και όριο:

```text
(row factor × strip factor +2) × LMUL ≤32 physical vector registers
```

Τα strip-unroll factors εφαρμόζονται στα πλήρη strips της κύριας φάσης. Το τελευταίο μερικό element strip εκτελείται ξεχωριστά. Δεν αναμειγνύουμε διαφορετικά VL μέσα στον MAC loop ενός register block.

Παράδειγμα width100, VL16, strip×5:

1. Ένα unrolled group5 strips καλύπτει 80 στοιχεία.
2. Cleanup ενός πλήρους strip καλύπτει τα 80..95.
3. Μετά από την κύρια φάση για όλες τις rows, ένα τελικό `vsetvli` θέτει VL4.
4. Η τελευταία φάση υπολογίζει μόνο τα 96..99, χωρίς over-read, over-store ή overcomputation πέρα από την πραγματική vector διάσταση.

Η τελευταία φάση επαναλαμβάνει τα ίδια point/cache-loop bounds μόνο για τις τελευταίες vector θέσεις. Δεν αλλάζει τα cache sizes. Το tail seeding/load/store χρησιμοποιεί το μικρότερο VL και ο output-stationary accumulator παραμένει μέσα στη reduction.

Υπάρχει ένα αρχικό `vsetvli` και ένα **υπό συνθήκη τελικό**, έξω από όλα τα MAC/strip loops. Όταν δεν υπάρχει ξεχωριστό element tail, το δεύτερο δεν εκτελείται. Δεν προστέθηκε restore σε full VL στο τέλος, επειδή δεν ακολουθούν άλλα full strips στο ίδιο kernel.

Τα bias/zero seeds, row cleanup και reduction partial-sum reloads εξακολουθούν να λειτουργούν. Οι vector clobbers καλύπτουν τα πλήρη LMUL groups. Η στρατηγική παραμένει double buffering με `vle → MAC → vle → MAC`, όχι loads όλων των operands πριν από τις πράξεις.

Η νέα παράμετρος `--layer fc2` αλλάζει το namespace των entry functions. Το default `--layer fc1` και το παλιό positional CLI διατηρούνται. Ο [checker](../_shared/check_tilemind.py) διαβάζει πλέον τις διαστάσεις από τα generated array headers και ο [check_driver.c](../_shared/check_driver.c) είναι παραμετρικός στα batch/input/output sizes.

## 6. Κώδικες και αντιστοιχίσεις

| Bitstream | Forward | dWeights | Σύνολο entries |
|---|---:|---:|---:|
| L4_V512 | 11 | 11 | 22 |
| L2_V1024 | 5 | 5 | 10 |
| L4_V2048 | 2 | 2 | 4 |
| L2_V4096 | 1 | 1 | 2 |
| **Σύνολο** | **19** | **19** | **38** |

Ανά pass υπάρχουν **13 physical RVV sources:4 agnostic και 9 dependent**. Σύνολο 26. Τα agnostic διατηρούνται μία φορά, χωρίς `vXXX`, και εκτελούνται μόνο στα επιλέξιμα profiles του run plan. Η λειτουργική συμβατότητα δεν παρακάμπτει το useful-LMUL pruning.

Όλοι οι componentwise-maximal συνδυασμοί row×main-full-strip παράγονται με την παραπάνω separate-tail στρατηγική. Η tail cleanup δεν απαιτείται να είναι από μόνη της maximal block. Δεν απορρίπτονται υποψήφιοι επειδή δεσμεύουν λιγότερους από 28 registers, έχουν row/strip υπόλοιπο ή ενδέχεται να έχουν scalar spills.

## 7. Τι επαληθεύτηκε

| Έλεγχος | Αποτέλεσμα |
|---|---|
| Stock-Pluto/TileMind flow, budget/band/sizes/vector axis | Και τα δύο passes PASS |
| Generator boundary tests | 9/9 PASS |
| Πραγματικά scalar Pluto outputs | 2/2 cases PASS, δύο datasets |
| Host emulation | 38/38 architecture entries PASS, δύο datasets |
| Πραγματικό RVV σε Spike | 38/38 architecture entries PASS, δύο datasets |
| FPGA ABI compilation | Και τα 26 physical sources PASS |
| Διπλό function text στο ίδιο pass/bitstream | Δεν βρέθηκε |
| FPGA run / cycles / performance winner | Δεν έγινε / δεν δηλώνεται |

Ελέγχθηκαν όλα τα **3200 forward outputs** και **51.200 dWeights outputs** ανά dataset. Ο ανεξάρτητος native reference υπολογίζει τη μαθηματική πράξη με double accumulators, με μη εκφυλισμένα μικρά integer datasets όπως στο FC1. Το RVV/host output ξεκινά από poison ώστε να ελεγχθεί το seeding του generated kernel.

Τα νέα boundary tests περιλαμβάνουν ταυτόχρονα row tail, υπόλοιπο ολόκληρων strips, element tail και reduction cache tiles, με bias και zero seeds. Υπάρχει επίσης έλεγχος ότι το single-strip source παραμένει ίδιο για όλους τους VLENs, ακόμη και όταν αλλάζει η ανάγκη για τελική VL φάση.

Τα Spike binaries έχουν διαφορετικό runtime/ABI από τα FPGA objects. Δεν χρησιμοποιούνται οι κύκλοι του simulator ως μέτρηση Ara/FPGA. Τα μεγάλα ELF, objects και expected data παρέμειναν στον coroni· τοπικά ήρθαν μόνο sources και reports/logs.

Reports: [READY](../../../results/fc/fc2_tilemind_20261114/READY.json), [scalar](../../../results/fc/fc2_tilemind_20261114/scalar.json), [host](../../../results/fc/fc2_tilemind_20261114/host.json), [Spike](../../../results/fc/fc2_tilemind_20261114/spike.json), [objects/flags](../../../results/fc/fc2_tilemind_20261114/objects.json), [offline audit](OFFLINE_AUDIT.json).

### Προστασία του FC1

Με τη νέα κοινή έκδοση αναπαράχθηκαν **και τα 264 προηγούμενα FC1 RVV/host C outputs byte προς byte ίδια**. Δεν αντικαταστάθηκαν τα παλιά FC1 generated sources ή reports. Επιπλέον, ο γενικευμένος reference driver παρήγαγε ακριβώς τα ίδια δύο-dataset native reference byte streams για forward και dWeights FC1: [regression report](../../../results/fc/fc2_tilemind_20261114/fc1_reference_regression/REGRESSION.json).

Δεν ξανατρέξαμε χωρίς λόγο όλη την παλιά 132-entry FC1 validation. Το νέο FC2 σύνολο ελέγχθηκε ολόκληρο. Τα [snapshots των εργαλείων κατά το FC2 validation](provenance/unroll.py) συνοδεύουν την παραγωγή.

## 8. Αναπαραγωγή

Από το root του workspace, για νέο directory:

```bash
/home/stavros/.venvs/tilemind/bin/python tools/tilemind/flow.py \
  --input fc/minivggnet/fc2/fwd/input.c \
  --function fc2_forward_kernel \
  --out-dir experiments/tilemind/fc2_reproduce/fwd/flow \
  --matrix --vlens 512 1024 2048 4096
```

Τα preprocessed inputs προήλθαν από `gcc -E -P` στα wrappers της πρώτης ενότητας. Για dWeights αλλάζουν input, function σε `fc2_dweights_kernel` και output directory.

```bash
python3 fc/minivggnet/_shared/unroll.py \
  --flow fc/minivggnet/fc2/fwd/flow \
  --operation fwd --layer fc2 \
  --out-dir experiments/tilemind/fc2_reproduce/fwd/unrolls
```

Για dWeights αλλάζουν flow, operation σε `dweights` και output directory. Το output directory πρέπει να είναι καινούργιο.

Offline checks στον coroni, από `/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project`:

```bash
/home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/venv/bin/python \
  fc/minivggnet/_shared/check_tilemind.py \
  --source fc/minivggnet/fc2 --layer fc2 \
  --out-dir artifacts/fc/fc2_tilemind_20261114 \
  --ara-root /home/smitropoulos/ara_alnet \
  --spike-runtime /home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/runtime \
  --jobs 30
```

Δεν χρειάστηκε αλλαγή των upstream Pluto/TileMind εργαλείων. Το κοινό flow εξακολουθεί να χρησιμοποιεί το pinned TileMind και το ίδιο stock Pluto της FC1 εργασίας.

Όταν ζητηθούν FPGA μετρήσεις, εφαρμόζεται το [κοινό single-kernel executable πρωτόκολλο](../../../docs/conv/FAIR_MEASUREMENTS.md). Δεν απαιτούνται convolution padding, rotation ή compaction· το seeding και οι πράξεις του generated FC kernel πρέπει να βρίσκονται μέσα στο total.
