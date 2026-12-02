# FC1/FC2: έτοιμη single-kernel FPGA σάρωση

**Η σάρωση ολοκληρώθηκε:** 191 run slots, 142 διαφορετικά linked FPGA images. Καταγράφηκαν 151 PASS, 18 NUMERICAL_FAIL και 22 TIMEOUT. Η [αρχική αναφορά ετοιμότητας](READINESS.md) περιγράφει το στάδιο πριν από την εκτέλεση και δεν είναι live status. Τα πραγματικά αποτελέσματα είναι στο `board_runs/`.

[Αναφορά ετοιμότητας](READINESS.md) · [Λίστα 191 binaries και hashes](binaries.csv) · [READY.json](READY.json) · [Αρχικό task plan](task_plan.json)

## Εκτέλεση από τον operator

Από `/home/stavros/pluto_work`:

Ο worker εκτελείται στο laptop όπου συνδέονται τα USB/JTAG/console του board.

```bash
# Read-only preflight, χωρίς board πρόσβαση:
python3 fc/minivggnet/fpga_single_sweep/worker.py

# Η παρακάτω εντολή ξεκινά πραγματικά τη σάρωση στο FPGA:
python3 fc/minivggnet/fpga_single_sweep/worker.py --execute
```

**Δεν χρειάζεται άλλο build ή αλλαγή driver.** Απαιτούνται η κανονική σύνδεση USB/JTAG/console, πρόσβαση στον coroni και ελεύθερο FPGA controller lock. Ο worker κατεβάζει ένα έτοιμο compressed image κάθε φορά, το ελέγχει, το φορτώνει και καθαρίζει τα δικά του μεγάλα προσωρινά αρχεία μετά το run. Τα μόνιμα ELF/raw binaries παραμένουν στον coroni.

Τα αποτελέσματα γράφονται στο `board_runs/`: `status.json`, `RESULTS.json`, `measurements.csv` και `fcNNNN/attemptN/result.txt`, μαζί με source/binary hashes, program/prep/DDR-verification logs. Τα IDs είναι **η θέση 0–190 στο task plan**, όχι το παλιό local `id` κάθε layer. Το `binaries.csv` χρησιμοποιεί αυτά τα global task IDs.

Για ομαλή παύση, δημιούργησε `fc/minivggnet/fpga_single_sweep/board_runs/STOP`. Ο worker σταματά μεταξύ tasks. Πριν από resume αφαιρείς αυτό το STOP και ξαναδίνεις την ίδια εντολή. Τα ολοκληρωμένα tasks δεν ξανατρέχουν· αν αλλάξει binary hash ή υπάρχει unresolved INCOMPLETE, η εκτέλεση σταματά για έλεγχο. Κάθε νέο worker invocation αντιμετωπίζει την ήδη φορτωμένη PL κατάσταση ως άγνωστη και δημιουργεί νέα καταγεγραμμένη PL epoch στο πρώτο pending task.

## Πρωτόκολλο

- Ένας kernel και dataset0 ανά executable. Στο update: μία κλήση, step0, μη μηδενικό αρχικό velocity.
- Runtime startup/exit LLC flush και startup fence.i διατηρούνται. Δεν προστέθηκε warm-up ή flush μέσα στον driver.
- Μετρώνται μόνο ολόκληρη η kernel call, τα δικά της seeds, loads/stores και tails. Initialization/poison, reference validation, printing και reset/load είναι εκτός timer.
- Πριν από κάθε executable: κανονικό reset/load, έλεγχος compressed/raw image και πλήρης έλεγχος του loaded binary στη DDR.
- Ίδιο PL μεταξύ επιτυχημένων runs του ίδιου bitstream. Τα bitstreams είναι pinned με SHA256 και ελεγμένα έναντι των υπαρχόντων MD5 records.
- **8 s για όλο το executable**, όχι μόνο τον timed kernel. Μετά από νεότερη εντολή, timeout καταγράφεται χωρίς retry· μετά από πέντε συνεχόμενα timeouts στο ίδιο bitstream γίνεται ένα reprogram. Τα πρώτα δύο tasks είχαν ήδη εκτελεστεί με το προηγούμενο πρωτόκολλο μίας retry και διατηρούν και τα δύο attempts. Νέα εκκίνηση worker ή αλλαγή bitstream ξεκινά fresh PL και νέο σερί.
- NUMERICAL_FAIL και TRAP καταγράφονται χωριστά, χωρίς να παρουσιάζονται ως timeout. INCOMPLETE/infrastructure errors σταματούν τη σάρωση. Δεν αποδίδεται η αιτία timeout σε kernel/vector instruction χωρίς πρόσθετα στοιχεία.
- Ο worker κρατά το κοινό `results/conv/fpga/logs/FPGA_CONTROLLER.lock` για όλη τη σάρωση· δεν εκτελούμε παράλληλο board worker.

Η αρχική cache κατάσταση ορίζεται από το reset/load/runtime/initialization pipeline· **δεν δηλώνεται cold-cache κατάσταση**. Ισχύει το [κοινό πρωτόκολλο](../../../docs/conv/FAIR_MEASUREMENTS.md).

## Αναπαραγωγή build — μόνο αν αλλάξει κάτι

Τα μεγάλα artifacts βρίσκονται στον coroni:

```text
/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/artifacts/fc/fpga_single_sweep_20261114/
  tasks/fc0000..fc0190/{study.elf,study.bin.gz,manifest.json}
  images/<image_key>/{fpga/study.elf,spike/study.elf,study.bin,study.bin.gz,manifest.json}
```

Τα συμβατά VLEN-agnostic profiles μοιράζονται το ίδιο image, με hard links στα task slots. Κανένα image δεν περιέχει δεύτερο υποψήφιο kernel. Το πλήθος 191 είναι πλήθος εκτελέσεων σε συγκεκριμένα bitstreams, όχι ανάγκη για 191 διαφορετικά byte streams.

Ο [prepare.py](prepare.py) εκτελείται μόνο στον coroni. Από το project root:

```bash
/home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/venv/bin/python \
  fc/minivggnet/fpga_single_sweep/prepare.py \
  --out-dir artifacts/fc/fpga_single_sweep_20261114 \
  --ara-root /home/smitropoulos/ara_alnet \
  --spike-runtime /home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/runtime \
  --jobs 30
```

Αλλαγή source/driver/plan/bitstream μετά το readiness απαιτεί νέο έλεγχο και ανανέωση του readiness. Το `task_plan.json` παραμένει αμετάβλητο input plan· η τελική ετοιμότητα καταγράφεται στα `READY.json` και `READINESS.md`.
