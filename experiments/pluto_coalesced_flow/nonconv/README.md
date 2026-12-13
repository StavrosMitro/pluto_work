# Pluto coalesced flow για FC και operators

Οι πηγές βρίσκονται στα [FC](../../../fc/pluto_coalesced_flow/README.md) και στους [operators](../../../operators/pluto_coalesced_flow/README.md). Κάθε ενεργό κελί έχει `scalar.c`, `tiled.c`, `schedule.json`, `simple.c`, `rvv/`, `harness/` και manifest. Κάθε δοκιμή κρατά το scalar input, το log, το ακριβές command και το `tiled.c` όταν το Pluto ολοκληρώνεται.

Το [Momentum SGD ανά layer](UPDATE.md) έχει ξεχωριστή παραγωγή και έλεγχο με `verify.py --updates`.

Εκτέλεση από τη ρίζα του workspace.

```bash
python3 -B experiments/pluto_coalesced_flow/nonconv/study.py
python3 -B experiments/pluto_coalesced_flow/nonconv/lower.py
python3 -B experiments/pluto_coalesced_flow/nonconv/verify.py all
```

Το `study.py` δέχεται `--pluto` για άλλη εγκατάσταση του Pluto. Οι host έλεγχοι χρησιμοποιούν τα harnesses του αρχικού flow και τρία datasets. Το cross-compile και ο Spike χρησιμοποιούν την εγκατάσταση Ara στο `~/ara`, που μπορεί να δοθεί με `verify.py --ara PATH`. Το `lower.py` ελέγχει το αποθηκευμένο schedule, τα hashes της δοκιμής και τα όρια που υποστηρίζει κάθε emitter πριν γράψει τους RVV κώδικες. Η προαιρετική `--fuse-init` εφαρμόζεται στα FC.

Η μελέτη έτρεξε 100 δοκιμές Pluto και επέλεξε 39 schedules. Πέρασαν 78/78 host checks για τα scalar και tiled kernels, 493/493 RVV cross-compiles και 87/87 έλεγχοι στο Spike. Ο Spike κάλυψε όλα τα `simple.c` και δείγμα unrolls, με δοκιμή δύο vector strips στο MaxPool 1 με μετατροπή layout και στη ReLU. Οι μετρήσεις FPGA εκκρεμούν.

## Λίστες FPGA

Ο [runner](../conv2_2_board/run_nonconv.py) προετοιμάζει τα FC, ReLU, BatchNorm και MaxPool, μαζί με το `pool1/fwd/NCHW_to_NHWC` και το αντίστροφο backward. Στο coroni, κάτω από `~/pluto_work_runs/pluto_coalesced_audit_20261210`, η λίστα της πρώτης φάσης είναι `out/nonconv/qualifying/tasks.json`. Περιλαμβάνει τα baselines και τα συμβατά maximal unrolls στα `L2_V1024` και `L4_V2048`.

Το `out/nonconv/extra_candidates/tasks.json` κρατά τους υποψήφιους για τα `L2_V2048` και `L4_V4096`. Μετά την πρώτη φάση, ο runner παίρνει τα baselines που πέρασαν και την ένωση των 40 ταχύτερων PASS unrolls ανά kernel και ανά αρχικό bitstream. Μετρά μόνο όσα είναι συμβατά με τα επιπλέον VLEN. Η λίστα του [Momentum SGD](UPDATE.md) είναι ήδη στο `out/updates/tasks.json`.

Η προετοιμασία ελέγχει τα bitstreams, κάνει build και έλεγχο πακέτου μεταφοράς για τα baseline images και κάνει dry run του worker. Τα unrolls έχουν περάσει cross-compile και χτίζονται κατά την εκτέλεση. Ο worker χτίζει προσωρινά ένα image ανά task και το αποδεσμεύει μετά τη χρήση. Τα FC, BatchNorm και MaxPool ελέγχονται με το αποθηκευμένο reference του harness. Η ReLU χρησιμοποιεί τον ανεξάρτητο pointwise έλεγχο του harness.

```bash
cd ~/pluto_work_runs/pluto_coalesced_audit_20261210
python3 -Bu scripts/run_nonconv.py --root "$PWD" --session 36487.pts-2.coroni --prepare
```

Η ρητή επιλογή `--execute` στη θέση του `--prepare` ενεργοποιεί την εκτέλεση.
