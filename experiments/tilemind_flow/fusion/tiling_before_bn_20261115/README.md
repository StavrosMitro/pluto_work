> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Πείραμα: fused forward+ReLU → Pluto/TileMind/Pluto → BN fusion

2026-11-15. NHWC MiniVGGNet conv1_2, FP32 batch32, C=K=32, H=W=32, kernel 3×3 stride1 pad1, ήδη padded input. Ακολουθήθηκε η προτεινόμενη σειρά: **πρώτα tiling του scalar forward+ReLU και μετά προσθήκη spatial training BN**. Δεν χρησιμοποιήθηκε ο προηγούμενος ψευδοκώδικας channel blocking.

**Η ροή ολοκληρώθηκε και πέρασε αριθμητικό έλεγχο σε όλα τα στάδια. Το νέο maxfuse μετά το tiling, ωστόσο, ξανάφερε το channel k εξωτερικά του forward/BN pipeline και δεν έδωσε contiguous channel-vectorized MAC. Τα N/Y tile bounds παραμένουν, αλλά το προηγούμενο schedule/locality δεν κλειδώθηκε.**

## Sources και στάδια

| Στάδιο | Αρχείο/αναφορά |
|---|---|
| Πραγματικό αρχικό fused scalar output | [forward+ReLU maxfuse C](../../../conv/minivggnet/conv1_2/fwd_relu/NHWC/pluto_fusion_20261115/out.c) |
| Κανονικοποιημένο ισοδύναμο input | [input.c](input.c), [normalization.json](normalization.json) |
| Stock Pluto probe | [probe.json](flow_declared_axis/probe/probe.json), [retained C](flow_declared_axis/probe/normalized_input.c) |
| TileMind model/config | [model.json](flow_declared_axis/tilemind/model.json), [ilp_params.py](flow_declared_axis/tilemind/ilp_params.py), [solver log](flow_declared_axis/tilemind/tilemind.log) |
| TileMind sizes | [result.json](flow_declared_axis/tilemind/result.json), [tile.sizes](flow_declared_axis/tilemind/tile.sizes) |
| Πραγματικό tiled forward+ReLU | [out.c](flow_declared_axis/pluto/out.c), [flow result](flow_declared_axis/result.json) |
| Tiled C + BN ως νέα είσοδος | [post_bn/input.c](post_bn/input.c), [provenance](post_bn/provenance.json) |
| Πρώτο output του νέου maxfuse | [post_bn/out.c](post_bn/out.c), [command](post_bn/command.json), [log](post_bn/pluto.log), [audit](post_bn/AUDIT.json) |

Δεν εφαρμόστηκε patch στο Pluto ή στο TileMind. Επαναχρησιμοποιήθηκαν ο υπάρχων δικός μας adapter/flow, ο pinned αμετάβλητος solver και οι υφιστάμενες references. Δεν τροποποιήθηκαν τα αρχικά layer sources ή τα FPGA kernels/plans.

## Κανονικοποίηση και περιορισμοί του υπάρχοντος adapter

Το αρχικό fused C έχει τη σειρά n,y,x,k, έπειτα bias, r/affine-s/c reduction και ReLU. Είναι ουσιαστικά untiled, αλλά περιέχει affine lower bounds στα reduction coordinates και δεν έχει SCoP markers.

Η άμεση κλήση του flow απορρίφθηκε με `Expected one explicit SCoP`. Ο πειραματικός [normalize.py](normalize.py) κάνει μόνο:

- Προσθήκη SCoP γύρω από το υπάρχον function body.
- Alpha-renaming των loop variables.
- Αντικατάσταση `old_iterator = affine_lower_bound + zero_based_iterator` και ισοδύναμη αναγραφή των subscripts.
- Αφαίρεση άχρηστων προσωρινών declarations.

**Δεν κάνει interchange, νέα fusion/fission ή αλλαγή της σειράς επισκέψεων/statements.** Έτσι ο adapter βλέπει rectangular zero-based loops, ενώ η πράξη και το υπάρχον fusion διατηρούνται. Η κανονικοποίηση ελέγχθηκε ανεξάρτητα αριθμητικά.

Το default automatic vector-order probe πέρασε από το Pluto αλλά η επόμενη band είχε μία coordinate που σήμαινε k στο bias/ReLU και r στον MAC. Ο υπάρχων adapter το απέρριψε με `Fused band needs one iterator per schedule coordinate`. Δεν άλλαξε ο parser/model για να υποστηρίξει αυτή την περίπτωση.

Χρησιμοποιήθηκε η ήδη υπάρχουσα επιλογή **`--vector-axis a3`**, δηλαδή δήλωση του channel axis στο κανονικοποιημένο source. Αυτή διατηρεί τη scalar point σειρά και απενεργοποιεί την intra-tile αναδιάταξη των probes. Ο marker της είναι **δικός μας `#pragma tilemind vector`, όχι αυτόματο Pluto vector pragma**. Το input axis k είναι πράγματι κοινό και ανεξάρτητο ανά output channel και στα τρία forward/ReLU statements, αλλά παραμένει scalar έξω από τις reductions σε αυτή την πειραματική σειρά.

Αποτυχημένα ενδιάμεσα directories: `raw_attempt` (έλλειψη SCoP), `flow` (outer 1 GiB hard cap ασύμβατο με το preexec limit 2 GiB που ζητά ο υπάρχων helper), `flow_run` (default probe/mixed coordinate rejection). Το ολοκληρωμένο run είναι μόνο το **`flow_declared_axis`**. Δεν πρόκειται για τρεις αποτυχίες του upstream TileMind solver.

## Τι επέλεξε το TileMind

Budget **2.097.152 bytes**, reserve fraction **0**, vector policy **none**. Το run χρησιμοποίησε τα defaults VLEN1024/LMUL1 του single-case flow, χωρίς να επιβάλει ελάχιστο ή πολλαπλάσιο VL στο tile. Δεν έγινε matrix VLEN/LMUL.

| Άξονας | Επιλεγμένο tile |
|---|---:|
| Batch n | 16 |
| Output y | 8 |
| Output x | 32, όλη η διάσταση |
| Output channels k | 32, όλη η διάσταση |
| Reduction r | 3, όλη η διάσταση |

Τα s=3 και c=32 είναι επίσης ολόκληρα. Το μη κοινό r κρατήθηκε full από την υπάρχουσα λογική του adapter ώστε ένα reduction tile να μη θεωρηθεί ολοκληρωμένη convolution από το ReLU epilogue.

Ο αμετάβλητος solver αναφέρει **Optimal**. Το objective της δικής μας ενσωμάτωσης είναι minimum tile count: η τιμή είναι **8 tiles**, όχι μετρημένος χρόνος. Το upstream μήνυμα `Estimated execution time: 8.00 cycles` δεν αποτελεί μέτρηση κύκλων και δεν το ερμηνεύουμε ως τέτοια.

Το συντηρητικό byte-box footprint του adapter είναι **1.781.888 bytes**:

| Array | Bytes στο μοντέλο του tile |
|---|---:|
| I | 696320 |
| W | 36864 |
| bias | 128 |
| O | 524288 |
| R | 524288 |

Πρόκειται για εκτίμηση LLC bytes που περιλαμβάνει forward+ReLU arrays, όχι για measured DRAM traffic/cache misses. Δεν περιέχει τους νέους BN buffers.

## Τελικό stock Pluto tiling πριν από το BN

Το flow έγραψε τα sizes σε `tile.sizes` και το stock Pluto τα εφάρμοσε με identity/nointratileopt. Ο υπάρχων έλεγχος επιβεβαίωσε τις band coordinates, τα πραγματικά sizes και τη διατήρηση της scalar point σειράς.

Το C έχει πραγματικό tiling: 2 batch blocks και 4 y blocks, με bounds `16*nb ... 16*nb+15` και `8*yb ... 8*yb+7`. Τα πλήρη k/x/r tiles δεν παράγουν ενεργούς αντίστοιχους εξωτερικούς block loops. **Δεν δημιουργήθηκε πραγματικό partial channel block σε αυτή την επιλογή του solver.**

Η μορφή είναι σχηματικά:

```text
for nb:
    for yb:
        for n in batch tile:
            for y in y tile:
                for x:
                    for k:
                        bias
                        for r,s,c: MAC
                        ReLU
```

## Προσθήκη BN και νέο maxfuse

Προστέθηκαν BN declarations και ακριβώς οι validated natural-NHWC training BN πράξεις από την προηγούμενη `from_vector_relu/input.c` του ίδιου layer. Αφετηρία του forward body ήταν το **πραγματικό tiled out.c**, όχι καινούριο convolution template.

Το τελευταίο stock πέρασμα ήταν `--pet --lastwriter --maxfuse --notile --prevector --noparallel --nounrolljam --debug`. Δεν χρησιμοποιήθηκαν .fst/.precut ούτε άλλη χειροκίνητη αναδιάταξη. Ο scheduler ολοκληρώθηκε σε περίπου 40 s, εντός CPU/address-space ορίων.

Το τελικό αποτέλεσμα είναι:

```text
for k:
    initialize BN sums
    for nb,yb,n,y,x: bias
    for nb,yb,n,y,x,r,affine_s,c: MAC
    for nb,yb,n,y,x: ReLU
    for n,y,x: mean sum
    mean scaling / EMA
    for n,y,x: variance sum
    variance scaling
    normalization / EMA
```

Τα numeric N=16/Y=8 tile bounds διατηρούνται στους forward βρόχους. **Δεν διατηρείται όμως η αρχική σειρά nesting ή το ίδιο fusion των φάσεων:** το k μετακινήθηκε πάνω από τους tile loops και bias/MAC/ReLU έγιναν χωριστά passes ανά channel. Τα BN statistics/normalization δεν μπήκαν αυτόματα μέσα σε κάθε αρχικό N/Y tile.

Υπάρχουν 4 vector pragmas, αλλά αφορούν bias/ReLU/normalization στο image width x και invstd στο batch με σταθερό k. Στο NHWC αυτά είναι strided accesses. Ο MAC δεν έχει pragma και ο k δεν είναι innermost. Συνεπώς **το tiling πριν από το BN δεν έλυσε από μόνο του το channel vectorization/fusion πρόβλημα**.

Το footprint/optimality των 1.781.888 bytes αφορά μόνο το προηγούμενο forward+ReLU schedule. Δεν αποτελεί πιστοποίηση LLC capacity ή βέλτιστου tiling του νέου fused BN προγράμματος: άλλαξαν accesses, buffers και σειρά εκτέλεσης. Δεν έγινε δεύτερη TileMind επίλυση για BN, ούτε επέκταση του adapter σε sqrt/statistical phases.

## Numerical verification

**4/4 native programs PASS στον coroni**, 4 jobs, 3 datasets ανά πρόγραμμα:

1. Κανονικοποιημένο fused forward+ReLU input.
2. Πραγματικό tiled forward+ReLU output.
3. Tiled body + BN input.
4. Τελικό maxfuse output με BN.

Όλα τα raw O/R και, όπου υπάρχουν, Xnorm/Y/mean/variance/EMA ελέγχθηκαν bitwise με τις υπάρχουσες ανεξάρτητες references. Bounds sanitizer ενεργός, χωρίς αριθμητική ή bounds αστοχία στα συγκεκριμένα datasets. Τα τέσσερα source hashes επαληθεύτηκαν τοπικά. [CHECKS.json](../../../results/fusion/tiling_before_bn_20261115/CHECKS.json).

Flags: `-O2 -fno-fast-math -ffp-contract=off -fno-tree-vectorize -fno-unroll-loops -fsanitize=bounds -fno-sanitize-recover=bounds`. Δεν αποδεικνύεται γενική bitwise ισοδυναμία για αυθαίρετα FP/NaN/Inf. Δεν έγιναν Spike/Verilator/FPGA runs, RVV generation ή μετρήσεις performance. Ο [verify.py](verify.py) επαναχρησιμοποιεί τις υπάρχουσες forward/BN harness functions.

## Εντολές του ολοκληρωμένου tiling flow

```sh
~/.venvs/tilemind/bin/python -B experiments/fusion/tiling_before_bn_20261115/normalize.py
prlimit --as=2147483648 --cpu=60 --core=0 -- ~/.venvs/tilemind/bin/python -B tools/tilemind/flow.py --input experiments/fusion/tiling_before_bn_20261115/input.c --function forward_relu --vector-axis a3 --out-dir experiments/fusion/tiling_before_bn_20261115/flow_declared_axis --cache-bytes 2097152 --reserve-fraction 0 --vector-policy none --timeout 60 --solver-timeout 60
# Σε επανάληψη χρειάζεται νέο, ανύπαρκτο --out-dir.
```

Το post_bn/input.c και το provenance διατηρούν όλο το υλικό της τελευταίας προσθήκης BN. Δεν έγιναν αλλαγές στα shared adapter/tool scripts γι' αυτό το πείραμα.

[Συγκεντρωτική αναφορά forward fusion](../../../docs/FORWARD_FUSION.md).
