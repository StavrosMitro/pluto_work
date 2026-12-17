# FC1: επιλογή tiles και pruning ανά VLEN / LMUL

Ημερομηνία: 2026-11-10. VLEN σε bits: 256, 512, 1024, 2048, 4096, 8192.
LMUL: 1, 2, 4, 8. Stock Pluto και upstream TileMind χωρίς patches.

## Τι αλλάζει σε σχέση με τη μία αυθαίρετη λύση CBC

Το προηγούμενο FC1 run επέλεξε `(Ti,Tj,Tp)=(32,2048,128)` ανάμεσα σε ισοδύναμες
λύσεις ως προς το πλήθος cache tiles. Το Tp=128 επιτρέπει στο VLEN=1024 ενεργό
μήκος 128 τόσο στο m4 όσο και στο m8. Το m8 είναι νόμιμο, αλλά δεν αυξάνει
το ενεργό μήκος στο συγκεκριμένο tile και δεσμεύει μεγαλύτερα register groups.

Η νέα ροή επιλέγει ξανά το cache tile για κάθε VLEN/LMUL πριν κάνει pruning.
Έτσι δεν απορρίπτει το m8 εξαιτίας ενός ανεπαρκούς, προηγουμένως επιλεγμένου Tp.

## Πώς συλλέγονται οι υποψήφιοι χωρίς patch

Ο upstream solver δεν έχει API που επιστρέφει όλες τις εφικτές λύσεις.
Το `solve.py --export-candidates` εκτελεί τον αυθεντικό solver μέσω `runpy`
και, μετά την ολοκλήρωσή του, αποθηκεύει το global `valid_tiles` του upstream
στο [candidate_domains.json](tilemind/candidate_domains.json).
Δεν αλλάζει upstream αρχείο ή συνάρτηση και δεν χρησιμοποιεί tracing/hooks.

Ο δικός μας κοινός capacity/policy filter ελέγχει το καρτεσιανό γινόμενο αυτών
των διαιρετών και αποθηκεύει **όλους** τους εφικτούς συνδυασμούς στο
[candidates.json](tilemind/candidates.json). Δεν κρατά μόνο ισοδύναμα optima.
Στο FC1: **780 συνδυασμοί, 744 εφικτοί**. Η vector policy του κοινού pool είναι
`none`, ώστε να μη χαθούν υποψήφιοι λόγω ενός μόνο VLEN/LMUL.
Το `keep_whole`, αν ζητηθεί, εξακολουθεί να εφαρμόζεται.

Το raw `tilemind/tile.sizes` είναι η μία λύση CBC, για διαγνωστική αναφορά.
Τα πραγματικά sizes προς χρήση ανά VLEN/LMUL είναι στα `variants/*/tile.sizes`.
Η επιλογή τους είναι δική μας πολιτική, όχι νέο αποτέλεσμα ILP ανά ζεύγος.

## Ρητή πολιτική επιλογής και pruning

Για FP32:

```text
VLMAX = VLEN_bits × LMUL / 32
T = tile του vector άξονα ή ολόκληρο extent αν είναι εκτός Pluto band
strips = ceil(T / VLMAX)
μέσο ενεργό μήκος = T / strips
χρήση χωρητικότητας group = T / (strips × VLMAX)
```

Το μέσο ενεργό μήκος λαμβάνει υπόψη και την ουρά. Είναι μέτρο χρήσιμων στοιχείων
ανά vector strip, όχι αριθμός Ara lanes, μέτρηση VRF occupancy όλου του kernel
ή εκτίμηση κύκλων. Υποθέτει το RVV strip-mining που θα κάνει αργότερα ο generator.

Για κάθε ζεύγος, η ταξινόμηση είναι λεξικογραφική:

1. Μεγαλύτερο μέσο ενεργό μήκος.
2. Λιγότερα cache tiles.
3. Μεγαλύτερο vector tile.
4. Λεξικογραφικά μεγαλύτερη εξάδα/λίστα sizes για σταθερό αποτέλεσμα σε ισοπαλίες.

Αυτή είναι δική μας heuristic. Το πρώτο κριτήριο μπορεί σε άλλα kernels να
θυσιάσει cache tile count για μεγαλύτερο ενεργό vector length· δεν είναι απλό
tie-break μόνο ανάμεσα στα παλιά ελάχιστα tiles.

Έπειτα, μέσα στο ίδιο VLEN, ένα μεγαλύτερο LMUL απορρίπτεται αν δεν αυξάνει το
μέσο ενεργό μήκος έναντι κάποιου ήδη επιλεγμένου μικρότερου LMUL. Η απόρριψη
είναι επιλογή του flow, όχι δήλωση ότι το LMUL είναι παράνομο στο RVV.
Ο περιορισμός registers για accumulators, operand buffers και unroll factors
παραμένει επόμενο φίλτρο του kernel-specific RVV generator.

## Αποτελέσματα FC1

Είσοδος: `c[32][512] += a[32][4096] × b[4096][512]`, βάρη 8 MiB.
Προέλευση: το preprocessed αντίγραφο του `fc/minivggnet/fc1/fwd/reference/pluto_fc_forward_input.c`.
Band: `(i,j,p)`, vector axis p, budget 2.097.152 bytes.

Σε όλα τα ζεύγη η πολιτική επιλέγει **`(32,512,512)`**:

```text
a tile = 32×512×4  =    65.536 bytes
b tile = 512×512×4 = 1.048.576 bytes
c tile = 32×512×4  =    65.536 bytes
σύνολο            = 1.179.648 bytes
cache tiles       = 1×8×1 = 8
```

| VLEN | LMUL που κρατάμε | LMUL που απορρίπτουμε | Μέσα ενεργά στοιχεία για τα επιλεγμένα LMUL |
|---:|---|---|---|
| 256 | 1,2,4,8 | — | 8,16,32,64 |
| 512 | 1,2,4,8 | — | 16,32,64,128 |
| 1024 | 1,2,4,8 | — | 32,64,128,256 |
| 2048 | 1,2,4,8 | — | 64,128,256,512 |
| 4096 | 1,2,4 | 8 | 128,256,512 |
| 8192 | 1,2 | 4,8 | 256,512 |

Δημιουργήθηκαν **21 scalar variants** και απορρίφθηκαν **3** πριν από codegen.
Δεν υπάρχει directory ή scalar output για τα απορριφθέντα ζεύγη.
Όλες οι επιλεγμένες περιπτώσεις έχουν ίδιο cache tiling και, συνεπώς, ίδιο
scalar C. Η ροή εκτέλεσε το τελικό Pluto μόνο μία φορά για αυτό το μοναδικό
tiling και αντέγραψε την αμετάβλητη έξοδό του στους 21 ξεχωριστούς φακέλους.
Τα metadata VLEN/LMUL διαφέρουν και θα χρησιμοποιηθούν στο επόμενο RVV στάδιο.

Το νέο κοινό scalar output έχει οκτώ j tiles των 512 και ολόκληρο p=512.
Στο VLEN=1024/m8 αυτό δίνει δύο strips των 256, ενώ στο m4 τέσσερα των 128.
Στο VLEN=4096/m4 χωρά ήδη όλο το p· το m8 δεν αυξάνει το ενεργό μήκος.

## Εντολή και artifacts

Ακριβής εντολή: [command.json](command.json).

```sh
~/.venvs/tilemind/bin/python -B tools/tilemind/flow.py \
  --input results/tilemind/fc1_band_only_2026-11-10/input.c \
  --out-dir results/tilemind/fc1_vlen_lmul_matrix_2026-11-10 \
  --matrix
```

Για επανάληψη απαιτείται νέο `--out-dir`. Το `--matrix` ορίζει τα έξι VLEN και
τα τέσσερα LMUL, δεν συνδυάζεται με τα single-case `--vlen`/`--lmul` και
χρησιμοποιεί vector policy `none` για το κοινό pool.
Στο base model τα VLEN=1024/LMUL=1 είναι ουδέτερα single-case metadata χωρίς
ενεργό vector constraint· τα πραγματικά ζεύγη βρίσκονται στο root result και
στα individual `variant.json`.

- [Συνολικό result / manifest](result.json): και τα 24 ζεύγη, απόφαση και λόγος pruning.
- [Upstream candidate domains](tilemind/candidate_domains.json) και
  [όλοι οι εφικτοί συνδυασμοί](tilemind/candidates.json).
- [Model](tilemind/model.json), [config](tilemind/ilp_params.py),
  [solver log](../../tss/tilemind/runs/fc1_vlen_lmul_matrix_2026-11-10/tilemind/tilemind.log).
- [Μοναδικό scalar C από Pluto](scalar/tiles_32_512_512/out.c),
  [Pluto log](../../tss/tilemind/runs/fc1_vlen_lmul_matrix_2026-11-10/scalar/tiles_32_512_512/pluto.log).
- Παράδειγμα προς vectorization:
  [VLEN1024/LMUL8 C](variants/v1024_m8/out.c) και
  [variant metadata](variants/v1024_m8/variant.json).
- [Validation / hashes](validation.json).

Η πρώτη απόπειρα επαναχρησιμοποίησης του παλιού retained probe απορρίφθηκε
λόγω διαφορετικού hash: είχε αφαιρεθεί ένα κενό statement `;` από το αρχείο.
Δεν αλλάξαμε εκείνο το artifact. Η επιτυχής εκτέλεση χρησιμοποίησε fresh probes
από `--input` και το ίδιο αρχικό FC1 kernel.

## Έλεγχοι και όρια

Πέρασαν δύο στοχευμένοι unit έλεγχοι (`test_matrix.py`): σταθερό Tp128 που
δεν κερδίζει από m8 στο VLEN1024 και επανεπιλογή Tp512 που αποκαθιστά το m8,
με pruning όταν έχει ήδη καλυφθεί όλο το p. Περιλαμβάνεται έλεγχος του μέσου
μήκους όταν υπάρχει ουρά.

Έγινε ένας αριθμητικός host checker στο μοναδικό scalar output και έλεγχος
ότι όλες οι παραγόμενες variant copies έχουν ακριβώς το ίδιο SHA256:

```text
outputs 16384 mismatches 0 max_error 0.0 checksum -143.0 reference -143.0
exit code: 0
```

Δεν παράχθηκε RVV κώδικας και δεν εκτελέστηκε Spike ή board. Δεν μετρήθηκαν
cycles, cache misses ή πραγματική VRF utilization. Το matrix αποτελεί αυτόματη
επιλογή και pruning υποψηφίων για το επόμενο στάδιο, όχι πρόβλεψη του ταχύτερου
LMUL ή unroll factor. Τα παλιά single-case runs διατηρούν τις παλιές αποφάσεις τους.
