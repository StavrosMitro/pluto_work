# Cache-order probe — conv1_1 FLAT dWeights

**Ένα binary για L4_V2048, batch32, FP32, τέσσερις διαδοχικές κλήσεις του ίδιου kernel. Δεν έγινε FPGA εκτέλεση.**

- [Έτοιμο raw FPGA binary](build/fpga/study.bin)
- [ELF](build/fpga/study.elf) · [Συμπιεσμένο binary](build/fpga/study.bin.gz)
- [Manifest: bitstream, SHA256/MD5 και διευθύνσεις](build/fpga/manifest.json)
- [Driver](driver.c) · [Kernel](kernel.c) · [Dispatch τεσσάρων ίδιων κλήσεων](build/fpga/table.c)
- [Dispatch assembly](build/fpga/run_case.disasm.txt)
- [Επιλογή/provenance](selection.json) · [Όρια μέτρησης](contract.json)
- [Offline έλεγχοι](READY.json): [host](build/host/result.log), [Spike](build/spike/result.log)
- [Κοινός analyzer](../analyze.py)

## Συνθήκες

Kernel `v2048_m1_uk4_uc1_ur1_us3_uvt2_upn2_sp`, ID528 της κανονικής suite. LMUL1, tiles`[32, 3, 3, 3, 8]`, unrolls`{'k': 4, 'c': 1, 'r': 1, 's': 3, 'v': 2}`. Είναι δείγμα από το υπάρχον pool, χωρίς νέα επιλογή tile sizes ή αλλαγή αριθμητικής/unroll. Δεν δηλώνεται ότι είναι ο ταχύτερος kernel.

Μία kernel definition στο linked executable, ίδια διεύθυνση κώδικα και ίδιοι buffers σε όλες τις θέσεις. Κάθε θέση ξαναχρησιμοποιεί το dataset0. Ο driver αντιγράφηκε byte προς byte από την έτοιμη κανονική suite. Δεν προστέθηκε flush/reset/warm-up ή διαφορετικό timing. Η κανονική σάρωση παραμένει ανεπηρέαστη.

Εκτός μέτρησης: Αρχικοποιούνται ξανά τα dense activations και dO· poison στα I, D και στο packed W. Το G κρατά το dense dO για το packing. Validation και logging παραμένουν εκτός total.

**Μέσα στο total:** Padding των activations, packing του dense dO στο FLAT stream με μηδενικές guard στήλες και υπολογισμός dW. Δεν απαιτείται compaction της εξόδου.

Κάθε κλήση ελέγχει όλα τα outputs: 864 στοιχεία dW σε KCRS: K32×C3×3×3.

## Ανάλυση μετά την εκτέλεση από τον χειριστή

Κρατάμε ολόκληρο το log από αυτό το binary, με τις τέσσερις θέσεις `kernel=0..3`, τέσσερα `bad=0` και τελικό `CHECK PASS`.

```bash
python3 conv/cache_order_probe_20261113/analyze.py /path/to/dweights_board_result.log
```

Το ίδιο script δέχεται πολλά logs του ίδιου pass για σύγκριση θέσεων σε επαναλήψεις. Δεν συνενώνουμε χρόνους από διαφορετικά passes. Απαιτείται ταυτοποίηση του loaded binary με το manifest.

Ο χρόνος κάθε θέσης είναι total του layer. Διαφορές θέσης μπορεί να περιλαμβάνουν data/instruction cache και άλλη hardware κατάσταση. Μία εκτέλεση δεν αρκεί για γενίκευση ή απόδοση αιτίας αποκλειστικά στην LLC.

## Build και offline έλεγχοι

Host4/4 και Spike V2048 4/4 PASS, με έλεγχο και των864 outputs σε κάθε κλήση. Έγινε FPGA compilation/linking, όχι FPGA εκτέλεση. Το Spike executable/ABI/runtime διαφέρει από το FPGA και οι χρόνοι του δεν είναι μέτρηση του Ara.

Τα artifacts δημιουργήθηκαν στον coroni. Rebuild από το server project:

```bash
/home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/venv/bin/python \
  conv/cache_order_probe_20261113/build.py \
  --probe-dir conv/cache_order_probe_20261113/dweights \
  --ara-root /home/smitropoulos/ara_alnet \
  --spike-runtime /home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/runtime
```

Ο κοινός builder υποστηρίζει πλέον `--probe-dir`. Το αρχικό forward binary και τα board logs του δεν αντικαταστάθηκαν.
