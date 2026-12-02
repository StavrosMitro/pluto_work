> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../../../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# conv1_2 NCHW: BN μετά το αναδιατεταγμένο forward+ReLU

Αφετηρία: `conv/minivggnet/conv1_2/fwd_relu/NCHW/pluto_fusion_20261115/vectorization/out.c`, SHA256 `5c5e11c769741ecd188a06b08bc582156557c13b3122f935bb4a3feca050b8da`.

[Είσοδος](input.c): το ήδη αναδιατεταγμένο forward+ReLU και το training BN στο ίδιο SCoP. [Fusion-only output](out.c): νέο maxfusion· δεν διατήρησε τη vector σειρά του MAC/ReLU. [Επόμενο vector-order pass](vectorization/README.md).

Native input/output PASS, 3 datasets, πλήρης έλεγχος forward/ReLU/BN/Xnorm/EMA. Χωρίς RVV generation ή FPGA runs.
