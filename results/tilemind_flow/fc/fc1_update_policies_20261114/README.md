# FC1 update: cache-first και vector-aware

[Κώδικες και πολιτικές](../../../fc/minivggnet/fc1/update/rvv/README.md) · [CHECKS](CHECKS.json) · [objects](objects.json)

21/21 Spike profiles PASS: cache-first 5, vector-aware 16. Δύο finite datasets × δύο steps με πλήρη bitwise έλεγχο weights/velocities και έλεγχο αμετάβλητων gradients. Ίδιο fused FP32 oracle και instruction body. Έξι compiled policy/LMUL variants για FPGA ABI και έξι για Spike ABI.

Ίδιο μοντελοποιημένο budget/footprint και πλήθος tiles στις δύο πολιτικές, διαφορετικό tiling/order και διαφορετικό ενεργό vector window. Δεν υπάρχει αποτέλεσμα επιδόσεων. Δεν έγινε FPGA run ούτε κατασκευάστηκε FPGA measurement binary. Τα μεγάλα artifacts παρέμειναν στον coroni.
