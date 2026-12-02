> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Standalone BN / MaxPooling / Softmax: tiling → simple RVV

Full MiniVGGNet **C1=32, C2=64, FC1=512, batch32, 100 classes**.
NCHW και NHWC, forward και backward. BN5/Softmax έχουν κοινό NC storage.

[Όλοι οι κώδικες](../../../operators/minivggnet/standalone_20261116/README.md)
· [Αναλυτική αναφορά](../../../docs/VGGNET_OPERATORS_TILING_RVV_20261116.md)
· [Σύνοψη ελέγχων](../../../results/operators/vggnet_20261116/SUMMARY.json).

**47 cases, 31 μοναδικά RVV C, όλα actual Spike PASS VLEN512, 3 datasets.**
62 ABI object compilations και machine audits PASS. Χωρίς register unrolling,
padding/overcomputation ή FPGA εκτέλεση. Τα upstream sources δεν άλλαξαν.

## Ροή

```bash
python3 -B experiments/operators/vggnet_20261116/suite.py generate
python3 -B experiments/operators/vggnet_20261116/check.py --stages scalar --jobs 2
python3 -B experiments/operators/vggnet_20261116/suite.py tile --jobs 2
python3 -B experiments/operators/vggnet_20261116/check.py --stages fused tiled --jobs 2
python3 -B experiments/operators/vggnet_20261116/vectorize.py
python3 -B experiments/operators/vggnet_20261116/check.py --stages host --jobs 2
python3 -B experiments/operators/vggnet_20261116/check_softmax_math.py
python3 -B experiments/operators/vggnet_20261116/rvv_check.py prepare
```

Τα BN περνούν πρώτα από πραγματικό stock `--maxfuse --notile --prevector`.
Το tiling flow επαναπαίζει αυτό το schedule, με `.precut`, χωρίς να επιβάλλει
ίδιο fusion στα διαφορετικά shapes. Το `fused.c` είναι το πραγματικό Pluto
output με αφαιρεμένα μόνο τα pragmas για την επόμενη extraction.

Το `tile_one` χρησιμοποιεί τον υπάρχοντα adapter `tools/tilemind/flow.py
--fusion-spec`, τον αμετάβλητο solver και stock Pluto, με LLC budget 2 MiB.
Η vectorization διαβάζει το **πραγματικό `tiled.c`**. Κρατά τα point loops,
κάνει strip mining και εκπέμπει extended RVV assembly με explicit clobbers.
Οι vector πράξεις δεν χρησιμοποιούν intrinsics, C vector types ή wrappers.
Το ξεχωριστό `host_model.c` χρησιμοποιείται μόνο για validation.

Το `rvv_check.py execute --jobs 4` εκτελείται στον coroni από το αντίστοιχο
project path, μετά τον συγχρονισμό του `validation_rvv/` και του script.
Χρησιμοποιεί το υπάρχον Ara toolchain/runtime. Τα πραγματικά object hashes,
commands και Spike logs είναι στο `results/operators/vggnet_20261116/rvv/`.
Δεν περιλαμβάνει deployment ή programming του FPGA.

Το `finalize.py` συνδέει τα current source hashes με τους ελέγχους και
ανανεώνει το ευρετήριο. Απαιτεί τα αποτελέσματα του coroni τοπικά στο
`results/operators/vggnet_20261116/rvv/`.

## Αναπαραγωγή και στοιχεία

- `cases.json`: όλα τα shapes, modes, actual cache tiles και leaf strides.
- `UPSTREAM.json`: hashes/path των scalar και Ara reference αρχείων.
- `reference/`: ακριβή scalar BN/Pool snapshots, χρησιμοποιούνται ως native oracle.
- `fusion/<sha>/`: πραγματικό stock max-fusion, log και command ανά μοναδική BN.
- `tiling_fused/<sha>/`: ενεργό retained-schedule tiling, model/solver/tile.sizes/logs.
- `validation/<case>/<stage>/`: native oracle checks και reference bytes.
- `validation_rvv/<sha>/`: input/reference bytes και job για το πραγματικό Spike.
- `results/.../FUSION_GEOMETRY.json`: τι ένωσε το Pluto και ποια accesses vectorized.

Οι παλιότεροι φάκελοι `tiling/` και μη επιλεγμένα hashes στο `tiling_fused/`
είναι diagnostics/δοκιμές προσαρμογής. Ενεργά είναι μόνο τα paths δεμένα
στα current `cases.json`/`provenance.json` και στο τελικό SUMMARY.

Η stable Softmax forward χρησιμοποιεί FP32 Cephes exp βασισμένο στο Ara,
με absolute+relative tolerance 2e-6. Τα backward kernels ελέγχονται bitwise
με ίδια input bytes· το γενικό Softmax backward ελέγχθηκε επιπλέον με
ανεξάρτητο dense float64 Jacobian. Οι παλιές αχρησιμοποίητες
`softmax_op_*` δεν αποτελούν τον ορισμό του ενεργού training head.
