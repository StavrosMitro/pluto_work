# FC1 MiniVGGNet: πλήρης band-only ροή Pluto + TileMind

Ημερομηνία: 2026-11-10. Ένα νέο flow run και ένας αριθμητικός host checker.
Δεν τροποποιήθηκαν το FC input, ο κώδικας της ενεργής ροής ή τα upstream εργαλεία.

## Είσοδος

Αρχικό αρχείο: `/home/stavros/pluto_work/fc/pluto_fc_forward_input.c`.
Είναι το forward FC1 που είχε χρησιμοποιηθεί στα παλιότερα Pluto πειράματα:

```text
c[32][512] += a[32][4096] × b[4096][512]
bias πριν από το SCoP, loop order i → j → p
```

Τα βάρη είναι **4096×512×4 = 8.388.608 bytes = 8 MiB**.
Το `a` είναι 524.288 bytes και το `c` είναι 65.536 bytes.
Το σύνολο a+b+c είναι 8.978.432 bytes, χωρίς το bias εκτός SCoP.

## Εντολές

Οι ακριβείς εντολές preprocessing/flow βρίσκονται στο [commands.json](commands.json).
Από `/home/stavros/pluto_work`:

```sh
gcc -E -P fc/minivggnet/fc1/fwd/reference/pluto_fc_forward_input.c \
  -o results/tilemind/fc1_band_only_2026-11-10/input.c
~/.venvs/tilemind/bin/python -B tools/tilemind/flow.py \
  --input results/tilemind/fc1_band_only_2026-11-10/input.c \
  --out-dir results/tilemind/fc1_band_only_2026-11-10/flow \
  --cache-bytes 2097152 --reserve-fraction 0 --vlen 1024 --lmul 1
```

Η εκτέλεση έχει ήδη ολοκληρωθεί· για επανάληψη χρειάζεται νέο `--out-dir`.
Χρησιμοποιήθηκε fresh `--input`, όχι επαναχρησιμοποίηση υπάρχοντος probe.

## Απόφαση TileMind και εφαρμογή Pluto

| Μέγεθος / στάδιο | Πραγματικό αποτέλεσμα |
|---|---|
| Band από το retained Pluto input | `(i,j,p)` = `(t7,t9,t11)` |
| Untiled άξονες εκτός band | Κανένας |
| Vector άξονας | p |
| LLC budget | 2.097.152 bytes, χωρίς reserve |
| VLEN / LMUL / vector policy | 1024 bits / 1 / minimum, VLMAX=32 |
| Solver status | Optimal |
| Tiles με σειρά `(i,j,p)` | **32, 2048, 128** |
| Πλήθος tiles | 1×2×4 = **8** |
| Διαγνωστική απαρίθμηση | 780 συνδυασμοί, 354 εφικτοί, ελάχιστο πλήθος tiles 8 |
| Έλεγχος εφαρμογής από stock Pluto | PASS |

Το footprint είναι το ενεργό δικό μας bbox μοντέλο, που για αυτό το απλό GEMM
δίνει τον συνήθη τύπο a+b+c:

```text
4 × (Ti×Tj + Tj×Tp + Ti×Tp)
= 4 × (32×2048 + 2048×128 + 32×128)
= 262.144 + 1.048.576 + 16.384
= 1.327.104 bytes < 2.097.152 bytes
```

Το τελικό stock Pluto παράγει ταυτόχρονα εξωτερικούς tile loops και
εσωτερικούς point loops. Με περιγραφικά ονόματα, η δομή του είναι:

```c
for (jb = 0; jb < 4096; jb += 2048)
  for (pb = 0; pb < 512; pb += 128)
    for (i = 0; i < 32; i++)
      for (j = jb; j < jb + 2048; j++)
        for (p = pb; p < pb + 128; p++)
          c[i][p] += b[j][p] * a[i][j];
```

Αυτό το απόσπασμα είναι επεξηγηματική μετονομασία, όχι χειροκίνητα παραγόμενο
production C. Στο αυθεντικό [out.c](flow/pluto/out.c), από τη γραμμή 17:
`t2` είναι ο αριθμός tile του j, `t3` ο αριθμός tile του p, `t4` το i,
`t5` το point j και `t6` το point p. Τα όρια του t6 αποθηκεύονται σε lbv/ubv.
Το `#pragma vector always` βρίσκεται πάνω από αυτόν τον point p loop.

Σε αντίθεση με την προηγούμενη NHWC περίπτωση `(7,7,1)`, εδώ οι διαστάσεις
και οι επιλεγμένοι διαιρέτες επιτρέπουν μη τετριμμένο tiling:
δύο εξωτερικές επαναλήψεις j με 2048 εσωτερικές και τέσσερις εξωτερικές
επαναλήψεις p με 128 εσωτερικές. Το i είναι ολόκληρο, οπότε ο δικός του
εξωτερικός tile loop απλοποιείται.

Δεν ισχυριζόμαστε ότι αυτή η οκτάδα tiles είναι μοναδικό optimum ή ταχύτερη
από τις άλλες επιλογές με οκτώ tiles. Η objective δεν είναι μοντέλο DRAM
traffic ή κύκλων. Δεν έγινε performance benchmark.

## Ένας αριθμητικός έλεγχος στον host

Το αρχικό FC harness τυπώνει δύο checksums αλλά επιστρέφει πάντα 0 και δεν
ελέγχει μεμονωμένα outputs. Γι' αυτό έγινε ένας έλεγχος μέσω χωριστού
[host_check.c](flow/pluto/host_check.c), που περιλαμβάνει το αυθεντικό `out.c`
και αντικαθιστά μόνο το entry point του harness μέσω macro. Ο kernel και το
generated `out.c` παραμένουν ακριβώς όπως τα έδωσε το Pluto.

Τα δεδομένα είναι μικροί ακέραιοι FP32 που εξαρτώνται και από τους δύο δείκτες
των arrays. Κάθε ένα από τα **16.384 outputs** συγκρίνεται με double reference,
με αρχική τιμή bias. Τα αθροίσματα παραμένουν ακριβώς αναπαραστάσιμα στο FP32.

```text
outputs 16384 mismatches 0 max_error 0.0 checksum -143.0 reference -143.0
exit code: 0
```

Οι εντολές είναι στο [host_commands.json](flow/pluto/host_commands.json),
η μεταγλώττιση στο [build.log](../../tss/tilemind/runs/fc1_band_only_2026-11-10/flow/pluto/build.log) και η έξοδος στο
[check.log](../../tss/tilemind/runs/fc1_band_only_2026-11-10/flow/pluto/check.log). Έγινε μία μεταγλώττιση και μία εκτέλεση
του checker, χωρίς νέα καμπάνια tests.

## Τι επαληθεύτηκε και τι παραμένει εκτός

Επαληθεύτηκαν το μέγεθος των βαρών, η fresh ακολουθία Pluto probes, η band,
η Optimal επίλυση του αμετάβλητου TileMind, η εφαρμογή των μεγεθών, ο marked
vector άξονας και όλα τα outputs στον host.

Δεν έγινε RVV generation, έλεγχος του `fc/minivggnet/_shared/unroll.py`, Spike ή board execution.
Επειδή το reduction j κόβεται σε δύο cache tiles, το RVV στάδιο πρέπει να
διατηρεί σωστά τα partial sums και να μην ξαναρχίζει από το bias στο δεύτερο
tile. Δεν μετρήθηκαν DRAM traffic, cache misses ή απόδοση.

Πλήρη στοιχεία και hashes: [validation.json](validation.json).
Κύρια artifacts:

- [Probe report](flow/probe/probe.json) και [band probe log](../../tss/tilemind/runs/fc1_band_only_2026-11-10/flow/probe/band_probe/pluto.log).
- [Model](flow/tilemind/model.json), [ilp_params.py](flow/tilemind/ilp_params.py),
  [TileMind log](../../tss/tilemind/runs/fc1_band_only_2026-11-10/flow/tilemind/tilemind.log), [tile.sizes](flow/tilemind/tile.sizes).
- [Τελικό Pluto C](flow/pluto/out.c), [Pluto log](../../tss/tilemind/runs/fc1_band_only_2026-11-10/flow/pluto/pluto.log),
  [συνολικό αποτέλεσμα](flow/result.json).
