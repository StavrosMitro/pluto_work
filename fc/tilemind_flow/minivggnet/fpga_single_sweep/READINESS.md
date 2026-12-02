# Αναφορά ετοιμότητας FPGA binaries — 2026-11-14

> Ιστορικό snapshot πριν από την εκτέλεση. Η σάρωση στη συνέχεια ολοκληρώθηκε· για την πραγματική πολιτική timeout και τα αποτελέσματα δες το [README](README.md) και το `board_runs/`. Τα παρακάτω statements «δεν έγινε FPGA execution» αναφέρονται στον χρόνο σύνταξης της αναφοράς.

**Ολοκληρώθηκε η προετοιμασία. Ο operator αναλαμβάνει μόνο την εκτέλεση μέσω worker.**

| Έλεγχος | Αποτέλεσμα |
|---|---:|
| Ταύτιση με FC1 + FC2 + update plans | 132 + 38 + 21 = **191**, χωρίς διπλότυπα ανά configuration |
| Διαφορετικά linked FPGA images | **142** |
| Single-kernel task slots με ELF/compressed binary | **191** |
| Final FPGA ELF: entry, buffers, alignment, memory map, timer/call order | **142/142 PASS** |
| Τελικοί measurement drivers με τα αντίστοιχα kernels στον Spike | **191/191 PASS** |
| Native references: ταύτιση με προηγούμενα validated δεδομένα | **5/5 cases PASS** |
| Startup fence.i/LLC flush και exit LLC flush, ίδιοι instruction blocks με συμφωνημένο baseline | **142/142 PASS** |
| Offline worker tests, χωρίς board πρόσβαση | **11/11 PASS** |
| FPGA execution / FPGA performance results | **Δεν έγινε / δεν υπάρχουν ακόμη** |

| Bitstream | Εκτελέσεις |
|---|---:|
| L4_V512 | 72 |
| L2_V1024 | 59 |
| L4_V2048 | 39 |
| L2_V4096 | 21 |
| **Σύνολο** | **191** |

Περιλαμβάνονται FC1/FC2 forward και plain dWeights, και FC1 standalone update cache-first/vector-aware. Το fused dWeights+update παραμένει scalar-only και **δεν περιλαμβάνεται**.

## Τι μετράται

Οι [FC driver](measurement_fc_driver.c) και [update driver](measurement_update_driver.c) εκτελούν dataset0 μία φορά. Το update εκτελεί μόνο step0, με τα δεδομένα αρχικοποιημένα πριν από τον timer. Στο interval βρίσκεται μόνο η κλήση της αντίστοιχης entry function. Το poison/initialization είναι πριν και το πλήρες validation/logging μετά.

Στα forward/dWeights το απαραίτητο bias/zero seed γίνεται από τον ίδιο τον RVV kernel, μέσα στον χρόνο. Δεν χρησιμοποιείται scalar baseline με δωρεάν output seeding. Στο update τα βάρη, το gradient και το μη μηδενικό velocity είναι οι αρχικές είσοδοι· οι fused πράξεις, το clipping και τα stores χρεώνονται κανονικά.

Στα **τελικά FPGA ABI ELF** αποκωδικοποιήθηκαν οι πραγματικές instructions του `main`: ακριβώς δύο cycle CSR reads με fence και ακριβώς μία κλήση της σωστής entry ανάμεσά τους. Ελέγχθηκε ότι δεν είναι συνδεδεμένος δεύτερος FC candidate. Οι διαστάσεις/μεγέθη και η 128-byte ευθυγράμμιση όλων των input/output buffers ελέγχθηκαν από τα τελικά symbols. Όλα είναι μέσα στο αρχικοποιούμενο DDR/BSS εύρος και πριν από το reserved transfer region. Το stack top και το exit sentinel συμφωνούν με το κοινό runtime.

Το runtime διατηρήθηκε χωρίς patches. Ο [read-only runtime auditor](audit_runtime.py) συνέκρινε στα τελικά raw images τους ακριβείς startup/exit flush instruction blocks του [συμφωνημένου contract](runtime_contract.json).

## References και validation

Για κάθε case παράχθηκαν native expected bytes από το reference branch του τελικού driver. Ελέγχθηκαν byte προς byte έναντι του dataset0 prefix των προηγούμενων full-output validated references. Στο update κρατήθηκαν μόνο weights/velocity του dataset0/step0, με explicit `fmaf` oracle, κοινό στις δύο policies.

Στον Spike χρησιμοποιήθηκαν οι **ίδιοι τελικοί measurement sources** και οι ίδιοι kernel sources/defines, με Spike ABI/runtime. Κάθε μία από τις 191 αντιστοιχίσεις παρήγαγε ακριβώς ένα `RESULT kernel=0 data=0`, με σωστό output count, `bad=0` και `CHECK PASS`.

Αυτό είναι offline functional verification των measurement drivers και static verification των FPGA executables. **Δεν παρουσιάζεται ως εκτέλεση του FPGA ABI binary στο πραγματικό FPGA.** Οι κύκλοι του Spike δεν χρησιμοποιούνται ως FPGA μετρήσεις. Η αριθμητική του update ελέγχεται έναντι fused FP32 reference, όχι ως bitwise ταυτόσημη με non-fused scalar SGD.

## Hashes, αρχεία και χρήση χώρου

- [binaries.csv](binaries.csv): και οι 191 εγγραφές με source/entry/defines, bitstream, binary/ELF/driver/reference SHA256 και πραγματικά remote paths.
- [READY.json](READY.json): πλήρες task mapping, compiler/runtime/driver hashes και pinned inventory των τεσσάρων bitstreams.
- [Build και measurement reports](../../../results/fc/fpga_single_sweep_20261114/READY.json): η αρχική remote readiness αναφορά.
- [Runtime audit](../../../results/fc/fpga_single_sweep_20261114/RUNTIME_AUDIT.json).
- [Actual ELF/gzip hashes και hard links όλων των 191 slots](../../../results/fc/fpga_single_sweep_20261114/READY_FILES_AUDIT.json).
- [Worker tests](../../../results/fc/fpga_single_sweep_20261114/worker_tests.log).
- [Generation snapshots](provenance/): ακριβής builder/driver/plan έκδοση του build. Η μεταγενέστερη cache guard αλλαγή του builder ελέγχει και την ακριβή ταύτιση compiler flags πριν από reuse· δεν αλλάζει measurement sources ή binaries.

FPGA compilation: κοινά `-O3 -fno-fast-math -ffp-contract=off`, vector autogeneration απενεργοποιημένο, `rv64imafc_zve64f/lp64`, ίδιο private FPGA runtime για όλα. Το native reference build χρησιμοποίησε GCC 7.5.0 στον coroni. Οι ακριβείς flags ανά image είναι στα manifests.

Τα περίπου **2,9 GiB** μεγάλων artifacts έμειναν στον coroni. Τοπικά μεταφέρθηκαν περίπου **15 MiB** metadata/logs/disassembly, χωρίς ELF, raw binaries ή expected-data blobs. Τα task slots χρησιμοποιούν hard links για κοινά images.

## Εντολή προς τον agent εκτέλεσης

Από `/home/stavros/pluto_work`, έλεγξε πρώτα χωρίς board πρόσβαση:

```bash
python3 fc/minivggnet/fpga_single_sweep/worker.py
```

Μετά ξεκίνα την πραγματική σάρωση:

```bash
python3 fc/minivggnet/fpga_single_sweep/worker.py --execute
```

Δεν χρειάζεται να χτίσεις binaries ή να τροποποιήσεις drivers. Ακολούθησε τις [οδηγίες worker/resume](README.md) και κατέγραψε όλα τα timeouts/αριθμητικά FAIL/traps. Το hardware transfer/execution τμήμα του worker ακολουθεί τα υπάρχοντα board helpers, αλλά **δεν εκτελέστηκε σε αυτή την προετοιμασία**· τα offline tests κάλυψαν result classification, dry-run, source preflight, timeout/retry και resume με mocked board.
