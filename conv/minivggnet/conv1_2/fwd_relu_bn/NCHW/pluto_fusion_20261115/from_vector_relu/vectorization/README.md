# conv1_2 NCHW relu_bn: vector-order pass

**ΕΚΚΡΕΜΕΣ για convolution/ReLU vectorization:** τα pragmas αφορούν άλλες φάσεις, όχι MAC/ReLU. Δεν είναι έτοιμο για τον επόμενο RVV μετασχηματισμό.

- [Παραγόμενο C](out.c): 3 vector pragmas, MAC loops: 0, ReLU loops: 0.
- [Είσοδος](input.c), [stock Pluto command](command.json), [log](pluto.log), [tile.sizes](tile.sizes), [έλεγχος ανά loop](AUDIT.json).
- Όλα τα pragmas παράχθηκαν από stock Pluto. Δεν μπήκαν χειροκίνητα.
- Single-domain envelope 1048576: δεν επιλέχθηκαν cache tiles. Δεν μένει ενεργό tile arithmetic στο body.
- Native FP32 validation: PASS σε 3 datasets, με έλεγχο όλων των outputs. Δεν έγινε FPGA/Spike ή RVV generation.
- Το pragma είναι υπόδειξη στον compiler, όχι απόδειξη έκδοσης RVV instructions ή βέλτιστου register blocking.

[Πλήρης αναφορά](../../../../../../../../experiments/fusion/vector_review_20261115/README.md)
