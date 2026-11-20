# FPGA: tiled gather dWeights

**Ολοκληρώθηκε:** 172/172 hardware runs, 86 PASS και 86 TIMEOUT, χωρίς
NUMERICAL_FAIL/TRAP. [Πλήρης αναφορά](board_runs/RESULTS.md) ·
[Αναλυτικό CSV](board_runs/measurements.csv).

Η παρούσα σάρωση αφορά 155 νέα gather images και 172 hardware run slots για
conv1_1/conv1_2/conv2_1/conv2_2, με scalar Pluto/TileMind cache tiles και maximal RVV unrolls.
Το [task_plan.json](task_plan.json) είναι το συγκεκριμένο input plan.
Η αρχική υλοποίηση/βασική validation βρίσκεται στο [UNROLL.md](../UNROLL.md).

Η ενεργή κατάσταση καταγράφεται στο `board_runs/status.json` και τα
πραγματικά αποτελέσματα σε `board_runs/RESULTS.json`, `measurements.csv`
και `gNNNN/attempt1/result.txt`. Τα IDs είναι 0..171 του παρόντος plan.

Προστέθηκε το νέο **L4_V4096**, LLC2MiB/FP32/AXI128, build 20261114, από το
`~/sshfs_dir/bitstream_archive`. Το MD5 συμφωνεί με το archive και το SHA256
είναι pinned στο READY. Τα νέα IDs 155..171 επαναχρησιμοποιούν ακριβώς τα
17 VLEN4096 images του L2_V4096, με ξεχωριστή εκτέλεση στη διαμόρφωση
των 4 vector lanes. Τα αρχικά IDs 0..154 και τα αποτελέσματά
τους διατηρήθηκαν. Τα αρχικά READY/plan snapshots είναι στα
`READY_4bitstreams.json` / `task_plan_4bitstreams.json`.

## Τι μετριέται

Ένας candidate ανά executable, dataset0, μία κλήση ολόκληρου batch32.
Το total περιλαμβάνει padding/copy dense X και την generated gather-GEMM
κλήση, μαζί με accumulator seeds, partial reloads, tails και stores.
Το dense dY διαβάζεται απευθείας. Δεν υπάρχει packed A ή im2col B.

Η geometry-only vectorized κατασκευή offsets γίνεται μία φορά εκτός timer,
όπως και dataset initialization/poison. Validation και printing γίνονται μετά.
Δεν υπάρχει αμέτρητη warm-up κλήση dWeights. Η cache κατάσταση καθορίζεται
από το πραγματικό reset/load/runtime/setup pipeline, όχι από cold-cache υπόθεση.

Ο [measurement_driver.c](measurement_driver.c) έχει ανεξάρτητο native
reference branch από dense X και dY. Τα αναμενόμενα bytes συγκρίνονται με
τον ήδη χρησιμοποιημένο ανεξάρτητο NumPy oracle. Οι τελικοί measurement
sources ελέγχονται στον Spike για κάθε entry, με όλα τα outputs.
Ο [prepare.py](prepare.py) ελέγχει τελικά FPGA ELF: διαστάσεις/ευθυγράμμιση/
BSS και stack bounds, timer-call order, μοναδικό kernel και το κοινό
startup fence.i/LLC flush και exit flush contract.

## Board protocol

Το [worker.py](worker.py) επαναχρησιμοποιεί την τρέχουσα FC `Board` transport
από `fc/minivggnet/fpga_single_sweep/worker.py`, χωρίς τροποποίηση του FC script.
Ο ίδιος global controller lock αποκλείει παράλληλα board runs.
Πριν από κάθε executable γίνεται reset/load και πλήρης DDR image verification.
Fresh PL στην εκκίνηση/αλλαγή bitstream, ίδιο PL μεταξύ κανονικών runs.

Ισχύει η νεότερη FC πολιτική: **8s ανά ολόκληρο executable, χωρίς retry,
reprogram μετά από 5 συνεχόμενα timeouts** στο ίδιο bitstream.
PASS, NUMERICAL_FAIL, TIMEOUT και TRAP καταγράφονται χωριστά.
Infrastructure/INCOMPLETE σφάλμα σταματά για έλεγχο. Timeout μόνο του δεν
αποδίδεται σε συγκεκριμένη vector εντολή.

Από το `/home/stavros/pluto_work/conv`, μετά το READY:

```sh
python3 -B minivggnet/_shared/dweights/direct_gather/fpga_single_sweep/worker.py
python3 -B minivggnet/_shared/dweights/direct_gather/fpga_single_sweep/worker.py --execute
```

Για ομαλή παύση δημιούργησε `board_runs/STOP`. Resume με την ίδια εντολή,
αφού αφαιρεθεί το STOP. Τα completed FINAL records δεν επαναλαμβάνονται,
και απαιτείται ίδιο binary hash. Νέα invocation θεωρεί την PL άγνωστη.

## Artifacts και builds

Μεγάλα ELF/raw binaries βρίσκονται μόνο στον coroni:

```text
/home/smitropoulos/pluto_work_runs/gather_dweights_20261115/
  project/conv/minivggnet/...
  artifacts/tasks/gNNNN/{fpga/study.elf,spike/study.elf,study.bin,study.bin.gz,manifest.json}
  build.log
```

Ο builder χρησιμοποιεί το Python3.8 venv και τα ήδη εγκατεστημένα εργαλεία,
private FPGA runtime και Spike runtime του προηγούμενου FC flow. Το Spike
bin directory πρέπει να είναι στο PATH για το dtc· το κάνει ο builder.
Τα metadata/logs μένουν τοπικά, κάθε compressed image κατεβαίνει προσωρινά,
φορτώνεται/ελέγχεται και καθαρίζεται από τον worker μετά το run.

Οι offline worker έλεγχοι στο [test_worker.py](test_worker.py) δεν προσπελαύνουν
USB/JTAG/UART. Καλύπτουν PASS classification, resume και πέντε timeouts χωρίς retry.

Η κοινή σύγκριση με ίδιο driver/δεδομένα, 60s και τρεις επαναλήψεις ανά περίπτωση βρίσκεται στο [matched/README.md](matched/README.md), με [live report](matched/board_runs/COMPARISON.md).
