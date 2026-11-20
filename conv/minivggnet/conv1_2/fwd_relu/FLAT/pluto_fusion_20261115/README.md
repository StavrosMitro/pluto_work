# conv1_2 FLAT: forward + ReLU

> Το αρχικό out.c είναι το fusion-only στάδιο. Για τον σωστό εσωτερικό vector άξονα και τα stock pragmas, βλ. [vectorization/out.c](vectorization/out.c) και [έλεγχο](vectorization/README.md).


[Pluto output](out.c) · [Input](input.c) · [Log](pluto.log) · [Audit](AUDIT.json) · [Συγκεντρωμένη αναφορά](../../../../../../experiments/fusion/minivggnet_forward_relu_20261115/README.md)

Scalar maxfusion, χωρίς tiling/unrolling ή batch normalization. Native checks PASS σε τρία datasets. Δεν παράχθηκε RVV και δεν έγινε FPGA run. Το Pluto δεν έβαλε vector pragma σε αυτό το fused nest.
