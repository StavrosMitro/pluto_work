# Shared FC generators

- [unroll.py](unroll.py): διατηρεί το legacy positional mode και προσθέτει `--flow` για τα πραγματικά Pluto/TileMind tiles, row×SIMD-strip blocking και double buffering. Υποστηρίζει fwd και dweights.
- Το `--layer fc2` χρησιμοποιεί FC2 entry names. Μερικό element strip εκτελείται σε χωριστή τελική φάση, με τη ρύθμιση VL έξω από MAC loops.
- [vectorize_simple.py](vectorize_simple.py): ο υπάρχων parser και το απλό παλιότερο vectorization.
- [check_tilemind.py](check_tilemind.py): offline scalar/host/Spike validation και FPGA-ABI object compilation για τα διαθέσιμα FC passes.
- [check_driver.c](check_driver.c): δύο datasets και έλεγχος όλων των outputs από ανεξάρτητο reference για fwd και dweights.
- [test_unroll_flow.py](test_unroll_flow.py): row/strip cleanup, partial reductions, bias/zero seeding και budget rules.

Η νέα FC1 εργασία και όλα τα παραγόμενα αρχεία εξηγούνται στο [fc1/TILEMIND.md](../fc1/TILEMIND.md). Δεν περιλαμβάνεται board deployment/run στα νέα scripts.
Η επέκταση FC2 και ο χειρισμός του vector άξονα100 εξηγούνται στο [fc2/TILEMIND.md](../fc2/TILEMIND.md). Ο checker/driver είναι παραμετρικός στα batch/input/output sizes.
