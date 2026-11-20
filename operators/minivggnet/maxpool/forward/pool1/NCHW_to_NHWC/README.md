# pool1 NCHW_to_NHWC forward, batch32

[Συλλογή](../../README.md) · [Αρχικό scalar](../../NCHW_to_NHWC/scalar.c) · [Είσοδος Pluto](pluto_input.c) · [Reordered](reordered.c) · [Tiled](tiled.c) · [Simple RVV](simple.c) · [Provenance](provenance.json)

LLC μόνο: tiles `[8, 16, 16, 32]` στη σειρά `n,out_y,out_x,c`, footprint 1572864/2097152 bytes. Vector axis: `c` (Pluto pragma).

Native PASS σε 8 datasets, bitwise τιμές και ακριβή indices. Το χειρογραμμένο simple.c πέρασε Spike VLEN128/512/1024/2048/4096 και lp64d/lp64, με 8 datasets. Οι FPGA μετρήσεις βρίσκονται σε εξέλιξη.
