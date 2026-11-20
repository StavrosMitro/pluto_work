# Fusion: τι μένει (σταματημένο 2026-11-05)

Φάκελος δουλειάς: [conv/fused/](../networks/minivggnet/fusion). Τα αρχεία στον πίνακα παρακάτω είναι μέσα σε αυτόν.

Η δουλειά του fused training forward (conv → ReLU → BN → MaxPool → Dropout) σταμάτησε εδώ. Τα αποτελέσματα και οι
εξηγήσεις είναι στο [FUSED_FORWARD.md](../networks/minivggnet/fusion/FUSED_FORWARD.md). Εδώ είναι μόνο **τι υπάρχει** και **τι δεν έχει γίνει**.

## Κατάσταση

| Τι | Κατάσταση |
|---|---|
| `pluto_fused_input.c` | Τρέχουσα μορφή: pool χωρίς `fx/fy`, conv **FLOW 4** (`n, k, oj, c, r, s, oi`) default. Bit-exact με vggnet (conv1_2, conv2_2, N=32) |
| `conv1_2_n32_maxfuse/` | **Παλιό** (V0: FLOW 0, pool με `fx/fy`). Δεν αντιστοιχεί στο τρέχον αρχείο. Κράτα το μόνο για σύγκριση (6 περάσματα ανά `k`) |
| `~/pluto_glpk` | Build με GLPK έτοιμο (`#define GLPK 1`, το `polycc` δείχνει στο δικό του binary). Δεν έχει τρέξει ακόμα |
| `~/pluto` | Stock, αμετάβλητο. Παραμένει η αναφορά |

## Τι μένει, με τη σειρά

### 1. Τρία τρεξίματα του τρέχοντος αρχείου (conv1_2, N=32)

Δεν έχουν γίνει. Κάθε τρέξιμο του Pluto θέλει ~5-7 λεπτά. Τρέχουν **ένα κάθε φορά**.
```bash
run_fused() {   # run_fused <φάκελος> <polycc> <flags fusion...>
  local dir=~/pluto_work/conv/fused/$1 pc=$2; shift 2
  mkdir -p "$dir" && ( cd "$dir" && ulimit -v 2097152 &&
    gcc -E -P -DN=32 -DC=32 -DK=32 -DP=32 -DQ=32 ../pluto_fused_input.c -o input.c &&
    time $pc input.c --pet --noparallel --nounrolljam --notile --intratileopt --prevector "$@" -o out.c > out.log 2>&1 &&
    gcc -O2 input.c -o input -lm && ./input > checksums_input.txt &&
    gcc -O2 out.c -o out -lm && ./out > checksums_out.txt &&
    diff -q checksums_input.txt checksums_out.txt && echo "checksums ΙΔΙΑ"
    rm -f input out )
}
run_fused conv1_2_n32_maxfuse_flow4    ~/pluto/polycc       --maxfuse
run_fused conv1_2_n32_typedfuse_flow4  ~/pluto_glpk/polycc  --typedfuse
run_fused conv1_2_n32_hybridfuse_flow4 ~/pluto_glpk/polycc  --hybridfuse
```
Σε κάθε φάκελο έλεγξε τα εξής:
```bash
grep "^T(S" out.log                  # σειρά βρόχων· η 2η τιμή δείχνει ποιες εντολές είναι στο ίδιο πέρασμα
grep -c "After intra-tile" out.log   # αν έτρεξε το loop ordering
grep -c "pragma ivdep" out.c         # πόσοι βρόχοι πήραν vector pragma
```
Ερωτήματα που πρέπει να απαντήσουν:
- **Κρατά το Pluto το FLOW 4** (`k, n, oj, c, r, s, oi`) μέσα στο fused nest; Με το FLOW 2 είχε κατεβάσει το `s` κάτω από τα `oj, oi`.
- **Πόσα περάσματα μένουν μέσα στο `k`;** Το V0 είχε 6. Με το pool σε 4 βρόχους περιμένουμε 4 στο stock.
  Ελάχιστο λόγω BN training: 3.
- **Τι κάνει το `--typedfuse` / `--hybridfuse`;** Πρόβλεψη (όχι μετρημένη): κρατά το conv χωριστά από τα αθροίσματα
  του BN, άρα λιγότερο fusion αλλά ίσως το `oi` στο εσωτερικό.
- Το τρέξιμο πρέπει να τυπώνει «checksums ΙΔΙΑ».

### 2. Αν το Pluto δεν κρατήσει τη σειρά του conv

Δεν έχει δοκιμαστεί τίποτα από τα παρακάτω:
- **Αρχείο `.precut`:** δίνει στο Pluto έτοιμες τις πρώτες γραμμές του schedule κάθε εντολής
  (`~/pluto/lib/pluto.c:940`). Θέλει κατανόηση της μορφής του αρχείου.
- **Αλλαγή σειράς με το χέρι στο `out.c`, μόνο μέσα στο πέρασμα του conv:** είναι νόμιμη, γιατί το `oi` είναι
  parallel και η σειρά `c → r → s` μένει. Το fusion το αποφασίζει το Pluto, η σειρά του conv μένει του απλού forward.
- **Αποδοχή της σειράς του Pluto και vector στο `oi` στο RVV:** τα `g_` forward kernels ήδη κάνουν vector το `oi`
  με τα `c, r, s` μέσα από αυτό.

### 3. V1 / V2 (\*): εκκρεμεί απόφαση

Περιγραφή στο [FUSED_FORWARD.md](../networks/minivggnet/fusion/FUSED_FORWARD.md), ενότητες 4-5.
- **V1:** όπως το vggnet, γράφει όλους τους πίνακες. Η αλλαγή του pool έχει ήδη γίνει.
- **V2:** το forward δεν γράφει `x_norm`, `bn_out`, `relu_out` (12 MiB λιγότερες εγγραφές ανά batch στο conv1_2, N=32).
  Το backward τα ξαναϋπολογίζει. Ανοιχτό: αν μπαίνει και το backward στο scope.

### 4. conv2_2

Δεν έχει τρέξει στο Pluto. Η μόνη αλλαγή είναι στο `gcc -E`: `-DC=64 -DK=64 -DP=16 -DQ=16` (bn4 → pool2).
Ο έλεγχος bit-exact με το vggnet έχει γίνει (PASS).

### 5. RVV kernel του fused block

Δεν έχει ξεκινήσει. Σημεία προσοχής:
- **conv:** vector στο `oi`. Η σειρά `c → r → s` ανά output να μείνει ίδια, για bit-exact.
- **ReLU, normalize, pool, dropout:** vector στο `x` χωρίς θέμα ακρίβειας.
- **`avg`/`var`:** είναι reductions. Με vector partial sums αλλάζει η σειρά του αθροίσματος, άρα όχι bit-exact με το
  vggnet. Με `vfredosum` (ordered) μένει bit-exact αλλά είναι αργό. Αποφασίζεται τι ανοχή δεχόμαστε.
- Η μάσκα του dropout φτιάχνεται έξω από το kernel, με την ίδια ακολουθία `rand()`.

### 6. Board

Δεν έχει γίνει τίποτα στο board. Στον έλεγχο bit-exact (x86, `-ffp-contract=off`) δεν υπάρχει FMA. Στο RISC-V το gcc
μπορεί να ενώσει `a*b + c` σε FMA. Πρέπει να βγει ίδιο με το vggnet build ή να οριστεί ανοχή.

## Έλεγχος bit-exact με το vggnet (για να ξαναγίνει)

Το harness ζούσε μόνο στο scratchpad και δεν υπάρχει πια. Η λογική του:
1. `#define main fused_main` και `#include "pluto_fused_input.c"`: τρέχει το ενιαίο αρχείο.
2. Πάνω στο ίδιο `O` (έξοδος conv) τρέχει τα **πραγματικά** `relu_op_forward`, `batch_norm_op_forward` (`layer_id` 2
   για conv1_2, 4 για conv2_2, `is_training = 1`), `max_pooling_op_forward` και `dropout_forward`. Πριν από αυτά
   καλεί `srand(42)` και `batchnorm_reset_running_stats()`.
3. `memcmp` σε όλους τους πίνακες: relu, avg, var, running stats, `x_norm` (από το `bn.x_norm`), έξοδος BN,
   pool+dropout, μάσκα.

Build: τα αρχεία των layers του vggnet γίνονται compile **χωριστά**, χωρίς `-DN/-DC/-DP/-DQ`, γιατί το
`batchnorm_layer.c` έχει τοπική μεταβλητή `N`:
```bash
V=~/vggnet/kernel; VD="-DC1_CHANNELS=32 -DC2_CHANNELS=64 -DALEXNET_STATIC_MAX_BATCH=32"
for l in activation batchnorm maxpooling dropout; do gcc -O2 -ffp-contract=off -w $VD -I$V -c $V/${l}_layer.c -o $l.o; done
gcc -O2 -ffp-contract=off -w -DN=32 -DC=32 -DK=32 -DP=32 -DQ=32 $VD -I$V harness.c *.o -o h -lm && ./h
```
