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

## dInput timing scope

The current dInput harness prepares rotated and packed weights before the
timed interval. The interval covers vectorized dO padding, the kernel and
FLAT compaction. Compare `cycles` with batch_tiling using rows where
`timing_scope=prepacked`. Use `total_with_packing_cycles` when both sides
charge weight preparation. Old dInput rows keep their cycles and are marked
`legacy_combined` or `legacy_padding`.

Rebuild from the current source bundle. Use a fresh run directory to preserve
the earlier evidence and avoid skipping variants with historical status files.
