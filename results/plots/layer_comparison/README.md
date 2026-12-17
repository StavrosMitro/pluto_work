> **Σημείωση 2026-12-02:** το περιεχόμενο ισχύει, αλλά οι διαδρομές άλλαξαν με την αναδιοργάνωση (δες [README](../../../README.md) και `.restructure/moves_20261202.tsv`).

# Layer-by-layer σύγκριση όλων των board μετρήσεων

Σελίδα: [index.html](index.html) (artifact: https://claude.ai/artifact/3fWwyt9DV6z24k5k3S7Zjm)

Αναπαραγωγή:

```
python3 tools/plots/collect_measurements.py   # -> measurements.csv, tiling_pairs.csv
python3 tools/plots/memory_model.py           # self-check: 66/66 conv slots = μεγέθη symbols των e2e ELF
python3 tools/plots/plot_layers.py            # -> PNG + PDF ανά layer, summary/, index.html
```

- `measurements.csv`: 9.689 board runs (FPGA μόνο), μία γραμμή ανά kernel variant × bitstream.
  Στήλες: layer, op, arch, layout, algorithm, schedule, lmul, variant, factors, registers, batch, status, cycles, dataset, evidence.
- `tiling_pairs.csv`: 184 ζεύγη tiled/untiled με ίδιο unroll (experiments/untiled_comparison_20261118): ο καλύτερος tiled
  kernel κάθε layer/op/layout/bitstream χωρίς τα cache-tile loops· 24 ήταν ήδη untiled, 16 είναι τα ζεύγη gather του dW.
- Σε κάθε layer εμφανίζονται μόνο οι αρχιτεκτονικές με ολοκληρωμένο run σε όλα τα ops του (fwd/dIn/dW ή fwd/bwd).
- Ανά layer: `<layer>_0_total` (conv: fwd+dIn+dW αθροιστικά, NCHW = καλύτερο από NCHW/FLAT ανά op, έναντι NHWC),
  `<layer>_0_tiling` (tiled vs untiled του καλύτερου unroll, + πίνακας στη σελίδα),
  `<layer>_0_scaling` (2× lanes + 2× VLEN: L2·256→L4·512, L2·1024→L4·2048, L2·4096→L4·8192),
  `<layer>_0_memory` (buffers ανά layout/αλγόριθμο, γραμμή LLC 2 MiB), και ανά op:
  `_1_arch_layout`, `_2_unrolls`, `_3_methods`, `_4_factors` (μόνο L2_V1024 / L4_V2048).
- Μνήμη: `tools/plots/memory_model.py`, από τα signatures/declarations των harnesses. Μετριέται κάθε buffer που αγγίζει
  η χρονομετρημένη πράξη (pad source, padded copy, FLAT stream + compaction, scratch του αλγορίθμου).
- Το conv1_2 / conv2_2 forward μετρήθηκε ανά εικόνα (N=1)· όλα τα άλλα με batch 32.
- Πηγές: `results/conv/fpga/results/latest_kernel_measurements.csv` (fwd), `dinput_n32_exhaustive`, `dweights_n32_exhaustive`,
  `conv/flat_correction/{group_sweep,single_sweep,next_stages}` (TileMind conv1_1/conv2_1),
  `conv/minivggnet/_shared/dweights/*` (gather/packed), `fc/minivggnet/fpga_single_sweep`, `results/fc/fc1_dinput_relu_fpga`,
  `experiments/operators/{maxpool_*,bn_seed_alignment_20261118,fpga_register_sweep_20261117,softmax_manual_20261117}`.
