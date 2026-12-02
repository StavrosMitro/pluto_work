> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Αναλυτική διαδικασία build και εκτέλεσης FPGA

Ημερομηνία αρχικής καταγραφής: 2026-11-14. Ενημέρωση με τις πραγματικές εκτελέσεις FC και τις μεταγενέστερες πολιτικές: 2026-11-15. Πρόκειται για περιγραφή των scripts αυτού του workspace, όχι γενικό tutorial του Ara. Δεν εκτελούμε τις εντολές του εγγράφου παράλληλα με ενεργό runner. Οι εντολές προϋποθέτουν αποκλειστικό έλεγχο του board.

> Οι ενότητες 1–30 περιγράφουν κυρίως την αρχική convolution σάρωση και το ιστορικό της. Η νεότερη ενότητα 31 καταγράφει τις διαφορές της πραγματικής FC σάρωσης, ειδικά την πολιτική timeout. Διαβάζουμε πάντα και το script της συγκεκριμένης ουράς: δεν εφαρμόζουμε αυτόματα μια ιστορική πολιτική σε άλλη εργασία.

## 1. Τι μετράμε και τι σημαίνει ένα run

Ένα run είναι ένας συγκεκριμένος kernel, σε συγκεκριμένο bitstream, με ένα dataset και logical batch32. Πλέον ένα executable καλεί **έναν kernel μία φορά**. Δεν μετράμε πολλούς kernels στο ίδιο executable και δεν εφαρμόζουμε αριθμητική διόρθωση στους παλιούς χρόνους.

| Layer | Batch | Input channels C | Output channels K | H=W |
|---|---:|---:|---:|---:|
| conv1_1 | 32 | 3 | 32 | 32 |
| conv2_1 | 32 | 32 | 64 | 16 |

Τα passes είναι Forward, dInput, dWeights και τα layouts Flat, NCHW, NHWC. Οι συνδυασμοί είναι 18. Τα bitstreams της συγκεκριμένης συλλογής είναι L4_V512, L2_V1024, L4_V2048, L2_V4096. Δεν συμπεριλαμβάνονται V256/V8192.

Το αρχικό πλάνο έχει3808 kernel/bitstream εγγραφές. Οι3668 είναι VLEN-dependent εγγραφές και οι140 agnostic εγγραφές. Αυτά είναι πλήθη εκτελέσεων, όχι πλήθη μοναδικών sources. Από τις παλιές τετράδες κρατάμε89 verified πρώτες θέσεις, ενώ3719 εγγραφές μπαίνουν στο νέο πλάνο. Το Flat Forward υποσύνολο νέων runs είναι374. Οι υπόλοιπες3345 ανήκουν στην επόμενη ουρά.

Οι παλιές θέσεις2–4 ξαναμετρώνται, ακόμη και αν είχαν PASS. Δεν αφαιρούμε0,9% από παλιούς χρόνους. Η παρατηρημένη διαφορά θέσης προέρχεται από συγκεκριμένο dWeights diagnostic και δεν αποδεικνύει ίδιο ποσοστό παντού.

## 2. Μηχανήματα και βασικά paths

Host workspace:

```text
/home/stavros/pluto_work/conv
```

Αρχικοί πηγαίοι kernels και κανόνες:

```text
/home/stavros/pluto_work/experiments/tilemind/minivgg_double_buffer_20261112/
    RUN_RULES.md
    run_plan.json
    <case>/case.json
    <case>/unrolls/<variant>/rvv.c
```

Local driver/build/deployment scripts:

```text
conv/flat_correction/start_singles.py
conv/flat_correction/prepare_single_plan.py
conv/flat_correction/build.py
conv/flat_correction/four_v2048/run.py       # template, όχι η ενεργή ουρά
conv/flat_correction/next_stages.py
conv/flat_correction/board_helper.sh
conv/flat_correction/ensure_xilinx_servers.py
conv/flat_correction/retry_split_incomplete.py
conv/flat_correction/clean_build_intermediates.py
```

Prepared drivers και offline έλεγχοι:

```text
conv/tilemind_prepared_20261113/cases/<case>/driver.c
conv/tilemind_prepared_20261113/cases/<case>/contract.json
conv/tilemind_prepared_20261113/runs.csv
conv/tilemind_prepared_20261113/images.json
conv/minivggnet/_shared/measurement_suite/prepare.py
conv/minivggnet/_shared/measurement_suite/driver.py
```

Coroni SSH alias: `coroni`, χρήστης `smitropoulos` από το SSH config. Project:

```text
/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project
```

Compiler/Ara στον host: `/home/stavros/ara`. Στον coroni: `/home/smitropoulos/ara_alnet`.

## 3. Οι δύο διαδρομές build δεν είναι ίδιες

### 3.1 Τρέχον Flat Forward: τοπικό build

Ο `start_singles.py` επιλέγει τις Flat Forward εγγραφές από `single_sweep/task_plan.json`. Για καθεμία παράγει ξεχωριστό μικρό wrapper και χρησιμοποιεί τον δοκιμασμένο Flat driver. Χτίζει τοπικά με `build.py` και ακολουθεί deployment/run.

### 3.2 Επόμενα layouts/passes: prepared drivers και remote build

Ο `next_stages.py` χρησιμοποιεί τους ήδη υπάρχοντες drivers των18 περιπτώσεων και τον builder στον coroni. Δεν ξανασχεδιάζει padding/rotation/packing. Επιλέγει ένα ID με `--ids ID`, κάνει link ένα executable με `kernel_count=1`, μεταφέρει manifest και gzip image, αποσυμπιέζει και τρέχει.

**Όριο επιβεβαίωσης:** το Flat Forward μονοπάτι έχει ήδη πραγματικά FPGA αποτελέσματα. Η αυτόματη επόμενη ουρά έχει συνδεθεί και αναμένει το lock του Flat Forward· η πλήρης μετάβαση και η εκτέλεση όλων των18 περιπτώσεων δεν είχαν ακόμη επιβεβαιωθεί στο board όταν γράφτηκε αυτό το έγγραφο. Τα offline PASS δεν παρουσιάζονται ως FPGA PASS.

## 4. Επιλογή και ταυτοποίηση kernel

1. Διαβάζεται το αρχικό `run_plan.json`.
2. Κάθε εγγραφή περιέχει bitstream, case, variant, source path, SHA256, LMUL, factors και VLEN metadata.
3. VLEN-dependent εγγραφή επιτρέπεται μόνο στο αντίστοιχο VLEN.
4. Τα agnostic sources ακολουθούν την ήδη εγκεκριμένη αντιστοίχιση του πλάνου.
5. Δεν εφαρμόζεται νέο φίλτρο75% κάλυψης, ελάχιστου28 registers ή αποκλεισμού scalar spills.
6. Δεν παράγονται επιπλέον unrolls από τον runner.
7. Ελέγχεται το SHA256 του πηγαίου αρχείου πριν χρησιμοποιηθεί.
8. Το νέο task plan διαχωρίζει `keep` και `run`.
9. Για τις παλιές τετράδες η θέση0 αντιστοιχεί στην πρώτη κλήση. Οι θέσεις1,2,3 είναι οι δεύτερη, τρίτη, τέταρτη.
10. Ένα παλιό πρώτο RESULT με `bad=0` διατηρείται. Οι λοιπές εγγραφές ξαναμπαίνουν στη νέα ουρά.

Το `single_sweep/plan.json` είναι παράγωγη λίστα singleton groups. Το `single_sweep/task_plan.json` είναι το input με τα κλειδιά `run`/`keep`. Δεν είναι εναλλάξιμα. Αυτός ο διαχωρισμός διορθώθηκε ώστε η επανεκκίνηση να μην αποτυγχάνει λόγω διαφορετικού JSON schema.

Τα IDs στο prepared `runs.csv` είναι τοπικά στη συγκεκριμένη suite. Η επόμενη ουρά βρίσκει το ID από το tuple `(bitstream, case, variant)` και ελέγχει και το source hash του παραγόμενου manifest.

## 5. Αρχεία που παράγει το τοπικό Flat build

Για κάθε task δημιουργείται `flat_correction/single_sweep/gNNNN/`:

```text
case/common.h
case/kernel_0.c
case/separate.c
driver_four.c
source_rows.json
selection.json
build.log
build/...
run.py
run.log
board_run/...
```

Το όνομα `driver_four.c` είναι ιστορικό. Το πλήθος κλήσεων προκύπτει από το `kernel_count`, το οποίο είναι1 στο single executable.

Το `common.h` ορίζει τις διαστάσεις του συγκεκριμένου layer, τις padded διαστάσεις και τα extern arrays. Για Flat Forward:

```text
WP = H+2
S = H*(H+2)
STORAGE = (H+2)*(H+2)+2
I[N][C][STORAGE]
W[K][C][3][3]
bias[K]
B[N][K][S]
D[N][K][H][H]
```

Ο wrapper μετονομάζει με preprocessor το `kernel` σε `compute_0` και το output `O` σε `B`. Περιλαμβάνει τον πηγαίο RVV kernel χωρίς αλλαγή των MAC/loops/unrolls. Το `run_case()` καλεί `compute_0()` και μετά `compact_output()`. Το driver βλέπει `kernel_count=1`.

Δεν γίνεται αλλαγή unroll από τον C compiler στο script παραγωγής. Ο wrapper προσαρμόζει τα symbols/το memory contract, όχι τη μαθηματική πράξη.

## 6. Παραγωγή reference στο τοπικό build

1. Το `build.py` διαβάζει `selection.json`.
2. Για ίδιο operation/layer μοιράζεται reference μέσα στο συγκεκριμένο build root.
3. Καλεί host GCC στον αρχικό `flat_correction/driver.c`, με `FC_REFERENCE=1`, `FLAT_SPLIT=1` και το case include directory.
4. Ο host reference υπολογίζει ανεξάρτητα το αναμενόμενο dense αποτέλεσμα και το γράφει ως raw floats στο stdout.
5. Το stdout αποθηκεύεται σε `build/references/fwd_<layer>/expected.bin`.
6. Το παλιό reference εργαλείο παράγει δύο datasets. Ο σημερινός FPGA driver εκτελεί μόνο dataset0. Δεν σημαίνει ότι μετράμε δύο datasets στο FPGA.
7. Ελέγχεται ότι το reference έχει ακριβώς `2*N*K*H*H*4` bytes για Forward.
8. Παράγεται `reference.S` με `.section .rodata`, `.balign 64`, symbol `expected` και `.incbin` του reference.
9. Το `reference.S` γίνεται object και συνδέεται στο τελικό executable. Έτσι ο FPGA checker έχει ενσωματωμένο reference και δεν χρειάζεται να το πάρει από την SD την ώρα του run.

Ενδεικτική πραγματική μορφή host compilation:

```bash
gcc -O3 -fno-tree-vectorize -fno-fast-math -ffp-contract=off \
  -DFC_REFERENCE=1 -DFLAT_SPLIT=1 -I<case-directory> \
  flat_correction/driver.c -o <reference-executable>
```

## 7. FPGA compiler flags και γιατί καταγράφονται

Ο compiler είναι το Ara LLVM `install/riscv-llvm/bin/clang`. Για FPGA χρησιμοποιούνται:

```text
-march=rv64imafc_zve64f
-mabi=lp64
-mno-relax
--sysroot=<ara>/install/riscv-llvm/riscv64-unknown-elf
-fno-vectorize
-fno-slp-vectorize
-mllvm -scalable-vectorization=off
-mllvm -riscv-v-vector-bits-min=0
-mno-implicit-float
-mcmodel=medany
-O3
-fno-fast-math
-ffp-contract=off
-fno-common
-fno-builtin-printf
-ffunction-sections
-fdata-sections
-std=gnu99
-Wno-unused-command-line-argument
-DFPGA=1
-resource-dir=<FPGA resource directory>
```

Τα explicit RVV asm των kernels παραμένουν. Το auto-vectorization απενεργοποιείται για να μην εισάγει διαφορετικές vector sequences ο compiler σε scalar κώδικα. Το FPGA ABI είναι `lp64`, όχι το `lp64d` του Spike. Η επιλογή resource directory και runtime αποφεύγει εισαγωγή μη υποστηριζόμενων double instructions από βοηθητικά αντικείμενα.

Το `-fno-fast-math`/`-ffp-contract=off` αφορά τις compiler-generated scalar πράξεις. Δεν αφαιρεί τις ρητές `vfmacc` του asm.

Τα ακριβή flags αποθηκεύονται στο compilation report ή στο prepared image manifest. Αυτά είναι η πηγή αλήθειας για ένα συγκεκριμένο binary· δεν αρκεί η γενική περιγραφή του εγγράφου.

## 8. Compile, link και παραγωγή raw image

Στο τοπικό Flat build γίνονται ξεχωριστά objects για:

1. `driver_four.c`.
2. `case/separate.c`, που περιλαμβάνει τον kernel.
3. `reference.S`.

Runtime objects:

```text
crt0.S.o.fpga16
printf.c.o.fpga16
string.c.o.fpga16
serial.c.o.fpga16
util.c.o.fpga16
```

Δεν ξαναχτίζεται το runtime σε κάθε run. Χρησιμοποιούνται τα υπάρχοντα objects. Το link γίνεται με LLVM lld μέσω clang:

```text
-fuse-ld=lld
-static -nostartfiles -nostdlib
-T<FPGA linker script>
-Wl,--gc-sections
<objects + runtime>
-lm
<resource-dir>/lib/libclang_rt.builtins-riscv64.a
```

Παράγεται πρώτα `check.elf`, κατόπιν:

```bash
llvm-objcopy -O binary check.elf check.fpga.bin
```

Δεν φορτώνουμε το ELF με τον SD loader. Φορτώνουμε το raw `.bin` στη σωστή base address.

### Έλεγχοι του τοπικού builder

- Ελέγχονται τα source hashes του selection.
- Παράγεται disassembly με `llvm-objdump --mattr=+v -d`.
- Απορρίπτονται οι συγκεκριμένες απαγορευμένες εντολές που απαριθμεί το script, όπως whole-register vector spill/load forms, `vid.v`, `vcompress.vm`, `vcpop.m`, `vfirst.m`, `vlm.v`.
- Ελέγχεται η απουσία double instructions με το pattern του builder.
- Διαβάζονται symbols με `llvm-nm`.
- Ελέγχεται ότι τα global arrays καλύπτονται από το διάστημα BSS που καθαρίζει ο driver.
- Ελέγχεται ότι το stack βρίσκεται πάνω από τα arrays.
- Καταγράφονται hashes ELF, binary, driver, header, source, reference και linker.

Αυτοί οι έλεγχοι δεν αποτελούν καθολική απόδειξη hardware ορθότητας. Το πλήρες FPGA validation γίνεται μετά την εκτέλεση.

Το raw binary μπορεί να περιέχει μεγάλα μηδενικά gaps λόγω linker sections. Δεν συμπεραίνουμε το πραγματικό μέγεθος χρήσιμου κώδικα από το raw file size. Η συμπίεση μειώνει σημαντικά το κόστος μεταφοράς.

## 9. Ακριβής εντολή τοπικού build

Παράδειγμα schema, με paths συγκεκριμένου task:

```bash
python3 flat_correction/build.py \
  --target fpga \
  --ara-root /home/stavros/ara \
  --jobs 1 \
  --methods separate \
  --suite /home/stavros/pluto_work/conv/flat_correction/single_sweep/gNNNN/selection.json \
  --driver-source /home/stavros/pluto_work/conv/flat_correction/single_sweep/gNNNN/driver_four.c \
  --output-dir /home/stavros/pluto_work/conv/flat_correction/single_sweep/gNNNN/build
```

Δεν τρέχουμε αυτή την εντολή πάνω στο ενεργό task ενώ ο runner χρησιμοποιεί τα ίδια outputs. Τα compiler logs και το `compilation.json` επιτρέπουν αναπαραγωγή μετά από διαγραφή των intermediates.

## 10. Compile/link ενός ID στον coroni

Για τις επόμενες περιπτώσεις χρησιμοποιούνται οι ήδη παραγόμενοι drivers, references και cached kernel objects. Η εντολή που παράγει ο `next_stages.py` έχει τη μορφή:

```bash
cd /home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project
/home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/venv/bin/python \
  conv/minivggnet/_shared/measurement_suite/prepare.py \
  --out-dir conv/tilemind_prepared_20261113 \
  --ara-root /home/smitropoulos/ara_alnet \
  --fpga-runtime conv/tilemind_prepared_20261113/runtime \
  --spike-runtime /home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/runtime \
  --jobs 1 --stage images --ids <ID>
```

Εσωτερικά:

1. Επαληθεύει πηγαίους hashes κατά τη φόρτωση του πλάνου.
2. Επιλέγει ακριβώς ένα ID.
3. Ελέγχει cached object και stamp με compiler hash, flags, alias, local headers και symbol defines.
4. Αν object/stamp δεν ταιριάζουν, ξανακάνει compile του συγκεκριμένου source.
5. Μετονομάζει entry σε `compute_<20 πρώτα ψηφία SHA256>`.
6. Προσαρμόζει output symbol στο alias που ορίζει το case: π.χ. `B` για Flat μη-dWeights, `D` για συνήθεις dense εξόδους, ειδικό `ONE` όπου το case το απαιτεί.
7. Δημιουργεί `table.c` με `const unsigned kernel_count=1` και ένα case0.
8. Κάνει compile το table με `-fno-jump-tables`.
9. Κάνει link με το prepared `driver_fpga.o`, `reference_fpga.o`, kernel object και FPGA runtime.
10. Ελέγχει `_stack_top=0x5ff00000`, `timer<0x4e000000` και raw image size μικρότερο από το όριο application memory.
11. Παράγει `images/custom_<ID>/fpga/study.elf`, `study.bin`, `study.bin.gz`, `manifest.json`.
12. Το manifest περιέχει source rows, binary SHA256/MD5, compressed SHA256, byte count, driver/reference hashes, flags, runtime hashes και symbol addresses.

Ο builder περιορίζει τη μνήμη των child build commands με `prlimit`. Δεν εφαρμόζουμε αυτόν τον περιορισμό σε όλο το deployment process/Vivado. Προηγούμενη κληρονόμηση ορίου μνήμης στον Vivado προκάλεσε `thread_resource_error`.

Το `next_stages.py` παίρνει με rsync μόνο manifest και gzip image. Ελέγχει το compressed hash, αποσυμπιέζει και ελέγχει το raw SHA256 πριν επικοινωνήσει με το board.

## 11. Πριν χρησιμοποιηθεί το FPGA: locks και σύνδεση

Υπάρχουν δύο επίπεδα αποκλεισμού:

- `flat_correction/single_sweep/worker.lock`: συντονίζει την τρέχουσα Flat ουρά και την επόμενη.
- `/home/stavros/pluto_work/results/conv/fpga/logs/FPGA_CONTROLLER.lock`: αποκλειστικός έλεγχος board για κάθε deployment/run.

Ο board runner παίρνει μη blocking exclusive `flock`. Αν άλλος controller χρησιμοποιεί το board, δεν πρέπει να συνεχίσει δεύτερος controller. Δεν ξεκινάμε παράλληλα δύο hardware runners.

Απαιτούνται οι USB συνδέσεις UART CP2108 (`10c4:ea71`) και JTAG FT232H (`0403:6014`). Το helper επιλέγει το κατάλληλο CP2108 tty και ανοίγει persistent `screen` session `board`,115200 baud.

Το UART log είναι:

```text
/home/stavros/pluto_work/results/conv/fpga/logs/screen.log
```

Το screen log flush interval τίθεται1s. Ο runner καταγράφει δικά του per-run logs, επειδή το κοινό screen log μπορεί να επανεκκινείται από το console helper. Δεν βασιζόμαστε μόνο στο κοινό screen log για ιστορικά αποτελέσματα.

Ο `ensure_xilinx_servers.py` ελέγχει/ξεκινά τα Xilinx servers. Χρησιμοποιούνται οι θύρες3121 (`hw_server`) και3042 (`cs_server`). Δεν σκοτώνουμε αυθαίρετα servers άλλων εργασιών.

## 12. Board Linux, SD και reset

Το board τρέχει Linux στον PS. Η εφαρμογή RVV τρέχει χωριστά στο PL. Οι UART shell εντολές αφορούν το PS Linux, όχι το RVV πρόγραμμα.

Στην αρχή κάθε deployment ελέγχονται/γίνονται:

```sh
mkdir -p /mnt/sd
mountpoint -q /mnt/sd || mount -t vfat /dev/mmcblk0p1 /mnt/sd
test -d /sys/class/gpio/gpio412 || echo 412 > /sys/class/gpio/export
echo out > /sys/class/gpio/gpio412/direction
echo 1 > /sys/class/gpio/gpio412/value
```

Στο συγκεκριμένο image το GPIO412 είναι το reset. `1` κρατά την εφαρμογή σε reset, `0` την απελευθερώνει. Δεν υποθέτουμε ότι ο ίδιος αριθμός ισχύει σε άλλο Linux/device tree: σε αλλαγή image ελέγχονται labels/base/ngpio.

Το ότι λείπει το `/mnt/sd/conv/...` δεν σημαίνει ότι διαγράφηκαν αρχεία. Στην πρόσφατη αποτυχία η SD απλώς δεν ήταν mounted. Με mount βρέθηκαν ξανά loader/prep/poll/condump. Το reset GPIO επίσης χρειαζόταν export μετά την επανεκκίνηση.

## 13. Memory map που χρησιμοποιεί ο runner

| Διεύθυνση | Χρήση |
|---|---|
| `0x40000000` | Base φόρτωσης raw εφαρμογής |
| έως πριν `0x4E000000` | Ελεγμένο application/data όριο της prepared διαδρομής |
| `0x4E000000` | Προσωρινό PSU staging συμπιεσμένου πακέτου |
| `0x4F000000` | Άνω όριο του staging διαστήματος που ελέγχεται έναντι Linux RAM |
| `0x50000004` | Μήκος κονσόλας εφαρμογής |
| `0x50002000` | Console payload buffer |
| `0x50000050` | Trap flag |
| `0x5FF00000` | Stack top στο συγκεκριμένο FPGA runtime |
| `0x5FFFF010` | End-of-computation sentinel / exit code |

Ο runner διαβάζει `/proc/iomem` και απορρίπτει overlap System RAM με το staging διάστημα. Αυτό είναι έλεγχος συγκεκριμένου Linux memory map, όχι γενική άδεια εγγραφής σε τυχαία RAM.

Το linker script έχει ιστορικά comments που δεν αντιστοιχούν όλα στις σημερινές numeric διευθύνσεις. Για πραγματική διεύθυνση κοιτάμε τις ενεργές linker definitions και τα ELF symbols/manifest. Η ονομασία `LLC` ενός linker MEMORY region δεν σημαίνει ότι όλη η εκτεταμένη περιοχή είναι φυσική LLC χωρητικότητα.

## 14. Πώς στέλνεται το binary χωρίς να βγει η SD

1. Ο host δημιουργεί `board_run/package.tar.gz` με ένα αρχείο `study.bin`.
2. Το πακέτο πρέπει να είναι μικρότερο από12MiB στον τρέχοντα runner.
3. Δημιουργεί `payload.bin`: το ίδιο compressed πακέτο με μηδενικό padding σε πολλαπλάσιο4 bytes για την XSDB εγγραφή.
4. Παράγει `transfer.tcl`.
5. Το XSDB συνδέεται στον server3121 και επιλέγει το PSU target.
6. Γράφει το payload στη διεύθυνση staging0x4E000000.

Μορφή Tcl:

```tcl
connect -url tcp:127.0.0.1:3121
after 500
targets -set -filter {name =~ "PSU"}
mwr -force -bin -file {<payload.bin>} 0x4E000000 <word-count>
disconnect
```

7. Το board Linux διαβάζει το staging μέσω `/tmp/conv_memread` και γράφει `/tmp/four2048.tar.gz`.
8. Διαβάζονται μόνο τα πραγματικά compressed bytes, όχι το extra4-byte padding.
9. Συγκρίνεται το MD5 του board archive με το MD5 του host archive.
10. Γίνεται extraction στο per-run path της SD και `sync`.
11. Ελέγχεται ξανά MD5 του extracted raw binary στην SD.

Η ονομασία `/tmp/four2048.tar.gz` είναι ιστορική· δεν ορίζει το bitstream που τρέχει. Το πραγματικό bitstream προκύπτει από task metadata και programming log.

### Αν λείπει το memread helper

Το `/tmp` χάνεται σε επανεκκίνηση. Ο runner συγκρίνει το MD5 του `/tmp/conv_memread` με το host helper:

```text
/home/stavros/pluto_work/experiments/fpga/memread
```

Αν λείπει/διαφέρει, το ξαναγράφει μέσω UART σε μικρά chunks40 bytes, ελέγχει MD5 και κάνει `chmod 700`. Έλλειψη helper προκαλεί αποτυχία μεταφοράς/MD5, όχι kernel timeout.

## 15. Πότε γίνεται reprogram του PL

**Ιστορικό convolution πρωτόκολλο:** η πραγματική μεταγενέστερη FC πολιτική διαφέρει· δες §31. Στη μεταγενέστερη convolution ουρά ίσχυσε επίσης ειδική μεταχείριση LMUL 1 (§31).

Στο νέο single protocol:

- Γίνεται στην πρώτη χρήση bitstream από τον worker ή σε αλλαγή bitstream.
- Δεν γίνεται ανά επιτυχημένο run στο ίδιο bitstream.
- Γίνεται μετά από timeout, πριν από μία και μοναδική retry προσπάθεια.
- Μετά από επίμονο timeout ο worker προχωρά στον επόμενο kernel.
- Μετά από restart worker, η τοπική μεταβλητή `last_bitstream` είναι άγνωστη, οπότε η πρώτη νέα εκτέλεση κάνει reprogram. Δεν συνάγεται προηγούμενο hardware state μόνο από ένα παλιό JSON.

Η εντολή του helper είναι:

```bash
bash flat_correction/board_helper.sh program L4_V2048
```

Το helper εντοπίζει το κατάλληλο `.bit` στον φάκελο:

```text
/home/stavros/pluto_work/artifacts/conv/fpga/bitstreams/
```

Ανοίγει το hardware target, θέτει JTAG frequency15MHz, επιλέγει `xczu9_0`, ορίζει `PROGRAM.FILE` και καλεί `program_hw_devices`. Ελέγχει επιτυχία μέσω `End of startup status: HIGH` στο programming log. Αποτυχία reprogram δεν είναι timeout εφαρμογής.

## 16. Reset, aligned load και readback verification

1. Η εφαρμογή μένει σε reset.
2. Καλείται:

```sh
sh /mnt/sd/conv/k4_app_prep_aligned.sh <remote-study.bin>
```

3. Το prep μηδενίζει console length και τα προβλεπόμενα debug words.
4. Θέτει το end sentinel σε `0xDEADDEAD`.
5. Καλεί τον aligned loader wrapper και τελικά το `/mnt/sd/load`.
6. Ο aligned wrapper επιβεβαιώνει ότι reset=1.
7. Υπολογίζει `padding=(16-size%16)%16`.
8. Αν δεν απαιτείται padding, καλεί απευθείας loader.
9. Διαφορετικά αντιγράφει το image προσωρινά, προσθέτει0–15 μηδενικά bytes και φορτώνει αυτό το προσωρινό αντίγραφο. Δεν τροποποιεί το πηγαίο binary της SD.
10. Το prep επιστρέφει `LOAD_EXIT=0` και `K4_APP_PREP_DONE`. Ο runner ελέγχει και ότι το reset παραμένει1.
11. Διαβάζεται πίσω **ολόκληρο το πραγματικό image** από0x40000000.
12. Συγκρίνεται MD5 αυτού του DDR readback με το host raw image.

Το memread δέχεται έως16MiB ανά κλήση. Για μεγαλύτερο raw image ο runner διαβάζει διαδοχικά chunks και περνά το concatenated stream σε μία `md5sum`. Το όριο16MiB είναι του helper ανά κλήση, όχι του συνολικού executable.

## 17. Poll και αυστηρός ορισμός timeout

Πριν το run μηδενίζεται το trap flag. Μετά:

```sh
sh /mnt/sd/k4_app_poll.sh 8
echo 1 > /sys/class/gpio/gpio412/value
/mnt/sd/conv/condump
```

Το poll script απελευθερώνει reset, ελέγχει το sentinel ανά περίπου1s και σταματά αμέσως όταν αλλάξει. Δεν περιμένει8s όταν η εφαρμογή τελειώσει στα2s.

Το όριο8s αφορά **ολόκληρο executable**: startup, initialization, poison, timed layer, validation, logs και exit. Δεν είναι μόνο το μετρούμενο convolution. Η εξωτερική αναμονή της UART εντολής είναι μεγαλύτερη, ώστε να χωρέσουν shell/condump/επικοινωνία· δεν αλλάζει το8s του poll.

Αν το sentinel παραμένειDEADDEAD, εμφανίζεται `still running/hung` και `TIMEOUT`. Μετά το poll τίθεται reset1 πριν διαβαστεί η εφαρμογική κονσόλα, ώστε να μη συνεχίζει να μεταβάλλεται.

Δεν αυξάνουμε τον χρόνο ενός timeout με πλασματική εκτίμηση κύκλων. Αν δεν υπάρχει RESULT, δεν υπάρχει μετρημένος total χρόνος.

## 18. Τι γίνεται μέσα στην εφαρμογή

Η ακριβής υλοποίηση διαφέρει ανά driver· οι τωρινοί drivers κρατούν initialization/poison και full validation εκτός total.

Γενική σειρά:

```text
runtime startup / BSS preparation
banner
initialize dataset0
poison prepared/output buffers
BEGIN kernel=0
fence; rdcycle
required preparation
kernel
required dense-output conversion
fence; rdcycle
full numerical validation
RESULT kernel=0 data=0 total=... outputs=... bad=...
CHECK PASS ή CHECK FAIL
runtime exit / end sentinel
```

Το παλιό Flat driver καθαρίζει ρητά την περιοχή BSS από `__bss_start` έως το symbol `timer` πριν την κύρια χρήση του. Οι έλεγχοι arrays του builder σχετίζονται με αυτόν τον μηχανισμό.

Στον τοπικό Flat Forward driver το `pad_input()` είναι μέσα στο total. Το `run_case()` περιλαμβάνει kernel και vectorized compaction. Δεν προστίθεται fence ανάμεσα σε padding, compute και compaction: τα δύο timing boundaries δίνουν το total layer.

Στο prepared contract:

| Pass | Εργασία που χρεώνεται μέσα στο total |
|---|---|
| Forward | Padding εισόδου + convolution/bias + dense output όπου χρειάζεται |
| dInput | Padding dO + rotation180°/transpose αρχικών weights + convolution + dense output όπου χρειάζεται |
| dWeights | Padding activations + απαιτούμενο packing dO/guards + υπολογισμός dW |

Το Flat έχει padded flattened internal streams. Στα Forward/dInput απαιτείται compaction για dense output. Στο dWeights η έξοδος είναι ο μικρός πίνακας dW και δεν απαιτείται αυτό το compaction.

Η μέτρηση κύκλων είναι διαφορά counters. Με το συγκεκριμένο50MHz clock, `seconds=cycles/50,000,000`, εφόσον έχει επιβεβαιωθεί το clock του bitstream. Το wall time όλης της διαδικασίας περιλαμβάνει πολλά ακόμη βήματα και δεν ταυτίζεται με αυτό το πηλίκο.

## 19. Δεδομένα και αριθμητικός έλεγχος

Ένα deterministic dataset0 χρησιμοποιείται σε κάθε run. Για τις prepared suites το πρωτόκολλο ορίζει activations/dO από μικρούς ακεραίους και weights/bias επίσης deterministic. Η ακριβής formula βρίσκεται στον driver/MEASUREMENT_PROTOCOL, όχι σε υπόθεση του runner.

Για το τοπικό Flat reference/driver διατηρείται η δική του κοινή αρχικοποίηση. Δεν αναμειγνύουμε reference ενός driver με τα δεδομένα άλλου μόνο επειδή έχουν ίδιο layer name.

Ο checker εξετάζει **όλα** τα dense outputs, όχι checksum μόνο. Το `outputs` είναι αριθμός στοιχείων:

- Forward: `N*K*H*H`.
- dInput: `N*C*H*H`.
- dWeights: `K*C*3*3` για τα συγκεκριμένα dense filters.

PASS του runner απαιτεί `CHECK PASS`, σωστό πλήθος RESULT, kernel index0 για single binary και `bad=0`. Το raw log διατηρείται ώστε να ελέγχονται banner, outputs, sentinel και trap fields ανεξάρτητα. Τα host/Spike samples ενισχύουν την ορθότητα αλλά δεν αντικαθιστούν το FPGA check κάθε run.

## 20. Trap, timeout και τεχνική αποτυχία δεν είναι το ίδιο

- **PASS:** πλήρες αριθμητικό αποτέλεσμα χωρίς bad outputs.
- **FAIL_OR_INCOMPLETE:** ο runner δεν βρήκε πλήρες επιτυχές σύνολο RESULT/CHECK. Χρειάζεται εξέταση raw log· δεν είναι αυτομάτως αριθμητικό bug.
- **TIMEOUT:** το whole executable δεν ολοκλήρωσε εντός poll limit.
- **Infrastructure error:** exception σε build, rsync, MD5, loader, reprogram ή UART. Η ουρά σταματά για έλεγχο.
- **Trap:** εξετάζεται το trap flag και τα diagnostics του condump.

Στις παρατηρημένες εκτελέσεις τα mcause/mepc/mtval μπορεί να περιέχουν παλιές σταθερές ακόμη και σε PASS. Δεν χαρακτηρίζουμε trap μόνο από μια μη μηδενική stale τιμή. Μηδενίζουμε το trap flag πριν το run και εξετάζουμε το νέο flag μαζί με το log.

Η απουσία καταγεγραμμένου trap δεν αποδεικνύει ότι δεν υπάρχει hardware stall. Το timeout δεν απομονώνει αιτία, PC ή στάδιο μνήμης.

Τα ιστορικά `VLEN=0` banners προκύπτουν από το συγκεκριμένο CSR/runtime reporting· δεν σημαίνουν ότι το προγραμματισμένο PL έχει μηδενικό vector length. Ελέγχουμε programming log και task metadata.

Ορισμένοι legacy Flat banners τυπώνουν ιστορικό variant name από το template header. Για ταυτοποίηση kernel χρησιμοποιούμε `source_rows.json`, source SHA256, selection και binary hash — όχι μόνο το banner. Το artifact διατηρείται ως περιορισμός τεκμηρίωσης, δεν μετατρέπεται σε πραγματική επιλογή λάθος VLEN.

## 21. Retry μετά από timeout

**Ιστορικό convolution πρωτόκολλο:** δεν περιγράφει τη μεταγενέστερη FC σάρωση. Για τις πραγματικές εξαιρέσεις και τις δύο πολιτικές δες §31.

1. Διατηρείται το πρώτο log/status.
2. Αντιγράφεται το `board_run` σε `before_reprogram/`.
3. Γίνεται fresh PL του ίδιου bitstream.
4. Γίνεται ξανά reset/load/full verification.
5. Τρέχει το **ίδιο binary**, με ίδιο hash και ίδιο8s.
6. Αν περάσει, κρατάμε PASS με καταγεγραμμένο ότι προηγήθηκε timeout.
7. Αν ξανακάνει timeout, χαρακτηρίζεται επίμονο και ο runner προχωρά.
8. Δεν γίνεται τρίτη προσπάθεια.

Στην τρέχουσα Flat ουρά το `RETRY_RESULT.json` περιέχει `first=TIMEOUT` και αποτέλεσμα `after_fresh_pl`. Το `board_run/status.json` περιέχει την τελευταία προσπάθεια, επομένως για ιστορικό πρώτης αποτυχίας χρειάζεται και το `before_reprogram`.

Στην επόμενη ουρά το `FINAL.json` περιέχει ID, row, attempts, τελικό result, values και manifest path. Οι ενδιάμεσες αποτυχίες παραμένουν στα attempt logs και στο before_reprogram.

## 22. Αρχεία αποτελεσμάτων και παρακολούθηση

Τρέχουσα Flat ουρά:

```text
flat_correction/single_sweep/status.json
flat_correction/single_sweep/task_plan.json
flat_correction/single_sweep/gNNNN/source_rows.json
flat_correction/single_sweep/gNNNN/board_run/status.json
flat_correction/single_sweep/gNNNN/board_run/result.txt
flat_correction/single_sweep/gNNNN/before_reprogram/
flat_correction/single_sweep/gNNNN/RETRY_RESULT.json
```

Επόμενη ουρά:

```text
flat_correction/next_stages_worker.log
flat_correction/next_stages/status.json
flat_correction/next_stages/idNNNN/manifest.json
flat_correction/next_stages/idNNNN/remote_build.log
flat_correction/next_stages/idNNNN/attempt1.log
flat_correction/next_stages/idNNNN/attempt2.log
flat_correction/next_stages/idNNNN/FINAL.json
```

Το `completed` μετρά επεξεργασμένα tasks, **όχι μόνο PASS**. Ένα persistent timeout αυξάνει επίσης το completed. Δεν συμπεραίνουμε επιτυχία από το completed μόνο.

Το κεντρικό status δεν γράφεται atomically σε όλα τα legacy scripts και μπορεί να μείνει παλιό αν ένα process πεθάνει. Ελέγχουμε και per-run status, τελευταία logs και αν υπάρχει ενεργή διεργασία. Αν JSON διαβαστεί ακριβώς τη στιγμή επανεγγραφής, επαναλαμβάνουμε την ανάγνωση αντί να θεωρήσουμε corruption.

## 23. Αυτόματη μετάβαση και ασφαλές resume

Η επόμενη ουρά ξεκίνησε ως process που περιμένει:

```bash
flock flat_correction/single_sweep/worker.lock \
  python3 -u flat_correction/next_stages.py
```

Όταν τελειώσει ο τωρινός Flat worker και αφήσει το lock, ο επόμενος το αποκτά. Ελέγχει ότι το Flat status έχει phase `flat_forward_finished_other_contracts_pending`. Αν ο Flat worker έπεσε σε τεχνικό σφάλμα και δεν ολοκλήρωσε, η επόμενη ουρά δεν θεωρεί σιωπηρά ότι τελείωσε.

Ο Flat worker παραλείπει υπάρχοντα finished task statuses, ελέγχοντας ότι η αντιστοίχιση source rows δεν άλλαξε. Αυτό περιλαμβάνει και καταγεγραμμένα persistent timeouts: δεν ξαναδοκιμάζονται σε κάθε resume.

Ο next-stages worker παραλείπει task με υπάρχον `FINAL.json`. Δεν αλλάζουμε/αναριθμούμε τα IDs ή τα group mappings κάτω από ενεργό worker.

Τα scripts υπάρχουν στο workspace, αλλά η προγραμματισμένη συνέχεια εξαρτάται από το ότι τα host processes παραμένουν ενεργά. Reboot/τερματισμός process απαιτεί ελεγχόμενο resume. Δεν πρόκειται για systemd service με εγγυημένο autorestart.

## 24. Παύση

Για να μη ξεκινήσει επόμενο Flat task:

```bash
touch flat_correction/single_sweep/STOP
```

Για την επόμενη ουρά:

```bash
touch flat_correction/next_stages/STOP
```

Το τρέχον task αφήνεται να τελειώσει, συμπεριλαμβανομένης ενδεχόμενης retry. Δεν κάνουμε kill στη μέση load/programming αν δεν υπάρχει ειδικός λόγος. Πριν από resume αφαιρείται μόνο το αντίστοιχο STOP με ρητή απόφαση συνέχειας. Περιορισμός της τωρινής υλοποίησης: ο Flat worker γράφει το ίδιο τελικό phase ακόμη και μετά από STOP. Άρα, πριν από γενική παύση, θέτουμε STOP και στην επόμενη ουρά, ώστε ένας queued worker να μην ξεκινήσει hardware run όταν ελευθερωθεί το lock. Ο έλεγχος phase μόνος του δεν ξεχωρίζει αυτή την περίπτωση.

## 25. UART framing και γιατί υπάρχουν επιπλέον markers

Οι PS shell εντολές στέλνονται μέσω `screen -X stuff`. Κάθε εντολή συνοδεύεται από μοναδικό marker ώστε ο host να γνωρίζει πότε ολοκληρώθηκε.

Ο runner προσθέτει `echo;` πριν από εντολές για να διαχωρίζεται το prompt από το πρώτο output line. Το end marker παράγεται ως δύο γειτονικά quoted κομμάτια. Έτσι το πλήρες token δεν υπάρχει αυτούσιο στο echoed command και δεν γίνεται πρόωρο match πριν εκτελεστεί η εντολή.

Σε commands που περιέχουν `$`, quotes ή shell expansion χρειάζεται προσοχή: υπάρχει host shell, screen transport και board shell. Μια μεταβλητή μπορεί να αναπτυχθεί σε λάθος επίπεδο. Προτιμάμε μικρές σταθερές εντολές ή ελεγμένα helper scripts και διατηρούμε τα πραγματικά outputs. Δεν θεωρούμε επιτυχία μόνο επειδή η εντολή στάλθηκε.

## 26. Καθαρισμός compilation και μεταφορών

Διατηρούνται τοπικά source rows, selections, generated C/headers, compiler logs, hashes, timing results και retry records.

Μετά από ολοκλήρωση μπορούν να αφαιρεθούν:

- `.o` intermediates.
- Host reference executable, αν διατηρείται το reference data/αναπαραγωγή του.
- ELF σύμφωνα με τη νεότερη εντολή του χρήστη.
- `package.tar.gz` και `payload.bin`: προσωρινά αντίγραφα μεταφοράς.
- Disassembly listings και ολοκληρωμένα raw binaries **μετά από αποθήκευση/επαλήθευση στον coroni**, όπως έγινε στον ειδικό καθαρισμό.

Τα identical reference files μπορούν να μοιράζονται χώρο με hardlinks. Αυτό δεν αλλάζει τα bytes τους· δεν πρέπει να τροποποιούνται in-place σαν να ήταν ανεξάρτητα.

Το `clean_build_intermediates.py` δεν πειράζει το τρέχον task σύμφωνα με το κεντρικό status. Καλείται από το template μετά από finished run και καθαρίζει παλιότερα ολοκληρωμένα tasks. Συνεπώς ένα τελευταίο task μπορεί να κρατήσει intermediates έως τον επόμενο καθαρισμό.

Στην επόμενη ουρά τα raw/gzip images μένουν στον coroni. Μετά την εκτέλεση διαγράφονται τοπικά τα αντίγραφα μεταφοράς. Τα manifests και τα αποτελέσματα παραμένουν.

Δεν σβήνουμε πηγαίους kernels ή αποτελέσματα για να κερδίσουμε χώρο. Δεν διαγράφουμε ενεργό image κατά το load. Σε disk-full ελέγχουμε τι ολοκληρώθηκε πραγματικά πριν το resume.

## 27. Πού αρχειοθετήθηκαν τα παλιά αρχεία

Πρώτο archive:

```text
coroni:/home/smitropoulos/pluto_work_runs/archive/old_group_binaries_20261113/
```

578 binary/ELF files επαληθεύτηκαν SHA256 πριν από την εγκεκριμένη τοπική διαγραφή. Τα επιπλέον logs/manifests διατηρήθηκαν. Αναφορά:

```text
flat_correction/old_binaries_transfer/TRANSFERRED_TO_CORONI.md
flat_correction/old_binaries_transfer/manifest.json
flat_correction/old_binaries_transfer/remote_verification.json
flat_correction/old_binaries_transfer/LOCAL_DELETION.json
```

Δεύτερο archive:

```text
coroni:/home/smitropoulos/pluto_work_runs/archive/completed_single_and_intermediates_20261114/
```

786 files, περιλαμβανομένων completed singles, παλιών intermediates/ELF/disassembly, αντιγράφηκαν και επαληθεύτηκαν πριν διαγραφούν τοπικά. Αναφορά:

```text
flat_correction/completed_archive_20261114/TRANSFERRED_TO_CORONI.md
flat_correction/completed_archive_20261114/manifest.json
flat_correction/completed_archive_20261114/verification.json
flat_correction/completed_archive_20261114/result.json
```

Τα archives κρατούν relative paths. Για επαναφορά επιλέγουμε ακριβές path από manifest και ελέγχουμε SHA256 μετά την ανάκτηση. Δεν χρειάζεται να αντιγράψουμε όλο το archive για να ανακτήσουμε ένα binary.

## 28. Διαγνωστικά tests: τι απέδειξαν και τι όχι

Τα `cache_order_probe_20261113/` είναι χωριστά από την κανονική συλλογή. Έτρεξαν repeated-call probes Forward/dInput/dWeights. Στο dWeights το πρώτο call ήταν επαναλαμβανόμενα περίπου0,9% ταχύτερο από τον μέσο των2–4. Με χωριστά identical single-call binaries στο ίδιο PL οι χρόνοι επανήλθαν κοντά στην πρώτη γρήγορη κλήση.

Το stress test single-call σταμάτησε με εντολή χρήστη στις28 εκτελέσεις, όλες PASS. Δεν ολοκλήρωσε100 runs και δεν αναπαρήγαγε timeout στον συγκεκριμένο kernel. Αυτό υποστηρίζει το single-binary protocol αλλά δεν εγγυάται absence of timeouts για άλλους kernels/bitstreams.

Reset/load/runtime startup διατηρούνται. Το runtime έχει startup/exit LLC flush και startup `fence.i`, σύμφωνα με την offline disassembly ανάλυση των probes. Επομένως «ίδιο PL» δεν σημαίνει «χωρίς cache flush». Δεν αποδίδουμε από αυτό το πείραμα την επίδραση αποκλειστικά στην LLC.

## 29. Συνηθισμένες αποτυχίες και ακριβής διάκριση

| Παρατήρηση | Τι ελέγχουμε | Τι δεν συμπεραίνουμε |
|---|---|---|
| `conv_memread: not found` | Helper επανεγκατάσταση, MD5, chmod | Kernel timeout |
| Prep script missing | SD mount και πραγματικό path | Ότι χάθηκε η SD συλλογή |
| GPIO value missing | Export, direction, device-tree mapping | Ότι χρειάζεται νέο kernel build |
| `thread_resource_error` στο Vivado | Host process/memory limits και servers | Αριθμητικό λάθος kernel |
| MD5 mismatch μετά staging | Bytes, framing, helper output, μεταφορά | PASS επειδή το file υπάρχει |
| `LOAD_EXIT` nonzero | Loader log, alignment, reset | Timeout εφαρμογής |
| `still running/hung` | Sentinel, BEGIN/RESULT, trap flag, retry | Αυτόματη γνώση του stuck PC |
| `CHECK FAIL`/bad outputs | Reference/driver/source/memory contract | Ότι κάθε reduction είναι λανθασμένο |
| Full disk | Intermediates, archives, active build integrity | FPGA hardware failure |
| Κεντρικό status παλιό | Process και επιμέρους logs | Ότι συνεχίζει επειδή phase=running |

## 30. Ελάχιστο σύνολο που κρατάμε για κάθε επιστημονική μέτρηση

1. Suite, case, logical shape, layout, pass και bitstream.
2. Source/variant ID, source SHA256, LMUL, unroll factors και VLEN eligibility.
3. Binary SHA256 και mapping στο driver/reference/compiler/runtime/linker.
4. Το timing contract: ποια preparation/output βήματα χρεώθηκαν.
5. Dataset count και deterministic initialization.
6. Πρωτόκολλο grouping: single ή παλιά θέση σε τετράδα.
7. Αν προηγήθηκε fresh PL, reset/load και retry.
8. Full raw console, sentinel/trap diagnostics, RESULT και validation status.
9. Total cycles μόνο για ολοκληρωμένα RESULT.
10. Διαδρομή archive αν το executable δεν διατηρείται πλέον τοπικά.

Με αυτά μπορεί να επανελεγχθεί η ταυτότητα της μέτρησης και να επαναληφθεί το συγκεκριμένο run χωρίς να βασιστούμε σε προφορική περιγραφή ή μόνο σε έναν αριθμό κύκλων.

## 31. Πραγματική FC σάρωση και μεταγενέστερες αποφάσεις

Η FC1/FC2 σάρωση της 14/11/2026 χρησιμοποιεί χωριστό pipeline από το convolution. Αποτελεί καταγραφή όσων έγιναν, όχι εντολή για επανεκτέλεση. Το `phase` σε status JSON μπορεί να είναι παλιό μετά από τερματισμό: ελέγχουμε διεργασίες, lock, timestamps και per-task `FINAL.json` πριν από οποιοδήποτε resume.

### Πλάνο, binaries και όρια χρονομέτρησης

- Input: `fc/minivggnet/fpga_single_sweep/task_plan.json`, με 132 FC1 forward/dWeights, 38 FC2 forward/dWeights και 21 FC1 standalone update profiles: **191 kernel/bitstream slots**. Το L4_V512 συμπεριλήφθηκε με μεταγενέστερη ρητή εντολή. Το fused dWeights+update δεν περιλαμβάνεται.
- Υπάρχουν **142 διαφορετικά linked FPGA images**, που επαναχρησιμοποιούνται σε συμβατά slots· κάθε image περιέχει έναν υποψήφιο kernel. Οι αντιστοιχίσεις, remote paths και hashes είναι στο `fc/minivggnet/fpga_single_sweep/binaries.csv` και στο `READY.json`. Τα μεγάλα binaries βρίσκονται στον coroni κάτω από `/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/artifacts/fc/fpga_single_sweep_20261114/`.
- Τα `measurement_fc_driver.c` και `measurement_update_driver.c` εκτελούν dataset0 και μία χρονομετρημένη κλήση. Για update χρησιμοποιείται step0. Η αρχικοποίηση και το poison είναι πριν από τον timer, ενώ validation και εκτυπώσεις μετά. Η πλήρης κλήση περιλαμβάνει seeds, loads/stores και tails του kernel. Το update reference χρησιμοποιεί explicit fused FP32 πράξεις και ελέγχει weights, velocity και αμετάβλητο gradient.
- Πριν από την εκτέλεση καταγράφηκαν 191/191 Spike measurement-driver checks και 142/142 έλεγχοι τελικών FPGA ELF. Αυτά είναι **offline** έλεγχοι, όχι FPGA PASS. Αναφορά και ακριβής προέλευση: `fc/minivggnet/fpga_single_sweep/READINESS.md` και `results/fc/fpga_single_sweep_20261114/`.

### Εκτέλεση από το laptop

Ο χρήστης ζήτησε για αυτή τη σάρωση **χωρίς tmux και χωρίς νέα systemd υπηρεσία**. Ο worker είναι απλή Python διεργασία, δεν καλεί μοντέλο AI και χρειάζεται πρόσβαση σε USB/JTAG, UART και coroni. Το `--execute` κάνει πραγματικό programming και εκτέλεση. Δεν ξεκινάμε δεύτερη διεργασία αν ήδη υπάρχει worker.

```bash
cd /home/stavros/pluto_work
# Πρώτα ελέγχουμε διεργασίες, το κοινό hardware lock και τα status/FINAL.
pgrep -af 'fc/minivggnet/fpga_single_sweep/worker.py|next_stages.py|start_singles.py'
# Offline preflight, χωρίς board I/O:
python3 fc/minivggnet/fpga_single_sweep/worker.py
# Πραγματική εκτέλεση ή ελεγχόμενο resume:
python3 -u fc/minivggnet/fpga_single_sweep/worker.py --execute
```

Ο worker κρατά αποκλειστικά το `results/conv/fpga/logs/FPGA_CONTROLLER.lock` για όλη τη σάρωση. Νέος worker προγραμματίζει fresh PL στο πρώτο pending task, επειδή δεν γνωρίζει την προηγούμενη κατάσταση. Σε αλλαγή bitstream γίνεται επίσης programming. Μεταξύ κανονικών runs στο ίδιο bitstream κρατά το PL, αλλά κάθε executable περνά από reset/load. Ο έλεγχος locks/διεργασιών παραμένει απαραίτητος πριν από χειροκίνητο board I/O.

Το transfer γίνεται από coroni προς laptop, πακετάρισμα και JTAG staging στη `0x4E000000`, ανάκτηση στο PS Linux με `/tmp/conv_memread`, εξαγωγή στο `/mnt/sd/conv/fc_single_current`, aligned load και poll του executable. Το `conv/flat_correction/conv_memread` είναι αντίγραφο του host helper· ο υπάρχων worker χρησιμοποιεί το `experiments/fpga/memread` και το επαναφέρει στο `/tmp` όταν λείπει. Το UART transport απαιτεί διαχωρισμό output από prompt με αρχικό `echo;` και μοναδικό split marker: χωρίς αυτό το `EXTRACT=0` μπορεί να συγκολληθεί στο prompt και να αποτύχει λανθασμένα το parsing.

**Έλεγχοι ταυτότητας/μεταφοράς:** παρότι κατά τη convolution συνέχεια είχε ζητηθεί αφαίρεση συγκρίσεων binary hashes, ο συγκεκριμένος FC worker όπως πράγματι εκτελέστηκε ελέγχει readiness/source/bitstream SHA256, compressed/raw SHA256 και MD5 transfer/loaded DDR, καθώς και το helper. Δεν θεωρούμε ότι η προηγούμενη convolution αλλαγή εφαρμόστηκε σιωπηρά και εδώ. Τα logs αποτυπώνουν την πραγματική συμπεριφορά.

### Timeout, παύση και resume

Το όριο είναι **8 s για ολόκληρο executable**, όχι μόνο για το timed interval. Αρχικά τα FC tasks 0 και 1 έτρεξαν με μία retry μετά από timeout. Στη συνέχεια, με νεότερη εντολή χρήστη, η FC πολιτική έγινε: **χωρίς retry και χωρίς άμεσο reprogram για κάθε timeout· μετά από πέντε συνεχόμενα timeouts στο ίδιο bitstream γίνεται ένα reprogram και συνεχίζει το επόμενο task**. Μη-timeout σπάει το σερί· αλλαγή bitstream ή νέα εκκίνηση worker το μηδενίζει, με fresh PL στο πρώτο task. Τα πρώτα δύο tasks κρατούν τα δύο πραγματικά attempts τους. Τα `five_timeouts_program.log` τεκμηριώνουν τα προγραμματισμένα recovery events.

Αυτή η πολιτική δεν είναι ίδια με την αρχική πολιτική §21. Στην προηγούμενη convolution `next_stages.py` είχε δοθεί άλλη εξαίρεση: LMUL 1 timeout → reprogram και χωρίς retry, ενώ στα υπόλοιπα LMUL υπήρχε μία retry. Δεν μεταφέρουμε αυτόματα τον κανόνα μιας σάρωσης σε άλλη.

Για ομαλή παύση: `touch fc/minivggnet/fpga_single_sweep/board_runs/STOP`. Ο worker τελειώνει το ενεργό task και σταματά μεταξύ tasks. Πριν από εξουσιοδοτημένο resume αφαιρούμε το συγκεκριμένο STOP και εκτελούμε ξανά τον worker. Τα ολοκληρωμένα `FINAL.json` παραλείπονται με έλεγχο ταυτότητας· unresolved INCOMPLETE ή σφάλμα υποδομής απαιτεί διερεύνηση. Αν υπάρξει διακοπή στη μέση προσπάθειας, ελέγχουμε πρώτα τα attempt/status/raw logs και διατηρούμε τα ήδη παραγόμενα αρχεία πριν από resume· δεν βαφτίζουμε build, UART, transfer ή programming error ως timeout.

### Αποτελέσματα και διάγνωση

Η FC ουρά ολοκληρώθηκε: **191/191 επεξεργασμένα slots**, 151 PASS, 18 NUMERICAL_FAIL, 22 TIMEOUT. Ανά bitstream: L4_V512 47/6/19, L2_V1024 54/3/2, L4_V2048 34/5/0, L2_V4096 16/4/1, με σειρά PASS/FAIL/TIMEOUT. Δύο reprogram logs καταγράφηκαν μετά από πέντε timeouts. Αυτή είναι ιστορική απογραφή· τα `FINAL.json` και logs είναι η πηγή για επανέλεγχο.

Τα αποτελέσματα βρίσκονται στο `fc/minivggnet/fpga_single_sweep/board_runs/`: `status.json`, `RESULTS.json`, `measurements.csv`, και `fcNNNN/FINAL.json`, `attemptN/result.txt` και επιμέρους logs. Τα FC IDs είναι θέσεις στο ενιαίο plan, όχι τα τοπικά IDs του κάθε layer. PASS απαιτεί πλήρες validation· FAIL κρατά τα raw αποτελέσματα· timeout χωρίς RESULT δεν δίνει έγκυρο total.

Στην ξεχωριστή convolution διάγνωση `conv/flat_correction/diagnostics/fail_id2402/`, μία επανάληψη αναπαρήγαγε 56 διαφορετικά outputs από 18.432. Το `difference_summary.json` συγκρίνει το DDR dump με το reference: μέγιστη απόλυτη διαφορά 186 και μέγιστη σχετική περίπου 2,05%. Αυτό αφορά **μόνο** το συγκεκριμένο case και δεν αποδεικνύει αιτία ή ίδια απόκλιση στα υπόλοιπα FAIL.

Για SD space, οι νεότεροι runners επαναχρησιμοποιούν κοινό staging directory. Η SD είχε γεμίσει από παλαιότερα αντίγραφα· τα αποτελέσματα και οι πηγές δεν είναι προσωρινά staging files. Οι μετρημένες εκδόσεις binaries που μεταφέρθηκαν και επαληθεύτηκαν πριν από τοπικό καθαρισμό αναφέρονται στο `conv/flat_correction/measured_cleanup_20261114/result.json` και στο αντίστοιχο manifest. Αποφεύγουμε διαγραφή ενεργού image, μοναδικών πηγών, references ή αποτελεσμάτων.
