# Συνέχιση 2026-11-17

Ο χρήστης ζήτησε ρητά **χωρίς systemd**. Εκτελούμε τους Python workers
απευθείας. Πριν από κάθε εκκίνηση ελέγχουμε PID και το κοινό FPGA lock.

Κατά την ανάληψη ο worker PID 3592213 δεν υπήρχε πια. Το status είχε
μείνει στο staging του task11, με 32/150 FINAL αποτελέσματα. Δεν υπήρχε
ενεργός compiler/Spike worker ούτε στον coroni.

Η simple σάρωση συνεχίστηκε με τον υπάρχοντα, αμετάβλητο worker:

```sh
python3 -u -B experiments/operators/fpga_register_sweep_20261117/worker.py --execute --out-dir /home/stavros/pluto_work/experiments/operators/fpga_register_sweep_20261117/board_simple
```

Νέο invocation: `e1b2bd9ebaa8481db1f9eb4d050e3ced`, αρχικό PID 3642510.
Επιβεβαιώθηκε νέο FINAL για task11: TIMEOUT. Στο στιγμιότυπο των 33 runs
υπάρχουν 14 PASS, 6 NUMERICAL_FAIL, 13 TIMEOUT. Το `status.json` και τα
`g*/FINAL.json` είναι η τρέχουσα πηγή αλήθειας· τα counts εδώ είναι ιστορικά.
Τα προηγούμενα FINAL διατηρήθηκαν και δεν επαναμετρήθηκαν.

Στον coroni συνεχίστηκε απευθείας με **python3.8** το `prepare.py --jobs 12 --jobs-file
experiments/operators/fpga_register_sweep_20261117/inputs/jobs_unroll_all.json`
στο project `/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project`.
Το προεπιλεγμένο python3 εκεί είναι 3.6 και αποτυγχάνει στο subprocess
`text=True` του κοινού audit. Χρησιμοποιούμε `/usr/bin/python3.8`.
Το jobs αρχείο συμφωνεί τοπικά/remote με SHA256
`ab13586bca6d6d8910c71123fb0662d25f3544a0643d16e5299656aadc9e86d4`.
Περιέχει 511 unique unroll images. Επαναχρησιμοποιούνται μόνο manifests που
περνούν τους ελέγχους του builder. Πριν τη συνέχιση υπήρχαν 289
`actual_fpga_object.log`, όλα με OPERATORS PASS. Δεν σημαίνει FPGA PASS ούτε
ολοκλήρωση και των 511 images. Η native validate ολοκληρώθηκε 550/550 σε
τρία datasets και ανανεώθηκε το LIVE.json.

Εκκρεμότητες:

- Ολοκλήρωση simple FPGA sweep, με 8s timeout, χωρίς retry, όπως στο README.
- Ολοκλήρωση remote unroll builds. Μεταφορά του τελικού BUILT.json τοπικά
  ως BUILT_unroll.json, readiness με `--require-actual-object`, dry run και
  έπειτα χωριστό board_unroll αφού ελευθερωθεί το FPGA lock.
- Τα παλαιά simple manifests δεν έχουν `spike_actual_fpga_object_pass`.
  Δεν αποδίδουμε την ίδια απόδειξη lp64 ελέγχου στην υπάρχουσα simple ουρά.
- BN inference: το diagnostic_v2 δείχνει scalar_y=vector_y=3f36d949 έναντι
  want_y=3f36d94a. Αυτό χρειάζεται έλεγχο αριθμητικής/ABI βιβλιοθηκών· δεν
  αποτελεί απόδειξη αστοχίας του vector multiply. Δεν χαλαρώθηκε tolerance.
- Vector divide: στο L4_V512 τα vv/vf/rf probes έκαναν TIMEOUT, το mul PASS.
  Δεν γενικεύουμε ακόμη σε όλες τις αρχιτεκτονικές ή σε κάθε timeout.

Τα μεγάλα binaries χτίζονται στον coroni. Ο τοπικός δίσκος είχε περίπου
3.3 GiB διαθέσιμα· δεν αντιγράφουμε ολόκληρο το remote artifact tree εδώ.

## Νεότερη κατεύθυνση του χρήστη

Ο χρήστης επιβεβαίωσε ότι το vector divide unit έχει αφαιρεθεί από όλα τα
bitstreams, ενώ ο scalar έχει divide. Ζήτησε αντικατάσταση της παλιάς
Softmax και επέλεξε stable Softmax + cross entropy loss, με απευθείας
logits gradient. Ζήτησε να ολοκληρωθεί πρώτα αυτή, και μετά να συζητήσουμε
το MaxPooling. Δεν αλλάζουμε τώρα το Pooling ή τα BN.

Η παλιά simple σάρωση ολοκληρώθηκε 150/150: 65 PASS, 25 NUMERICAL_FAIL,
60 TIMEOUT. Τα αποτελέσματά της περιλαμβάνουν τις παλιές Softmax και δεν
αντιπροσωπεύουν τη νέα υλοποίηση. Τα 511 παλιά unroll builds ολοκληρώθηκαν.

Νέα πηγή/flow: experiments/operators/softmax_ce_20261117.
Ενεργή ουρά: READY_softmax_ce_v2.json. Builds: BUILT_softmax_ce_v2.json.
FPGA logs: board_softmax_ce_v2. Χωρίς systemd, άμεσος Python worker.
Η τελική σύνοψη είναι results/operators/softmax_ce_20261117/SUMMARY.json
όταν ολοκληρωθεί το finalize.py.

Η CE v1 (board_softmax_ce) έκανε timeout 5/5. Το phase diagnostic πέρασε
maximum, exp, sum, scalar inverse, log και normalize· σταμάτησε στο gradient
με vector indices. Η v2 χρησιμοποιεί vector DX=Y*(1/32) και scalar
DX[label]-=1/32. Native scalar/reordered/tiled bit-exact PASS, vector host
model PASS και πραγματικό FPGA-object Spike PASS σε VLEN512/1024/2048/4096,
τρία datasets. Machine audits δεν βρίσκουν vector divide ή vid.v.
Η v2 έχει ήδη FPGA PASS σε L4_V512 και L2_V1024 κατά τη συγγραφή αυτού του
σημειώματος. Η πραγματική τρέχουσα κατάσταση βρίσκεται στα FINAL.json.

Τελική ενημέρωση: **Softmax+CE v2 FPGA 5/5 PASS**. Ο worker ολοκληρώθηκε
χωρίς timeout ή numerical failure. Το finalize.py ολοκληρώθηκε και
δημιούργησε SUMMARY.json και operators/minivggnet/softmax_ce_20261117/README.md.
Δεν έχει γίνει αλλαγή στο MaxPooling μετά το αίτημα αναβολής του χρήστη.
