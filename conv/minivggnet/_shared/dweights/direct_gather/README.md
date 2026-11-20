# Direct gather dWeights

Οι tiled/vectorized/unrolled κώδικες παράγονται από το
[unroll_gather.py](unroll_gather.py). [Οδηγίες, register policy και έλεγχοι](UNROLL.md).
Τα πλήρη generated sources βρίσκονται στους ανά-layer φακέλους `n32_fp32/unrolls/`.

Η νέα generic **scalar βάση** βρίσκεται στα [scalar.c](scalar.c) και
[scalar.h](scalar.h), με [οδηγίες και συμβόλαιο](SCALAR.md).
Αυτή είναι η αφετηρία για tiling, vectorization και unrolls.
Ο vectorized builder των offsets είναι στο [offsets_rvv.c](offsets_rvv.c).
Οι ανά-layer scalar είσοδοι παράγονται από το
[prepare_scalar_inputs.py](prepare_scalar_inputs.py).
Το [FLOW.md](FLOW.md) εξηγεί τις πραγματικές εισόδους, το TN και το
[lut_flow.py](lut_flow.py) που συμπεριλαμβάνει και το LUT στο TileMind μοντέλο.
Έλεγχος: `python3 -B conv/minivggnet/_shared/dweights/direct_gather/check_scalar.py`
από το workspace root.

Πρώτο FP32 prototype: [direct_gather.c](direct_gather.c) υπολογίζει dWeights
απευθείας από padded X και dense dY με vluxei32.v στην εσωτερική reduction.
Ο [check_direct_gather.c](check_direct_gather.c) συγκρίνει όλα τα dW με
ανεξάρτητο direct oracle. Το σταθερό LUT προϋπολογίζεται μία φορά ανά layer.
Δεν δημιουργούνται packed A ή im2col B.

Το παρόν prototype είναι m1, χωρίς cache tiling ή unroll sweep. Η μέχρι τώρα
κατάσταση και οι περιορισμοί ελέγχων καταγράφονται στο
[STATUS.md](STATUS.md).

[Ακριβής σύγκριση μνήμης packed/gather και σχέση με τον χρόνο](../packed_tiled/MEMORY_AND_PERFORMANCE.md).

[Κοινή σύγκριση όλων των μεθόδων και paired gather με/χωρίς cache tiling](../gather_comparison/README.md).
