# Έτοιμα για εκτέλεση: conv1_2 / conv2_2 — παλιοί νικητές

**Κατάσταση: offline προετοιμασία ολοκληρωμένη. Δεν έγινε εκτέλεση FPGA.**

72 προγραμματισμένες εκτελέσεις kernels σε 72 συμπιεσμένα binaries, για 18 περιπτώσεις. Batch32, FP32, forward/dInput/dWeights και FLAT/NCHW/NHWC.

Bitstreams: `L4_V512`, `L2_V1024`, `L4_V2048`, `L2_V4096`. Δεν περιλαμβάνονται V256/V8192.

- [Πλήρης λίστα εκτελέσεων, IDs, kernel index και αρχεία](runs.csv)
- [Binaries και manifests](images.json)
- [Σύνθεση κάθε binary, έως4 kernels ίδιας περίπτωσης και bitstream](group_plan.json)
- [Αποτελέσματα ελέγχων](checks_summary.json)
- [Έλεγχος πληρότητας και hashes](OFFLINE_AUDIT.json)
- [Πρωτόκολλο κόστους και περιορισμοί](../tilemind_prepared_20261113/MEASUREMENT_PROTOCOL.md)
- [Κοινά scripts](../minivggnet/_shared/measurement_suite/README.md)

## Τι επαληθεύτηκε

Ανεξάρτητο scalar reference για όλες τις 18 περιπτώσεις, έλεγχος όλων των outputs. 72 Spike εκτελέσεις, μία για κάθε επιλεγμένο baseline/bitstream, με έλεγχο όλων των outputs. Όλες PASS. Δεν δηλώνεται host εκτέλεση των παλιών RVV kernels.

Ελέγχθηκαν τα hashes και των 72 τοπικών συμπιεσμένων εικόνων και η αντιστοίχιση manifest–driver–πηγαίου kernel. Τα Spike executables έχουν διαφορετικό ABI/runtime από τα FPGA binaries.

## Αποσυμπίεση ενός binary

Από το root του repo:

```bash
python3 conv/minivggnet/_shared/measurement_suite/materialize.py --prepared conv/tilemind_prepared_20261113_baselines --group p0000
```

Παράγει `/tmp/minivgg_prepared/tilemind_prepared_20261113_baselines/p0000/study.bin`, επαληθεύοντας SHA256 και μήκος. Δεν το φορτώνει ούτε το τρέχει. Το manifest δίνει bitstream, IDs, σειρά kernels, SHA256/MD5 και διευθύνσεις συμβόλων.

Τα IDs είναι τοπικά σε κάθε suite: στο αρχείο αποτελεσμάτων πρέπει να αποθηκεύεται και το όνομα του suite. Ολόκληρη η ουρά προκύπτει μόνο από `images.json` / `runs.csv`. Τα προαιρετικά `custom_*` είναι παραδείγματα επιλογής, εκτός ουράς· δεν προστίθενται ως επιπλέον επαναλήψεις των ίδιων IDs.

## Αρχεία ανά περίπτωση

| Περίπτωση | Kernels προς εκτέλεση | Driver | Όρια μέτρησης | Reference |
|---|---:|---|---|---|
| conv1_2_flat_dinput | 4 | [driver.c](cases/conv1_2_flat_dinput/driver.c) | [contract.json](cases/conv1_2_flat_dinput/contract.json) | [έλεγχος](cases/conv1_2_flat_dinput/independent.log) |
| conv1_2_flat_dweights | 4 | [driver.c](cases/conv1_2_flat_dweights/driver.c) | [contract.json](cases/conv1_2_flat_dweights/contract.json) | [έλεγχος](cases/conv1_2_flat_dweights/independent.log) |
| conv1_2_flat_fwd | 4 | [driver.c](cases/conv1_2_flat_fwd/driver.c) | [contract.json](cases/conv1_2_flat_fwd/contract.json) | [έλεγχος](cases/conv1_2_flat_fwd/independent.log) |
| conv1_2_nchw_dinput | 4 | [driver.c](cases/conv1_2_nchw_dinput/driver.c) | [contract.json](cases/conv1_2_nchw_dinput/contract.json) | [έλεγχος](cases/conv1_2_nchw_dinput/independent.log) |
| conv1_2_nchw_dweights | 4 | [driver.c](cases/conv1_2_nchw_dweights/driver.c) | [contract.json](cases/conv1_2_nchw_dweights/contract.json) | [έλεγχος](cases/conv1_2_nchw_dweights/independent.log) |
| conv1_2_nchw_fwd | 4 | [driver.c](cases/conv1_2_nchw_fwd/driver.c) | [contract.json](cases/conv1_2_nchw_fwd/contract.json) | [έλεγχος](cases/conv1_2_nchw_fwd/independent.log) |
| conv1_2_nhwc_dinput | 4 | [driver.c](cases/conv1_2_nhwc_dinput/driver.c) | [contract.json](cases/conv1_2_nhwc_dinput/contract.json) | [έλεγχος](cases/conv1_2_nhwc_dinput/independent.log) |
| conv1_2_nhwc_dweights | 4 | [driver.c](cases/conv1_2_nhwc_dweights/driver.c) | [contract.json](cases/conv1_2_nhwc_dweights/contract.json) | [έλεγχος](cases/conv1_2_nhwc_dweights/independent.log) |
| conv1_2_nhwc_fwd | 4 | [driver.c](cases/conv1_2_nhwc_fwd/driver.c) | [contract.json](cases/conv1_2_nhwc_fwd/contract.json) | [έλεγχος](cases/conv1_2_nhwc_fwd/independent.log) |
| conv2_2_flat_dinput | 4 | [driver.c](cases/conv2_2_flat_dinput/driver.c) | [contract.json](cases/conv2_2_flat_dinput/contract.json) | [έλεγχος](cases/conv2_2_flat_dinput/independent.log) |
| conv2_2_flat_dweights | 4 | [driver.c](cases/conv2_2_flat_dweights/driver.c) | [contract.json](cases/conv2_2_flat_dweights/contract.json) | [έλεγχος](cases/conv2_2_flat_dweights/independent.log) |
| conv2_2_flat_fwd | 4 | [driver.c](cases/conv2_2_flat_fwd/driver.c) | [contract.json](cases/conv2_2_flat_fwd/contract.json) | [έλεγχος](cases/conv2_2_flat_fwd/independent.log) |
| conv2_2_nchw_dinput | 4 | [driver.c](cases/conv2_2_nchw_dinput/driver.c) | [contract.json](cases/conv2_2_nchw_dinput/contract.json) | [έλεγχος](cases/conv2_2_nchw_dinput/independent.log) |
| conv2_2_nchw_dweights | 4 | [driver.c](cases/conv2_2_nchw_dweights/driver.c) | [contract.json](cases/conv2_2_nchw_dweights/contract.json) | [έλεγχος](cases/conv2_2_nchw_dweights/independent.log) |
| conv2_2_nchw_fwd | 4 | [driver.c](cases/conv2_2_nchw_fwd/driver.c) | [contract.json](cases/conv2_2_nchw_fwd/contract.json) | [έλεγχος](cases/conv2_2_nchw_fwd/independent.log) |
| conv2_2_nhwc_dinput | 4 | [driver.c](cases/conv2_2_nhwc_dinput/driver.c) | [contract.json](cases/conv2_2_nhwc_dinput/contract.json) | [έλεγχος](cases/conv2_2_nhwc_dinput/independent.log) |
| conv2_2_nhwc_dweights | 4 | [driver.c](cases/conv2_2_nhwc_dweights/driver.c) | [contract.json](cases/conv2_2_nhwc_dweights/contract.json) | [έλεγχος](cases/conv2_2_nhwc_dweights/independent.log) |
| conv2_2_nhwc_fwd | 4 | [driver.c](cases/conv2_2_nhwc_fwd/driver.c) | [contract.json](cases/conv2_2_nhwc_fwd/contract.json) | [έλεγχος](cases/conv2_2_nhwc_fwd/independent.log) |

## Πού βρίσκονται τα πλήρη build artifacts

Coroni: `/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/conv/tilemind_prepared_20261113_baselines`. Εκεί παραμένουν τα μη συμπιεσμένα binaries, ELF, objects και references. Τοπικά διατίθενται τα συμπιεσμένα images, generated C, manifests και logs, ώστε να μη γεμίσει ο δίσκος.

Πηγαίοι kernels: `conv/tilemind_prepared_20261113_baseline_sources`. Οι πηγαίοι κώδικες των αρχικών μετρήσεων δεν αντικαταστάθηκαν.

## Ειδικές περιπτώσεις παλιών νικητών

Οι παλιοί forward kernels N1 εκτελούνται32 πραγματικές φορές για logical batch32. Το staging/padding και η εξαγωγή dense output ανά εικόνα χρεώνονται μέσα στο total. Αυτό διατηρεί την παλιά αριθμητική και τα unrolls, αλλά έχει διαφορετική οργάνωση μνήμης από έναν εγγενή N32 kernel.

Σε τρία NCHW dWeights profiles δεν υπάρχει προηγούμενο direct PASS. Χρησιμοποιείται ο προηγούμενος PASS `im2col_gemm_e32`, με packing/GEMM/combine μέσα στο total και διακριτή ένδειξη `implementation=im2col_gemm`:

| Layer | Bitstream |
|---|---|
| conv1_2 | L4_V2048 |
| conv2_2 | L2_V1024 |
| conv2_2 | L2_V4096 |

Τα `legacy/*/provenance.json` στο source directory καταγράφουν την αρχική πηγή/μέτρηση και τις προσαρμογές. Έγιναν αλλαγές include, extern/aliases συμβόλων και, μόνο στα GEMM wrappers, αφαίρεση εσωτερικών component clocks/fences. Η αριθμητική, το packing και τα unrolls διατηρούνται. Οι παλιοί αριθμοί κύκλων είναι μόνο ιστορική τεκμηρίωση.
