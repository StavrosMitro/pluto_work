> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Operators: scalar → Pluto → TileMind → RVV → FPGA

Οδηγός της ροής που χρησιμοποιούμε στις 18/11/2026. Αφορά **full MiniVGGNet, batch=32**, FP32: spatial BN training forward, BN5/FC1 training forward, full BN backward και max pooling. Τα BN1/BN2 έχουν C=32,S=1024, τα BN3/BN4 C=64,S=256 και το BN5 512 features, S=1. Δεν εξετάζουμε inference ή την alpha διαμόρφωση.

Η ροή πλέον κρατά διακριτά το αρχικό scalar, την πραγματική έξοδο των εργαλείων, το χειρόγραφο simple και τα παραγόμενα register-blocked προγράμματα. Κάθε μέτρηση συνδέεται με συγκεκριμένα sources, binary, ABI και bitstream μέσω manifests/hashes. **Επιτυχία στο Spike δεν σημαίνει αριθμητική επιτυχία στο FPGA.** Οι τρέχουσες BN αποκλίσεις παραμένουν υπό διερεύνηση· ο οδηγός περιγράφει τη διαδικασία, δεν τις χαρακτηρίζει λυμένες.

## 1. Αρχεία και εργαλεία

Όλες οι παρακάτω σχετικές εντολές εκτελούνται από:

```bash
cd /home/stavros/pluto_work
```

| Περιεχόμενο | Θέση |
|---|---|
| Scalar πηγή εφαρμογής | `~/vggnet/kernel/` |
| Παραδείγματα χειρόγραφης vector assembly | `~/ara/apps/vggnet/` |
| Pluto | `~/pluto/polycc` |
| Python περιβάλλον TileMind | `~/.venvs/tilemind/bin/python` |
| Δικός μας adapter | `tools/tilemind/` |
| Upstream TileMind | `~/TileMind/` |
| Spatial BN forward sources | `operators/minivggnet/batchnorm/training_20261118/` |
| BN5 forward και full backward sources | `operators/minivggnet/batchnorm/full_20261118/` |
| Pool sources | `operators/minivggnet/maxpool/{forward,backward}/` |
| Πειράματα, logs, catalogues | `experiments/operators/` |

Το upstream TileMind είναι pinned στο `29eccd85ad47751124593f07d158099d15c035a4` του `https://github.com/oshy516/TileMind.git`. Το [upstream.json](../tools/tilemind/upstream.json) καταγράφει την προέλευση. Οι προσαρμογές γίνονται στον τοπικό adapter, χωρίς αλλαγή του upstream solver.

Ανά case διατηρούμε `scalar.c`, `pluto_input.c`, `fused.c`, `reordered_vector.c`, `tiled.c`, `simple.c`, provenance και τα παραγόμενα unrolls. Το `tiled.c` διατηρείται ως έξοδος εργαλείου, ακόμη και όταν το simple περιλαμβάνει τεκμηριωμένη χειροκίνητη βελτιστοποίηση.

## 2. Καθορισμός scalar σημασιολογίας

Ξεκινάμε από τον πραγματικό κώδικα της εφαρμογής. Εξειδικεύουμε τις διαστάσεις και αντικαθιστούμε τα πεδία του `op` με σαφείς παραμέτρους/πίνακες. Δεν αλλάζουμε αυθαίρετα τη μαθηματική πράξη, τη σειρά των αθροίσεων ή τα outputs που χρειάζεται το training.

Για PET/Pluto εκθέτουμε τους τοπικούς accumulators ως μικρούς πίνακες ανά κανάλι, ώστε να αποτυπωθούν οι εξαρτήσεις. Το literal scalar και αυτό το `pluto_input.c` συγκρίνονται με native εκτέλεση. Αυτό είναι προσαρμογή εισόδου εργαλείου, όχι διαφορετικό μοντέλο αναφοράς.

Στο BN backward υπολογίζουμε ολόκληρη τη συνάρτηση: `dxnorm`, `d_gamma`, `d_beta`, `S1`, `S2`, `d_input`. Το incoming gradient περιέχει ήδη το `1/B` της cross entropy· δεν διαιρούμε ξανά τα `d_gamma/d_beta` με B. Οι FP32 reductions κρατούν τη σειρά batch και μετά spatial. Στο forward η normalization χρησιμοποιεί biased variance, ενώ το running variance ενημερώνεται με τη διόρθωση Bessel.

Για pooling η αφαίρεση του αρχικού zero-pass επιτρέπεται μόνο εφόσον τα μη επικαλυπτόμενα 2×2 παράθυρα καλύπτουν πλήρως το input και γράφουμε και τις τέσσερις θέσεις. Δεν γενικεύεται σε padding, ακάλυπτα borders ή overlapping windows.

## 3. Pluto: max fusion, loop ordering και vector pragma

Χωρίζουμε την επιλογή schedule από το cache tiling. Πρώτα δοκιμάζουμε max fusion χωρίς tiling και χωρίς επιπλέον ordering/vector hints:

```bash
~/pluto/polycc input.c --pet --maxfuse --notile \
  --nointratileopt --noprevector --nounrolljam --noparallel \
  --debug -o fused.c > fusion.log 2>&1
```

Έπειτα ενεργοποιούμε ordering και vector pragma:

```bash
~/pluto/polycc input.c --pet --maxfuse --notile \
  --intratileopt --prevector --nounrolljam --noparallel \
  --debug -o reordered_vector.c > ordering.log 2>&1
```

Αυτές είναι οι εντολές του σταδίου, με το `input.c` να είναι το αντίστοιχο `pluto_input.c`. Τρέχουν σε ξεχωριστούς καθαρούς φακέλους εργασίας, όπου κρατάμε επίσης τα βοηθητικά αρχεία schedule του Pluto. Το `--notile` είναι ρητό: ο συγκεκριμένος Pluto έχει ενεργά defaults που δεν πρέπει να συναγάγουμε από το help. Βλ. [PLUTO_CHEATSHEET.md](PLUTO_CHEATSHEET.md).

Το `--maxfuse` ζητά το μέγιστο νόμιμο fusion· δεν εγγυάται ένα μοναδικό loop. Mean → variance → normalization έχουν πραγματικές εξαρτήσεις. Διαβάζουμε τον παραγόμενο κώδικα και τα logs για να δούμε τι έγινε. Το vector pragma υποδεικνύει άξονα, δεν παράγει το δικό μας RVV assembly.

Οι υπάρχουσες υλοποιήσεις του σταδίου είναι τα [codegen_probe.py](../experiments/operators/batchnorm_training_20261118/codegen_probe.py), [ordering_probe.py](../experiments/operators/batchnorm_training_20261118/ordering_probe.py) και [flow.py](../experiments/operators/batchnorm_full_20261118/flow.py). Κρατούν πραγματικά commands και native checks. Κάποια χρησιμοποιούν σταθερούς φακέλους: δεν τα ξανατρέχουμε πάνω σε ενεργό sweep. Για νέα δοκιμή δημιουργούμε νέα revision/φακέλους.

## 4. TileMind: tiling μόνο για την LLC

Κρατάμε το schedule που προέκυψε και ζητάμε tiles για **2,097,152 bytes**, χωρίς reserve και χωρίς ξεχωριστό L1-D tiling. Η ιδέα διαφορετικών scalar L1-D/vector LLC tiles καταγράφεται στο [L1D_LLC_TILING.md](../tools/tilemind/L1D_LLC_TILING.md), αλλά δεν εφαρμόζεται εδώ.

Για τις πολυφασικές BN χρησιμοποιούμε `--fusion-spec`. Το spec περιλαμβάνει source, SHA256, function, layout και group. Ο adapter εξάγει typed schedule, κατασκευάζει `.precut` και επανεφαρμόζει τα tiles πάνω στο διατηρημένο schedule. Ελέγχει τους τύπους των συντεταγμένων και τα tiles που πράγματι εφαρμόστηκαν.

Παράδειγμα επανάληψης σε καινούργιο φάκελο, χωρίς να πειράξουμε τις τρέχουσες μετρήσεις:

```bash
RUN_DIR=$(mktemp -d /home/stavros/pluto_work/experiments/operators/bn_llc_replay_XXXXXX)
python3 - "$RUN_DIR/spec.json" <<'PY'
from pathlib import Path
import hashlib, json, sys
p = Path('/home/stavros/pluto_work/operators/minivggnet/batchnorm/full_20261118/bn1_bn2_NCHW_backward_full/reordered_vector.c')
spec = dict(source=str(p), source_sha256=hashlib.sha256(p.read_bytes()).hexdigest(),
            function='kernel', layout='NCHW', group='bn1_bn2_NCHW_backward_full')
Path(sys.argv[1]).write_text(json.dumps(spec, indent=2) + '\n')
PY
~/.venvs/tilemind/bin/python -B tools/tilemind/flow.py \
  --fusion-spec "$RUN_DIR/spec.json" --out-dir "$RUN_DIR/llc" \
  --cache-bytes 2097152 --reserve-fraction 0 --timeout 90
```

Για το απλούστερο pooling frontend, παράδειγμα ανεξάρτητης νέας εκτέλεσης:

```bash
~/.venvs/tilemind/bin/python -B tools/tilemind/flow.py \
  --input operators/minivggnet/maxpool/backward/pool1/NCHW/pluto_input.c \
  --function mp_pool1_nchw_backward_batch32 \
  --out-dir experiments/operators/pool1_backward_llc_NEW \
  --cache-bytes 2097152 --reserve-fraction 0 --vector-policy none --timeout 45
```

Ο φάκελος `_NEW` πρέπει να μην υπάρχει. Για τις multiphase BN, ο τελικός Pluto χρησιμοποιεί `--pet --lastwriter --maxfuse --tile --nointratileopt --noprevector --noparallel --nodiamond-tile --nounrolljam --debug`. Το retained `.precut` καθορίζει το schedule· δεν ξαναζητάμε ανεξάρτητη επιλογή vector axis σε αυτό το στάδιο.

Ο solver επιλέγει με το δικό του μοντέλο tile count και συντηρητικού footprint. Αυτό δεν αποτελεί μέτρηση cache misses ή κύκλων. Οι shaped και flat scratch προσβάσεις ελέγχονται ως προς τη σημασιολογική αντιστοίχιση· δεν γίνεται σιωπηρή μετατροπή layout.

| Case | Επιλεγμένο tiling | Συντηρητικό footprint, bytes |
|---|---|---:|
| BN1/BN2 forward | 1 channel, mixed coordinate 128 | 1,187,876 |
| BN3/BN4 forward | 2 channels, mixed coordinate 256 | 1,118,280 |
| BN5 forward | 512 features, phase coordinate 94 | 473,088 |
| BN1/BN2 backward | 2 channels, spatial 1024 | 1,048,632 |
| BN3/BN4 backward | 8 channels, spatial 256 | 1,048,800 |
| BN5 backward | 512 features, phase coordinate 62 | 276,480 |

Τα 94/62 είναι συντεταγμένες συνενωμένων φάσεων, όχι batch sizes. Το batch παραμένει 32. Κρατάμε τα tiles του εργαλείου, όπως συμφωνήθηκε, χωρίς να τα αντικαθιστούμε με χειροκίνητο channel/batch tiling.

Η παραγωγή κώδικα από το CLI δεν αρκεί ως numerical validation. Για το προηγούμενο BN replay μπορούμε να εκτελέσουμε το υπάρχον native check:

```bash
~/.venvs/tilemind/bin/python - "$RUN_DIR/llc/pluto/out.c" <<'PY'
from pathlib import Path
import sys, json
sys.path.insert(0, 'experiments/operators/batchnorm_full_20261118')
from flow import CASES, native_check
case = next(c for c in CASES if c['name'] == 'bn1_bn2_NCHW_backward_full')
ref = Path('operators/minivggnet/batchnorm/full_20261118') / case['name'] / 'scalar.c'
r = native_check(case, ref, Path(sys.argv[1]))
print(json.dumps(r, indent=2))
assert r['passed']
PY
```

## 5. Simple RVV: χειρόγραφη μετατροπή

Το **simple γράφεται με το χέρι**, πάνω στον scalar/tiled κώδικα. Οι βρόχοι, τα pointers, οι διευθύνσεις και οι scalar πράξεις παραμένουν C. Αντικαθιστούμε τις κατάλληλες πράξεις των εσωτερικών loops με inline vector assembly. Δεν χρησιμοποιούμε host model ως υποκατάστατο εκτέλεσης RVV και δεν παράγουμε το simple με script.

Κανόνες που εφαρμόζουμε:

- Scalar πράξεις ανά κανάλι, EMA, sqrt και reciprocal παραμένουν C. Αποφεύγουμε vector pipeline με `vl=1` για έναν scalar αριθμό.
- Το `inv_std` υπολογίζεται μία φορά ανά κανάλι/feature. Η αρχική unsuffixed σταθερά `0.00001` διατηρείται, μαζί με το απαιτούμενο scalar intermediate. Αυτό δεν μετατρέπει τις reductions σε double.
- Χρησιμοποιούμε ordered `vfredosum.vs`, χωρίς reassociation/FMA. Στο backward το M είναι δύναμη του δύο, οπότε ο πολλαπλασιασμός με το ακριβώς αναπαραστάσιμο `1/M` δεν χρειάζεται προσεγγιστικό reciprocal.
- Δεν υπάρχουν vector divide/sqrt ή scalar inline assembly. Δεν προσθέτουμε άσκοπα scope blocks μέσα στα loops.
- Το configuration-only `vsetvli` δεν έχει `memory` clobber. Τα data asm δηλώνουν όλα τα physical registers που γράφουν και τις επιδράσεις στη μνήμη.
- Μεταφέρουμε το `vsetvli` έξω μόνο όταν το VL είναι σταθερό και δεν μεσολαβεί κλήση/πράξη που μπορεί να αλλάξει vector state. Μετά από scalar math calls επαναφέρουμε τη διαμόρφωση. Τα tails χρησιμοποιούν πραγματικό remaining length.

Οι χειροκίνητες αλλαγές σημειώνονται ρητά. Στο BN backward ξανασυγχωνεύουμε τις τέσσερις ανεξάρτητες reductions πάνω σε κοινά `d_output/x_norm` loads, όπως στον αρχικό scalar. Κρατάμε τα LLC tiles και τη σειρά κάθε αθροίσματος, αλλά δεν ισχυριζόμαστε ότι όλο το point schedule είναι πλέον αυτούσια έξοδος Pluto. Στο BN5 forward συγχωνεύονται χειροκίνητα τα ανεξάρτητα normalization/output passes του πρώτου sample ώστε το `x_norm` να περάσει μέσω register.

Στο NC, οι reductions πάνω στο batch διαβάζουν με `vlse32.v` και stride 512 floats. Στο spatial NCHW vectorize γίνεται πάνω στον συνεχόμενο spatial άξονα. Η διάταξη δεδομένων καθορίζει τον άξονα και το είδος load/store.

## 6. Register grouping, full inner unroll και paired buffering

Τα scripts διαβάζουν το pinned simple και παράγουν μόνο τις blocked παραλλαγές και τα catalogues:

```bash
python3 -B experiments/operators/batchnorm_training_20261118/unroll.py
python3 -B experiments/operators/batchnorm_full_20261118/unroll.py
```

Αυτές οι εντολές ανανεώνουν generated αρχεία: εκτελούνται **πριν** από build/READY, όχι όσο τρέχει sweep των ίδιων artifacts.

Για κάθε φάση κρατάμε μόνο χρήσιμα LMUL. Για FP32, `VLMAX=VLEN*LMUL/32`. Μεγαλύτερο LMUL έχει νόημα όταν μειώνει τα strips έναντι του προηγούμενου grouping. Το πραγματικό grouping μπορεί να είναι μικρότερο ανά φάση, ανάλογα με live registers και trip count.

Κάνουμε full expansion των εσωτερικών SIMD strips, χωρίς επιπλέον outer-loop unroll ή καρτεσιανό γινόμενο επιλογών ανά φάση. Τα loads/operations/stores αναμειγνύονται ανά δύο μικρές ομάδες: δύο εναλλασσόμενες τράπεζες, καθεμία έως δύο chunks, με loads της επόμενης πριν ολοκληρωθούν οι πράξεις/stores της τρέχουσας. Τα leftovers έχουν single-strip cleanup χωρίς padding ή overcomputation.

### Ευθυγράμμιση reduction registers

Στο συγκεκριμένο Ara κρατάμε ολόκληρες ευθυγραμμισμένες ομάδες και για τους reduction seeds/destinations. Η παλιά χρήση v31 ή v29 ανεξάρτητα από LMUL προκάλεσε hardware traps, παρότι ο Spike επέτρεπε τη συγκεκριμένη χρήση scalar seed registers.

| LMUL | Forward seed base | Τέσσερις backward seed bases |
|---|---|---|
| m1 | v31 | v28, v29, v30, v31 |
| m2 | v30 | v24, v26, v28, v30 |
| m4 | v28 | v16, v20, v24, v28 |
| m8 | v24 | Δεν χωρούν seeds και operands |

Allocation, initialization, extraction και clobbers χρησιμοποιούν την ίδια αντιστοίχιση. Η backward reduction m4 επιτρέπεται μόνο όπου χωρούν και οι τέσσερις seed groups και τα operands· με μεγαλύτερα prefetch banks πέφτει σε m2/m1. Η τελική normalization μπορεί ανεξάρτητα να χρησιμοποιεί μεγαλύτερο LMUL.

Το BN5 backward έχει batch span 32, που χωρά ήδη σε ένα m1 strip στα VLEN1024/2048/4096. Δεν παράγουμε άσκοπα unrolls. Στο BN5 forward ενδιαφέρει το συνεχόμενο loop των 512 features· τα batch loops 32/31 παραμένουν m1 όταν μεγαλύτερο grouping δεν προσφέρει κάτι.

## 7. Validation πριν από FPGA

Ελέγχουμε σε ξεχωριστά επίπεδα:

1. Native bitwise σύγκριση scalar, εργαλειακής εισόδου, fused, reordered και tiled, με παρατήρηση όλων των πραγματικών outputs.
2. Compile των πραγματικών RVV sources για τα δύο ABI, σε πολλαπλά VLEN και datasets.
3. Audit του emitted assembly: καμία αθέλητη compiler vectorization έξω από το inline asm, vector spills, vector div/sqrt, unordered reduction ή FMA που αλλάζει τη συμφωνημένη αριθμητική.
4. Spike με το **πραγματικό FPGA object**, ενσωματωμένο στο κατάλληλο test runtime, πέρα από το ξεχωριστό hard-float build.

Τα σχετικά checks εκτελούνται με:

```bash
python3 -B experiments/operators/bn_seed_alignment_20261118/test_alignment.py
python3 -B experiments/operators/batchnorm_training_20261118/audit_unroll.py
python3 -B experiments/operators/batchnorm_full_20261118/audit.py
python3 -B experiments/operators/batchnorm_training_20261118/unroll_check.py --out-dir aligned_seed_checks_NEW
python3 -B experiments/operators/batchnorm_full_20261118/check.py --unroll --out-dir aligned_seed_checks_NEW
```

Τα νέα output directories πρέπει να μην υπάρχουν. Για επανεκτέλεση μπορεί να χρειάζεται επαναφορά των archived fixtures, όπως περιγράφεται παρακάτω. Τα checks και τα builds δεν ξαναγράφουν τα artifacts ενός ενεργού sweep.

| Build | ISA / ABI |
|---|---|
| Spike hard-float | `-march=rv64gcv_zfh_zvfh -mabi=lp64d` |
| FPGA, χωρίς scalar D | `-march=rv64imafc_zve64f -mabi=lp64` |

Στα RVV kernels χρησιμοποιούνται μεταξύ άλλων `-O3 -std=gnu11 -mcmodel=medany -mno-relax -fno-fast-math -ffp-contract=off -fno-vectorize -fno-slp-vectorize -fno-unroll-loops -mno-implicit-float -fno-math-errno`. Οι ακριβείς compiler invocations καταγράφονται στα build manifests. Δεν αλλάζουμε ABI για να παρακάμψουμε αποτυχία.

Τα aligned blocked checks είναι 42 για spatial forward και 64 για τη full suite, με πέντε datasets ανά check. Τα logs είναι evidence για συγκεκριμένα sources/hashes, όχι γενική εγγύηση hardware ορθότητας. Ο Spike ελέγχει λειτουργική ISA συμπεριφορά και δεν αναπαριστά το RTL/timing του Ara.

## 8. Παραγωγή drivers και build στον coroni

Πρώτα παράγουμε oracles, πραγματικούς validation/measurement drivers και transfer bundles:

```bash
python3 -B experiments/operators/batchnorm_training_20261118/prepare_fpga.py
python3 -B experiments/operators/batchnorm_full_20261118/prepare_fpga.py
```

Τα oracles προκύπτουν από native scalar/tiled εκτέλεση, με τρία datasets για το FPGA flow. Καταγράφονται inputs, διευθύνσεις, hashes και jobs. Το source wrapper καλεί τον πραγματικό operator, όχι host model.

```bash
rsync -azH experiments/operators/batchnorm_training_20261118/transfer/ coroni:/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/
rsync -azH experiments/operators/batchnorm_full_20261118/transfer/ coroni:/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/
```

Για τη διορθωμένη seed-aligned revision, το συνδυασμένο jobs manifest είναι το `experiments/operators/fpga_register_sweep_20261117/inputs/jobs_bn_seed_aligned.json`: ενώνει τις δύο suites και προσθέτει το prefix `bn_seed_aligned_` στις ταυτότητες. Περιέχει 59 images, που αντιστοιχούν σε 92 αρχιτεκτονικά tasks.

```bash
python3 - <<'PYJOBS'
from pathlib import Path
import json
base = Path('experiments/operators/fpga_register_sweep_20261117/inputs')
jobs = []
for name in ('jobs_batchnorm_training.json', 'jobs_bn_full.json'):
    for job in json.loads((base / name).read_text()):
        job['identity'] = 'bn_seed_aligned_' + job['identity']
        jobs.append(job)
assert len(jobs) == 59
(base / 'jobs_bn_seed_aligned.json').write_text(json.dumps(jobs, indent=2) + '\n')
PYJOBS
rsync -az experiments/operators/fpga_register_sweep_20261117/inputs/jobs_bn_seed_aligned.json coroni:/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/fpga_register_sweep_20261117/inputs/
ssh coroni 'cd /home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project && python3.8 -u -B experiments/operators/fpga_register_sweep_20261117/prepare.py --jobs 8 --only bn_seed_aligned --jobs-file experiments/operators/fpga_register_sweep_20261117/inputs/jobs_bn_seed_aligned.json'
rsync -az coroni:/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/artifacts/operators/fpga_register_sweep_20261117/BUILT_bn_seed_aligned.json experiments/operators/bn_seed_alignment_20261118/BUILT.json
```

Το remote build εκτελεί Spike validation, ελέγχει και το actual soft-ABI object, και παράγει τα εκτελέσιμα μέτρησης. Reuse επιτρέπεται μόνο με τα ίδια απαιτούμενα hashes/runtime contracts.

## 9. READY και εκτέλεση στο board

Το READY παράγεται από το BUILT με απαίτηση actual-object validation:

```bash
python3 -B experiments/operators/fpga_register_sweep_20261117/readiness.py \
  --built /home/stavros/pluto_work/experiments/operators/bn_seed_alignment_20261118/BUILT.json \
  --out /home/stavros/pluto_work/experiments/operators/bn_seed_alignment_20261118/READY.json \
  --require-actual-object
```

Για την τρέχουσα seed-aligned revision, μετά το readiness και πριν από το launch:

```bash
python3 - <<'PYREADY'
from pathlib import Path
import json
p = Path('experiments/operators/bn_seed_alignment_20261118/READY.json')
r = json.loads(p.read_text())
r['bitstream_inventory'].pop('L4_V512', None)
p.write_text(json.dumps(r, indent=2) + '\n')
PYREADY
```

Πριν το launch ελέγχουμε την τελική task list και αφαιρούμε το `L4_V512` και από το bitstream inventory. Επιτρεπόμενες αρχιτεκτονικές είναι **L2_V1024, L4_V2048, L2_V4096, L4_V4096**. Το READY παγώνει πριν αρχίσουν τα runs· δεν το αναγεννούμε ενόσω τρέχει ο worker.

Dry run:

```bash
python3 -B experiments/operators/fpga_register_sweep_20261117/worker.py \
  --ready experiments/operators/bn_seed_alignment_20261118/READY.json \
  --out-dir experiments/operators/bn_seed_alignment_20261118/board_runs
```

Πραγματική εκτέλεση, ίδια εντολή με `--execute`:

```bash
python3 -B experiments/operators/fpga_register_sweep_20261117/worker.py \
  --ready experiments/operators/bn_seed_alignment_20261118/READY.json \
  --out-dir experiments/operators/bn_seed_alignment_20261118/board_runs --execute
```

Ο worker εκτελείται απευθείας, **χωρίς systemd**. Χρησιμοποιεί το κοινό lock `results/conv/fpga/logs/FPGA_CONTROLLER.lock`. Δεν τρέχουμε δεύτερο controller ή παράλληλο UART probe. Κάθε run ακολουθεί reset/load και ελέγχους μεταφοράς/decompression/DDR όπως ορίζει ο driver.

Μετράμε μία πλήρη κλήση batch32. Initialization, comparison και printing μένουν εκτός του operator timer. Δεν προσθέτουμε warmup και δεν χαρακτηρίζουμε τη μέτρηση cold-cache χωρίς αντίστοιχη απόδειξη cache state.

Ο executable timeout είναι 8 s. Τα οριστικά timeouts δεν ξανατρέχουν αυτόματα. Μετά από πέντε συνεχόμενα timeouts γίνεται επαναπρογραμματισμός σύμφωνα με την policy. `NUMERICAL_FAIL` και `TRAP` καταγράφονται και η ουρά συνεχίζει. Ελλιπής controller/wrapper εκτέλεση χρειάζεται έλεγχο πριν από recovery.

Τα αποτελέσματα αποθηκεύονται ανά `gNNNN/FINAL.json`, με raw `attempt1/result.txt` και τα αντίστοιχα hashes. Συγκρίνουμε κύκλους για κατάταξη **μόνο σε PASS**. Παρακολούθηση και αναφορά:

Νεότερη οδηγία χρήστη: **κρατάμε τους κύκλους και στα `NUMERICAL_FAIL`**, σε JSON, CSV και αναφορές, εφόσον υπάρχει ολοκληρωμένο RESULT. Το numerical outcome παραμένει ξεχωριστό πεδίο. Οι ήδη καταγεγραμμένοι χρόνοι ανακτώνται από τα immutable raw records χωρίς επανεκτέλεση. Το παλιό pinned worker διατηρείται ως `worker_before_numerical_cycles_20261118.py` για αναπαραγωγή των ιστορικών READY manifests.

```bash
cat experiments/operators/bn_seed_alignment_20261118/board_runs/status.json
python3 -B experiments/operators/bn_seed_alignment_20261118/report.py
```

Το report υποστηρίζει και `--watch`, αλλά δεν ανοίγουμε επιπλέον watchers αν υπάρχει ήδη ενεργός. Η τρέχουσα κατάσταση βρίσκεται στο [FPGA_RESULTS.md](../experiments/operators/bn_seed_alignment_20261118/FPGA_RESULTS.md), όχι σε στατικούς αριθμούς προόδου αυτού του οδηγού.

## 10. Reboot / επανασύνδεση FPGA

Η επανεμφάνιση Linux prompt δεν αρκεί ως επιβεβαίωση reset της accelerator πλευράς. Αφού σταματήσει/ολοκληρωθεί ο controller και είναι διαθέσιμο το κοινό lock, χρησιμοποιούμε τα υπάρχοντα helpers:

```bash
bash conv/flat_correction/board_helper.sh console
python3 -B experiments/operators/batchnorm_full_20261118/recover_console.py --initialize
```

Το recovery χειρίζεται echo/console, GPIO412 direction/reset και SD mount. Τα προσωρινά board helpers μπορεί να έχουν χαθεί μετά το reboot· ο worker τα ξαναμεταφέρει. Συνεχίζουμε με το ίδιο READY και output directory ώστε τα ήδη finalized αποτελέσματα ίδιων hashes να παραμείνουν. Αν υπάρχει interrupted wrapper attempt, διατηρούμε τα logs και καταγράφουμε recovery πριν την επανεκτέλεση. Δεν μετατρέπουμε ένα οριστικό TIMEOUT σε αθόρυβο retry.

## 11. Διάγνωση trap και numerical fail

Για trap κρατάμε `mcause`, `mepc`, `mtval`, bitstream και binary hash. Αντιστοιχίζουμε το PC με disassembly του **ίδιου ELF**. Έτσι εντοπίστηκε παλιό `mcause=2`, `mepc=0x4000348c`, instruction `vfredosum.vs v31,v0,v31` ενώ ήταν ενεργό m2. Αυτό οδήγησε στη διόρθωση ευθυγραμμισμένων seed groups. Δεν αρκεί να κοιτάμε το σημερινό source για παλιό binary.

Ελέγχουμε ότι το trap record έχει έγκυρο marker/πεδία. Corrupted ή αμετάβλητα output buffers δεν δίνουν αξιόπιστη διάγνωση μόνο επειδή ο parser εμφάνισε μη μηδενικό flag.

Το numerical fail είναι διαφορετικό: ο operator μπορεί να ολοκληρώνεται αλλά τα output bits να διαφέρουν. Το baseline `348889/2097376` αντιστοιχεί σε περίπου **16.63% διαφορετικές λέξεις**, όχι σε 16.63% σχετικό αριθμητικό σφάλμα. Για να μετρήσουμε τη σοβαρότητα απαιτούνται actual/expected τιμές, πρώτο mismatch, absolute/relative error και ULP, και σύγκριση ενδιάμεσων sum/mean/variance/inv.

Το ότι ο Spike περνά ακόμη και με το πραγματικό FPGA object είναι ισχυρό στοιχείο για το build, αλλά δεν αποδεικνύει ότι φταίει αποκλειστικά το hardware. Δεν συγχέουμε τη διόρθωση alignment με εξήγηση των numerical fails και δεν χαλαρώνουμε αθόρυβα tolerances. Επίσης η προσεγγιστική exp της softmax έχει ξεχωριστό αριθμητικό contract από το BN.

### Νεότερη ερμηνεία των 92 αποτελεσμάτων

Πιθανότερη κοινή εξήγηση είναι διαφορές στρογγυλοποίησης. Αυτό έχει επιβεβαιωθεί ως μικρή απόκλιση 1–2 ULP στο BN5 backward της L4_V4096· η γενίκευση στα υπόλοιπα runs παραμένει υπόθεση εργασίας. Βλ. [μετρήσεις και ακριβές scope](../experiments/operators/bn_seed_alignment_20261118/NUMERICAL_INTERPRETATION.md). Τα raw BIT_EXACT failures παραμένουν ως έχουν.

## 12. Αρχειοθέτηση μεγάλων artifacts

Τα μεγάλα ELF/binaries/fixtures μεταφέρονται στον coroni. Διατηρούμε τοπικά sources, scripts, commands, logs, manifests, hashes και μικρά αποτελέσματα. Πριν σβήσουμε τοπικό μεγάλο αρχείο, ελέγχουμε remote SHA256 και προστατεύουμε όσα χρησιμοποιεί το ενεργό READY.

Οι υπάρχουσες αρχειοθετήσεις βρίσκονται στα:

- `/home/smitropoulos/pluto_work_runs/local_artifact_archive_20261118_bn_pool/`
- `/home/smitropoulos/pluto_work_runs/local_artifact_archive_20261118_seed_alignment/`

Τα manifests/verification/cleanup records βρίσκονται στο [artifact_archive_20261118](../experiments/operators/artifact_archive_20261118/) και στο [bn_seed_alignment_20261118](../experiments/operators/bn_seed_alignment_20261118/). Επαναφορά του πρώτου archive, με διατήρηση σχετικών διαδρομών:

```bash
rsync -azH --files-from=experiments/operators/artifact_archive_20261118/files.txt \
  coroni:/home/smitropoulos/pluto_work_runs/local_artifact_archive_20261118_bn_pool/ \
  /home/stavros/pluto_work/
```

Για το δεύτερο χρησιμοποιούμε το αντίστοιχο `files.txt` και το seed-alignment archive. Δεν διαγράφουμε artifacts ενεργής ουράς. Τα νέα validation ELF μπορούν να δημιουργούνται σε προσωρινό directory, με διατήρηση των logs/hashes μετά τον καθαρισμό.

## 13. Σχετικά records

- [Spatial BN forward: sources, adaptations και έλεγχοι](../operators/minivggnet/batchnorm/training_20261118/README.md)
- [BN5 forward και full BN backward](../operators/minivggnet/batchnorm/full_20261118/README.md)
- [Max pooling forward](../operators/minivggnet/maxpool/forward/README.md)
- [Max pooling backward](../operators/minivggnet/maxpool/backward/README.md)
- [TileMind adapter](../tools/tilemind/README.md)
- [Τρέχουσα seed-aligned FPGA αναφορά](../experiments/operators/bn_seed_alignment_20261118/FPGA_RESULTS.md)

Τα παλιότερα operator reports περιγράφουν ιστορικές revisions. Δεν αναμειγνύουμε τα PASS, traps ή κύκλους τους με διαφορετικό σημερινό source/binary.
