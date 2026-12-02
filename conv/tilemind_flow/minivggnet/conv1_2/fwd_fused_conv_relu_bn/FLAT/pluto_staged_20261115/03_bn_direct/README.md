# conv1_2 03_bn_direct

Ελεγμένη άμεση προσθήκη BN.

[out.c](out.c) και [vectorization/out.c](vectorization/out.c): 3 datasets PASS με bounds sanitizer. Ο MAC παραμένει εκκρεμής ως προς το εσωτερικό vector loop.

[Αναφορά και έλεγχοι](../../../../../../../experiments/fusion/flat_staged_bn_20261115/README.md).
