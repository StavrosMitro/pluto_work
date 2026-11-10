# TileMind: frontend για Ara και χάρτης αρχείων

Οργάνωση: 2026-11-10. Το upstream εργαλείο, ο δικός μας κώδικας και τα παλιά
πειράματα έχουν διαφορετικές θέσεις.

## Αυθεντικό TileMind

Repository: `/home/stavros/TileMind`.

- Origin: `https://github.com/oshy516/TileMind.git`
- Commit: `29eccd85ad47751124593f07d158099d15c035a4` (detached HEAD).
- Δεν εφαρμόζεται κανένα δικό μας patch.
- Τα δύο scripts που χρησιμοποιούσαμε είναι στο
  `/home/stavros/TileMind/linear-algebra/blas/gemm/`:
  - `benchmark_preprocess.py`: upstream frontend.
  - `benchmark_ilp_auto.py`: upstream sequential solver.
- Το repository έχει και άλλες εκδοχές των scripts, ανά benchmark. Η παραπάνω
  εκδοχή GEMM είναι εκείνη με την οποία συγκρίθηκαν τα προηγούμενα πειράματα.
- Τα configs και τα generated παραδείγματα που περιλαμβάνει το ίδιο το upstream
  repository είναι επίσης upstream αρχεία, όχι δικές μας ρυθμίσεις για Ara.

Το Python περιβάλλον βρίσκεται χωριστά στο `/home/stavros/.venvs/tilemind`.
Οι εξαρτήσεις καταγράφονται στο `requirements.txt` αυτού του φακέλου. Ο δικός μας
κώδικας χρησιμοποιεί pycparser/SymPy· ο upstream solver εισάγει NumPy/PuLP.

## Δικά μας αρχεία

Ο παρών φάκελος `/home/stavros/pluto_work/tss/tilemind/` είναι η θέση της
ενσωμάτωσης για Ara. Ο νέος κώδικας δεν εφαρμόζει patches και δεν αντιγράφει τον
upstream solver σε κάθε run.

| Αρχείο | Ρόλος |
|---|---|
| `input_parser.py` | Κανονικοποίηση δικού μας C και κλήση των αυθεντικών TileMind συναρτήσεων ανάλυσης |
| `kernel.py` | Έλεγχοι affine προσβάσεων και δικό μας συντηρητικό μοντέλο LLC bytes |
| `frontend.py` | Pluto schedule/band/vector axis → `model.json` και `ilp_params.py` |
| `solve.py` | Κλήση αμετάβλητου solver, έλεγχος απάντησης, παραγωγή `tile.sizes` |
| `test_frontend.py` | Έλεγχοι footprint, περιορισμών, απορρίψεων και σύνδεσης με solver |
| `CODEBASE.md` | Επεξήγηση του κώδικα, των δικών μας επιλογών και των ορίων |
| `upstream.json` | Upstream paths/commit/hashes |
| `runs/` | Παραγόμενα δικά μας configs/models/results, χωριστά ανά περίπτωση/LMUL |

Διάβασε πρώτα το [CODEBASE.md](CODEBASE.md). Τα παλιά `s2_flow.py`, `s2_dinput.py`
και `review_model.py` χάθηκαν· ο νέος κώδικας είναι νέα, περιορισμένη υλοποίηση,
με objective πλήθους tiles. Δεν ανακτά τη χαμένη traffic heuristic.

Ο solver ελέγχει αν υπάρχει το config στο working directory. Το `solve.py`
χρησιμοποιεί `runpy` από εκεί, ώστε να εισαχθεί **το δικό μας** `ilp_params.py`
και όχι το ομώνυμο upstream παράδειγμα. Επαληθεύει πρώτα τα upstream hashes.

## Parser εισόδου χωρίς αλλαγή στο TileMind

Το `input_parser.py` παράγει **αντίγραφο του δικού μας input**, όχι αλλαγμένο
TileMind script. Αποτιμά σταθερές ακέραιες εκφράσεις σε loop bounds, array shapes
και subscripts και μορφοποιεί τα loops σε χωριστές γραμμές. Για παράδειγμα,
`t < 32*(32+2)` γίνεται `t < 1088` και `r*(32+2)` γίνεται `r*34`.
Δεν αναδιατάσσει loops ή statements και δεν αλλάζει τα αρχικά αρχεία.

Έπειτα καλεί τις αυθεντικές `extract_computation_code`, `analyze_loop_structure`
και `analyze_array_accesses` με κανονικοποιημένα κόστη. Δεν καλεί το upstream
`main`, host cache detection ή microbenchmark και δεν τροποποιεί συναρτήσεις.
Ελέγχει ότι τα upstream loop sizes/statement count/arrays συμφωνούν με το C·
fallback μεγέθη όπως το 1000 δεν γίνονται αποδεκτά.

Αυτόνομη χρήση, από το project root, για ήδη preprocessed C:

```sh
~/.venvs/tilemind/bin/python -B tss/tilemind/input_parser.py \
  /path/to/input.c --out-dir tss/tilemind/runs/input_review
```

Παράγονται `normalized_input.c`, `upstream_frontend.json` και
`upstream_frontend.log`. Το `frontend.py` εκτελεί πλέον αυτό το βήμα αυτόματα.
Η διόρθωση της μορφής εισόδου δεν αντικαθιστά το μοντέλο LLC: η upstream
γεννήτρια footprint χρησιμοποιεί τα ονόματα iterators, χωρίς να διατηρεί
συντελεστές/offsets όπως στο `2*x+r`. Ο συντηρητικός υπολογισμός αυτής της
γεωμετρίας παραμένει δικός μας στο `kernel.py` και δηλώνεται ως τέτοιος.

## Χρήση του νέου frontend

Είσοδοι: το `input.c` που δόθηκε στο Pluto, το debug log του tiling probe και
το παραγόμενο C με το vector pragma. Το input πρέπει να έχει αναπτυγμένα macros,
στατικά FP32 arrays και ένα explicit SCoP. Ο adapter δεν τρέχει το Pluto.

Για τη νέα ροή το αρχικό probe χρησιμοποιεί `--maxfuse --tile --nounrolljam
--noparallel --nodiamond-tile --intratileopt --debug`, χωρίς `--identity`, ώστε
να βρεθούν schedule/fusion. Το δοκιμαστικό default tiling εκθέτει τις bands και
τον vector άξονα· τα default μεγέθη του probe δεν υιοθετούνται ως τελική επιλογή.

Παράδειγμα προετοιμασίας από τα υπάρχοντα NHWC αρχεία, από το project root:

```sh
~/.venvs/tilemind/bin/python -B tss/tilemind/frontend.py \
  --input conv/nhwc_s2/pluto/tk128/input.c \
  --pluto-log conv/nhwc_s2/pluto/tk128/out.log \
  --pluto-output conv/nhwc_s2/pluto/tk128/out.c \
  --out-dir tss/tilemind/runs/review_nhwc_m1 \
  --vlen 1024 --lmul 1 --keep-whole r
```

Το παράδειγμα διαβάζει παλιά artifacts με identity scheduling· δεν αποτελεί
νέα δοκιμή της φάσης maxfuse. Όταν εξετάσουμε το παραγόμενο μοντέλο, ο solver καλείται:

```sh
~/.venvs/tilemind/bin/python -B tss/tilemind/solve.py \
  tss/tilemind/runs/review_nhwc_m1
```

Το `tile.sizes` γράφεται μόνο μετά από Optimal, έλεγχο byte budget/policies και
συμφωνία με τη διαγνωστική απαρίθμηση. Για κάθε νέα ρύθμιση χρησιμοποιείται νέος
φάκελος, χωρίς overwrite. Η δεύτερη κλήση Pluto και το RVV script είναι επόμενα
στάδια και δεν εκτελούνται από αυτά τα scripts.

Έλεγχοι της έκδοσης με parser: `runs/parser_checks/unit-tests.log` και
προετοιμασία τεσσάρων υπαρχόντων cases στο `runs/parser_checks/validation.json`.
Τα `runs/frontend_checks/` διατηρούν τα αποτελέσματα της προηγούμενης έκδοσης.

Έλεγχος εγκατάστασης: `/tmp/tilemind_install_check_7dmfovst/` περιέχει νέο,
μικρό δικό μας config (`4×8`, budget 128 bytes), ακριβή εντολή και solver log.
Ο αμετάβλητος solver έδωσε Optimal, tiles `4,8`, objective `1`. Το `pip check`
πέρασε και το upstream git working tree παρέμεινε καθαρό. Πρόκειται για έλεγχο
εγκατάστασης/config import, όχι για ανακατασκευή του adapter ή έλεγχο Ara.

## Παλιές δοκιμές με patches — μόνο στο /tmp

Αρχείο πειραμάτων:
`/tmp/tilemind_patches_2026-11-10_tjfcrflj/demo_tilemind_dinput/`.

Μεταφέρθηκε ολόκληρος ο παλιός φάκελος για να μείνουν μαζί κώδικας και στοιχεία:

- `tilemind.patch`: τα δύο patches.
- `run.py`: παλιός adapter μαζί με την παραγωγή των patches.
- `runs_v1024/`: patched solver copies, δικά μας parameters, tiles, C και logs.
- `cache_config_tests/`: οι τρεις δοκιμές αφαίρεσης του LLC patch. Και οι τρεις
  διατηρούν το patch των vector υποψηφίων.
- `probe/`, `input.c`, `upstream/`, `.venv`, αρχικό `README.md`.

Το `/tmp/tilemind_patches_2026-11-10_tjfcrflj/archive_manifest.json` καταγράφει
τις προηγούμενες/νέες διαδρομές και hashes όλων των αρχείων. Επαληθεύτηκε ότι
η μεταφορά διατήρησε 1.675 εγγραφές αρχείων και symlinks.
Το ιστορικό δεν είναι τρέχουσα εγκατάσταση: το παλιό `run.py` και το παλιό venv
περιέχουν παραδοχές για την προηγούμενη θέση τους. Το `/tmp` είναι προσωρινό,
όπως ζητήθηκε, και μπορεί να καθαριστεί σε επανεκκίνηση.

## Συμφωνημένη ροή

Pluto scheduling με `--maxfuse` → δικός μας adapter → αμετάβλητος TileMind
solver → `tile.sizes` → stock Pluto → δικό μας RVV/register-blocking script.
Χωριστά τελικά nests αξιολογούνται σε χωριστά αρχεία.

Δεν προτείνεται αλλαγή του μοντέλου automatic sizing του Pluto ή patch του
TileMind. Η οικογένεια υποψηφίων παραμένει εκείνη των upstream διαιρετών.
Ο adapter υποστηρίζει fused statements με συμβατά ορθογώνια domains και μία band.
Η διατήρηση/επαλήθευση του schedule μεταξύ των δύο κλήσεων του Pluto παραμένει
εκκρεμότητα της πλήρους ροής. Δεν αρκεί `--identity` στο αρχικό, μη μετασχηματισμένο
input αν η πρώτη κλήση άλλαξε τη σειρά.
