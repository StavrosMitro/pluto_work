# Εντολές Pluto για coalescing και fusion έως το MaxPool

Η τελική δοκιμή καλύπτει τη διαδρομή `conv2_2 → ReLU → training BN4 → MaxPool2` του MiniVGGNet σε NHWC και FP32, με batch 32. Ο Pluto στο `~/pluto` ήταν στο commit `dc46216`. Για τους ελέγχους στον host χρησιμοποιήθηκαν Python 3.10.16 και GCC 13.4.0.

## Τελική εντολή Pluto

Η εντολή εκτελέστηκε στον φάκελο `window_expr_tight`, με το πηγαίο `scalar.c` στον ίδιο φάκελο. Το `--determine-tile-size` επιλέγει τα μεγέθη με cache 2 MiB και στοιχεία 4 bytes.

```bash
run=/tmp/pluto-conv-relu-bn-pool.mE0yPZfO/window_expr_tight
cd "$run"
"$HOME/pluto/polycc" scalar.c --pet --tile --determine-tile-size \
  --cache-size=2097152 --data-element-size=4 --intratileopt --prevector \
  --noparallel --nodiamond-tile --nounrolljam --debug \
  --coeff-bound=1 --maxfuse -o tiled.c
```

Η συνέλιξη κράτησε το coalescing `p = 16*n + h` και `q = 64*(3*r + s) + c`. Το τελευταίο MAC, η ReLU και η ενημέρωση του `sum[k]` βρίσκονται στον ίδιο βρόχο καναλιών. Αφού υπολογιστούν τα batch statistics, το Pluto έβαλε το normalization των τεσσάρων τιμών, το MaxPool 2×2 και το argmax στον ίδιο εσωτερικό βρόχο `k`. Το tile του pooling είναι `p=32, x=8, k=64`, με `p = 8*n + out_y`. [scalar.c](/tmp/pluto-conv-relu-bn-pool.mE0yPZfO/window_expr_tight/scalar.c) · [tiled.c](/tmp/pluto-conv-relu-bn-pool.mE0yPZfO/window_expr_tight/tiled.c:136) · [pluto.log](/tmp/pluto-conv-relu-bn-pool.mE0yPZfO/window_expr_tight/pluto.log)

## Έλεγχος bitwise σε νέο φάκελο

Η επανεκτέλεση χρησιμοποιεί τα αποθηκευμένα `scalar.c`, `reference.c` και `driver.c` του πειράματος. Οι δοκιμές αρχικοποιούν τρία datasets, συγκρίνουν τις ενδιάμεσες εξόδους, τα batch statistics, το MaxPool και το argmax. Στο τρίτο dataset μηδενίζουν τα βάρη της συνέλιξης για να ελέγξουν ότι σε ισοπαλία επιλέγεται η πρώτη θέση του παραθύρου.

```bash
run=/tmp/pluto-conv-relu-bn-pool.mE0yPZfO/window_expr_tight
replay=$(mktemp -d /tmp/pluto-maxpool-replay.XXXXXXXX)
cp "$run/scalar.c" "$replay/"
cp /tmp/pluto-conv-relu-bn-pool.mE0yPZfO/reference.c "$replay/"
cp "$run/contract_check/driver.c" "$replay/"
cd "$replay"

"$HOME/pluto/polycc" scalar.c --pet --tile --determine-tile-size \
  --cache-size=2097152 --data-element-size=4 --intratileopt --prevector \
  --noparallel --nodiamond-tile --nounrolljam --debug \
  --coeff-bound=1 --maxfuse -o tiled.c > pluto.log 2>&1
cmp tiled.c "$run/tiled.c"

symbols=(I W bias bn_gamma bn_beta O R Y XN mean variance running_mean
         running_var sum sq inv P PI forward_block)
ref_defs=()
out_defs=()
for symbol in "${symbols[@]}"; do
  ref_defs+=("-D${symbol}=ref_${symbol}")
  out_defs+=("-D${symbol}=out_${symbol}")
done

cflags=(-std=gnu11 -O3 -fno-fast-math -fno-common -ffp-contract=fast -march=native)
cc "${cflags[@]}" "${ref_defs[@]}" -c reference.c -o ref_.o
cc "${cflags[@]}" "${out_defs[@]}" -c tiled.c -o out_.o
cc "${cflags[@]}" driver.c ref_.o out_.o -lm -o check
./check
```

Το αποτέλεσμα ήταν `PASS bitwise on 3 datasets`. Ο έλεγχος έγινε και με `-ffp-contract=off`, αφαιρώντας το `-march=native`. Τα αποτελέσματα αφορούν ορθότητα στον host. Οι κύκλοι και η κίνηση στην cache του FPGA παραμένουν αμέτρητα. [Log με FP contraction](/tmp/pluto-conv-relu-bn-pool.mE0yPZfO/window_expr_tight/contract_check/check.log) · [Log με FP contraction off](/tmp/pluto-conv-relu-bn-pool.mE0yPZfO/window_expr_tight/check/check.log)

## Εντολές των προηγούμενων δοκιμών

Τα παρακάτω scripts εκτελέστηκαν από το workspace. Οι φάκελοι `/tmp` κρατούν τα πηγαία, τις εντολές ανά kernel, τον παραγόμενο C κώδικα και τα logs. Η επανεκτέλεση από τα παραδείγματα απαιτεί να υπάρχουν αυτά τα scratch αρχεία.

### Coalescing στο Pluto flow

```bash
audit=/tmp/pluto-flow-joined.ZWbK2JAG
spatial=/tmp/pluto-flow-spatial.bbHSsJpl
study=/tmp/pluto-coalescing-study.B81AUhOG

python3 -u "$audit/sweep.py" > "$audit/sweep.log"
python3 -u "$audit/retry.py" > "$audit/retry.log"
python3 -u "$audit/verify.py" reduction_join baseline > "$audit/verify.log"
python3 -u "$audit/verify.py" fc_flat_output bn_guards bn_flat_uses \
  bn_guards_lastwriter bn_flat_uses_lastwriter bn_guards_candl inner_join \
  > "$audit/verify_retry.log"
python3 -u "$audit/verify.py" outer_join > "$audit/verify_outer.log"
OPENBLAS_NUM_THREADS=1 python3 -u "$audit/audit.py" > "$audit/audit.log"
OPENBLAS_NUM_THREADS=1 python3 "$audit/compare.py"

python3 -u "$spatial/run.py" > "$spatial/run.log"
OPENBLAS_NUM_THREADS=1 python3 "$spatial/measure.py"

python3 -u "$study/sweep_output.py" > "$study/run.log"
OPENBLAS_NUM_THREADS=1 python3 -u "$study/metrics.py"
```

Ο αρχικός έλεγχος κάλυψε 74 kernels. Ο πίνακας TSV για τις συνελίξεις περιέχει 324 αρχικά και εναλλακτικά schedules, με το πλήθος των reduction tiles, το αποτύπωμα και τον εσωτερικό βρόχο. [Σύγκριση 74 kernels](/tmp/pluto-flow-joined.ZWbK2JAG/comparison.tsv) · [324 convolution schedules](/tmp/pluto-coalescing-study.B81AUhOG/all_convolution_trials.tsv)

### Διάγνωση στο dWeights NHWC

```bash
cd /tmp/pluto-conv22.sv4LpIXG/dweights_nhwc/valgrind_cb1
valgrind --tool=memcheck --error-exitcode=98 --log-file=valgrind.log \
  "$HOME/pluto/tool/pluto" scalar.c --pet --tile --determine-tile-size \
  --cache-size=2097152 --data-element-size=4 --noparallel --nodiamond-tile \
  --nounrolljam --nofuse --intratileopt --prevector --coeff-bound=1 -o tiled.c

cd ../linearized_nofuse_cb1
valgrind --tool=memcheck --error-exitcode=98 --log-file=valgrind.log \
  "$HOME/pluto/tool/pluto" scalar.c --pet --tile --determine-tile-size \
  --cache-size=2097152 --data-element-size=4 --noparallel --nodiamond-tile \
  --nounrolljam --nofuse --intratileopt --prevector --coeff-bound=1 -o valgrind_tiled.c
```

Στον αρχικό κώδικα το Valgrind κατέγραψε προσπέλαση εκτός ορίων στον επιλογέα tile sizes. Με τον ενιαίο reduction δείκτη, κατέγραψε μηδέν σφάλματα. [Αρχικό Valgrind log](/tmp/pluto-conv22.sv4LpIXG/dweights_nhwc/valgrind_cb1/valgrind.log) · [Valgrind log μετά το coalescing](/tmp/pluto-conv22.sv4LpIXG/dweights_nhwc/linearized_nofuse_cb1/valgrind.log)

### ReLU, training BatchNorm και MaxPool

```bash
relu=/tmp/pluto-fused-coalesced.Mnd6qY96
bn=/tmp/pluto-conv-relu-bn.ZnSZMcP1
automatic=/tmp/pluto-bn-automatic.Lb9HwVni
pool=/tmp/pluto-conv-relu-bn-pool.mE0yPZfO

python3 -u "$relu/run.py"
python3 -u "$bn/experiment.py"
python3 -u "$bn/experiment.py" two_regions three_regions \
  two_regions_epilogue_sum two_regions_epilogue_mean
python3 -u "$bn/experiment.py" shaped_two_regions shaped_three_regions shaped_epilogue_sum
python3 -u "$automatic/sweep_epilogue.py" > "$automatic/run.log"
python3 -u "$pool/study.py" > "$pool/run.log"
```

Το `at_last_q` χρησιμοποίησε `--maxfuse --coeff-bound=2048` για τη ReLU στον τελευταίο MAC. Η εκδοχή training BN με `--coeff-bound=1` αρχικοποιεί το `sum[k]` στην πρώτη ενημέρωσή του και περνά χωριστά SCoPs για mean, variance και normalization. Το `window_expr_tight` επεκτείνει αυτή την εκδοχή μέχρι το MaxPool. [Εντολή ReLU](/tmp/pluto-fused-coalesced.Mnd6qY96/at_last_q/command.txt) · [Εντολή training BN](/tmp/pluto-bn-automatic.Lb9HwVni/all_regions/single_stmt_qk_pw_tight/command.txt) · [Αποτελέσματα MaxPool](/tmp/pluto-conv-relu-bn-pool.mE0yPZfO/run.log)
