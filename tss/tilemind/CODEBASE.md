# Πώς δουλεύει ο νέος κώδικας

Αυτή είναι η πρώτη έκδοση του δικού μας frontend. Το Pluto παραμένει υπεύθυνο
για schedule/fusion και για την παραγωγή tiled C. Ο αμετάβλητος TileMind solver
παραμένει υπεύθυνος για την επιλογή tile sizes μέσα στην οικογένεια διαιρετών.
Ο δικός μας κώδικας περιγράφει το kernel, τους περιορισμούς και το κριτήριο.

## 0. `input_parser.py`: προσαρμογή του δικού μας C στην upstream είσοδο

Η `normalize_source` χρησιμοποιεί AST για να αποτιμήσει σταθερές ακέραιες
εκφράσεις και να παράγει χωριστό `normalized_input.c`. Δεν κάνει source-level
αντικαταστάσεις μέσα στο TileMind. Υποστηρίζει σταθερά `+`, `-`, `*` και unary
signs στα bounds/shapes/subscripts, με έλεγχο εύρους int32. Δεν μαντεύει τιμές
για runtime expressions. Τα macros χρειάζονται προηγουμένως preprocessing.
Δεν αλλάζει loop order, statement order ή τη σημασία του SCoP.

Η `analyze_upstream` εισάγει το pinned αυθεντικό `benchmark_preprocess.py` και
καλεί συγκεκριμένες συναρτήσεις του, χωρίς `main` ή αλλαγή σε globals/functions:
`extract_computation_code`, `analyze_loop_structure`, `analyze_array_accesses`.
Τα κόστη είναι 1.0 για την ανάλυση· δεν εκτελούνται host probes. Τα αποτελέσματα
ελέγχονται απέναντι στα στατικά bounds, statements και arrays που διαβάστηκαν
από το C. Διατηρούνται το log και η σύνοψη στο μοντέλο.

Αυτό διορθώνει το γνωστό parsing πρόβλημα του `32*(32+2)`. Δεν αποδίδουμε στον
upstream parser την ανακάλυψη της γεωμετρίας των footprints: η συνάρτηση
`analyze_array_dimensions` κρατά ποια loop variables υπάρχουν σε ένα index και
τα πολλαπλασιάζει, χωρίς συντελεστές ή offsets. Η αντικατάσταση του 1088 από
literal δεν αρκεί για halo/stride accounting. Αυτός είναι ο χωριστός ρόλος του
παρακάτω δικού μας μοντέλου.

## 1. `kernel.py`: έλεγχοι και μοντέλο των προσβάσεων

Η `read_kernel` διαβάζει C με pycparser. Δεν αναγνωρίζει «conv» από το όνομα ούτε
αντικαθιστά άγνωστο kernel με GEMM. Διαβάζει τα loop bounds, τα FP32 array shapes,
τα statements και τα affine subscripts μέσα σε ένα explicit SCoP.
Υποστηρίζει και πολλά statements, όπως το fused `B=A+1; D=B*2`.

Τα bounds πρέπει να είναι σταθεροί ακέραιοι μετά το preprocessing, τα loops να
είναι ορθογώνια από 0 με βήμα +1 και τα subscripts ακέραια affine. Προσβάσεις έξω από
τις δηλωμένες διαστάσεις, μη ορθογώνια domains, pointers/calls/side effects και
μη υποστηριζόμενες μορφές απορρίπτονται. Οι επαναλαμβανόμενοι iterator names
χρειάζονται τα ίδια domains σε όλα τα statements.

Η `byte_boxes` αντικαθιστά τα μήκη των tiled αξόνων με μεταβλητές tile sizes.
Τα υπόλοιπα loops συνεισφέρουν ολόκληρο το εύρος τους. Για subscript όπως
`2*x+r`, με spatial tile Tx και ολόκληρο reduction μήκους 3, το εύρος είναι
`2*(Tx-1)+3`. Το γινόμενο των spans επί 4 δίνει FP32 bytes.

Ένας πίνακας μετριέται μία φορά, ακόμη και αν χρησιμοποιείται σε πολλά fused
statements. Προσβάσεις με τους ίδιους affine συντελεστές ενώνονται με βάση τα
offsets. Αν οι συντελεστές διαφέρουν, χρησιμοποιείται συντηρητικά ολόκληρη η
αντίστοιχη δηλωμένη διάσταση. Αυτό αποφεύγει λάθος υπόθεση για το tile anchor,
αλλά μπορεί να αποκλείσει χρήσιμα tiles. Δεν χρησιμοποιείται νέο ISL engine.

Τα footprints αφορούν τα arrays που αγγίζει το scalar SCoP. Δεν είναι misses,
traffic ή πρόβλεψη κύκλων. Δεν περιλαμβάνουν code/stack ούτε επιπλέον προσβάσεις
που μπορεί αργότερα να εισαγάγει ο RVV generator, π.χ. bias μέσα στο kernel.

## 2. `frontend.py`: τι ζητάμε από τον TileMind

Η `read_schedule` διαβάζει από το Pluto debug log το αρχικό schedule κάθε
statement και την εξωτερική tilable band. Από το τελικό schedule και το
`#pragma vector always` στο C εντοπίζει τον υποψήφιο vector άξονα. Οι scalar
schedule coordinates δεν παίρνουν τιμή στο `tile.sizes`.

Η πρώτη έκδοση υποστηρίζει permutations των αρχικών loops, μία κοινή band και
matching loop names/domains στα fused statements. Skewed/σύνθετες συντεταγμένες
ή πολλές bands απορρίπτονται. Ο vector άξονας του τελικού επιλεγμένου tiling θα
χρειαστεί νέο έλεγχο μετά τη δεύτερη κλήση Pluto.

Η `prepare` συνδυάζει το schedule και τα footprints σε `model.json`. Το αρχείο
καταγράφει original axis names, ranges, shapes, footprints, budget, VLEN/LMUL,
policy, hashes των εισόδων και του frontend. Τα solver names είναι `d0_b0`,
`d1_b0`, ... με τη σειρά της band· η αντιστοίχιση παραμένει στο μοντέλο.
Πλέον προηγείται αυτόματα η κανονικοποίηση και η upstream ανάλυση. Η έκδοση
του μοντέλου είναι 2 και καταγράφεται hash του `normalized_input.c`.

Η `parameters` γράφει το `ilp_params.py`:

- `L1_size = budget_bytes`: χρησιμοποιούμε την αριθμητική υποδοχή ως LLC budget.
- `read_only_constraint`: κοινό byte footprint όλων των arrays.
- `read_write_constraint = None`: δεν ενεργοποιείται ξεχωριστός L2 περιορισμός.
- Omit array-role declarations και κενό column-major metadata, ώστε να μην
  αλλάξει ο upstream solver τη στρατηγική ή την objective.
- Όλα τα `T_* = 1.0`: κανονικοποίηση, χωρίς host/Ara latency ισχυρισμούς.
- Objective: γινόμενο του πλήθους tiles των αξόνων. Η έκφραση δεν έχει παρενθέσεις,
  επειδή ο συγκεκριμένος upstream solver τις αφαιρεί πριν την αποτίμηση.

Οι περιορισμοί αποκλεισμού προστίθενται στο footprint με ποινή `budget+1` όταν
παραβιάζονται. Έτσι απορρίπτονται από τον υπάρχοντα numeric capacity constraint,
χωρίς patch. Υπάρχει και block-specific constraint ώστε να μη χρειάζεται ο
upstream term-filter να αναλύει τις δικές μας boolean εκφράσεις.

## 3. Οι ρητές επιλογές της πρώτης έκδοσης

- Default LLC: 2 MiB, reserve fraction 1/8, άρα 1.835.008 bytes. Το reserve είναι
  επιλεγμένο περιθώριο, όχι συμπέρασμα του εργαλείου. Δεν υπάρχουν lines/sets.
- Default vector policy `minimum`: T >= min(extent,VLMAX). Είναι δική μας
  πολιτική απόδοσης, όχι απαίτηση RVV ορθότητας. `none` αφαιρεί τον περιορισμό.
  `multiple` επιτρέπει πολλαπλάσια VLMAX ή ολόκληρο τον άξονα. Τελικές ουρές
  παραμένουν επιτρεπτές. VLMAX = VLEN_bits*LMUL/32.
- `--keep-whole`: ονομασμένοι άξονες της band παίρνουν ολόκληρο το extent.
  Χρησιμεύει π.χ. όταν ο RVV generator δεν υποστηρίζει reduction tiling.
  Εκτός band τα loops ήδη μετριούνται ολόκληρα.
- Μόνο upstream διαιρέτες. Το `768` για extent `1088` δεν προστίθεται.
- Objective: μόνο πλήθος tiles. Δεν ανακτήθηκε η χαμένη traffic heuristic.
  Ισοπαλίες επιτρέπονται· δεν προσφέρεται εγγύηση μοναδικής επιλογής.

Η `reference_optimum` απαριθμεί την ίδια οικογένεια για διαγνωστικό έλεγχο του
solver και για έγκαιρο infeasible. Δεν επιλέγει τα τελικά tiles. Το default
όριο είναι 100.000 συνδυασμοί, επειδή και ο upstream solver κατασκευάζει το
καρτεσιανό γινόμενο. Αν ξεπεραστεί, η προετοιμασία σταματά ρητά.

## 4. `solve.py`: πού γίνεται η επιλογή

Ελέγχει ότι το config αντιστοιχεί στο μοντέλο και τα upstream scripts έχουν τα
pinned hashes. Καλεί τον αυθεντικό solver από το run directory με `runpy`.
Αυτό εξασφαλίζει ότι εισάγεται το δικό μας config αντί του upstream example.
Υπάρχουν timeout και όριο μνήμης 2 GiB.

Αποθηκεύει command/log και απαιτεί ακριβώς ένα Optimal block, χωρίς diagnostics
σφάλματος/fallback. Ελέγχει ξανά τα επιλεγμένα μεγέθη ως διαιρέτες, το byte
budget, τις policies και την objective απέναντι στη διαγνωστική απαρίθμηση.
Μόνο τότε γράφει `result.json` και `tile.sizes` με τη σειρά της band.

Η upstream ένδειξη «cycles» δεν χρησιμοποιείται ως χρόνος. Το result δηλώνει
ξεχωριστά ότι δεν παρήγαγε tiled C και δεν επικύρωσε RVV ή board execution.

## 5. Τι ελέγχθηκε και τι ακολουθεί

Οι έλεγχοι εκτελούνται από το project root:

```sh
~/.venvs/tilemind/bin/python -B -m unittest discover \
  -s tss/tilemind -p test_frontend.py -v
```

Περιλαμβάνουν σύγκριση stride-2 footprints με όλες τις πραγματικές προσβάσεις
μικρών tiles, συνένωση fused arrays, συντηρητική περίπτωση διαφορετικών affine
maps, config policies, απόρριψη unsupported/infeasible περιπτώσεων και μία μικρή
πραγματική επίλυση με τον αμετάβλητο upstream solver.

Η έκδοση με input parser περιλαμβάνει επιπλέον έλεγχο ότι ο αυθεντικός frontend
διαβάζει πλέον 1088, idempotence της κανονικοποίησης και ίδιο αριθμητικό έλεγχο
στο αρχικό/κανονικοποιημένο C. Τα logs και η προετοιμασία από τα σωζόμενα FLAT
dInput, FC1, NHWC stride-2 και fused Pluto artifacts καταγράφονται στο
`runs/parser_checks/validation.json`, μαζί με το `unit-tests.log`.
Δεν εκτελέστηκαν νέες επιλύσεις των μεγάλων kernels ούτε η δεύτερη κλήση Pluto,
RVV/Spike ή board. Το παλιό patch-based demo παραμένει μόνο στο /tmp.

Το επόμενο τεστ της πλήρους ροής πρέπει να ελέγξει τη μεταφορά του schedule
μεταξύ των δύο κλήσεων Pluto, την πραγματική εφαρμογή των sizes και τον τελικό
vector άξονα. Ο frontend δεν θεωρεί αυτά τα βήματα ήδη αποδεδειγμένα.
