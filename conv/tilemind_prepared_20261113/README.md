# Έτοιμα για εκτέλεση: conv1_1 / conv2_1

**Κατάσταση: offline προετοιμασία ολοκληρωμένη. Δεν έγινε εκτέλεση FPGA.**

3,808 προγραμματισμένες εκτελέσεις kernels σε 982 συμπιεσμένα binaries, για 18 περιπτώσεις. Batch32, FP32, forward/dInput/dWeights και FLAT/NCHW/NHWC.

Bitstreams: `L4_V512`, `L2_V1024`, `L4_V2048`, `L2_V4096`. Δεν περιλαμβάνονται V256/V8192.

- [Πλήρης λίστα εκτελέσεων, IDs, kernel index και αρχεία](runs.csv)
- [Binaries και manifests](images.json)
- [Σύνθεση κάθε binary, έως4 kernels ίδιας περίπτωσης και bitstream](group_plan.json)
- [Αποτελέσματα ελέγχων](checks_summary.json)
- [Έλεγχος πληρότητας και hashes](OFFLINE_AUDIT.json)
- [Πρωτόκολλο κόστους και περιορισμοί](../tilemind_prepared_20261113/MEASUREMENT_PROTOCOL.md)
- [Κοινά scripts](../minivggnet/_shared/measurement_suite/README.md)

## Τι επαληθεύτηκε

Ανεξάρτητο scalar reference για όλες τις 18 περιπτώσεις, έλεγχος όλων των outputs. 72 host και72 Spike εκτελέσεις δειγματοληπτικά (4 kernels ανά περίπτωση, Spike στο V512). Όλα PASS. Όλοι οι υπόλοιποι kernels μεταγλωττίστηκαν και έγιναν link, χωρίς πλήρη αριθμητική δοκιμή καθενός.

Ελέγχθηκαν τα hashes και των 982 τοπικών συμπιεσμένων εικόνων και η αντιστοίχιση manifest–driver–πηγαίου kernel. Τα Spike executables έχουν διαφορετικό ABI/runtime από τα FPGA binaries.

## Αποσυμπίεση ενός binary

Από το root του repo:

```bash
python3 conv/minivggnet/_shared/measurement_suite/materialize.py --prepared conv/tilemind_prepared_20261113 --group p0000
```

Παράγει `/tmp/minivgg_prepared/tilemind_prepared_20261113/p0000/study.bin`, επαληθεύοντας SHA256 και μήκος. Δεν το φορτώνει ούτε το τρέχει. Το manifest δίνει bitstream, IDs, σειρά kernels, SHA256/MD5 και διευθύνσεις συμβόλων.

Τα IDs είναι τοπικά σε κάθε suite: στο αρχείο αποτελεσμάτων πρέπει να αποθηκεύεται και το όνομα του suite. Ολόκληρη η ουρά προκύπτει μόνο από `images.json` / `runs.csv`. Τα προαιρετικά `custom_*` είναι παραδείγματα επιλογής, εκτός ουράς· δεν προστίθενται ως επιπλέον επαναλήψεις των ίδιων IDs.

## Αρχεία ανά περίπτωση

| Περίπτωση | Kernels προς εκτέλεση | Driver | Όρια μέτρησης | Reference |
|---|---:|---|---|---|
| conv1_1_flat_dinput | 175 | [driver.c](cases/conv1_1_flat_dinput/driver.c) | [contract.json](cases/conv1_1_flat_dinput/contract.json) | [έλεγχος](cases/conv1_1_flat_dinput/independent.log) |
| conv1_1_flat_dweights | 582 | [driver.c](cases/conv1_1_flat_dweights/driver.c) | [contract.json](cases/conv1_1_flat_dweights/contract.json) | [έλεγχος](cases/conv1_1_flat_dweights/independent.log) |
| conv1_1_flat_fwd | 251 | [driver.c](cases/conv1_1_flat_fwd/driver.c) | [contract.json](cases/conv1_1_flat_fwd/contract.json) | [έλεγχος](cases/conv1_1_flat_fwd/independent.log) |
| conv1_1_nchw_dinput | 110 | [driver.c](cases/conv1_1_nchw_dinput/driver.c) | [contract.json](cases/conv1_1_nchw_dinput/contract.json) | [έλεγχος](cases/conv1_1_nchw_dinput/independent.log) |
| conv1_1_nchw_dweights | 137 | [driver.c](cases/conv1_1_nchw_dweights/driver.c) | [contract.json](cases/conv1_1_nchw_dweights/contract.json) | [έλεγχος](cases/conv1_1_nchw_dweights/independent.log) |
| conv1_1_nchw_fwd | 172 | [driver.c](cases/conv1_1_nchw_fwd/driver.c) | [contract.json](cases/conv1_1_nchw_fwd/contract.json) | [έλεγχος](cases/conv1_1_nchw_fwd/independent.log) |
| conv1_1_nhwc_dinput | 140 | [driver.c](cases/conv1_1_nhwc_dinput/driver.c) | [contract.json](cases/conv1_1_nhwc_dinput/contract.json) | [έλεγχος](cases/conv1_1_nhwc_dinput/independent.log) |
| conv1_1_nhwc_dweights | 16 | [driver.c](cases/conv1_1_nhwc_dweights/driver.c) | [contract.json](cases/conv1_1_nhwc_dweights/contract.json) | [έλεγχος](cases/conv1_1_nhwc_dweights/independent.log) |
| conv1_1_nhwc_fwd | 172 | [driver.c](cases/conv1_1_nhwc_fwd/driver.c) | [contract.json](cases/conv1_1_nhwc_fwd/contract.json) | [έλεγχος](cases/conv1_1_nhwc_fwd/independent.log) |
| conv2_1_flat_dinput | 212 | [driver.c](cases/conv2_1_flat_dinput/driver.c) | [contract.json](cases/conv2_1_flat_dinput/contract.json) | [έλεγχος](cases/conv2_1_flat_dinput/independent.log) |
| conv2_1_flat_dweights | 667 | [driver.c](cases/conv2_1_flat_dweights/driver.c) | [contract.json](cases/conv2_1_flat_dweights/contract.json) | [έλεγχος](cases/conv2_1_flat_dweights/independent.log) |
| conv2_1_flat_fwd | 212 | [driver.c](cases/conv2_1_flat_fwd/driver.c) | [contract.json](cases/conv2_1_flat_fwd/contract.json) | [έλεγχος](cases/conv2_1_flat_fwd/independent.log) |
| conv2_1_nchw_dinput | 136 | [driver.c](cases/conv2_1_nchw_dinput/driver.c) | [contract.json](cases/conv2_1_nchw_dinput/contract.json) | [έλεγχος](cases/conv2_1_nchw_dinput/independent.log) |
| conv2_1_nchw_dweights | 172 | [driver.c](cases/conv2_1_nchw_dweights/driver.c) | [contract.json](cases/conv2_1_nchw_dweights/contract.json) | [έλεγχος](cases/conv2_1_nchw_dweights/independent.log) |
| conv2_1_nchw_fwd | 136 | [driver.c](cases/conv2_1_nchw_fwd/driver.c) | [contract.json](cases/conv2_1_nchw_fwd/contract.json) | [έλεγχος](cases/conv2_1_nchw_fwd/independent.log) |
| conv2_1_nhwc_dinput | 172 | [driver.c](cases/conv2_1_nhwc_dinput/driver.c) | [contract.json](cases/conv2_1_nhwc_dinput/contract.json) | [έλεγχος](cases/conv2_1_nhwc_dinput/independent.log) |
| conv2_1_nhwc_dweights | 99 | [driver.c](cases/conv2_1_nhwc_dweights/driver.c) | [contract.json](cases/conv2_1_nhwc_dweights/contract.json) | [έλεγχος](cases/conv2_1_nhwc_dweights/independent.log) |
| conv2_1_nhwc_fwd | 247 | [driver.c](cases/conv2_1_nhwc_fwd/driver.c) | [contract.json](cases/conv2_1_nhwc_fwd/contract.json) | [έλεγχος](cases/conv2_1_nhwc_fwd/independent.log) |

## Πού βρίσκονται τα πλήρη build artifacts

Coroni: `/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/conv/tilemind_prepared_20261113`. Εκεί παραμένουν τα μη συμπιεσμένα binaries, ELF, objects και references. Τοπικά διατίθενται τα συμπιεσμένα images, generated C, manifests και logs, ώστε να μη γεμίσει ο δίσκος.

Πηγαίοι kernels: `experiments/tilemind/minivgg_double_buffer_20261112`. Οι πηγαίοι κώδικες των αρχικών μετρήσεων δεν αντικαταστάθηκαν.
