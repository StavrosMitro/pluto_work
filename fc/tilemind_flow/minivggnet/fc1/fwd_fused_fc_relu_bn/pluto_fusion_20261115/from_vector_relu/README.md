> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# fc1 matrix: BN μετά το αναδιατεταγμένο forward+ReLU

Αφετηρία: `fc/minivggnet/fc1/fwd_relu/pluto_fusion_20261115/vectorization/out.c`, SHA256 `0dfa721a8393bc00dfdb524cae863361b118999599b7b6437d8284d635d502c4`.

[Είσοδος](input.c): το ήδη αναδιατεταγμένο forward+ReLU και το training BN στο ίδιο SCoP. [Fusion-only output](out.c): νέο maxfusion· δεν διατήρησε τη vector σειρά του MAC/ReLU. [Επόμενο vector-order pass](vectorization/README.md).

Native input/output PASS, 3 datasets, πλήρης έλεγχος forward/ReLU/BN/Xnorm/EMA. Χωρίς RVV generation ή FPGA runs.
