# MiniVGGNet FC2

Ενεργοί κώδικες: stock Pluto → TileMind → stock Pluto → RVV unrolling.

- [Forward scalar / RVV](fwd/INDEX.md)
- [dWeights scalar / RVV](dweights/INDEX.md)
- [Πλήρης τεχνική αναφορά](TILEMIND.md)
- [Run plan: 38 αντιστοιχίσεις](run_plan.csv)
- [Provenance](provenance/)

13 διαφορετικοί RVV kernels ανά pass. Host/Spike PASS, FPGA ABI compilation PASS. Τα [τελικά single-kernel FPGA binaries και ο worker είναι έτοιμα](../fpga_single_sweep/READINESS.md). Δεν έγινε FPGA μέτρηση.
