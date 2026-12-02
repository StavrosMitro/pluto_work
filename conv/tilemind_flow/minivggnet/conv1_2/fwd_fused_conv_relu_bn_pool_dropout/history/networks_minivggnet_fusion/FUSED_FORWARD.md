# Fused training forward: conv → ReLU → BN → MaxPool → Dropout

Ένα block του MiniVGGNet (`~/vggnet/main.c`: conv2 → relu2 → bn2 → pool1 → dropout) σε ένα SCoP,
ώστε το Pluto να αποφασίσει το fusion. Pluto: `~/pluto` (stock, **χωρίς GLPK**). Ημερομηνία: 2026-11-04.

## 1. Αρχεία

| Αρχείο | Τι είναι |
|---|---|
| `pluto_fused_input.c` | Το ενιαίο αρχείο. Είσοδος στο Pluto, πλήρες πρόγραμμα με checksums. Από 2026-11-04 το pool είναι γραμμένο χωρίς τους βρόχους `fx, fy` (bit-exact με vggnet, ίδια checksums). Το **V0** παρακάτω είναι η μορφή πριν από αυτή την αλλαγή |
| `vggnet_src/` | Αμετάβλητα αντίγραφα: `activation/batchnorm/maxpooling/dropout_layer.{c,h}` από `~/vggnet/kernel` και `pluto_conv_nchw_input.c` |
| `conv1_2_n32_maxfuse/` | Τρέξιμο του Pluto πάνω στο V0 (`input.c`, `out.c`, `out.log`, `checksums_*.txt`) |

## 2. Αποτέλεσμα του V0 (conv1_2, N=32)

```bash
gcc -E -P -DN=32 -DC=32 -DK=32 -DP=32 -DQ=32 ../pluto_fused_input.c -o input.c
~/pluto/polycc input.c --pet --noparallel --nounrolljam --maxfuse --notile --intratileopt --prevector -o out.c
gcc -O2 out.c -o out -lm && ./out
```

- Το Pluto θέλει **384 s**. Το `out.c` κάνει compile και τα checksums είναι **ίδια** με του `input.c`.
- Το `input.c` είναι **bit-exact** με τις συναρτήσεις του vggnet σε όλους τους πίνακες
  (conv1_2 και conv2_2, N=4 και N=32).

### Δομή: ένας βρόχος `k` γύρω από όλα, 6 περάσματα μέσα του

| Πέρασμα | Περιέχει | Γιατί είναι χωριστό |
|---|---|---|
| 1 | conv (`n, c, oj, oi, r, s`) | Το Pluto κόβει όπου αλλάζει ο αριθμός των βρόχων (7 → 4). Δεν είναι απαραίτητο |
| 2 | ReLU + `avg +=` | |
| 3 | `var +=` | **Υποχρεωτικό**: θέλει το τελικό `avg` |
| 4 | normalize + αρχική τιμή του pool | **Υποχρεωτικό**: θέλει το τελικό `var` |
| 5 | pool max (`fx, fy`) | Ο αριθμός των βρόχων αλλάζει (4 → 6). Δεν είναι απαραίτητο |
| 6 | dropout | Ο αριθμός των βρόχων αλλάζει (6 → 4). Δεν είναι απαραίτητο |

Το κόψιμο λόγω αριθμού βρόχων γίνεται στο `cut_conservative` → `cut_scc_dim_based` (`~/pluto/lib/pluto.c:541, 629`),
που καλείται και με `--maxfuse`.

### Loop ordering: δεν έκανε τίποτα

- Στο `out.log` **δεν υπάρχει** το `[pluto] After intra-tile optimize`, που το Pluto τυπώνει όταν αλλάζει κάτι.
- Αιτία (`~/pluto/lib/post_transform.c:446`): χωρίς tiling αλλάζει σειρά μόνο αν η permutable band είναι η πιο
  εσωτερική, και δεν περνά βρόχους πάνω από scalar διαστάσεις. Εδώ η band είναι μόνο το `k`.
- **Άρα η σειρά μέσα σε κάθε layer είναι αυτή της εισόδου, και το `FLOW` του conv μετράει.** Με τις ίδιες σημαίες:
  - FLOW 0 → `k, n, c, oj, oi, r, s` (V0)
  - FLOW 1 → `k, n, oj, oi, c, r, s` (προηγούμενο τρέξιμο)
  - FLOW 2 → `k, n, c, r, oj, oi, s` (313 s, ίδια checksums). Το Pluto δεν κρατά ακριβώς τη σειρά της εισόδου
    (το `s` μπήκε μέσα από τα `oj, oi`), αλλά εξαρτάται από αυτή. Σε κανένα FLOW το spatial δεν βγήκε εσωτερικό.
- Στο conv μόνο του (όχι fused) το loop ordering δουλεύει και βάζει το spatial στο εσωτερικό:
  `nchw/step1_sched/sched.log` δίνει `k, oj, oi, c, r, s` → «After intra-tile optimize» → `k, oj, c, r, s, oi`,
  με `#pragma ivdep` στο `oi`.
- Γιατί η ίδια πράξη βγαίνει με άλλη σειρά: το Pluto βγάζει ένα schedule για όλες τις εντολές μαζί. Το βήμα που
  βάζει τον vector βρόχο στο εσωτερικό τρέχει μόνο όταν η εντολή είναι μόνη της στην εσωτερική band (ή με tiling).
  Η υπόλοιπη σειρά βγαίνει από το ILP, και όταν δύο επιλογές κοστίζουν το ίδιο κρατά τη σειρά της εισόδου.
- **FLOW 4** (2026-11-04, default στο `pluto_fused_input.c`): `n, k, oj, c, r, s, oi`, δηλαδή η σειρά του απλού
  forward. Bit-exact με vggnet, ίδια checksums. Μένει να φανεί αν το Pluto την κρατά μέσα στο fused SCoP.

### Vector pragma (`--prevector`): μόνο στο dropout

Οι άλλοι εσωτερικοί βρόχοι είναι reductions ή έχουν stride 2:
- conv: `O +=`
- ReLU: το Pluto το ένωσε με το `avg +=`
- `var +=`
- normalize: στον ίδιο βρόχο είναι η αρχική τιμή του pool, που διαβάζει με stride 2
- pool max

## 3. Τι ΔΕΝ αλλάζει σε καμία εκδοχή

- **BN training = 2 φράγματα ανά κανάλι**: όλο το `avg` πριν το `var`, όλο το `var` πριν το normalize.
  Τα `avg`/`var` είναι μέρος του forward (η έξοδος εξαρτάται από αυτά) και **δεν** μεταφέρονται στο backward.
  Ελάχιστο: 3 περάσματα ανά `k`:
  1. conv + ReLU + `avg`
  2. `var`
  3. normalize + pool + dropout
- Με το stock Pluto το conv (7 βρόχοι) μένει πάντα χωριστό από τα 4D layers. Αναμενόμενο ελάχιστο: **4 περάσματα**.
- Ενιαίο loop nest γίνεται μόνο σε inference (BN = scale/shift).

> (\*) **Τα V1 και V2 εκκρεμούν**: δεν έχει αποφασιστεί αν θα γίνουν.

## 4. V1 (\*): όπως το vggnet

**Στόχος:** ίδιο forward με το δίκτυο. Γράφει όλους τους πίνακες που γράφει το δίκτυο, και όλοι είναι bit-exact με το vggnet.

**Αλλαγή από το V0 (έγινε ήδη στο `pluto_fused_input.c`, 2026-11-04):** pool χωρίς τους βρόχους `fx, fy`. Η αρχική τιμή και οι 4 συγκρίσεις γράφονται ως 5 εντολές 4D,
με την ίδια σειρά σύγκρισης όπως στο `mp_op_forward_single` (`fx` στήλη έξω, `fy` γραμμή μέσα).
```c
pool_out = bn_out[2oy][2ox];
pool_out = MAX(pool_out, bn_out[2oy  ][2ox  ]);   /* fx=0, fy=0 */
pool_out = MAX(pool_out, bn_out[2oy+1][2ox  ]);   /* fx=0, fy=1 */
pool_out = MAX(pool_out, bn_out[2oy  ][2ox+1]);   /* fx=1, fy=0 */
pool_out = MAX(pool_out, bn_out[2oy+1][2ox+1]);   /* fx=1, fy=1 */
```
"4D" σημαίνει 4 βρόχοι γύρω από την εντολή (`n, k, oy, ox`), όπως τα άλλα layers. Δεν έχει σχέση με vectorization.

**Πίνακες:** `O`, `relu_out`, `bn_x_norm`, `bn_out`, `pool_out`, `avg`, `var`, running stats.

**Αναμενόμενη δομή (να επιβεβαιωθεί):** `for k { conv | ReLU+avg | var | normalize+pool+dropout }`.

## 5. V2 (\*): forward χωρίς ό,τι κρατιέται μόνο για το backward

Ποιος πίνακας του forward διαβάζεται στο backward (`~/vggnet/kernel/train.c:540-565`, `~/vggnet/main.c:263-290`):

| Πίνακας forward | Ποιος τον διαβάζει |
|---|---|
| `act_conv2` (= `O`) | `relu_op_backward`: `input > 0` |
| `act_relu2` (= `relu_out`) | **κανείς** στο backward (μόνο το BN forward) |
| `bn2 x_norm` | `batch_norm_op_backward_full` / `_input_only` |
| `bn2 var` | BN backward (`inv_std`) |
| `act_bn2` (= `bn_out`) | `max_pooling_op_backward`: ξαναβρίσκει το argmax |
| `do1_mask` | `dropout_backward` |
| `act_pool1` (μετά το dropout) | conv3 forward και backward |
| `running_mean/var` | μόνο inference και checkpoint |

**Ιδέα:** το forward κρατά μόνο ReLU (in-place στο `O`), `avg`, `var`, `pool_out`, `mask`. Τα υπόλοιπα
ξαναϋπολογίζονται στο backward με τις ίδιες εκφράσεις, άρα βγαίνουν bit-exact:
- `x_norm = (relu - avg) * inv_std`, με `inv_std = 1/sqrtf(var + EPSILON)`
- `bn_out = gamma * x_norm + beta` (μόνο για το argmax του pool)
- μάσκα ReLU: `relu > 0` ⇔ `O > 0`
- running stats: μετά το forward (π.χ. στο βήμα SGD), από τα `avg`/`var`

**Αλλαγές forward σε σχέση με το V1:**
- ReLU in-place στο `O` (δεν υπάρχει πια `relu_out`)
- χωρίς τους πίνακες `bn_x_norm` και `bn_out`: το BN υπολογίζεται inline πάνω στις 4 τιμές του παραθύρου του pool
- χωρίς running stats

**Κέρδος:** στο conv1_2 με N=32 κάθε πλήρης πίνακας είναι 4 MiB. Λείπουν οι εγγραφές του `relu_out`, του `x_norm`
και του `bn_out`, δηλαδή **12 MiB λιγότερες εγγραφές ανά batch**. Το πέρασμα 4 γράφει μόνο το `pool_out` (1/4 του μεγέθους).
Ο αριθμός περασμάτων μένει ίδιος με το V1, γιατί τα φράγματα του BN μένουν.

**Κόστος (μεταφέρεται στο backward):**
- Ξαναϋπολογισμός του `x_norm` (sub + mul ανά στοιχείο) και του `bn_out` (mul + add) για το argmax.
- Αλλάζουν οι `relu_op_backward`, `batch_norm_op_backward_*` και `max_pooling_op_backward` (διαβάζουν άλλους buffers).

**Έλεγχος:** τα `pool_out`, `avg`, `var` και `mask` bit-exact με το V1. Επίσης, τα `x_norm` και `bn_out` που
ξαναϋπολογίζονται πρέπει να είναι ίδια με του V1.

## 6. GLPK (προαιρετικό, δεν έχει γίνει)

- **GNU Linear Programming Kit:** βιβλιοθήκη C για επίλυση LP/MIP.
- Το Pluto το υποστηρίζει προαιρετικά: `./configure --enable-glpk` (`~/pluto/configure.ac:110`).
- Δίνει το framework `--dfp` και τα `--typedfuse`, `--hybridfuse`, `--delayedcut`, `--lp`, `--clusterscc`. Αυτά κάνουν
  fusion με διαφορετικό αλγόριθμο (fusion conflict graph).
- Το `libglpk-dev` 5.0 είναι εγκατεστημένο (2026-11-04). Το `~/pluto` όμως έχει γίνει build χωρίς αυτό
  (το `config.h` έχει `GLPK` undefined).
- Για δοκιμή: **ξεχωριστό** build (π.χ. `~/pluto_glpk`), ώστε το stock `~/pluto` να μείνει η αναφορά.
  Αρχικό configure: `./configure --with-clang-prefix=/usr/lib/llvm-14`. Προσθέτουμε `--enable-glpk` και κάνουμε
  πλήρες rebuild (`make clean`), γιατί το `-DGLPK` μπαίνει στα CFLAGS και το make δεν ξαναχτίζει από μόνο του
  όταν αλλάζουν τα flags.
- Δεν είναι γνωστό αν θα ενώσει το conv με το ReLU. Θέλει δοκιμή.
- Το `--typedfuse` ενεργοποιεί μόνο του τα `--dfp`, LP με GLPK, `--lastwriter` και SCC clustering. Το `--hybridfuse`
  ενεργοποιεί το `--typedfuse` (`~/pluto/tool/main.cpp:438-532`).

```bash
cp -a ~/pluto ~/pluto_glpk && cd ~/pluto_glpk
./configure --with-clang-prefix=/usr/lib/llvm-14 --enable-glpk
grep -n "define GLPK" config.h                  # πρέπει: #define GLPK 1
make clean && make 2>&1 | tee build.log
grep "^pluto=" ~/pluto_glpk/polycc              # πρέπει: /home/stavros/pluto_glpk/tool/pluto
~/pluto_glpk/tool/pluto --help | grep -- --dfp  # εμφανίζεται μόνο αν μπήκε το GLPK
```

## 7. Ανοιχτά

- **FLOW του conv:** default το FLOW 4 (σειρά του απλού forward). Να ελεγχθεί αν το Pluto την κρατά με
  `--maxfuse`, `--typedfuse` και `--hybridfuse`.
- **Vectorization του epilogue:** ReLU, normalize, pool και dropout γίνονται vector πάνω στο `x`. Τα αθροίσματα
  `avg`/`var` είναι reductions. Με vector partial sums αλλάζει η σειρά του αθροίσματος, άρα δεν βγαίνουν
  bit-exact με το vggnet. Το ordered reduction (`vfredosum`) κρατά τη σειρά αλλά είναι αργό.
- **conv2_2:** ίδια αρχεία με `-DC=64 -DK=64 -DP=16 -DQ=16` (bn4 → pool2).
- **Backward του V2:** μέσα στο scope ή μόνο το forward;
