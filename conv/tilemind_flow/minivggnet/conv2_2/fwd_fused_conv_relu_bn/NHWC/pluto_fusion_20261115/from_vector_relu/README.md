> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../../../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# conv2_2 NHWC: BN μετά το αναδιατεταγμένο forward+ReLU

Αφετηρία: `conv/minivggnet/conv2_2/fwd_relu/NHWC/pluto_fusion_20261115/vectorization/out.c`, SHA256 `603c9e4a618818956108e937223ed8b55e36b9a5e4bfea86e5aa493a0be25837`.

[Είσοδος](input.c): το ήδη αναδιατεταγμένο forward+ReLU και το training BN στο ίδιο SCoP. [Fusion-only output](out.c): νέο maxfusion· δεν διατήρησε τη vector σειρά του MAC/ReLU. [Επόμενο vector-order pass](vectorization/README.md).

Native input/output PASS, 3 datasets, πλήρης έλεγχος forward/ReLU/BN/Xnorm/EMA. Χωρίς RVV generation ή FPGA runs.
