# Τέσσερα ίδια dWeights binaries, μία κλήση το καθένα

**conv1_1 FLAT dWeights, N32, FP32, L4_V2048. Έτοιμα μόνο για εκτέλεση από τον χρήστη. Δεν έγινε FPGA εκτέλεση ή programming σε αυτή την προετοιμασία.**

| Σειρά | Binary | Κλήσεις ανά executable |
|---:|---|---:|
| 1 | [01.bin](binaries/01.bin) | 1 |
| 2 | [02.bin](binaries/02.bin) | 1 |
| 3 | [03.bin](binaries/03.bin) | 1 |
| 4 | [04.bin](binaries/04.bin) | 1 |

Τα τέσσερα αρχεία είναι byte προς byte ίδια και έχουν ίδιο SHA256/MD5. Τα διαφορετικά ονόματα προσδιορίζουν τη σειρά των τεσσάρων ξεχωριστών reset/load/εκτελέσεων. [Manifest και hashes](manifest.json) · [ELF](build/fpga/study.elf) · [Offline checks](READY.json).

## Σχέση με το προηγούμενο πείραμα

Χρησιμοποιείται το ήδη χτισμένο και μετρημένο dWeights executable. Αλλάζει μόνο η σταθερά `kernel_count` από4 σε1, χωρίς compilation ή relinking. Συγκεκριμένα, αλλάζει ένα byte στη λέξη δεδομένων που περιέχει τον μετρητή. Οι διευθύνσεις, οι εντολές, ο kernel, το tiling/unrolling, οι πίνακες, το runtime και το embedded reference παραμένουν ίδια.

Ο [offline preparer](prepare.py) εντοπίζει το σύμβολο στο ELF, ελέγχει ότι η τιμή ήταν4, θέτει1 και επαληθεύει ότι ολόκληρο το raw image διαφέρει από το αρχικό σε ακριβώς ένα byte. Δημιουργεί έπειτα τέσσερα ίδια αντίγραφα του single-call binary. Το αρχικό repeat4 executable και οι προηγούμενες μετρήσεις παραμένουν ανέπαφα.

Ο [driver](../driver.c) συνεχίζει να εκτελεί την ίδια ακολουθία, αλλά ο εξωτερικός βρόχος έχει πλέον μόνο μία επανάληψη:

```text
initialize(dataset0), poison
start timer
padding activations + FLAT dO packing/guard zeroing
ίδιο dWeights kernel
stop timer
validation όλων των864 dW outputs
```

Στο dWeights δεν απαιτείται output compaction. Τα dataset initialization, poison και validation παραμένουν εκτός του total, όπως στο repeat4 test. Κάθε binary αναμένεται να δώσει ένα `RESULT kernel=0 data=0 ... outputs=864 bad=0`, banner `count=1` και τελικό `CHECK PASS`.

## Πρωτόκολλο για τον χειριστή

1. Διατηρείται το ήδη φορτωμένο, γνωστό L4_V2048. Δεν προστίθεται fresh PL/programming σε αυτό το πείραμα.
2. Εκτελείται το01.bin με το κανονικό reset/load/DDR verification/poll.
3. Ακολουθούν02.bin,03.bin,04.bin με την ίδια διαδικασία, χωρίς reprogram του PL ανάμεσά τους.
4. Κρατιούνται τέσσερα ξεχωριστά πλήρη logs, η σειρά εκτέλεσης, τα hashes και όλες οι καταστάσεις PASS/FAIL/timeout/trap.

**Χωρίς fresh PL δεν σημαίνει χωρίς reset ή χωρίς LLC flush.** Το υπάρχον runtime έχει startup και exit LLC flush, καθώς και startup `fence.i`. Αυτό επαληθεύτηκε στην assembly και διατηρήθηκε. Δείτε [startup/exit disassembly](build/fpga/startup_and_exit.disasm.txt). Επομένως, το πείραμα εξετάζει διαφορετικά executables με το κανονικό reset/load/runtime και σταθερό PL. Δεν αποτελεί δοκιμή διατήρησης warm LLC μεταξύ executables.

Το wall-clock όριο περιλαμβάνει επίσης initialization και validation· timeout ολόκληρου executable δεν προσδιορίζει μόνο του τη φάση της στάσης. Η κανονική σάρωση δεν ξεκινά από αυτά τα αρχεία.

## Ανάλυση των τεσσάρων logs

Από το root του repo, με τα logs σε σειρά εκτέλεσης:

```bash
python3 conv/cache_order_probe_20261113/dweights/separate_binaries/analyze.py /path/to/01.log /path/to/02.log /path/to/03.log /path/to/04.log --json /tmp/dweights_separate_analysis.json
```

Ο analyzer απαιτεί ένα αριθμητικό PASS ανά log,864 outputs και θετικό χρόνο. Εμφανίζει ποσοστιαίες διαφορές από το πρώτο binary, spread και μέσο των binaries2–4 ως προς το πρώτο. Δεν υποθέτει ότι ένα PASS log προέρχεται από τη σωστή εικόνα: ο χειριστής ταυτοποιεί το binary μέσω του manifest.

Αν και τα τέσσερα totals είναι κοντά στην παλιότερη ταχύτερη πρώτη κλήση, αυτό θα στηρίζει ότι το reset/load/runtime startup επαναφέρει συνθήκες ευνοϊκές για την πρώτη κλήση, χωρίς να απαιτείται fresh PL σε κάθε run. Δεν απομονώνει ποιο από αυτά προκαλεί τη διαφορά. Αν η διαφορά πρώτου–επόμενων παραμείνει, θα χρειάζεται περαιτέρω έλεγχος της κατάστασης που επιβιώνει του κανονικού reset/load. Δεν γίνεται αριθμητική διόρθωση0,9% στους χρόνους.

## Offline επαλήθευση και αναπαραγωγή

Το αντίστοιχο single-call host executable και το single-call Spike V2048 executable ελέγχονται αριθμητικά, με864 outputs το καθένα. Τα τέσσερα FPGA binaries έχουν κοινό hash. Οι χρόνοι Spike δεν αποτελούν μέτρηση FPGA. [Host log](build/host/result.log) · [Spike log](build/spike/result.log).

Η παραγωγή έγινε στον coroni, μόνο offline. Από το server project:

```bash
/home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/venv/bin/python conv/cache_order_probe_20261113/dweights/separate_binaries/prepare.py --ara-root /home/smitropoulos/ara_alnet
```

Δεν περιλαμβάνεται script που κάνει programming, reset, load ή run στο board.
