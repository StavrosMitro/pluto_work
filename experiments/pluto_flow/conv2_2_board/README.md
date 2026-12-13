# conv2_2 (pluto_flow): build και μετρήσεις στο board από τον coroni

Kernels: `conv/pluto_flow/minivggnet/conv2_2/` (11 κελιά, 1.764 παραλλαγές, ~5.000 εκτελέσεις). Τρέχουν στον
coroni, όπου είναι συνδεδεμένο το ZCU102 ([docs/FPGA_ON_CORONI.md](../../../docs/FPGA_ON_CORONI.md)).
Φάκελος εκεί: `~/pluto_work_runs/pluto_flow_conv2_2_20261203/{src,scripts,out,runs}`.

| Αρχείο | Τι κάνει |
|---|---|
| `build.py` | expected ανά κελί στον Spike, ένα FPGA binary ανά παραλλαγή, δείγμα 3% στον Spike. 15 παράλληλες δουλειές |
| `worker_coroni.py` | οι εκτελέσεις στο board (dry run χωρίς `--execute`), από τον worker του fc για το laptop |
| `collect.py` | φέρνει τα αποτελέσματα από τον coroni σε CSV: `results/pluto_flow/conv2_2/fpga_measurements.csv` και τα `measurements.csv` των κελιών |
| `memread` | βοηθός του board για ανάγνωση της DDR (αντίγραφο του `experiments/fpga/memread`) |

## Κανόνες
- **Bitstreams:** ακριβώς τα αρχεία των μετρήσεων από το laptop, με όνομα και sha256 στο `BITSTREAMS` του worker:
  L4_V512, L4_V2048, L2_V4096 `…_allfixes_20261015`, L2_V1024 `…_allfixes_20261014`. Το archive του coroni έχει και
  `probes-llc_20261118` και `noprobes_20261202` εκδόσεις, που **δεν** χρησιμοποιούνται. Κάθε παραλλαγή μόνο στα VLEN του `maximal_vlens`.
  Οι γεννήτριες έχουν ήδη εφαρμόσει τον κανόνα LMUL: μεγαλύτερο LMUL μόνο αν το μισό γεμίζει τον vector άξονα.
- **Ένας kernel ανά binary.** Reset και φόρτωση πριν από κάθε εκτέλεση, με md5 του binary στη μνήμη του board και στη DDR.
- **Reprogram** μόνο όταν αλλάζει bitstream ή μετά από 5 συνεχόμενα timeouts. Δεν ξανατρέχει ένα timeout.
- **Timeout:** 30 s στην αρχή (`--timeout 30`). Ανά κελί και bitstream, μετά από 5 ολοκληρωμένες εκτελέσεις, γίνεται
  max(4, ⌈2,5 × η πιο αργή⌉) αν αυτό είναι κάτω από 30 s. Τα 8 s που ορίστηκαν αρχικά έκοβαν kernels που τελειώνουν σε 8–14 s
  (βαθμονόμηση 2026-12-03 στο L2_V1024, `dInput/FLAT`: 6/6 PASS, 286–558 M κύκλοι, ~45 M κύκλοι/s, ~1,7 s το harness).
- **Status:** PASS, NUMERICAL_FAIL (κρατάμε τους κύκλους), TIMEOUT, TRAP, INCOMPLETE (έξοδος χωρίς `CHECK`).
  Η έξοδος του `condump` κόβεται στα 16 KB, γιατί ένα χαλασμένο μέγεθος έστελνε 16 MiB στη σειριακή.
- **Χρόνος:** ίδιο scope με το harness των κελιών (padding + kernel + compaction όπου υπάρχει), 1 dataset (dataset0).

## Τι βρέθηκε στον πιλότο (2026-12-03, L4_V512, μόνο `simple`)
- 8 TIMEOUT στα 8 s, 1 PASS (dWeights_pluto_order/NHWC, 316 M κύκλοι), 2 TRAP. Ο χρήστης αποφάσισε να μη μετρηθεί το L4_V512.
  Το sweep τρέχει στα L2_V1024, L4_V2048, L2_V4096 (3.281 εκτελέσεις, ~20 s η καθεμία).
- **TRAP (διορθώθηκε):** το `simple.c` των `dWeights_reduction_NCHW` και `dWeights_reduction_flat` είχε στο inline asm
  `vfredusum.vs v13, v0, v12` σε m4. Το spec το επιτρέπει, το Ara όχι (`mcause=2`). Στις 2026-12-03 το `vd` έγινε `v16`, τα δύο
  binaries χτίστηκαν ξανά στη θέση τους (`out/images/<cell>/simple/`) και ξανατρέχουν. `scripts/scan_vred.py`: 0 από 1.764 πλέον.
- Το `VLEN=0` που τυπώνει το harness στο board είναι μόνο εκτύπωση (το `csrr vlenb` δίνει 0 στο Ara). Τα kernels δεν το χρησιμοποιούν.

## Τι άλλαξε στο harness
Ένα flag, `HOST_EXPECTED`, στο `conv2_2/harness/check.h` και στα `fwd/NHWC`, `fwd_fused_conv_relu/NHWC` `harness/check.c`.
Το expected του dataset0 βγαίνει **μία φορά ανά κελί στον Spike** (ίδιο ISA, το `scalar.c` με τα flags του README του κελιού,
`DUMP_EXPECTED`) και μπαίνει στο binary ως blob. Το board δεν τρέχει το scalar reference: παλιότερα έπαιρνε δεκάδες δευτερόλεπτα ανά
dataset. Οι kernels και ο χρονομετρημένος κώδικας δεν αλλάζουν.

## Flags
Όπως στις προηγούμενες μετρήσεις (`measurement_suite/prepare.py`): `-O3 -fno-fast-math -ffp-contract=off`,
`rv64imafc_zve64f`/`lp64` για FPGA, `rv64gcv`/`lp64d` για Spike, `-fno-vectorize -fno-slp-vectorize`, και επιπλέον `-fcommon`
(ο kernel και το reference μοιράζονται τους πίνακες) και `-fno-unroll-loops` (τα unrolls είναι γραμμένα στον κώδικα).
Το reference: `-ffp-contract=fast` και τα `-D…=reference*` του README κάθε κελιού. Runtime: το ίδιο με το `tools/fpga/runtime`.

## 2026-12-03: λάθος bitstream και board σε κακή κατάσταση
- Ο worker έπαιρνε το τελευταίο `.bit` του archive, δηλαδή το `probes-llc_20261118`, στα L2_V1024 και L4_V2048.
  Τα runs εκείνα (TIMEOUT, σκουπίδια στο mailbox, «BOARD_FAULT») είναι άκυρα: `runs/invalid_probes_llc_bitstream_20261203/`.
  Ο πιλότος στο L4_V512 είχε το σωστό bitstream και μένει.
- Μετά από αυτά, ο Cortex-A53 #0 του PS βρέθηκε σταματημένος (`External Debug Request`) και το known-good test της
  1/12 (`~/fpga_test/README.md` §7) κολλούσε. Λύθηκε με `umount /mnt/sd; reboot -f` στο board: το test ξαναβγήκε PASS
  (23.704.790 κύκλοι). Ο έλεγχος «BOARD_FAULT» αφαιρέθηκε, γιατί έδινε λάθος ετικέτες.
- Έλεγχος του worker: το `fc0045` (fc single sweep, PASS στο laptop, 23.991.487) στο L2_V1024 έδωσε PASS, 23.998.195.
- Τα 13 runs του L2_V1024 με timeout 8 s (12 TIMEOUT, 1 PASS) μεταφέρθηκαν στο `runs/timeout8s_20261203/` και ξανατρέχουν με 30 s.
- **Κελιά με reductions** (`dWeights_reduction_NCHW`, `dWeights_reduction_flat`): ο έλεγχος με όριο σφάλματος (Σ|I·dO| ανά στοιχείο)
  έπαιρνε ~100 s στον CVA6, έξω από τον χρονομετρημένο κώδικα, οπότε όλα έβγαιναν TIMEOUT στα 30 s. Απόφαση χρήστη: στο board
  συγκρίνεται μόνο το `simple.c` (6/6 PASS). Οι υπόλοιπες παραλλαγές χτίζονται με `NO_CHECK` (μόνο κύκλοι, status `NO_CHECK`)
  και ελέγχονται στον Spike (όλες: NCHW 384/384, flat 718/718 σωστά). Τα objects του kernel έμειναν ίδια (533/533 `k.o`).
  Τρέχουν μετά το sweep των άλλων κελιών (`scripts/chain_reduction.sh`), timeout 120 s με τον κανόνα 2,5×.
- `dWeights_pluto_order/NCHW`: kernels 37–50 s. Στον Spike όλα (111), στο board τα 10 με τις λιγότερες εντολές ανά bitstream,
  timeout 300 s (30/30 PASS, 1,76–2,43 G κύκλοι). Τα υπόλοιπα `NOT_RUN`.
- Από εδώ και πέρα ο Spike τρέχει μόνο δείγμα (απόφαση χρήστη). Η στήλη `spike` του CSV δείχνει όπου υπάρχει αποτέλεσμα.

## 2026-12-03 βράδυ: νέο build, νέο sweep
- 15:13 UTC το sweep σταμάτησε στα 873/3.281: μετά από `reboot -f` το U-Boot έμεινε στο `ZynqMP>` (κάτι σταμάτησε το
  autoboot) και το `xsdb rst -system` του `chain_reduction.sh` άφησε τον A53 #0 σε «Reset Catch» στο 0xffff0000 (δεν
  φορτώνει από την SD). Λύθηκε με soft reset του PS (`mwr -force 0xFF5E0218 0x10`, ό,τι κάνει το `reboot -f`) και `con`.
  Ο worker κάνει πλέον αυτό: soft reset αντί για `rst -system`, και όσο περιμένει το Linux `boot` στο prompt του U-Boot και `con` σε σταματημένο πυρήνα.
- Στο μεταξύ ο κώδικας άλλαξε (vectorized padding στο `harness/padding.h`, prepacked βάρη στα dInput, νέα `check.c`).
  Απόφαση χρήστη: build από την αρχή και νέο sweep σε **νέο φάκελο** `~/pluto_work_runs/pluto_flow_conv2_2_prepacked_20261203/`
  (`scripts/chain_prepacked.sh`). Ο παλιός φάκελος μένει ως έχει. Τοπικά τα παλιά αποτελέσματα είναι στο
  `results/pluto_flow/conv2_2/legacy_scalar_padding_20261203/`. Το `collect.py` διαβάζει μόνο τον νέο φάκελο.
- 19:24 UTC, νέο sweep στα 282/2.068 (όλα PASS): run κόλλησε, το reboot πέτυχε, αλλά ο A53 #0 σταμάτησε ξανά
  («External Debug Request») αμέσως μετά και η αλυσίδα σταμάτησε στις 19:32. Το απλό `con` απαντά «Already running»·
  `stop` και μετά `con` τον ξεκινά. Ο worker το κάνει πλέον μέσα στο `step()`: αν δεν πάρει απάντηση, κάνει `stop`+`con` σε
  σταματημένο A53 και ξαναπεριμένει πριν κάνει reboot (καταγραφή στο `runs/halts/halts.log`).
- 20:12 UTC ξανά κόλλημα (A53 #0 σταμάτησε στο memread αμέσως μετά τη μεταφορά JTAG) και soft reset με το shell νεκρό, χωρίς
  umount. Το FAT της SD χάλασε («deleting FAT entry beyond EOF») και ο kernel το έκανε read-only. Το `k4_app_prep_aligned.sh`
  γράφει το log του στο `/mnt/sd/k4_load_out.txt`, οπότε όλα έβγαιναν «LOAD FAILED». Από τότε ο worker προσαρτά την SD
  **read-only** και τρέχει αντίγραφο του prep script στο `/tmp/pf/` με το log στο `/tmp/pf/k4_load_out.txt` (ίδιες εντολές
  φόρτωσης). Έτσι ένα reset δεν μπορεί να χαλάσει την SD ξανά. Ο έλεγχος σταματημένου πυρήνα αφορά μόνο τον A53 #0 (Linux με nproc 1).
- Το `dInput/NHWC simple` βγήκε TIMEOUT (30 s) όπως και στο παλιό sweep. Και τα δύο κολλήματα (19:24, 20:12) έγιναν στα runs του.

## dInput timing scope

The current dInput harness prepares rotated and packed weights before the
timed interval. The interval covers vectorized dO padding, the kernel and
FLAT compaction. Compare `cycles` with batch_tiling using rows where
`timing_scope=prepacked`. Use `total_with_packing_cycles` when both sides
charge weight preparation. Old dInput rows keep their cycles and are marked
`legacy_combined` or `legacy_padding`.

**Διόρθωση ερμηνείας (2026-12-10).** Σε όλα τα board runs dInput του `pluto_flow` με `timing_scope=prepacked` το `packing_cycles` είναι 0: conv2_2 1.276, conv2_1 1.195 και conv1_2 1.301 γραμμές, όλες PASS. Το harness καλούσε τα `prepare_dinput_weights`/`pad_dO_data` μέσω weak αναφορών που διαβάζονται από το `.got`. Στο FPGA το `.got` βρίσκεται μετά το `.bss` και μηδενίζεται από τη `main()`, οπότε ο έλεγχος για 0 έπεφτε στο fallback. Το packing των βαρών έτρεξε επομένως **μέσα στο `padding`** και άρα μέσα στο `cycles`/total, όχι πριν από το χρονομετρημένο διάστημα. Η ετικέτα `prepacked` σε αυτές τις γραμμές δεν σημαίνει ότι το packing έμεινε εκτός χρόνου. Οι πρωτογενείς μετρήσεις μένουν όπως είναι. Ο collector του `pluto_coalesced_flow` βάζει `timing_note` σε τέτοιες γραμμές. Το harness του `pluto_coalesced_flow` χρησιμοποιεί weak ορισμούς και άμεσες κλήσεις, και στον Spike μετρά ξανά χωριστό packing.

Rebuild from the current source bundle. Use a fresh run directory to preserve
the earlier evidence and avoid skipping variants with historical status files.

## 2026-12-04: conv2_1 με τον ίδιο τρόπο (ρίζα `~/pluto_work_runs/pluto_flow_conv2_1_20261204`)

Έλεγχος ότι η μέτρηση του conv2_1 είναι δίκαιη ως προς το conv2_2:
- Οι εντολές του Pluto είναι ίδιες σε όλα τα 11 cells, αν αφαιρεθεί το όνομα του layer.
- Τα `harness/check.c` διαφέρουν μόνο στα κανάλια (C=32 αντί για 64), οπότε ο χρονομετρημένος κώδικας είναι ίδιος (padding, kernel,
  compaction, packing των βαρών του dInput έξω από το διάστημα).
- Οι κανόνες των generators είναι ίδιοι. Και στα δύο layers οι generators ξαναβγάζουν ακριβώς τα υπάρχοντα αρχεία.
  - Το dInput/NHWC έχει 146 αντί για 226 variants, γιατί ο διανυσματικός άξονας c έχει μήκος 32 και ο ίδιος κανόνας κόβει LMUL.
- Το fused cell έχει 107 RVV variants στο conv2_1 και κανένα στο conv2_2. Απόφαση χρήστη: το fused cell του conv2_1 δεν τρέχει.
- Στο harness του conv2_1 μπήκαν τα ίδια `#ifdef` της πλακέτας με το conv2_2: `HOST_EXPECTED`, `DUMP_EXPECTED`, `NO_CHECK`.
  Μπήκαν στο `harness/check.h`, στο `fwd/NHWC` και στο `fwd_fused_conv_relu/NHWC`. Χωρίς τα defines ο κώδικας είναι ίδιος.
- Τα `build.py` και `collect.py` παίρνουν `--layer conv2_1`. Το default (conv2_2) δίνει τα ίδια αρχεία.
- Spike: δείγμα 3% (ίδιο seed και κανόνας), 51/51 PASS.

Η αλυσίδα `scripts/chain_conv2_1.sh`:
1. Χτίζει τα binaries των 10 cells.
2. Βγάζει το top-10 του dWeights_pluto_order/NCHW στο Spike.
3. Περιμένει να τελειώσει το `chain_prepacked.sh` του conv2_2 με `chain done`.
4. Τρέχει τα ίδια 4 βήματα με τα ίδια timeouts και bitstreams (L2_V1024, L4_V2048, L2_V4096). Το fused cell εξαιρείται.

Χώρος: ο `/home` του coroni ήταν 99% γεμάτος (31 GB ελεύθερα). Με εντολή του χρήστη σβήστηκαν τα build products (elf, bin, bin.gz,
o, s, S, asm, dump, package.tar.gz) των παλιών ριζών `minivgg_vsetvli_20261112`, `pluto_flow_conv2_2_20261203`,
`gather_dweights_20261115`, `flat_correction_20261112` και `minivgg_register_blocks_v2_20261111`. Η λίστα των αρχείων μένει στο
`deleted_build_products_20261204.txt` κάθε ρίζας. Τα runtimes (`runtime/`, `fpga_runtime/`, `resource-dir/`) έμειναν, όπως και τα
`archive*`. Μετά: 190 GB ελεύθερα.

### 2026-12-04 21:55 UTC: timeout των reductions 120 → 75 s (απόφαση χρήστη)

Στο βήμα 4 (reductions, `NO_CHECK`) **κάθε grouped παραλλαγή με us≥2 κολλάει στην πλακέτα**. Στο L2_V1024 ήταν 74/74 TIMEOUT. Οι
grouped με us=1 (62/62) και όλες οι plain (59/59) τελειώνουν. Στο Spike οι grouped με us≥2 είναι σωστές και έχουν σχεδόν τις
ίδιες εντολές με τις plain δίδυμές τους (π.χ. 102,1 M έναντι 101,6 M), άρα δεν είναι αργές αλλά κολλάνε. Αφορά 393 από τα 1096
tasks ανά layer. Το πιο αργό run που τελείωσε πήρε 54 s.
- Το βήμα 4 σταμάτησε καθαρά με `runs/STOP` στις 198/1096 και συνεχίζει με `scripts/chain_prepacked_resume.sh` (`--timeout 75`,
  log `sweep_reduction_75s.log`). Τα runs που είχαν γίνει κρατούν το timeout των 120 s. Ο handover έγινε με
  `scripts/handover_20261204.sh`.
- Το conv2_1 (`chain_conv2_1.sh`) περιμένει και τα δύο scripts `chain_prepacked*` και τρέχει τα reductions με 75 s.

### 2026-12-04 22:08 UTC: στα reductions μόνο `*_grouped_sp` (απόφαση χρήστη)

Μετά από 204/1096 runs του βήματος 4 (όλα στο L2_V1024) σταμάτησε καθαρά με `runs/STOP`. Τα reductions συνεχίζουν μόνο με τις
`*_grouped_sp` παραλλαγές: `red_grouped_sp/tasks.json` (358 tasks στα 3 bitstreams, 70 ήδη μετρημένα), timeout 75 s,
`scripts/chain_prepacked_grouped_sp.sh` (log `sweep_reduction_grouped_sp.log`, handover `scripts/handover_grouped_sp.sh`).
- **Γιατί:** στη θεωρία το grouped μοιράζει κάθε load του `I` σε uk βάρη, οπότε με uk≥2 περνά από load-bound σε FMA-bound. Το `_sp`
  φορτώνει από πριν την επόμενη γραμμή. Στο L2_V1024 το καλύτερο grouped_sp έδωσε 1183 M (NCHW) και 537 M (FLAT) κύκλους kernel,
  έναντι 1887 M / 885 M του καλύτερου plain και 3948 M / 1119 M του simple. Κατά διάμεσο ήταν 0,92× το grouped με το ίδιο
  block (22 ζεύγη).
- Οι grouped_sp με us≥2 (181/358) μένουν στη λίστα και θα βγουν TIMEOUT (κόλλημα με `vfslide1down` υπό `tu`, βλ. παραπάνω).
- Οι plain και grouped μένουν `NOT_RUN` εκτός από όσες μετρήθηκαν στο L2_V1024 πριν από την αλλαγή.
- Το conv2_1 (`chain_conv2_1.sh`) κάνει το ίδιο: πρώτα το `simple` με έλεγχο (300 s) και μετά μόνο το `red_grouped_sp` (75 s).

### 2026-12-04 22:23 UTC: timeout 35 s στα grouped_sp reductions (απόφαση χρήστη)

Το βήμα των `grouped_sp` συνεχίζει με `--timeout 35` (`scripts/chain_prepacked_grouped_sp35.sh`, handover
`scripts/handover_grouped_sp35.sh`, log `sweep_reduction_grouped_sp35.log`). Ένα κόλλημα κοστίζει πλέον ~45 s αντί για ~74 s.
- Στο L2_V1024 δύο NCHW grouped_sp με us=1 (που δεν κολλάνε) πήραν 39 s, οπότε στο L2_V4096 κάποια κανονικά runs μπορεί να
  ξεπεράσουν τα 35 s.
- Μετά το βήμα, το `scripts/move_short_timeouts.py` μετακινεί κάθε TIMEOUT task με us=1 και timeout < 75 s στο
  `runs/timeout35s_20261204/`. Μένει ως αποδεικτικό και το `collect.py` δεν το παίρνει. Τα tasks αυτά ξανατρέχουν μία φορά με 75 s
  (`sweep_reduction_grouped_sp_rerun75.log`). Τα TIMEOUT με us≥2 μένουν.
- Το conv2_1 (`chain_conv2_1.sh`) κάνει το ίδιο.

### 2026-12-05: τέλος και των δύο layers

- conv2_2: `chain done` στις 01:34 UTC, 2599 runs. Στο βήμα με 35 s, 3 grouped_sp με us=1 βγήκαν TIMEOUT (2 στο L4_V2048 και
  1 στο L2_V4096, NCHW). Μετακινήθηκαν και ξανάτρεξαν με 75 s: 3/3 NO_CHECK.
- conv2_1: board steps από 01:35 έως 15:23 UTC (`chain done`), 2387 runs.
  - main: 1990 PASS, 3 TIMEOUT (`dInput/NHWC simple`, ένα σε κάθε bitstream, όπως στο conv2_2)
  - top-10 dW NCHW: 30/30 PASS
  - reduction simple: 6/6 PASS
  - grouped_sp: 177 NO_CHECK και 181 TIMEOUT (ακριβώς τα us≥2). Κανένα us=1 δεν ξεπέρασε τα 35 s (το πιο αργό: 20 s), οπότε
    το rerun με 75 s δεν είχε τίποτα να τρέξει.
  - κανένα NUMERICAL_FAIL ή TRAP
  - το fused δεν έτρεξε (απόφαση χρήστη)
  - CSV: `collect.py --layer conv2_1` → `results/pluto_flow/conv2_1/fpga_measurements.csv` και τα measurements.csv των cells

## 2026-12-05: conv1_2 με τον ίδιο τρόπο (ρίζα `~/pluto_work_runs/pluto_flow_conv1_2_20261205`)

Το conv1_2 έχει C=32, K=32 και έξοδο 32×32, άρα τόσα MACs όσα το conv2_2. Έλεγχος ότι η μέτρηση είναι δίκαιη ως προς τα conv2_2
και conv2_1:
- Οι εντολές του Pluto είναι ίδιες σε όλα τα 11 cells, αν αφαιρεθεί το όνομα του layer. Τα tiles που διαλέγει το Pluto διαφέρουν,
  όπως και ο σκελετός των βρόχων (π.χ. tile στον `t` του FLAT, `h_tile` στο NCHW). Αυτό είναι επιλογή του Pluto και δεν αλλάζει.
- Τα harness, αν αφαιρεθούν οι αριθμοί, είναι ίδια με του conv2_1 πριν από το port. Εξαίρεση είναι ένα επιπλέον
  `#include <string.h>` στα `fwd/NHWC` και fused, που δεν αλλάζει κώδικα.
  - Μπήκαν τα ίδια `#ifdef` της πλακέτας (`HOST_EXPECTED`, `DUMP_EXPECTED`, `NO_CHECK`), με τις διαστάσεις του conv1_2.
  - Μετά το port, τα harness είναι ίδια με του conv2_1, αν αφαιρεθούν οι αριθμοί.
- Οι generators ξαναβγάζουν ακριβώς τα υπάρχοντα αρχεία. Οι διαφορές τους από το conv2_1 είναι διαστάσεις και σκελετός βρόχων.
  Υπήρχε μία διαφορά κανόνα:
  - στα planar kernels (sc/sp των fwd και dInput NCHW/FLAT) το tap `s_lo + 2` γινόταν load
  - στα conv2_2/conv2_1 βγαίνει με δεύτερο `vfslide1down`
  - Απόφαση χρήστη: δύο slides όπως στα conv2_x. Άλλαξε μία γραμμή στο `generate_scheduled_unrolls.py` του conv1_2 και
    ξαναβγήκαν 582 αρχεία (300 sc, 282 sp). Μετά την αλλαγή, π.χ. το `fwd/NCHW m1_un10_uk1_uh3_uv1_sp` έχει 96 slides και 96 loads,
    όπως στα conv2_x.
- Variants: ίδιοι κανόνες, άλλα μήκη αξόνων, άρα άλλοι αριθμοί.
  - ~2135 runs στο κύριο βήμα (conv2_2: 2065, conv2_1: 1993)
  - 358 grouped_sp, όπως και στα conv2_x
  - Το fused (67 RVV variants) δεν τρέχει, όπως στο conv2_1. Απόφαση χρήστη (19:58 UTC, "το fused δεν μας ενδιαφέρει"):
    μένει έξω από παντού, και από το δείγμα Spike. Το fused είναι το τελευταίο cell, οπότε η επιλογή του δείγματος για τα
    άλλα 10 cells δεν αλλάζει. Η πρώτη αλυσίδα (19:55) σταμάτησε και ξεκίνησε η διορθωμένη στις 19:57. Το build που
    έτρεχε δεν σταμάτησε, και η νέα αλυσίδα το περιμένει.
- Τα `build.py` και `collect.py` παίρνουν `--layer conv1_2`. Το `build.py` παίρνει τώρα και το μέγεθος της εικόνας (H). Τα μεγέθη
  των conv2_2/conv2_1 βγαίνουν ίδια.

Η αλυσίδα `scripts/chain_conv1_2.sh`:
1. binaries των 10 cells
2. δείγμα Spike 3% (ίδιο seed και κανόνας). Αν δεν περάσουν όλα, η αλυσίδα σταματά πριν από την πλακέτα.
3. top-10 του dW NCHW στο Spike και λίστα των grouped_sp
4. περιμένει να μην τρέχει άλλος worker
5. τα ίδια βήματα και timeouts με το conv2_1:
   - main 30 s
   - top-10 300 s
   - reductions simple 300 s
   - grouped_sp 35 s, με rerun 75 s για όσα us=1 βγουν TIMEOUT (`runs/timeout35s_20261205/`)

Ξεκίνησε στις 19:55 UTC.

## 2026-12-05: conv1_1 αμέσως μετά το conv1_2 (ρίζα `~/pluto_work_runs/pluto_flow_conv1_1_20261205`)

Το conv1_1 έχει C=3, K=32, έξοδο 32×32 και δεν έχει dInput cells (πρώτο layer). Ίδιος έλεγχος με το conv1_2:
- Οι εντολές του Pluto είναι ίδιες με τα conv2_2 και conv1_2 και στα 8 cells.
- Τα harness, αν αφαιρεθούν οι αριθμοί, είναι ίδια με του conv1_2 πριν από το port. Μπήκαν τα ίδια `#ifdef` της πλακέτας.
  Μετά, αν αφαιρεθούν οι αριθμοί, είναι ίδια με του conv1_2.
- Οι generators ξαναβγάζουν ακριβώς τα υπάρχοντα αρχεία. Οι διαφορές τους από το conv1_2 είναι διαστάσεις, σκελετός βρόχων και
  ο κώδικας του dInput που λείπει.
  - Είχε την ίδια διαφορά κανόνα με το conv1_2 (load στο tap `s_lo + 2` των planar kernels).
  - Διορθώθηκε με τον ίδιο τρόπο, όπως ζήτησε ο χρήστης ("με τον ίδιο τρόπο"): ξαναβγήκαν 291 αρχεία (150 sc, 141 sp).
- Το fused μένει έξω από παντού.
- `build.py` / `collect.py`: `--layer conv1_1` (C=3, K=32, H=32).
- Runs:
  - κύριο βήμα 1066
  - top-10 dW NCHW (19 variants, 57 tasks στο Spike)
  - reductions simple
  - 219 grouped_sp

Η αλυσίδα `scripts/chain_conv1_1.sh`:
1. περιμένει να φτάσει το conv1_2 στα βήματα της πλακέτας, ώστε να τρέχει ένα build τη φορά με 15 cores
2. binaries, δείγμα Spike 3% (όλα PASS, αλλιώς σταματά), top-10 και λίστα των grouped_sp
3. περιμένει το `chain done` του conv1_2
4. τα ίδια βήματα και timeouts στην πλακέτα

Ξεκίνησε στις 20:02 UTC.

### 2026-12-07: τέλος conv1_2 και conv1_1

Όλα τα tasks των λιστών έχουν run στα L2_V1024, L4_V2048 και L2_V4096. Δεν υπάρχει κανένα NUMERICAL_FAIL ή TRAP και το fused δεν έτρεξε.

- conv1_2: board steps από 2026-12-05 20:14 έως 2026-12-07 00:46 UTC (`chain done`), 2529 runs.
  - main: 2132 PASS και 3 TIMEOUT (`dInput/NHWC simple`, ένα σε κάθε bitstream, όπως στο conv2_1)
  - top-10 dW NCHW: 30/30 PASS
  - reduction simple: 6/6 PASS
  - grouped_sp: 177 NO_CHECK και 181 TIMEOUT (ακριβώς τα us≥2)
  - Στο βήμα με 35 s, 5 grouped_sp NCHW με us=1 βγήκαν TIMEOUT (`uk1_uc14_ur2` σε 3 bitstreams, `uk1_uc16_ur1` σε 2).
    Μετακινήθηκαν στο `runs/timeout35s_20261205/` και ξανάτρεξαν με 75 s: 5/5 NO_CHECK σε 36-37 s.
- conv1_1: board steps από 2026-12-07 00:47 έως 08:42 UTC (`chain done`), 1321 runs. Δεν έχει dInput cells.
  - main: 1066/1066 PASS
  - reduction simple: 6/6 PASS
  - grouped_sp: 92 NO_CHECK και 127 TIMEOUT (ακριβώς τα us≥2). Κανένα us=1 δεν ξεπέρασε τα 35 s.
  - top-10 dW NCHW: 29 PASS και 1 TIMEOUT
    - Το TIMEOUT είναι το `m1_uk5_uc3_ur2_uv1_db` στο L2_V4096, με το adaptive timeout των 20 s (2,5 × το πιο αργό από τα 5
      πρώτα runs του cell).
    - Το binary έφτασε σωστά (md5 ίδιο), αλλά το πρόγραμμα δεν έβγαλε τίποτα: ούτε το `VLEN=` που τυπώνει πρώτο, 0 bytes console,
      marker 0.
    - Το ίδιο kernel πέρασε σε 5-6 s στα άλλα δύο bitstreams και στο Spike έχει ίδιο πλήθος εντολών. Μοιάζει με αποτυχία της
      πλακέτας στην εκκίνηση, όχι με κόλλημα του kernel. Το επόμενο run πέρασε κανονικά.
    - Κατά τον κανόνα (χωρίς retry) μένει TIMEOUT.
- CSV: `collect.py --layer conv1_2` και `--layer conv1_1` → `results/pluto_flow/<layer>/fpga_measurements.csv` και τα
  measurements.csv των cells.

## 2026-12-07: batchnorm και max pooling (ρίζα `~/pluto_work_runs/pluto_flow_ops_20261207`)

Τα 22 cells του `operators/pluto_flow/minivggnet` (`bn1_bn2`, `bn3_bn4`, `bn5`, `pool1`, `pool2`) τρέχουν "δίκαια" ως προς τα conv
(χρήστης). Είναι 470 kernels: 38 batchnorm και 432 max pooling.

Έλεγχοι πριν από το build:
- Οι 22 καταγεγραμμένες εντολές του Pluto ξαναδίνουν το `tiled.c` byte-for-byte. Οι generators (`generate_unrolls.py`,
  `generate_batchnorm_unrolls.py`) ξαναδίνουν όλα τα αρχεία byte-for-byte.
- Τα flags του Pluto είναι ίδια με των conv, εκτός από το fusion: εδώ `--maxfuse`, στα conv `--nofuse`.
  - Με `--nofuse` αλλάζει το schedule και στα 22 cells (π.χ. το pool fwd γίνεται ένα πέρασμα ανά σύγκριση), ενώ τα RVV
    kernels είναι γραμμένα πάνω στο fused schedule.
  - Ο χρήστης κράτησε το `--maxfuse`.

Port των board `#ifdef` στο harness, όπως στα conv. Χωρίς τα macros ο κώδικας μένει ίδιος.
- `check.h` (pooling) και `batchnorm_check.h`: το `HOST_EXPECTED` αντιγράφει το reference του dataset 0 από blob, στο σημείο
  όπου αλλιώς τρέχει το `reference()`. Το `DUMP_EXPECTED` το τυπώνει σε hex και σταματά.
- Το batchnorm τυπώνει πλέον και `VLEN=` πριν από οτιδήποτε άλλο, όπως τα conv και το pooling.
- Έλεγχος στο host (x86 με `tiled.c`, 4 cells): η κανονική διαδρομή, το dump και το `HOST_EXPECTED` δίνουν CHECK PASS.
  Ένα αλλοιωμένο blob δίνει CHECK FAIL.
  - Στο batchnorm πιάνεται αλλαγή στον εκθέτη. Μια αλλαγή στο χαμηλό byte του mantissa είναι μέσα στο tolerance.

Build: `build_ops.py`, που παίρνει από το `build.py` τα flags, το runtime, το link, το blob και τον Spike.
- ένα binary ανά kernel, `-DHOST_EXPECTED -DDATASETS=1`
- το reference γίνεται μία φορά ανά cell στο Spike (VLEN 512)
- δείγμα Spike 3% με τον ίδιο seed, και πρέπει να περάσει όλο
- Διαφορές από τα conv:
  - Το reference είναι μέσα στο harness, οπότε δεν γίνεται link το `scalar.c`.
  - Ο χρόνος είναι μόνο η κλήση του kernel (`kernel=`): εδώ δεν υπάρχει padding ή compaction.
  - Με ένα dataset, το pooling ελέγχεται στην πλακέτα μόνο με το dataset 0 (μικροί ακέραιοι με πολλές ισοβαθμίες). Τα NaN,
    inf και τα signed zeros ελέγχθηκαν στο Spike με τα 3 datasets.
- Το `study.bin` φτάνει τα 33,5 MB στο bn1_bn2: το `.l2` μετά το `.bss` γεμίζει με μηδενικά, όπως και στα conv. Το πακέτο
  είναι 7,9 MB gz, κάτω από το όριο των 12 MB.
- Smoke test σε 4 cells (62 binaries): Spike 4/4 PASS.

Η αλυσίδα `scripts/chain_ops.sh` ξεκίνησε στις 13:55 UTC.
1. binaries και δείγμα Spike (όλα PASS, αλλιώς σταματά)
2. περιμένει ελεύθερη πλακέτα
3. `sweep_batchnorm.log` και μετά `sweep_maxpool.log`, και τα δύο με `--timeout 30` και ίδια bitstreams και worker
- Συλλογή: `collect.py --layer operators` → `results/pluto_flow/operators/fpga_measurements.csv` και τα `measurements.csv`
  των cells (cycles = κύκλοι του kernel, layer = bn1_bn2, pool1, ...).

## 2026-12-07: L2_V2048 και L4_V4096 (ρίζα `~/pluto_work_runs/pluto_flow_newbits_20261207`)

Ο χρήστης ζήτησε και τα άλλα δύο bitstreams, όχι εξαντλητικά: σε κάθε κελί (layer/πέρασμα/layout) τα 40 καλύτερα από κάθε
ένα από τα L2_V1024, L4_V2048, L2_V4096. Τρέχει η ένωσή τους, κάθε kernel μία φορά ανά νέο bitstream.
Λίστα και αριθμοί: [NEWBITS.md](NEWBITS.md), παράγεται από το `newbits_select.py`.

- Bitstreams: builds LLC 2 MiB, FP32, χωρίς probes, της 2026-12-02 (επιλογή χρήστη). Τα sha τους είναι στο `worker_coroni.py`.
  Τα άλλα τρία είναι builds του Οκτωβρίου με την ίδια ρύθμιση. Δεν έχει ελεγχθεί αν τα δύο builds δίνουν ίδιους κύκλους.
- Τα conv binaries ξαναχτίστηκαν από τη ρίζα κάθε layer με το δικό της `build.py` (`newbits_prepare.py`). Είναι
  1511/1511 ίδια σε md5 με αυτά που μετρήθηκαν. Τα `study.elf` και `*.o` σβήστηκαν μετά τον έλεγχο.
- Τα operators χρησιμοποιούν τα binaries της σάρωσης ops. Μπαίνουν όσα πέρασαν σε τουλάχιστον ένα από τα τρία bitstreams,
  συν το `simple`, και η επιλογή γίνεται όταν τελειώσει η αλυσίδα ops.
- Βήματα πλακέτας ανά layer, όπως στην πρώτη σάρωση:
  - main 30 s
  - dWeights_pluto_order/NCHW 300 s
  - reductions: simple 300 s, grouped_sp 35 s και ένα us=1 TIMEOUT ξανά με 75 s
- Στο τέλος τρέχουν τα operators με 30 s.
- Τα conv είναι 2428 runs και τα operators περίπου 480. Εκτίμηση: περίπου 19–20 h στην πλακέτα. Ξεκινούν μετά το
  "chain done" της αλυσίδας ops (`chain_newbits.sh`).

## 2026-12-07: fully connected fc1 και fc2 (ρίζα `~/pluto_work_runs/pluto_flow_fc_20261207`)

Ο χρήστης ζήτησε τα fully connected layers με batch 32 σε όλα τα bitstreams που μετράμε: L2_V1024, L4_V2048, L2_V4096,
L2_V2048 και L4_V4096. Πηγή: `fc/pluto_flow/minivggnet`, 10 κελιά χωρίς το fused, όλα τα variants (380 kernels), αφού δεν
υπάρχει προηγούμενη μέτρηση στην πλακέτα για να γίνει επιλογή. Κάθε variant τρέχει στα bitstreams των `maximal_vlens` του.

- Έλεγχος κανόνων πριν τη σάρωση:
  - Εντολή του Pluto ίδια με τα conv fwd/dInput (`--nofuse --intratileopt`, cache 2 MiB, `--determine-tile-size`).
  - Generator με τους ίδιους κανόνες με τα output-stationary schedules των conv: VLEN 512–4096, LMUL 1–8, κανόνας
    χρήσιμου LMUL, maximal blocks μέσα στους 32 registers, πλήρη strips (`span // vlmax`), ξεχωριστή φάση για την ουρά.
    Τα `reuse`/`db` αντιστοιχούν στα `sc`/`db` (1 ή 2 operand groups).
  - Στο harness (`fc/pluto_flow/minivggnet/check.h`) μπήκαν τα `HOST_EXPECTED` και `DUMP_EXPECTED`, όπως στα conv και στα
    operators. Τίποτα άλλο δεν άλλαξε. Δοκιμάστηκαν τοπικά (κανονικό, HOST_EXPECTED, DUMP_EXPECTED == reference) σε 4 κελιά.
- `build_fc.py` = `build_ops.py` με τρεις διαφορές:
  - Το reference του dump χτίζεται με `-ffp-contract=fast`, όπως το `scalar.c` των conv.
  - Το blob έχει μέγεθος `sizeof RESULT`.
  - Τα tasks πάνε και στα L2_V2048 και L4_V4096.
- Αλυσίδα `chain_fc.sh`:
  1. binaries και δείγμα Spike 3% (όλα PASS, αλλιώς σταματά)
  2. περιμένει το "chain done" της αλυσίδας L2_V2048/L4_V4096
  3. `sweep_fc.log` με `--timeout 120`. Δεν ξέρουμε ακόμα χρόνους FC στην πλακέτα. Ο worker το μικραίνει ανά κελί και
     bitstream μετά από 5 runs.
- 966 runs: L2_V1024 298, L4_V2048 216, L2_V2048 216, L2_V4096 118, L4_V4096 118. Εκτίμηση: περίπου 6–8 h.

## 2026-12-08: runs που δεν ξεκίνησαν στα L2_V2048 / L4_V4096

- Στα builds noprobes_20261202 ο CVA6 σταμάτησε για ώρες να ξεκινά οποιοδήποτε binary. Δεν τυπώθηκε ούτε `VLEN=`, και
  τα runs γράφτηκαν TIMEOUT, TRAP ή INCOMPLETE με `started: False`. Το binary ήταν σωστό στη DDR (md5).
- Και στο conv2_2 και στο conv2_1 ξεκίνησε στο πρώτο run του dWeights_pluto_order/NCHW στο L4_V4096, που ήρθε αμέσως μετά
  το ίδιο κελί στο L2_V2048. Το ξαναπρογραμματισμα του PL δεν βοήθησε. Διορθωνόταν μόνο μετά από reboot του PS (δύο
  αυτόματες επαναφορές του worker, `hang_1` στις 23:36 και 04:12 UTC). Η αιτία δεν είναι γνωστή.
- Χάθηκαν 83 runs στο conv2_2 και 342 στο conv2_1 (μαζί με 97 grouped_sp που είχαν ήδη μετακινηθεί για το βήμα των 75 s).
  Όσα μέτρησαν κανονικά συμφωνούν με την πρώτη σάρωση (583/584 PASS και στο παλιό bitstream του ίδιου VLEN).
- Τι έγινε (χρήστης, 2026-12-08, «κάνε τα βήματα που προτείνεις»):
  1. Η αλυσίδα σταμάτησε στις 08:53 UTC.
  2. Τα runs που δεν ξεκίνησαν μετακινήθηκαν στο `<layer>/runs/not_started_20261208` (`archive_not_started.py`). Τα
     TIMEOUT όπου το kernel ξεκίνησε μένουν (κανόνας: όχι επανάληψη).
  3. Ο worker κάνει τώρα reboot του PS όταν ένα run δεν ξεκινά και το ξανατρέχει μία φορά. Η πρώτη προσπάθεια μένει στο
     `<run>/not_started_N/`.
  4. Έλεγχος πλακέτας με το conv2_2 fwd/NCHW `simple` στα δύο bitstreams (`conv2_2/check_20261208`).
  5. Η αλυσίδα `chain_resume_20261208.sh` τρέχει ό,τι λείπει με τα ίδια βήματα και timeouts, μετά τα FC, και τελευταίο,
     χωριστά, το dWeights_pluto_order/NCHW στο L4_V4096.

## 2026-12-09: τέλος της αλυσίδας και συλλογή

- Η `chain_resume_20261208.sh` τελείωσε στις 2026-12-09 05:59 UTC (περίπου 21 h). Κανένα run δεν έμεινε χωρίς να
  ξεκινήσει. Ο worker έκανε reboot του PS 10 φορές (9 στο L4_V4096, μαζί με 1 στα FC, και 1 στο L2_V2048) και κάθε
  επανάληψη έδωσε κανονικό αποτέλεσμα. Το dWeights_pluto_order/NCHW στο L4_V4096, που έτρεξε τελευταίο, πέρασε 40/40
  στα 4 layers, άρα δεν είναι αυτό που προκαλεί το πρόβλημα.
- Τα binaries των L2_V2048 / L4_V4096 είναι ίδια byte προς byte με αυτά των L4_V2048 / L2_V4096 (md5, 1.536/1.536). Γι' αυτό
  το δείγμα Spike αντιστοιχίζεται πλέον με βάση το VLEN.
- Το `collect.py` (χρήστης, 2026-12-09) παίρνει και τη ρίζα `pluto_flow_newbits_20261207/<layer>/runs/` για κάθε layer
  και για τα operators (στο `results/pluto_flow/<layer>/fpga/runs_newbits_20261207/`), καθώς και το `--layer fc`. Οι
  παλιές γραμμές έμειναν ίδιες (έλεγχος πριν και μετά).

| | L2_V2048 | L4_V4096 |
|---|---|---|
| conv2_2 | 308 PASS · 59 NO_CHECK · 1 TIMEOUT | 290 · 38 · 2 |
| conv2_1 | 298 · 59 · 1 | 279 · 38 · 2 |
| conv1_2 | 306 · 59 · 1 | 288 · 38 · 1 |
| conv1_1 | 162 · 31 · 1 | 150 · 16 · 0 |
| operators | 240 PASS | 220 PASS · 18 TIMEOUT (pool1/fwd/NCHW) |

- Τα TIMEOUT των conv είναι kernels που ξεκίνησαν: dInput NCHW/NHWC και ένα dWeights NCHW στο conv1_1.
- Το pool1/fwd/NCHW κολλάει και στα δύο L4 bitstreams και περνάει στα τρία L2.
- FC: 966/966 PASS (L2_V1024 298, L4_V2048 216, L2_V4096 118, L2_V2048 216, L4_V4096 118).
  - Στους πίνακες των FC: `cycles` = kernel, `packing_cycles` = prepare_weights, `total_cycles` = και τα δύο.
  - Μένουν `NOT_RUN` μόνο οι 67 παραλλαγές με maximal_vlens 512 και το fused fc_relu.
- Τα plots (`tools/plots/plot_layers.py`) δεν ξέρουν το L2_V2048 (λίστα `ARCHS`), γι' αυτό δεν ξανατρέχουν. Το `tools/`
  μένει ως έχει.
