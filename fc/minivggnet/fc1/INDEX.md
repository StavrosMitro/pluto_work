# MiniVGGNet FC1

Ενεργοί κώδικες: stock Pluto → TileMind → stock Pluto → RVV unrolling.

- [Forward scalar / RVV](fwd/INDEX.md)
- [dWeights scalar / RVV](dweights/INDEX.md)
- [dInput with backward ReLU: fused zeroing and ReLU, tiled GEMM](dinput_relu/README.md)
- [Standalone update με velocity — scalar και απλό RVV](update/INDEX.md)
- [Fused dWeights + update — scalar](dweights_update/INDEX.md)
- [Αναφορά των δύο update flows](UPDATE_FLOW.md)
- [Πλήρης τεχνική αναφορά](TILEMIND.md)
- [Run plan: 132 αντιστοιχίσεις](run_plan.csv)
- [Provenance](provenance/)

Τα forward και dWeights έχουν από 55 physical RVV kernels και το κοινό root run plan τους. Το standalone update έχει δύο RVV policies με κοινό instruction body και δικό του 21-entry run plan μέσα στο update/rvv. Host/Spike και compilation αποτελέσματα καταγράφονται στις αντίστοιχες αναφορές. Τα [τελικά single-kernel FPGA binaries και ο worker είναι έτοιμα](../fpga_single_sweep/READINESS.md). Δεν έγινε FPGA μέτρηση.
