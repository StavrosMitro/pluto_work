# Pluto + TileMind για Ara: πλήρες report της τρέχουσας ροής

Ημερομηνία: 2026-11-10.

Η υλοποιημένη ροή παίρνει ένα υποστηριζόμενο C kernel, χρησιμοποιεί stock Pluto
για την επιλογή εσωτερικής σειράς/vector άξονα, ανακαλύπτει ξανά το band που
μπορεί να κάνει tile το Pluto στο παραγόμενο C και ζητά από τον αμετάβλητο
TileMind solver μεγέθη μόνο για αυτό το band. Το τελικό tiled C παράγεται
πάντα από stock Pluto μέσω `tile.sizes`.

Η εκτέλεση της 2026-11-10 που περιγράφεται παρακάτω έφτασε μέχρι scalar tiled C
και έλεγχο στον host. Η επέκταση της **2026-11-11** προσθέτει18 MiniVGGNet
convolution cases και multidimensional RVV register blocking, μαζί με πολλά
SIMD strips. Η νέα συλλογή έχει4.744 variants, όλα compiled στον coroni,
και69 δειγματοληπτικούς full-output native/Spike ελέγχους. Βλ.
[πλήρες report και περιορισμούς](../../conv/minivggnet/_shared/tilemind_suite/README.md) και
[δείκτη παραγόμενων αρχείων](../../results/tilemind/minivgg_conv1_1_conv2_1_n32/INDEX.md).
Δεν έχει γίνει εκτέλεση στον Ara/FPGA ή μέτρηση απόδοσης αυτής της συλλογής.

## 1. Στόχος και αποφάσεις

- Αυτόματη επιλογή αξιοπρεπών, όχι κατ' ανάγκην άριστων ως προς ταχύτητα, tiles.
- Είσοδοι: kernel, δυνατότητες tiling του Pluto και LLC budget σε bytes.
- Στόχος εφαρμογών: convolutions MiniVGGNet/ResNet-18 και FC/GEMM.
- Καμία αλλαγή στο automatic tile-sizing μοντέλο του Pluto.
- Κανένα patch στον TileMind. Τα παλιότερα patched πειράματα είναι ιστορικά.
- Ο tiler παραμένει το Pluto. Ο δικός μας κώδικας δεν γράφει χειροκίνητα τα
  tiled loops στην ενεργή ροή.
- Cache lines/sets είναι εκτός μοντέλου. Το budget είναι ολόκληρη η LLC,
  εκτός αν ο χρήστης ζητήσει ρητά reserve.
- Χωριστά τελικά nests αξιολογούνται σε χωριστά αρχεία. Η υλοποίηση απαιτεί
  ένα κοινό outer tilable band που καλύπτει όλα τα statements του SCoP.

## 2. Αυθεντικά εργαλεία και περιβάλλον

| Στοιχείο | Θέση / ταυτότητα |
|---|---|
| Stock Pluto | `/home/stavros/pluto/polycc` |
| Pluto commit | `dc462163c8b4fc97d378a4d245d1a64741cb4111` |
| Αυθεντικό TileMind | `/home/stavros/TileMind` |
| TileMind origin | `https://github.com/oshy516/TileMind.git` |
| TileMind commit | `29eccd85ad47751124593f07d158099d15c035a4` |
| Upstream frontend που χρησιμοποιούμε | `/home/stavros/TileMind/linear-algebra/blas/gemm/benchmark_preprocess.py` |
| Upstream solver που χρησιμοποιούμε | `/home/stavros/TileMind/linear-algebra/blas/gemm/benchmark_ilp_auto.py` |
| Python περιβάλλον | `/home/stavros/.venvs/tilemind` |
| Δική μας ενσωμάτωση | `/home/stavros/pluto_work/tss/tilemind` |

Το TileMind repository περιέχει και άλλες εκδόσεις ανά benchmark. Η παραπάνω
έκδοση είναι αυτή που χρησιμοποιεί η ενσωμάτωση. Το [upstream.json](upstream.json)
καταγράφει τα paths, το commit και τα SHA256 των δύο upstream scripts.
Το `solve.py` ελέγχει αυτά τα hashes πριν από κάθε επίλυση.

Στον έλεγχο πριν τη σύνταξη του report, το TileMind είχε καθαρό working tree.
Το Pluto δεν είχε tracked διαφορές εκτός submodules. Αυτό δεν αποτελεί έλεγχο
ανακατασκευής κάθε binary από τον πηγαίο κώδικα.

## 3. Ποια αρχεία γράψαμε εμείς

Όλες οι παρακάτω διαδρομές είναι σχετικές με το παρόν report.

| Αρχείο | Ρόλος και κύριες συναρτήσεις |
|---|---|
| [flow.py](flow.py) | Συνδέει όλα τα στάδια. `main`, `tile` για τελικό Pluto και ελέγχους εφαρμογής |
| [matrix.py](matrix.py) | Επιλογή από όλο το εφικτό candidate pool ανά VLEN/LMUL και pruning χωρίς κέρδος ενεργού μήκους |
| [probe.py](probe.py) | `probe`, `invoke`: full-extent probe, διατήρηση C και ανακάλυψη band στη νέα σειρά |
| [input_parser.py](input_parser.py) | `normalize_source`, `repair_pluto_function`, `analyze_upstream`: κανονικοποίηση C και χρήση αυθεντικών συναρτήσεων ανάλυσης TileMind |
| [kernel.py](kernel.py) | `read_kernel`: bounds/arrays/affine accesses. `byte_boxes`: δικό μας συντηρητικό byte footprint |
| [frontend.py](frontend.py) | `read_schedule`, `prepare`, `prepare_probe`, `parameters`, `write_run`: σύνδεση Pluto με το config του solver |
| [solve.py](solve.py) | `solve`: εκτέλεση αμετάβλητου solver, έλεγχος απάντησης και παραγωγή `tile.sizes` |
| [test_frontend.py](test_frontend.py), [test_probe.py](test_probe.py) | Δικοί μας έλεγχοι, όχι upstream tests |
| [test_matrix.py](test_matrix.py) | Έλεγχοι retile πριν το pruning, group saturation και ουρών |
| [upstream.json](upstream.json), [requirements.txt](requirements.txt) | Paths/hashes εργαλείων και Python dependencies |
| [README.md](README.md), [CODEBASE.md](CODEBASE.md), αυτό το report | Οδηγίες, περιγραφή κώδικα και αποτίμηση |
| `runs/` | Παραγόμενα configs, logs, C και πρόσθετα πειραματικά scripts· όχι upstream κώδικας |

Η διαφορά «χωρίς patch» και «χωρίς δικό μας μοντέλο» είναι ουσιαστική:
δεν αλλάζουμε τον solver, αλλά το footprint, το LLC budget, οι προαιρετικές
πολιτικές και η objective του config παραμένουν δικές μας επιλογές.

## 4. Γιατί δεν εκτελούμε απευθείας το upstream frontend main

Το upstream frontend έχει ανίχνευση cache του host μέσω `lscpu` και host
microbenchmarks. Αυτά δεν περιγράφουν τον Ara. Ο parser του επίσης χρειάζεται
προσαρμογή μορφής εισόδου: για παράδειγμα, bounds όπως `32*(32+2)` πρέπει να
καταλήγουν σε 1088 και να μη γίνονται δεκτές τιμές fallback.

Το δικό μας `input_parser.py` δημιουργεί αντίγραφο του C με αποτιμημένες
σταθερές εκφράσεις. Καλεί τις αυθεντικές `extract_computation_code`,
`analyze_loop_structure`, `analyze_array_accesses`, χωρίς το upstream `main`,
χωρίς host probes και χωρίς αντικατάσταση των upstream συναρτήσεων.
Τα αποτελέσματα ελέγχονται απέναντι στα bounds/arrays/statements που διαβάζουμε
εμείς. Τα κόστη αυτής της ανάλυσης είναι κανονικοποιημένα σε 1.0.

Η ενεργή γεωμετρία footprint προέρχεται από το δικό μας `kernel.byte_boxes`.
Το ότι χρησιμοποιούμε συναρτήσεις upstream parsing δεν σημαίνει ότι το
σημερινό footprint είναι το upstream μοντέλο του TileMind.

## 5. Τα στάδια και τα πραγματικά flags

```text
αρχικό C
  → discovery Pluto pass για την αρχική band
  → Pluto με full-extent tile.sizes και intratileopt/prevector
  → scheduled.c, ουσιαστικά untiled, με vector pragma
  → κανονικοποίηση σε normalized_input.c
  → νέο Pluto band probe πάνω σε αυτό το C
  → config με μεταβλητές μόνο για αυτή τη band
  → upstream TileMind solver
  → tile.sizes μόνο για τη band
  → stock Pluto πάνω στο ίδιο normalized C και με τα ίδια band-probe flags
  → τελικό tiled C
  → μελλοντικό kernel-specific RVV script
```

### 5.1 Full-extent probe

Το `probe.py:39` χρησιμοποιεί:

```text
--pet --tile --identity --intratileopt --prevector
--noparallel --nodiamond-tile --nounrolljam --debug
```

Η πρώτη διαγνωστική κλήση ανακαλύπτει την αρχική band. Έπειτα γράφονται τα
πλήρη extents αυτής της band στο `tile.sizes`. Η κύρια κλήση έχει ένα tile
ανά tiled άξονα, οπότε τα εξωτερικά tile loops εξαφανίζονται στα υποστηριζόμενα
cases, ενώ το intratile optimization μπορεί να επιλέξει εσωτερική σειρά.
Δεν χρησιμοποιούμε sizes ίσα με 1 για αυτό το βήμα.

Η πραγματική έξοδος διατηρείται ως `scheduled.c`. Ελέγχουμε ότι τα ενεργά
loops αντιστοιχούν ένα προς ένα στα αρχικά loops με ολόκληρα ranges.

### 5.2 Κανονικοποίηση του παραγόμενου C

Ο parser επιλύει σταθερά `lbv/ubv`, διατηρεί το `#pragma vector always`,
επαναφέρει SCoP γύρω από το υποστηριζόμενο marked nest και κρατά την
αρχικοποίηση εκτός αυτού. Οι generated iterators δηλώνονται στα `for`, ώστε
να μη συγκρούονται με τις δηλώσεις της επόμενης Pluto κλήσης.
Παράγεται `normalized_input.c`, χωρίς αλλαγή του αρχικού input.

### 5.3 Νέα ανακάλυψη band και τελικό tiling

Το band probe και το τελικό pass χρησιμοποιούν:

```text
--pet --tile --identity --nointratileopt --prevector
--noparallel --nodiamond-tile --nounrolljam --debug
```

Η σειρά έχει ήδη επιλεγεί. Δεν ζητάμε νέα intra-tile αναδιάταξη στο τελικό pass.
Χρησιμοποιούμε το ίδιο C και τα ίδια flags που χρησιμοποιήθηκαν για την
ανακάλυψη της τελικής band. Με fresh `--input`, η ροή κάνει συνολικά τέσσερις
κλήσεις Pluto και μία επίλυση TileMind· οι τρεις Pluto κλήσεις είναι μέσα στο
`probe.py`, η τέταρτη εφαρμόζει τα επιλεγμένα μεγέθη.

## 6. Τι σημαίνει band και γιατί δεν δίνουμε ένα size για κάθε C loop

Band είναι ομάδα schedule διαστάσεων που το Pluto θεωρεί κατάλληλη για κοινό
tiling. Μπορεί να υπάρχουν περισσότερα bands μέσα σε ένα ενιαίο φυσικό nest.
Η απουσία εξωτερικών tile loops στο C δεν αποδεικνύει ότι όλοι οι άξονες
ανήκουν στο ίδιο tilable band.

Το `frontend.read_schedule`, από τη γραμμή 28, διαβάζει το debug log:

```text
[pluto_tile] Outermost tilable bands
...
[pluto_tile] Innermost tilable bands
```

Η ενεργή υλοποίηση χρησιμοποιεί τη μία εξωτερική band που επιλέγει το stock
Pluto για το συγκεκριμένο pass. Συνδέει τα βάθη με τους source iterators μέσω
των `T(S...)` records. Οι scalar schedule coordinates δεν παίρνουν tile size.

Το `tile.sizes` καταναλώνεται με βάση αυτή τη band, όχι ως αυθαίρετη λίστα
με ένα μέγεθος για κάθε φυσικό loop. Η προσθήκη έκτης τιμής δεν αναγκάζει τον
tiler να κόψει έναν έκτο άξονα εκτός της επιλεγμένης band.

## 7. Το «πάγωμα» των εκτός-band loops, ακριβώς

Δεν καλούμε κάποια upstream συνάρτηση `freeze_loop`. Περιορίζουμε τις
μεταβλητές του προβλήματος που κατασκευάζει το δικό μας frontend.

Στο `frontend.py:153` η band διαβάζεται από το log και περνά ως όρισμα στη
δική μας `byte_boxes(kernel, band)`. Το κρίσιμο σημείο είναι `kernel.py:164`:

```python
widths = {v: sp.Symbol(f'd{band.index(v)}_b0_tile') if v in band else hi-lo+1
          for v, (lo, hi) in kernel['ranges'].items()}
```

- Μέσα στη band: το μήκος γίνεται άγνωστο tile size.
- Έξω από τη band: το μήκος γίνεται σταθερός αριθμός, ίσος με το πλήρες extent.
- Τα untiled loops συνεχίζουν να συνεισφέρουν στο footprint όλων των arrays.

Η `parameters(model)`, `frontend.py:112`, δημιουργεί `loop_vars` μόνο για τη
band. Για το retained NHWC είναι `(oj,oi,r)` και ο solver βλέπει τρεις αγνώστους.
Τα `(s,c,k)=(3,256,512)` είναι ήδη σταθεροί παράγοντες του footprint.
Το `untiled_extents` στο μοντέλο καταγράφει αυτή την απόφαση ρητά.

Υπάρχει διαφορετικός, προαιρετικός μηχανισμός `keep_whole` για άξονες μέσα στη
band. Αυτός προσθέτει ποινή `budget+1` όταν το tile διαφέρει από το πλήρες
μήκος. Χρησιμοποιήθηκε στο προηγούμενο πείραμα έξι μεταβλητών για ολόκληρα
reductions. Δεν απαιτείται για τους εκτός-band άξονες της σημερινής ροής.

## 8. Πώς περνά η είσοδος στον αμετάβλητο TileMind

Η `write_run`, `frontend.py:205`, γράφει το δικό μας `ilp_params.py` σε νέο
run directory. Το αρχείο περιέχει κανονικές Python αναθέσεις:

```python
L1_size = 2097152
loop_vars = ['d0_b0', 'd1_b0', 'd2_b0']
d0_b0_size = 7
d1_b0_size = 7
d2_b0_size = 3
# Επίσης: κοινό footprint constraint, objective και block metadata.
```

Το `solve.py:31` εκτελεί τον αυθεντικό solver μέσω `runpy`, με working
directory τον φάκελο του δικού μας config. Αυτό αποφεύγει την κατά λάθος
εισαγωγή του example `ilp_params.py` από το upstream script directory.

Ο upstream `benchmark_ilp_auto.py:11` ελέγχει αν υπάρχει `ilp_params.py`.
Αν υπάρχει, παραλείπει το upstream preprocessing. Στη γραμμή 30 εκτελεί:

```python
from ilp_params import *
```

Αυτή είναι υπάρχουσα upstream συμπεριφορά. Δεν τροποποιούμε το αρχείο του solver
και δεν περνάμε κάποιο νέο upstream function argument ή νέο CLI flag.

## 9. LLC budget, footprint και objective

Το default LLC budget είναι **2.097.152 bytes**, με `reserve_fraction=0`.
Το προηγούμενο `7/8 × LLC` ήταν δικό μας περιθώριο, όχι απαίτηση του Ara.
Το `--reserve-fraction` παραμένει διαθέσιμο ως ρητή επιλογή.

Το config χρησιμοποιεί το όνομα `L1_size` ως αριθμητική υποδοχή του LLC budget.
Δεν ισχυριζόμαστε ότι η LLC είναι L1. Όλα τα arrays, περιλαμβανομένου του
read-write output, μπαίνουν μία φορά στο κοινό `read_only_constraint`.
Το label αυτό χρησιμοποιείται για τον κοινό περιορισμό χωρητικότητας· δεν
μετατρέπει σημασιολογικά τις εγγραφές του C σε reads.

Το `read_write_constraint` είναι `None`, το `L2_size` είναι 0 και δεν
δηλώνονται array roles που θα ενεργοποιούσαν άλλη upstream στρατηγική.
Τα `T_*` είναι 1.0. Το `cache_line=1` είναι placeholder και δεν εισάγει
μοντελοποίηση πραγματικών cache lines. Όλα αυτά είναι δικές μας ρυθμίσεις.

Η `byte_boxes` υπολογίζει συντηρητικά affine bounding boxes σε FP32 bytes.
Λαμβάνει υπόψη coefficients/offsets, π.χ. το `2*x+r`. Ενοποιεί επαναλαμβανόμενες
προσβάσεις στον ίδιο πίνακα· για διαφορετικούς affine χάρτες μπορεί να
χρησιμοποιήσει ολόκληρη τη δηλωμένη διάσταση ως συντηρητικό fallback.
Δεν μοντελοποιεί misses, replacement, associativity, code/stack ή πρόσθετα
arrays που μπορεί να εισάγει αργότερα ο RVV generator.

Η upstream solver objective είναι το γινόμενο του πλήθους tiles των μεταβλητών αξόνων.
Ελαχιστοποιεί αυτό το μέγεθος μέσα στο συγκεκριμένο μοντέλο, όχι DRAM traffic
ή χρόνο στον Ara. Οι υποψήφιοι είναι μόνο upstream διαιρέτες. Το 768 δεν
εξετάζεται για μήκος 1088. Το `reference_optimum` απαριθμεί την ίδια οικογένεια
για διαγνωστικό έλεγχο, με default όριο 100.000 συνδυασμών· δεν επιλέγει την
τελική λύση αντί του TileMind στο single-case mode. Στο πρόσθετο matrix mode
υπάρχει δική μας επιλογή ανά VLEN/LMUL από όλο το εφικτό pool, όπως περιγράφεται
στο τμήμα 17. Η επιλογή αυτή δεν παρουσιάζεται ως απόφαση του upstream ILP.

## 10. Vector policy, LMUL και register blocking

Το Pluto pragma υποδεικνύει υποψήφιο vector άξονα. Δεν παράγει RVV intrinsics.
Η δική μας προαιρετική `vector_policy` εφαρμόζεται μόνο αν ο vector άξονας
είναι μεταβλητός μέσα στη band:

- `none`: κανένας πρόσθετος περιορισμός.
- `minimum`, default: `T >= min(extent,VLMAX)`.
- `multiple`: πλήρης άξονας ή πολλαπλάσιο του VLMAX.

Για FP32, `VLMAX = VLEN_bits * LMUL / 32`. Οι παραπάνω κανόνες είναι δικές μας
πολιτικές, όχι απαιτήσεις RVV ορθότητας. Δεν γίνεται ακόμη πλήρες μοντέλο
register pressure ή κοινή βελτιστοποίηση LMUL και register blocking.
Στο retained NHWC το k είναι εκτός band, συνεπώς μένει ολόκληρο 512 και δεν
έχει solver variable στην οποία να εφαρμοστεί vector policy.

## 11. Έλεγχοι πριν γίνει δεκτό το αποτέλεσμα

Το `solve.py` απαιτεί ένα Optimal block χωρίς fallback/error, σωστούς διαιρέτες,
τήρηση budget/policies και συμφωνία objective με τη διαγνωστική απαρίθμηση.
Μόνο τότε γράφει το τελικό `tile.sizes` του TileMind.

Το `prepare_probe` ελέγχει το retained input hash, ότι το band probe χρησιμοποίησε
ακριβώς αυτό το input, ότι η band συμφωνεί με το `probe.json` και ότι διατηρείται
ο vector άξονας. Το τελικό `flow.tile`, από `flow.py:16`, ελέγχει:

1. Ίδιο input schedule και ίδια επιλεγμένη band.
2. Σωστές συντεταγμένες `axis/size` στο log μετά το tiling για κάθε statement.
3. Ίδια σειρά point coordinates, λαμβάνοντας υπόψη την εκτύπωση `//1`.
4. Ίδιο marked vector άξονα στο παραγόμενο C.

Αυτοί είναι δομικοί έλεγχοι σύνδεσης εργαλείων, όχι γενική απόδειξη ορθότητας
μετασχηματισμών. Ο αριθμητικός host checker είναι πρόσθετος έλεγχος του παραδείγματος.
Το `flow.py` δεν εκτελεί αυτόματα binaries ή benchmarks.

## 12. Τα πειράματα που οδήγησαν στη σημερινή επιλογή

Αναλυτικά: [σύγκριση έξι μεγεθών](../../results/tilemind/six_axis_comparison/README.md).
Σειρά της εξάδας: `(oj,oi,r,s,c,k)`, LLC 2 MiB, objective πλήθους tiles.

| Περιορισμοί | Footprint | Tiles που επέλεξε ο solver | Εκτιμώμενα bytes |
|---|---|---|---:|
| Όλοι ελεύθεροι | Δικό μας bbox | `7,7,1,3,256,512` | 1.872.896 |
| Όλοι ελεύθεροι | Upstream TileMind | `7,7,1,3,256,512` | 1.823.744 |
| r,s,c ολόκληρα | Δικό μας bbox | `7,7,3,3,256,128` | 1.435.136 |
| r,s,c ολόκληρα | Upstream TileMind | `7,7,3,3,256,128` | 1.656.320 |

Ίδια tiles σε αυτό το case δεν αποδεικνύουν ισοδυναμία των δύο μοντέλων.
Το ενεργό frontend συνεχίζει να χρησιμοποιεί το δικό μας bbox footprint.

Στο αναδιατεταγμένο C η εξωτερική band ήταν `(oj,oi,r)`. Όταν ζητήθηκε `Tk=128`,
το Pluto κράτησε k=512. Δεν μίκρυνε αυτόματα άλλους άξονες για να αντισταθμίσει
το footprint: τα δοσμένα μεγέθη δεν επανεπιλύονται βάσει LLC από αυτό το pass.
Το πραγματικό footprint σύμφωνα με το upstream μοντέλο ανέβαινε από
1.656.320 σε 5.270.528 bytes. Αυτό είναι αποτυχία αντιστοίχισης της ζητούμενης
λύσης με το παραγόμενο C, όχι μέτρηση συγκεκριμένης επιβράδυνσης.

Το ίδιο Tk εφαρμόστηκε όταν το τελικό tiling έγινε στο αρχικό C με κατάλληλη
αντιστοίχιση sizes. Αυτό αποδεικνύει ότι ο vector άξονας δεν είναι γενικά
υποχρεωτικά untiled. Η σημερινή επιλεγμένη ροή όμως κρατά το αναδιατεταγμένο C
και περιορίζει την αναζήτηση στη δική του πραγματική band.

Στη δοκιμή [upstream footprint](../../results/tilemind/upstream_footprint_checks/results.json),
το να χαρακτηριστεί απλώς non-tileable ένα reduction μπορούσε να παραλείψει
τη συνεισφορά του: 68 bytes αντί 112 πραγματικών σε μικρό conv. Με πλήρη
σταθερό παράγοντα έδινε 140 στο ίδιο case· μικρό GEMM έδωσε 104/104.
Γι' αυτό «untiled» δεν σημαίνει «αφαιρούμε αυτόν τον άξονα από το footprint».

## 13. Όρια της σημερινής υλοποίησης

- Απαιτούνται preprocessed macros, στατικά FP32 arrays, explicit SCoP,
  zero-based ορθογώνια loops με σταθερά bounds και βήμα +1, affine προσβάσεις.
- Μη υποστηριζόμενες περιπτώσεις απορρίπτονται. Δεν προσφέρεται γενικός parser
  αυθαίρετου C, skewed schedules ή runtime shapes.
- Το `--identity` παραλείπει τον κύριο automatic scheduler/fusion. Η σημερινή
  ροή κρατά ήδη fused nests, αλλά δεν υλοποιεί το αρχικό ζητούμενο automatic
  maxfusion διαφορετικών nests. Το `intratileopt` έχει πιο περιορισμένο ρόλο.
- Η αλλαγή σειράς μπορεί να περιορίσει ποιοι άξονες ανήκουν στην τελική band.
  Δεν υπάρχει κοινή αναζήτηση loop order και cache tiles.
- Ολόκληρο LLC budget δεν εγγυάται ότι όλα τα δεδομένα παραμένουν στην cache.
  Το footprint είναι εκτίμηση working set, όχι μετρημένη κίνηση DRAM.
- Output-stationary register blocking δεν προκύπτει από το `read_only_constraint`.
  Αν το cache tiling κόβει reduction, ο RVV generator πρέπει να διατηρεί/φορτώνει
  σωστά τα partial sums. Ο υπάρχων NHWC generator δεν γενικεύθηκε εδώ.
- Αριθμητική ισότητα στα μικρά ακέραια FP32 δεδομένα του harness δεν εγγυάται
  bitwise ισότητα για αυθαίρετα floating-point δεδομένα και αναδιατάξεις αθροίσματος.
- Οι επιτυχημένες εκτελέσεις NHWC και FC1 που περιγράφονται παρακάτω δεν
  επικυρώνουν συνολικά MiniVGGNet, ResNet-18, όλα τα dInput kernels ή όλα τα
  FC/GEMM shapes με την τελική ροή.

## 14. Προέλευση στοιχείων και χαμένα πειράματα

| Κατηγορία | Τι τεκμηριώνει |
|---|---|
| Υπάρχων upstream και δικός μας κώδικας | Πραγματικά interfaces, παραμέτρους και σημερινή υλοποίηση |
| `runs/six_axis_comparison/` | Σωζόμενες επιλύσεις, σύγκριση footprints, Pluto/manual C και host checks |
| `runs/band_only_flow/nhwc_s2/` | Προηγούμενη πλήρης δοκιμή της σημερινής band-only ροής |
| Νέα εκτέλεση του επόμενου τμήματος | Fresh αναπαραγωγή από αρχικό C, με νέα logs και host check |
| `todo/tilemind.md` και παλιά memory notes | Ιστορικά αποτελέσματα των χαμένων scratchpad scripts, όχι fresh αναπαραγωγή |

Τα `s2_flow.py`, `s2_dinput.py`, `review_model.py` και τα παλιά scratchpad runs
χάθηκαν. Οι καταγραφές όπως «28 Optimal και 8 διαφορετικά tiled C» παραμένουν
στοιχεία σημειώσεων, όχι αποτελέσματα της νέας εκτέλεσης. Δεν αναζητήθηκαν
ξανά τα χαμένα αρχεία και δεν ανακατασκευάστηκε η παλιά DRAM traffic heuristic.

Τα παλιά patched πειράματα μεταφέρθηκαν στο
`/tmp/tilemind_patches_2026-11-10_tjfcrflj/demo_tilemind_dinput/`, μαζί με patches,
adapter, solver copies και logs. Ο κατάλογος και το archive manifest αφορούν
ιστορικό υλικό, όχι τη σημερινή αμετάβλητη εγκατάσταση. Το `/tmp` είναι προσωρινό.

## 15. Νέο πλήρες παράδειγμα μετά τη σύνταξη του report

Η νέα εκτέλεση ολοκληρώθηκε: από αρχικό C μέχρι tiled C και έναν host checker.
Χρησιμοποιήθηκε το NHWC stride-2 forward convolution του ResNet-18 layer4.0.conv1,
με N=1, C=256, K=512, φίλτρο 3×3 και output 7×7.

Φάκελος: [runs/report_example_2026-11-10/](../../results/tilemind/report_example_2026-11-10).
Η ακριβής εντολή αποθηκεύτηκε στο `command.json` και η έξοδος στο `flow.log`.

```sh
cd /home/stavros/pluto_work
~/.venvs/tilemind/bin/python -B tools/tilemind/flow.py \
  --input conv/resnet18/layer4_0_conv1/fwd/NHWC/pluto/tk128/input.c \
  --out-dir results/tilemind/report_example_2026-11-10/nhwc_s2 \
  --cache-bytes 2097152 --reserve-fraction 0 \
  --vlen 1024 --lmul 1
```

Το παράδειγμα δεν χρησιμοποιεί το `--probe-dir`, ώστε να εκτελεστούν ξανά
όλα τα στάδια του Pluto probe. Κάθε νέο run χρειάζεται ανύπαρκτο `--out-dir`.

Πραγματική δομή των κύριων flow artifacts:

```text
nhwc_s2/
  probe/
    discovery/                 αρχική ανακάλυψη band
    scheduled.c                αυθεντικό full-extent Pluto output
    normalized_input.c         διατηρούμενο C για το επόμενο pass
    probe.json                 order/vector/ονόματα/hashes
    band_probe/                log και output για τη νέα band
  tilemind/
    model.json                 band, πλήρη untiled extents, footprint, πολιτικές
    ilp_params.py              δικό μας config του upstream solver
    tilemind.log               πραγματική επίλυση
    tile.sizes                 απόφαση μόνο για τη band
    result.json                solver validation
  pluto/
    input.c, tile.sizes         τελικές είσοδοι του stock Pluto
    out.c, pluto.log            τελικό tiled C και schedule
    command.json               ακριβής Pluto εντολή
  result.json                  έλεγχος σύνδεσης των σταδίων
```

### 15.1 Αποτελέσματα της νέας εκτέλεσης

| Στάδιο / μέγεθος | Επαληθευμένο αποτέλεσμα |
|---|---|
| Αρχικό loop order | `(k,oj,oi,r,s,c)` |
| Αρχική band / full-extent probe sizes | `(k,oj,oi,r)` / `(512,7,7,3)` |
| Retained loop order | `(oj,oi,r,s,c,k)` |
| Generated names | `(t10,t12,t14,t16,t18,t19)` αντίστοιχα |
| Νέα εξωτερική band | `(t10,t12,t14)` = `(oj,oi,r)` |
| Μεταβλητές του solver | Τρεις: `d0_b0`, `d1_b0`, `d2_b0` |
| Πλήρη untiled extents | `s=3`, `c=256`, `k=512` |
| LLC budget | 2.097.152 bytes, reserve 0 |
| VLEN / LMUL / VLMAX | 1024 bits / 1 / 32 FP32 στοιχεία |
| Vector policy | `minimum`, χωρίς πρόσθετο περιορισμό στο k επειδή είναι εκτός band |
| TileMind status | Optimal |
| TileMind sizes | **7, 7, 1**, για `(oj,oi,r)` |
| Διαγνωστική απαρίθμηση | 8 συνδυασμοί, 4 εφικτοί, ελάχιστο πλήθος tiles 3 |
| Εκτιμώμενο footprint | **1.872.896 bytes** |
| Εφαρμογή από τελικό Pluto | PASS, ακριβώς τα τρία ζητούμενα sizes |
| Τελικός vector άξονας | k, ολόκληρο 512 |
| Αριθμητικός host checker | PASS, exit code 0, 25.088 outputs |
| RVV / Spike / board | Δεν εκτελέστηκαν |

Το footprint αυτού του tile αναλύεται ως εξής. Με `Toj`, `Toi`, `Tr` τα μόνα
μεταβλητά μεγέθη, και ολόκληρα s,c,k:

```text
I = 4 × 256 × (2×Toj + Tr − 2) × (2×Toi + 1)
W = 4 × Tr × 3 × 256 × 512
O = 4 × Toj × Toi × 512

Για (Toj,Toi,Tr) = (7,7,1):
I =   199.680 bytes
W = 1.572.864 bytes
O =   100.352 bytes
Σ = 1.872.896 bytes ≤ 2.097.152 bytes
```

Το bias αρχικοποιεί το output έξω από το SCoP και δεν περιλαμβάνεται ως
ξεχωριστό array στο παραπάνω footprint. Αν ένα επόμενο RVV kernel το διαβάζει
μέσα στην tiled εργασία, πρέπει να ληφθεί υπόψη εκεί.

Στο τελικό Pluto log εμφανίζεται:

```text
T(S1): (t10/7, t12/7, t14/1, t10, t12, t14//1, t16, t18, t19)
```

Στο τελικό φυσικό C ο r tile loop βρίσκεται εξωτερικά και ο point r loop,
λόγω μεγέθους 1, εξαφανίζεται. Έπειτα υπάρχουν τα oj,oi,s,c και το marked k.
Αυτό είναι πραγματικό αποτέλεσμα strip-mining και τοποθέτησης tile loops,
όχι ένδειξη ότι χάθηκε ο r άξονας. Ο RVV generator χρειάζεται υποστήριξη των
partial sums μεταξύ διαφορετικών r tiles.

### 15.2 Host compilation και αριθμητικός έλεγχος

Έγινε μία μεταγλώττιση και μία εκτέλεση του τελικού C:

```sh
gcc -O1 -Wno-unknown-pragmas \
  results/tilemind/report_example_2026-11-10/nhwc_s2/pluto/out.c \
  -o results/tilemind/report_example_2026-11-10/nhwc_s2/pluto/host_check
results/tilemind/report_example_2026-11-10/nhwc_s2/pluto/host_check
```

Αποτέλεσμα:

```text
checksum 97.0 reference 97.0
exit code: 0
```

Ο υπάρχων checker συγκρίνει κάθε ένα από τα 7×7×512 outputs με double reference
και επιστρέφει αποτυχία αν υπάρχει έστω ένα λάθος ή διαφορετικό checksum.
Η επιτυχία αφορά τα συγκεκριμένα υπάρχοντα δεδομένα του harness, όχι μέτρηση
απόδοσης ή γενική μελέτη floating-point σφάλματος. Δεν έγινε νέα καμπάνια
unit tests σε αυτή την εκτέλεση.

### 15.3 Αρχεία για έλεγχο και αναπαραγωγή

- [Ακριβής εντολή flow](../../results/tilemind/report_example_2026-11-10/command.json).
- [Συγκεντρωμένος έλεγχος και hashes](../../results/tilemind/report_example_2026-11-10/validation.json):
  Python/GCC versions, upstream commits, έξοδοι host checker και SHA256 των έξι
  δικών μας scripts που χρησιμοποιήθηκαν.
- [Retained C](../../results/tilemind/report_example_2026-11-10/nhwc_s2/probe/normalized_input.c).
- [Band probe log](../../results/tss/tilemind/runs/report_example_2026-11-10/nhwc_s2/probe/band_probe/pluto.log),
  band στη γραμμή 33.
- [Μοντέλο](../../results/tilemind/report_example_2026-11-10/nhwc_s2/tilemind/model.json) και
  [config του solver](../../results/tilemind/report_example_2026-11-10/nhwc_s2/tilemind/ilp_params.py).
- [TileMind log](../../results/tss/tilemind/runs/report_example_2026-11-10/nhwc_s2/tilemind/tilemind.log),
  Optimal στη γραμμή 106, και [tile.sizes](../../results/tilemind/report_example_2026-11-10/nhwc_s2/tilemind/tile.sizes).
- [Τελικό tiled C](../../results/tilemind/report_example_2026-11-10/nhwc_s2/pluto/out.c),
  kernel από τη γραμμή 20, vector pragma στη γραμμή 28.
- [Τελικό Pluto log](../../results/tss/tilemind/runs/report_example_2026-11-10/nhwc_s2/pluto/pluto.log),
  εφαρμοσμένο tile schedule στη γραμμή 59.
- [Host εντολές](../../results/tilemind/report_example_2026-11-10/nhwc_s2/pluto/host_commands.json),
  [build log](../../results/tss/tilemind/runs/report_example_2026-11-10/nhwc_s2/pluto/build.log),
  [check log](../../results/tss/tilemind/runs/report_example_2026-11-10/nhwc_s2/pluto/check.log).
- [Τελικό flow result](../../results/tilemind/report_example_2026-11-10/nhwc_s2/result.json).

Το `tilemind/result.json` δηλώνει `tiled_c_generated=false`, επειδή αφορά μόνο
το στάδιο του solver. Το root `nhwc_s2/result.json` δηλώνει `true`, επειδή αφορά
τη συνολική ολοκληρωμένη ροή μέχρι το τελικό Pluto pass.

## 16. Πρόσθετο πλήρες παράδειγμα: FC1 MiniVGGNet, βάρη 8 MiB

Μετά την εξέταση του εκφυλισμένου NHWC tiling `(7,7,1)`, εκτελέστηκε η ίδια
ροή στο υπάρχον `fc/minivggnet/fc1/fwd/reference/pluto_fc_forward_input.c`, χωρίς αλλαγή του input ή της
ενεργής υλοποίησης. Έγινε preprocessing με `gcc -E -P` σε νέο run directory,
fresh flow από `--input` και ένας αριθμητικός host checker.

Αναλυτικά στοιχεία και εντολές:
[runs/fc1_band_only_2026-11-10/README.md](../../results/tilemind/fc1_band_only_2026-11-10/README.md).

| Μέγεθος / στάδιο | Επαληθευμένο αποτέλεσμα |
|---|---|
| FC1 | `c[32][512] += a[32][4096] × b[4096][512]` |
| Βάρη | 4096×512×4 = **8.388.608 bytes = 8 MiB** |
| Band από Pluto | `(i,j,p)`, ολόκληρο το nest |
| Vector άξονας | p |
| LLC budget | 2.097.152 bytes, reserve 0 |
| TileMind | Optimal, tiles **`(32,2048,128)`** |
| Πλήθος tiles | 1×2×4 = **8** |
| Εκτιμώμενο footprint a+b+c | **1.327.104 bytes** |
| Εφαρμογή από stock Pluto | PASS, με εξωτερικούς και εσωτερικούς tile/point loops |
| Host checker | **16.384 outputs, μηδέν αποκλίσεις**, exit code 0 |
| RVV / Spike / board | Δεν εκτελέστηκαν |

Το βάρος ανά tile είναι 2048×128×4 = 1.048.576 bytes, το a tile είναι
32×2048×4 = 262.144 bytes και το c tile είναι 32×128×4 = 16.384 bytes.
Ο τύπος είναι `4*(Ti*Tj + Tj*Tp + Ti*Tp)`. Η objective έχει ελάχιστο 8 tiles
στην οικογένεια upstream διαιρετών· δεν αποδεικνύει μοναδική ή ταχύτερη επιλογή.

Το παραγόμενο [out.c](../../results/tilemind/fc1_band_only_2026-11-10/flow/pluto/out.c), από τη
γραμμή 17, έχει t2=0..1 ως j tile loop, t3=0..3 ως p tile loop, t5 από
`2048*t2` έως `2048*t2+2047` και marked vector t6 από `128*t3` έως `128*t3+127`.
Εδώ υπάρχει μη τετριμμένο tiling, σε αντίθεση με το NHWC παράδειγμα όπου οι
μεταβλητοί άξονες είχαν πρώτα μήκη 7,7,3 και μόνο διαιρέτες 1/full extent.

Ο παλιός FC checker μόνο τύπωνε checksum και επέστρεφε πάντα 0. Χρησιμοποιήθηκε
χωριστό host wrapper που περιλαμβάνει το αυθεντικό Pluto output χωρίς αλλαγή
του kernel, με μικρά ακέραια FP32 δεδομένα που εξαρτώνται από όλους τους δείκτες
και σύγκριση κάθε output με double reference. Η έξοδος είναι:

```text
outputs 16384 mismatches 0 max_error 0.0 checksum -143.0 reference -143.0
```

Τα commands, τα logs και τα hashes υπάρχουν στο αντίστοιχο run directory και
στο [validation.json](../../results/tilemind/fc1_band_only_2026-11-10/validation.json).
Επειδή το reduction j κόβεται, το επόμενο RVV στάδιο χρειάζεται σωστό χειρισμό
partial sums. Δεν επικυρώθηκε εδώ ο υπάρχων FC RVV generator.

## 17. Matrix VLEN/LMUL και αυτόματο pruning

Το αρχικό FC1 Tp128 δεν επέτρεπε μεγαλύτερο ενεργό μήκος στο VLEN1024/m8
από ό,τι στο m4. Αυτό δεν καθιστά το m8 παράνομο, αλλά ο ίδιος αριθμός χρήσιμων
στοιχείων σε μεγαλύτερο register group δεν αποτελεί κέρδος ενεργού μήκους.
Η νέα επιλογή εξετάζει ξανά τα tiles για κάθε grouping πριν το απορρίψει.

Προστέθηκε `flow.py --matrix` για VLEN **256,512,1024,2048,4096,8192** και
LMUL **1,2,4,8**, με ελάχιστο νέο κώδικα επιλογής στο δικό μας `matrix.py`.
Το `solve.py --export-candidates` διαβάζει το global `valid_tiles` από το
dictionary που επιστρέφει το `runpy.run_path` μετά την ολοκλήρωση του upstream
solver και το αποθηκεύει. Δεν αλλάζει το upstream source ή τις συναρτήσεις του.
Δεν υπάρχει upstream API που να επιστρέφει απευθείας όλες τις εφικτές λύσεις.

Ο κοινός δικός μας filter απαριθμεί αυτούς τους συνδυασμούς με το ίδιο config
capacity/keep-whole constraint και αποθηκεύει όλους τους εφικτούς, όχι μόνο
τα ελάχιστα ως προς cache tile count. Το base pool έχει vector policy `none`.

Για κάθε ζεύγος VLEN/LMUL, η δική μας πολιτική προτιμά λεξικογραφικά:

1. Μέγιστο μέσο ενεργό μήκος `T/ceil(T/VLMAX)` για τον vector άξονα.
2. Ελάχιστο πλήθος cache tiles.
3. Μεγαλύτερο vector tile και έπειτα deterministic σειρά στα υπόλοιπα sizes.

Το μέτρο λαμβάνει υπόψη ουρές. Δεν είναι αριθμός lanes, συνολική VRF κατοχή
ή πρόβλεψη κύκλων. Στα άλλα kernels αυτή η προτεραιότητα μπορεί να προτιμήσει
περισσότερα cache tiles για μεγαλύτερο ενεργό μήκος· δεν είναι μόνο tie-break.
Το μεγαλύτερο LMUL απορρίπτεται αν δεν αυξάνει το μέσο ενεργό μήκος έναντι
επιλεγμένου μικρότερου LMUL στο ίδιο VLEN. Το register budget του unrolling
παραμένει χωριστός έλεγχος του RVV generator.

Η νέα πραγματική εκτέλεση βρίσκεται στο
[runs/fc1_vlen_lmul_matrix_2026-11-10/README.md](../../results/tilemind/fc1_vlen_lmul_matrix_2026-11-10/README.md).
Το FC1 έδωσε **744 εφικτούς από 780 συνδυασμούς** χωρίς single-case vector
περιορισμό. Η πολιτική επέλεξε `(Ti,Tj,Tp)=(32,512,512)` για όλα τα ζεύγη,
με footprint **1.179.648 bytes** και 8 cache tiles.

| VLEN | Επιλεγμένα LMUL | Απορριφθέντα LMUL |
|---:|---|---|
| 256 | 1,2,4,8 | — |
| 512 | 1,2,4,8 | — |
| 1024 | 1,2,4,8 | — |
| 2048 | 1,2,4,8 | — |
| 4096 | 1,2,4 | 8 |
| 8192 | 1,2 | 4,8 |

Δημιουργήθηκαν scalar C και metadata για **21 επιλεγμένα ζεύγη**· για τα τρία
απορριφθέντα δεν δημιουργήθηκε κώδικας. Επειδή εδώ τα tiles συνέπεσαν, τα 21
scalar C είναι ίδιες byte copies ενός και μόνο stock Pluto output. Αυτό είναι
σωστό: οι διαφορές VLEN/LMUL θα εμφανιστούν στο επόμενο RVV στάδιο.

Πέρασαν δύο στοχευμένοι unit έλεγχοι του selection/pruning και ένας host
checker του μοναδικού scalar output, με 16.384 outputs, μηδέν αποκλίσεις και
έλεγχο ότι όλα τα αντίγραφα έχουν ίδια SHA256. Δεν έγινε RVV/Spike/board.
Ο υφιστάμενος RVV generator δεν συνδέθηκε ακόμη με το manifest.

## 18. Επιβεβαίωση ότι k και FLAT t μπορούν να γίνουν cache tiled

Το ότι ο vector άξονας είναι εκτός της band του retained C δεν αποτελεί
γενική απαγόρευση του Pluto. Ελέγχθηκε εκ νέου η εναλλακτική: εφαρμογή tiling
στο αρχικό input, όπου ο άξονας ανήκει στην band, και intratile optimization
στο ίδιο pass για να μετακινηθεί ο point vector loop εσωτερικά.

Χρησιμοποιήθηκε stock Pluto με `--tile --identity --intratileopt --prevector
--nounrolljam --noparallel --nodiamond-tile --pet --debug`, αποκλειστικά σε
αντίγραφα στο `/tmp/pluto_vector_band_ciqt6uwd/`.

| Case | Αρχική band | Δοκιμαστικά sizes | Τελικό αποτέλεσμα |
|---|---|---|---|
| NHWC | `(k,oj,oi,r)` | `(128,7,7,3)` | Τέσσερα k tiles και εσωτερικός vector k των 128 |
| FLAT dInput N32/C32/K32/T1088 | `(n,c,t,k)` | `(32,32,64,32)` | Δεκαεπτά t tiles και εσωτερικός vector t των 64 |

Τα sizes αυτά δόθηκαν χειροκίνητα για έλεγχο της δυνατότητας του Pluto, όχι ως
νέα αποτελέσματα TileMind. Στην έξοδο NHWC τα vector bounds είναι `128*t2`
και `128*t2+127`. Στην έξοδο FLAT είναι `64*t6` και `64*t6+63`.

Πέρασαν ένας αριθμητικός host έλεγχος ανά kernel: NHWC 25.088 outputs με
`checksum 97.0 reference 97.0`, FLAT 1.114.112 outputs με μηδέν αποκλίσεις
από double reference σε μικρά ακέραια FP32 δεδομένα. Δεν έγινε RVV/Spike/board.

Δοκιμάστηκαν επίσης τα υπαρκτά αλλά μη εμφανιζόμενα στο help `--ft 0 --lt 5`
πάνω στο retained NHWC. Δεν επέκτειναν την band ώστε να περιλάβει το k.
Ο κώδικας του stock Pluto βρίσκει outermost bands στο `lib/tile.c:217`, ενώ
το `pluto_tile_band` παίρνει first/last από το ίδιο το αντικείμενο Band.
Τα συγκεκριμένα flags δεν παρέχουν την επιθυμητή επέκταση στην παρούσα έκδοση.

Για ενσωμάτωση αυτής της εναλλακτικής, ο TileMind πρέπει να χρησιμοποιεί την
band του input στο οποίο θα εφαρμοστεί πραγματικά το τελικό tiling, και το
τελικό pass να επιτρέπει `--intratileopt`. Πρέπει να ελεγχθεί ξανά ο τελικός
vector άξονας για κάθε επιλεγμένο tiling. Ο σημερινός έλεγχος αμετάβλητης
σειράς point coordinates δεν μπορεί να παραμείνει αυτούσιος, αφού η νέα
διαδρομή ζητά σκόπιμα intra-tile αναδιάταξη.

Δεν αλλάχτηκε ακόμη η ενεργή band-only ροή από αυτό το capability probe.
Δεν τεκμηριώνεται καθολική λύση για αυθαίρετα fused kernels ή loops με άλλες
εξαρτήσεις. Τα αναλυτικά artifacts είναι προσωρινά στο παραπάνω `/tmp` directory·
τα συμπεράσματα και οι έλεγχοι διατηρούνται εδώ.

## 19. Τρέχουσα ροή στο MiniVGGNet FLAT dInput N32

Εφαρμόστηκε η ενεργή ροή χωρίς αλλαγές στο conv1_2 dInput με
N=32, C=K=32, P=Q=32 και FLAT t=1088. Η είσοδος του ιστορικού demo
αντιγράφηκε μόνιμα σε νέο run directory· δεν χρησιμοποιήθηκαν ο παλιός
adapter, patched solver ή παλιό Python περιβάλλον.

Δείκτης με links για όλα τα στάδια και κάθε VLEN/LMUL:
[runs/minivgg_dinput_flat_n32_2026-11-10/README.md](../../results/tilemind/minivgg_dinput_flat_n32_2026-11-10/README.md).

| Στάδιο / μέγεθος | Πραγματικό αποτέλεσμα |
|---|---|
| Retained σειρά | n,c,k,r,s,t |
| Τελική band | n,c,k |
| Επιλεγμένα tiles | **8,32,16** |
| Εκτός band | r=3, s=3, t=1088, ολόκληρα στο footprint |
| Footprint I/W/O | 592.896 / 18.432 / 1.114.112 bytes |
| Συνολικό footprint | **1.725.440 / 2.097.152 bytes** |
| Υποψήφιοι | 182 εφικτοί από 216 συνδυασμούς |
| Matrix | **24 selected, 0 skipped**, με ίδιο cache tiling |
| Πραγματικά tile loops | 4 στο n και 2 στο k, με αντίστοιχα point loops |
| Vector loop | Πλήρες t=1088, χωρίς cache tile στο t |
| Τελικό pass | identity/nointratileopt/nounrolljam, όπως πριν |
| Host checker | **1.114.112 outputs, μηδέν αποκλίσεις**, exit 0 |

Δημιουργήθηκαν 24 ξεχωριστά scalar C/metadata directories από μία κοινή
αυθεντική έξοδο Pluto. Έγινε ένας αριθμητικός host checker και επιβεβαιώθηκε
ίδια SHA256 στις copies. Με πλήρες t=1088, κάθε αύξηση LMUL αυξάνει το μέσο
ενεργό μήκος για τα συγκεκριμένα έξι VLEN, επομένως δεν έγινε pruning.
Αυτό δεν σημαίνει πλήρη χρήση κάθε group ή αποδεδειγμένο κέρδος χρόνου.
Δεν έγινε RVV generation, Spike, board ή performance measurement.

## 20. Λογικά επόμενα βήματα

1. Εξέταση του παραγόμενου C και των partial sums πριν συνδεθεί RVV generator.
2. Σύνδεση του συγκεκριμένου επιτυχημένου FC1 παραδείγματος με τον RVV generator,
   χωρίς γενικευμένη νέα καμπάνια tests σε κάθε μικρή αλλαγή.
3. Προσαρμογή kernel-specific unrolling/register blocking με βάση τα πραγματικά
   tiles και το επιλεγμένο LMUL· έπειτα RVV compilation/Spike με χωριστή εντολή.
4. Αν απαιτηθεί αυτόματο maxfusion, ξεχωριστή επίλυση αυτού του scheduling
   σταδίου. Δεν πρέπει να παρουσιαστεί το σημερινό identity probe ως maxfusion.
5. Η αντικατάσταση του δικού μας footprint με upstream τύπους παραμένει πιθανή
   μείωση κώδικα, αφού τεκμηριωθεί επαρκώς για τις συγκεκριμένες affine προσβάσεις.

Δεν χρειάζεται patch για την υλοποιημένη band-only σύνδεση. Το ουσιαστικό δικό
μας έργο είναι η δημιουργία σωστού config και ο έλεγχος ότι το Pluto εφαρμόζει
ακριβώς τη λύση για την οποία ελέγχθηκε το LLC budget.
