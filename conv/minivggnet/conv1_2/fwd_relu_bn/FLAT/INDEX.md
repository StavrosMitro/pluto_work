# conv1_2 FLAT forward + ReLU + BN

[Άμεση προσθήκη BN: παραγόμενο C](pluto_staged_20261115/03_bn_direct/out.c) · [μετά το vector-order pass](pluto_staged_20261115/03_bn_direct/vectorization/out.c).

Native validation PASS, 3 datasets με bounds sanitizer. Η ReLU και το normalization έχουν pragmas, αλλά ο MAC δεν έχει τον ζητούμενο innermost vector άξονα. Δεν είναι έτοιμο RVV kernel.

Τα 01_compaction/vectorization και 02_bn είναι αποτυχημένα diagnostics με παραβίαση ορίων· δεν προορίζονται για μέτρηση.

[Πλήρης αναφορά](../../../../../experiments/fusion/flat_staged_bn_20261115/README.md).
