# MiniVGGNet fully connected

Ίδια δομή με conv και operators: `<layer>/<pass>/<layout>/` με `README.md`, `measurements.csv`,
`rvv/` (μόνο μετρημένοι kernels), `scalar/`, `pluto/`, `harness/`.

| Layer | Passes |
|---|---|
| [fc1](fc1/INDEX.md) (4096 → 512, batch 32) | `fwd/NC`, `dWeights/NC`, `update/NC`, `dInput_fused_relu/{W_nontransposed,W_transposed}`, fused: `fwd_fused_fc_relu`, `fwd_fused_fc_relu_bn` |
| [fc2](fc2/INDEX.md) (512 → 100, batch 32) | `fwd/NC`, `dWeights/NC` |

- `fpga_single_sweep/`: τα board runs του fc (fwd, dWeights, update) και ο worker τους.
- `_shared/`: κοινή γεννήτρια και offline checks.
- `history/`: οι παλιοί φάκελοι ανά pass (flows, provenance, παλιά INDEX/README).
