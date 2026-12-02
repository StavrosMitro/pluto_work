> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Κατάσταση παράδοσης — 2026-11-13

Ο χρήστης ανέθεσε μόνο την προετοιμασία. Δεν έγινε FPGA run/deployment σε αυτή την εργασία.

- Νέα suite `conv/tilemind_prepared_20261113`:3808 εγγραφές,982 binaries,18 περιπτώσεις. Όλα μεταγλωττίστηκαν/έγιναν link στον coroni.18 ανεξάρτητα references,72 host και72 Spike εκτελέσεις PASS (δειγματοληψία νέων kernels, Spike V512).
- Baselines `conv/tilemind_prepared_20261113_baselines`:72 επιλεγμένοι παλιοί νικητές,72 binaries,18 περιπτώσεις.18 references,72 Spike εκτελέσεις PASS σε τέσσερα bitstreams. Αρχικά sources άθικτα· αντίγραφα/adapters στο `conv/tilemind_prepared_20261113_baseline_sources`.
- Κοινό logical batch32, FP32, L4_V512/L2_V1024/L4_V2048/L2_V4096. Total περιλαμβάνει padding, dInput rotation/transpose και παραγωγή dense output. Οι παλιοί forward N1 εκτελούνται32 πραγματικές φορές, με staging/extraction μέσα στο total. Τρία NCHW dWeights baselines είναι im2col/GEMM και επισημαίνονται διακριτά.
- Τοπικά παραδόθηκαν `.bin.gz`, manifests, generated C, logs, README, runs.csv και OFFLINE_AUDIT.json. Raw ELF/bin/objects/references και πλήρες runtime παραμένουν στον coroni στο `/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/conv/`.
- Επαληθεύτηκαν hashes όλων των1054 queued compressed images, sources και drivers. Το materialize.py δοκιμάστηκε σε main p0000, baseline p0000 και custom_0_1, χωρίς εκτέλεση binary. Το custom είναι εκτός ουράς.
- Δεν υπάρχει ένδειξη FPGA PASS για τους νέους drivers. Χρειάζεται hardware επιβεβαίωση και έλεγχος σειράς/κατάστασης cache από τον χειριστή. Δεν έγινε Verilator test.

Δείτε τα README των δύο suites και `conv/tilemind_prepared_20261113/MEASUREMENT_PROTOCOL.md` για όλες τις λεπτομέρειες και τους περιορισμούς.
