# Max pooling forward: batch32, τρία layouts, LLC-only tiling

2026-11-17. Kernel 2×2, stride2, πλήρη παράθυρα, χωρίς padding.
Οι scalar συναρτήσεις του χρήστη διατηρούνται στα
[NCHW](NCHW/scalar.c), [NCHW→NHWC](NCHW_to_NHWC/scalar.c),
[NHWC](NHWC/scalar.c), μαζί με wrapper για batch32.

Κάθε έξοδος συνοδεύεται από int32 index μέσα στο παράθυρο:
`0=πάνω αριστερά`, `1=πάνω δεξιά`, `2=κάτω αριστερά`, `3=κάτω δεξιά`.
Η σύγκριση είναι αυστηρά `>`: η πρώτη μέγιστη τιμή κερδίζει στις ισοπαλίες.
Δεν χρησιμοποιούνται οι παλιότερες pooling βάσεις χωρίς indices.
Το backward πρέπει να χρησιμοποιήσει την ίδια κωδικοποίηση/σειρά επιλογής.

## Πραγματική ροή

Αρχικό scalar → ισοδύναμη scalar είσοδος Pluto με `?:` → full-extent
Pluto probe για σειρά loops και vector pragma → TileMind LLC budget 2 MiB →
stock Pluto με τα επιλεγμένα sizes → αριθμητικός έλεγχος ολόκληρου batch32.
Δεν υπάρχει tiling για L1-D. Τα χειρογραμμένα simple RVV και τα register unrolls
περιγράφονται παρακάτω.

Το εγκατεστημένο Pluto απορρίπτει τα data-dependent `if` ακόμη και με `--pet`.
Επίσης οι δοκιμές με loop-local scalars δεν διατηρούσαν όλους τους υπολογισμούς.
Γι' αυτό το `pluto_input.c` κρατά το ενδιάμεσο maximum/index στις αντίστοιχες
θέσεις output/indices, με `?:`. Ενημερώνει πρώτα το index και μετά το maximum,
ώστε και οι δύο συγκρίσεις να χρησιμοποιούν την προηγούμενη μέγιστη τιμή.
Αυτή η είσοδος είναι πραγματικό εκτελέσιμο scalar C που ελέγχεται απέναντι στον
αρχικό κώδικα· δεν υπάρχει host model. Δεν αλλάχτηκαν Pluto ή upstream TileMind.

Ο δικός μας footprint parser επεκτάθηκε για arrays με στατικά extents στις
παραμέτρους συναρτήσεων και για 32-bit integer arrays των indices. Όλα τα ενεργά
input/output/indices συνυπολογίζονται στην LLC, 4 bytes ανά στοιχείο.

## Shapes και επιλεγμένα tiles

| Layer | Batch | Input ανά εικόνα | Input + output + indices ολόκληρου batch |
|---|---:|---|---:|
| pool1 | 32 | 32×32×32 | 6 MiB |
| pool2 | 32 | 64×16×16 | 3 MiB |

| Layer/layout | Band | Tiles | Footprint | Vector axis | Πηγές |
|---|---|---|---:|---|---|
| pool1 NCHW | n,c,out_y,out_x | 8,32,16,16 | 1,5 MiB | out_x | [C](pool1/NCHW/README.md) |
| pool1 NCHW→NHWC | n,out_y,out_x,c | 8,16,16,32 | 1,5 MiB | c | [C](pool1/NCHW_to_NHWC/README.md) |
| pool1 NHWC | n,out_y,out_x,c | 8,16,16,32 | 1,5 MiB | c | [C](pool1/NHWC/README.md) |
| pool2 NCHW | n,c,out_y,out_x | 16,64,8,8 | 1,5 MiB | out_x | [C](pool2/NCHW/README.md) |
| pool2 NCHW→NHWC | n,out_y,out_x,c | 16,8,8,64 | 1,5 MiB | c | [C](pool2/NCHW_to_NHWC/README.md) |
| pool2 NHWC | n,out_y,out_x,c | 16,8,8,64 | 1,5 MiB | c | [C](pool2/NHWC/README.md) |

Οι άξονες προέρχονται από Pluto pragmas, όχι από μέτρηση ταχύτητας.
Το NCHW→NHWC γράφει συνεχόμενα κανάλια αλλά διαβάζει διαφορετικά κανάλια με
μεγάλο input stride. Το NHWC απαιτεί input ήδη σε NHWC. Τα αποτελέσματα δεν
αποδεικνύουν ποια διάταξη είναι ταχύτερη στο FPGA.

## Έλεγχοι

**18/18 native PASS:** 6 περιπτώσεις × είσοδος/reordered/tiled, 8 datasets
ανά έλεγχο. Ελέγχονται bitwise οι τιμές, ακριβώς τα indices, τα guards των
buffers και ότι το input δεν μεταβάλλεται. Περιλαμβάνονται τυχαίες τιμές,
όλες οι θέσεις νικητή, ισοπαλίες, αρνητικές τιμές κάτω από -1111111,
NaN, ±infinity και ±0. Οι αναφορές εκτελούν τον αρχικό scalar του χρήστη.
Επιπλέον πέρασαν 39 tests του TileMind adapter.

Τα `reordered.c` και `tiled.c` είναι μορφοποιημένα αντίγραφα των πραγματικών
εξόδων Pluto. Οι raw έξοδοι, οι εντολές, τα hashes και τα logs φυλάσσονται στα
[πειράματα](../../../../experiments/operators/maxpool_forward_20261117/).
[Αριθμητικά αποτελέσματα](../../../../experiments/operators/maxpool_forward_20261117/CHECKS.json).
## Simple vectorization και register unrolls

Υπάρχει `simple.c` σε καθεμία από τις έξι περιπτώσεις. Χειρογραμμένο C με RVV
assembly, e32/m1 και δυναμικό `vsetvli`, ίδια LLC tiles και ίδια σειρά loops:

- NCHW: vector κατά `out_x`, τέσσερα strided loads με stride 8 bytes.
- NHWC: vector κατά `c`, τέσσερα συνεχόμενα loads από τα τέσσερα pixels.
- NCHW→NHWC: vector κατά `c`, strided loads μεταξύ input planes και συνεχόμενα stores.

Τα maximum και indices μένουν σε registers, με `vmflt.vv` και δύο merges ανά
σύγκριση. Υπάρχει μόνο ένα τελικό store για κάθε vector maximum και indices.
Δηλώνονται `v0`, `v1`, `v2`, `v3`, `memory` ως clobbers.
**60/60 Spike PASS**: 6 kernels × lp64d/lp64 × VLEN128/512/1024/2048/4096,
8 datasets ανά run, bitwise τιμές και ακριβή indices απέναντι στον αρχικό scalar.

Το [unroll.py](../../../../experiments/operators/maxpool_forward_20261117/unroll.py)
ακολουθεί τους υπάρχοντες
[κανόνες των operators](../../../../experiments/operators/fpga_register_sweep_20261117/README.md):
όλα τα **componentwise-maximal** register blocks ανά χρήσιμο VLEN/LMUL profile.
Το m1 είναι πάντα επιλέξιμο· μεγαλύτερο LMUL μόνο όταν το μισό του δεν καλύπτει
ήδη τον πραγματικό vector span. Δεν εφαρμόζεται φίλτρο 28 registers, 75% κάλυψης
ή ceil/pass-count. Δεν προστίθεται convolution-style double buffering.

Κάθε ζωντανό stream κρατά maximum και index. Προστίθενται mask και shared
candidate, με σωστό LMUL alignment: `(2*Q+2)*LMUL <= 32` reserved registers.
Το mask γράφει μόνο το `v0`, αλλά το υπόλοιπο πρώτο LMUL group δεν μπορεί να
χρησιμοποιηθεί από aligned data groups. Καταγράφονται χωριστά τα πραγματικά
register writes και το reserved budget.

Unroll axes: `n,c,out_y` στο NCHW και `n,out_y,out_x` στις εκδοχές με NHWC έξοδο,
καθώς και τα πλήρη SIMD chunks όπου ο vector άξονας υπερβαίνει το VLMAX.
Δεν μικραίνει τεχνητά το VL. Τα batch blocks μένουν μέσα στο αρχικό LLC tile.
Μη διαιρέσιμα extents καλύπτονται με ξεχωριστά ακριβή cleanup blocks.
Οι παραλλαγές SIMD-chunk unroll έχουν συγκεκριμένο target VLEN και επιλέγονται
μόνο για τις αντίστοιχες αρχιτεκτονικές. Οι υπόλοιπες χρησιμοποιούν δυναμικό VL.

Οι **228 unrolls** βρίσκονται σε `pool*/<layout>/unrolls/`, μαζί με τις 6 simple
βάσεις: **234 πηγές, 708 FPGA runs** σε πέντε αρχιτεκτονικές.
Όλοι οι scalar υπολογισμοί διευθύνσεων, offsets και loops παραμένουν σε C.
Τα `asm` περιέχουν μόνο RVV εντολές και πλήρη vector/memory clobbers.
Το `vsetvli` είναι έξω από το register blocking, μία φορά ανά συνάρτηση:
τα συγκεκριμένα power-of-two spans έχουν πλήρη strips στα επιλεγμένα profiles.
Δεν παράγεται host model. Η προηγούμενη all-feasible/m1 παραγωγή με scalar
assembly αποσύρθηκε από το operators και δεν συμμετέχει στο unroll sweep.
Το image builder ελέγχει και το πραγματικό lp64 FPGA object στον Spike.
Οι FPGA μετρήσεις είναι σε εξέλιξη, χωρίς systemd.

[Κατάλογος](../../../../experiments/operators/maxpool_forward_20261117/UNROLL_CATALOGUE.json) ·
[Simple Spike checks](../../../../experiments/operators/maxpool_forward_20261117/rvv_checks_all_layouts/CHECKS.json) ·
[Έλεγχος clobbers](../../../../experiments/operators/maxpool_forward_20261117/CLOBBER_AUDIT.json).
