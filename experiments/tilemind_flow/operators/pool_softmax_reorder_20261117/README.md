> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Pooling / Softmax — πρώτα reordering, μετά tiling

[Κώδικες και πραγματικά pragmas](../../../operators/minivggnet/pool_softmax_reordered_20261117/README.md)
· [Αναλυτική αναφορά](../../../docs/POOL_SOFTMAX_REORDER_BEFORE_TILING_20261117.md)
· [Αποτελέσματα](../../../results/operators/pool_softmax_reorder_20261117/SUMMARY.json).

Η διαδικασία ακολουθεί τα `tools/tilemind/REPORT.md` §5 και
`fc/minivggnet/fc1/TILEMIND.md` §3:

1. Full-extent Pluto probe με `--tile --identity --intratileopt --prevector`.
2. Καταγραφή πραγματικού loop order / vector pragma / logical axis.
3. Νέο band probe στην retained σειρά.
4. TileMind και τελικό Pluto `--nointratileopt --prevector` στην ίδια είσοδο.
5. Marker-aware simple RVV assembly, native checks και πραγματικό Spike.

**11 cases, 15 phase models.** Pool1/Pool2 forward/backward NCHW/NHWC και
Softmax forward/generic backward/CE backward NC32×100. Οι BN μένουν στην
προηγούμενη συλλογή, με 216 αμετάβλητα source/provenance hashes.

```bash
python3 -B experiments/operators/pool_softmax_reorder_20261117/workflow.py prepare
python3 -B experiments/operators/pool_softmax_reorder_20261117/workflow.py whole
python3 -B experiments/operators/pool_softmax_reorder_20261117/workflow.py probe --jobs 2
# Inspect results/operators/pool_softmax_reorder_20261117/AXES.json first.
python3 -B experiments/operators/pool_softmax_reorder_20261117/workflow.py tile --jobs 2
python3 -B experiments/operators/pool_softmax_reorder_20261117/validate.py native --jobs 2
python3 -B experiments/operators/pool_softmax_reorder_20261117/vectorize.py
python3 -B experiments/operators/pool_softmax_reorder_20261117/validate.py native --stages host --jobs 2
python3 -B experiments/operators/pool_softmax_reorder_20261117/validate.py rvv-prepare
```

Στον αντίστοιχο φάκελο του coroni, μετά τον συγχρονισμό script/jobs:

```bash
python3 -B remote_check.py --jobs 4
```

Το `remote_check.py` χρησιμοποιεί τον ήδη επαληθευμένο validator του
`../vggnet_20261116/rvv_check.py`, με χωριστό job/results directory.
Τα αποτελέσματα επιστρέφουν στο `results/operators/pool_softmax_reorder_20261117/rvv/`.
Έπειτα το `finalize.py` επαληθεύει source/object/driver hashes και δημιουργεί
το ευρετήριο. Δεν εκτελεί FPGA deployment ή programming.

Η Softmax παραμένει **ένας kernel, με κοινό εξωτερικό sample loop**.
Τα φάση-αρχεία εξυπηρετούν τον adapter. Τα max/sum/dot δεν απέκτησαν Pluto
SIMD pragmas: το automatic probe το καταγράφει πριν από την explicit
custom-reduction διαδρομή. Τα private `tilemind reduction` markers
διακρίνονται από τα πραγματικά `vector always` του Pluto.

`probe_v2/` είναι η ενεργή διαδρομή. Τα `probe/` directories κρατούν την
πρώτη διάγνωση του parser. `automatic_reduction_probe/` και
`whole_function_probe/` περιέχουν τα πραγματικά automatic αποτελέσματα.

Τελικός έλεγχος: **11/11 Spike VLEN512**, 3 datasets, **22/22 ABI/machine
audits**, 55/55 native stage checks, **29/29 tool/workflow tests**.
Χωρίς register unrolling, overcomputation ή νέα FPGA μέτρηση.
