# conv2_2 · dInput · NHWC

FP32, batch 32, input gradient NHWC και βάρη RSCK. Ο caller καλεί `pad_dO_NHWC()` για να μεταφέρει το dense `dO_raw` στο εσωτερικό του `dO[32][18][18][64]` με μηδενικό περίγραμμα. Ο πυρήνας `dInput_NHWC()` αντιστρέφει τις χωρικές συντεταγμένες των βαρών μέσω των δεικτών `2-r` και `2-s`. [scalar.c](scalar.c) · [Εντολή Pluto](pluto_command.txt)

Το `simple.c` χρησιμοποιεί RVV στον `c` του zero pass. Στον MAC, ο Pluto άφησε τον reduction άξονα `k` εσωτερικό και έβγαλε scalar κώδικα. Το `simple.c` διατηρεί τη σειρά `r,s,k` και κρατά έναν scalar accumulator ανά output και reduction tile. [tiled.c](tiled.c) · [simple.c](simple.c) · [Tiling και fusion](PLUTO_TILING_FUSION.md)

Το harness μετρά το padding του `dO` και το `dInput_NHWC()` χωριστά. Το `counter` κρατά τον χρόνο του kernel. Η αναφορά χτίζεται με `-DdInput_NHWC=reference_mac -Dpad_dO_NHWC=reference_pad`, `-fcommon` και `-ffp-contract=fast`. [Harness](harness/check.c) · [Κατάσταση FPGA](measurements.csv)

Τα `scalar.c` και `tiled.c` συμφώνησαν bitwise σε τρία host datasets. Το `simple.c` συμφώνησε bitwise με τη scalar αναφορά στο πρώτο dataset στο Spike με VLEN 256. Το link με το FPGA harness πέρασε.

Οι unrolled παραλλαγές του `rvv/` χρησιμοποιούν vector lanes για ανεξάρτητα `c`. Η `prepare_dinput_weights()` περιστρέφει και πακετάρει τα βάρη σε RSKC πριν από τη χρονομετρημένη διαδρομή. Ο MAC κάνει unit-stride loads των βαρών και αθροίζει με τη σειρά `r,s,k` του Pluto σε κάθε lane. [Backward register blocking](../../BACKWARD_UNROLLS.md) · [Παραλλαγές](measurements.csv)

## Comparing preparation costs

The current harness reports `packing` separately from `padding`, `kernel`
and `compaction`. `total` is padding + kernel + compaction and matches the
prepacked-weight timing scope of batch_tiling. `total_with_packing` adds
rotation and packing for comparisons that charge preparation to both flows.
The timed padding uses FP32 RVV zero-fill and row copies. Legacy results
include packing in `padding` for packed variants and use the older copy path.

Packed variants expose `pad_dO_data()` and `prepare_dinput_weights()` for
callers that time the stages separately. The layout-specific `pad_dO_*()`
entry point still prepares both the padded gradient and the weights.
