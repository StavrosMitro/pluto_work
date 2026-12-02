> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Συγκέντρωση τριών NHWC conv2_2 fusion versions

Τα τρία τελικά αρχεία και η πλήρης αναφορά βρίσκονται στο:

[conv2_2/NHWC/fusion_versions_20261115](../../../conv/minivggnet/conv2_2/fwd_relu_bn/NHWC/fusion_versions_20261115/README.md).

Το `prepare.py` αντιγράφει τα δύο προηγουμένως ελεγμένα ενιαία max/typed outputs, επιβεβαιώνει ότι έχουν κοινό input και σωστά validation hashes, και εκτελεί δύο νέες ανεξάρτητες maxfuse μετατροπές για τη χωριστή έκδοση. Τα `conv_relu/` και `batchnorm/` περιέχουν inputs, actual outputs, ακριβείς εντολές, resource logs και audits. Δεν υπάρχει TileMind ή tiling σε αυτή τη δοκιμή.

```sh
python3 -B experiments/fusion/nhwc_conv2_2_versions_20261115/prepare.py
```

Η νέα σύνθεση ελέγχεται με τον υπάρχοντα checker `../fusion_then_vector_20261115/verify.py`, το `case.json` του παρόντος directory και explicit `--sources .../maxfuse_separate.c`. Το verification έγινε στον coroni. Η επανεκτέλεση του prepare αναπαράγει το C αλλά επαναφέρει το validation της νέας σύνθεσης σε pending μέχρι να ελεγχθεί ξανά το hash/output.
