# conv1_2 χωρίς slides

Παραλλαγές για μέτρηση κύκλων στο Cheshire/Ara `L4_V4096`, batch 32. Η στήλη κύκλων αφορά τα καταγεγραμμένα αρχικά runs στο ίδιο bitstream.

| Παραλλαγή | Αρχικός kernel | Αρχικοί κύκλοι | Loads και slides |
|---|---|---:|---|
| [dWeights FLAT](dweights_flat/kernel.c) | [`k2c2r1s3_n1_m2_sl`](../untiled_comparison_20261118/dense_sources/2092/kernel.c) | 116.419.218 | Ένα load του `I` ανά vector chunk. Τα δύο ανεξάρτητα loads του `G` παραμένουν. Αφαιρέθηκαν το δεύτερο load του `I`, τα τέσσερα slides και τα scalar loads των άκρων τους. |
| [fwd FLAT](fwd_flat/kernel.c) | [`g_m1_k16_c1_r3_s3_sl`](../untiled_comparison_20261118/dense_sources/2094/kernel.c) | 51.813.090 | Ένα load του `I` ανά input channel και vector chunk. Αφαιρέθηκαν δύο επιπλέον loads του `I`, έξι slides και τα scalar loads των άκρων τους. |
| [dInput NCHW](dinput_nchw/kernel.c) | [`c_n1c8h3k1_m1_sl`](../untiled_comparison_20261118/dense_sources/2095/kernel.c) | 62.540.409 | Ένα load του `I` ανά input channel και vector chunk, σε καθεμία από τις τέσσερις διαδρομές του κώδικα. Αφαιρέθηκαν 12 επιπλέον vector-load sites, 32 slide sites και τα αντίστοιχα scalar loads των άκρων. |
| [dInput FLAT](dinput_flat/kernel.c) | [`c_n1c16k1_m1_sl`](../untiled_comparison_20261118/dense_sources/2090/kernel.c) | — | Ένα load του `I` ανά input channel και vector chunk. Σε κάθε διαδρομή αφαιρέθηκαν δύο επιπλέον vector loads, έξι slides και τα scalar loads των άκρων τους. |

Οι vector operands που αντιστοιχούσαν σε αφαιρεμένα loads και slides διαβάζονται πλέον από registers γεμισμένα με FP32 `1.0` πριν από τους βρόχους του microkernel. Τα MACs διατηρούν τη σειρά τους. Το αποτέλεσμα έχει σκόπιμα διαφορετικές αριθμητικές τιμές.

Το `make` παράγει τέσσερα ανεξάρτητα `.elf` και `.bin` στο `build/`. Για μεμονωμένο build χρησιμοποίησε `make dweights_flat`, `make fwd_flat`, `make dinput_nchw` ή `make dinput_flat`. Το `ARA_ROOT` έχει προεπιλογή `~/ara`.

Κάθε πρόγραμμα τυπώνει `TIMING_ONLY cycles=… outputs=… checksum=…`. Ο μετρητής καλύπτει την ίδια κλήση `kernel()` με τα αρχικά runs, μαζί με το padding ή compaction που εκτελεί το αντίστοιχο wrapper. Ο υπολογισμός του checksum είναι εκτός χρονομέτρησης. Το checksum αφορά την αναπαραγωγιμότητα του πειράματος.

## Μετρήσεις στο FPGA (2026-12-04, coroni)

`board/run_coroni.py`, αποτελέσματα στο `board/results/` (`speedup.csv`, `results.json`, `runs/`). Σε κάθε bitstream τρέχουν
ζευγάρια: το `with_slides/` είναι τα αρχικά kernels (2092, 2094, 2095) χτισμένα με το ίδιο Makefile, `source.c` και
`measurement.c`, οπότε διαφέρει μόνο το `kernel.c`. Bitstreams των μετρήσεων (L2_V1024 `_20261014`, L4_V2048 και L2_V4096
`_20261015`, L4_V4096 `_20261114`), καρφωμένα με sha256. Ένα run ανά binary. Το checksum κάθε binary είναι ίδιο σε όλα τα bitstreams.

| arch | dWeights FLAT | fwd FLAT | dInput NCHW | dInput FLAT |
|---|---:|---:|---:|---:|
| L2_V1024 | 1,296× | 1,060× | 1,080× | 1,048× |
| L4_V2048 | 1,306× | 1,050× | 1,118× | 1,036× |
| L2_V4096 | 1,142× | 1,018× | 1,080× | 1,015× |
| L4_V4096 | 1,209× | 1,039× | 1,118× | 1,032× |

Στο L4_V4096 τα controls ξαναβγάζουν τις μετρήσεις της 2026-11-18 (+0,001%, −0,18%, −0,03%). Έναντι εκείνων των αριθμών:
1,209×, 1,041×, 1,118×.

Το dInput FLAT (control: `dense_sources/2090`) δεν είχε μετρηθεί στο board στις 2026-11-18, άρα μόνο έναντι του control.
