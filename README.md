# Pluto / Ara workspace

Kernels για το MiniVGGNet στον Ara (RVV), οργανωμένα **ένας φάκελος ανά layer, pass και layout**
(αναδιοργάνωση 2026-12-02):

```
conv/minivggnet/<conv1_1|conv1_2|conv2_1|conv2_2>/<fwd|dInput|dWeights>/<FLAT|NCHW|NHWC|NCHWc>/
operators/minivggnet/<pool1|pool2|bn1_bn2|bn3_bn4|bn5|softmax>/<fwd|bwd>/<layout>/
    README.md         τι είναι και ο καλύτερος kernel ανά bitstream
    measurements.csv  οι μετρήσεις board του κελιού
    rvv/              μόνο οι RVV kernels που μετρήθηκαν (SOURCES.csv: προέλευση + sha256)
    scalar/  pluto/   ο αρχικός scalar κώδικας και ο κώδικας μετά το Pluto
    harness/          ο driver της μέτρησης (όπου υπάρχει)
    history/          παλιότερες εκδοχές και παλιά README (δεν είναι στο git)
```

- [conv](conv/INDEX.md): convolutions, και τα fused passes `fwd_fused_conv_*` (conv → ReLU → BN → pool).
- [operators](operators/INDEX.md): max pooling, batch norm, softmax.
- [fc](fc/minivggnet/README.md): fully connected (fc1, fc2).
- [networks](networks/INDEX.md): ολόκληρο το δίκτυο (E2E) και το παλιότερο forward-only.
- [experiments](experiments), [results](results), [tools](tools/INDEX.md), [docs](docs/INDEX.md), [todo](todo/README.md).
- `artifacts/`: μόνο τα bitstreams της FPGA. `tools/fpga/runtime/`: το runtime για το link των binaries.

Όλες οι μετρήσεις μαζί: `results/plots/layer_comparison/measurements.csv`
(`tools/plots/collect_measurements.py` → `tools/plots/plot_layers.py`).
Χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.
