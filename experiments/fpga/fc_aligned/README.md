# FC images με πίνακες `aligned(128)`, τα ίδια kernels

Γράφτηκε 2026-11-07. Χωρίς deploy, χωρίς run στο board. Είναι η μεσαία παραλλαγή της σύγκρισης που περιγράφεται στο
[../fc_v31/README.md](../fc_v31/README.md).

- **Kernels:** ίδια με το `fc_initial` (forward, dW pet, dW rar) και το `fc_maxfuse` (maxfuse), με ίδιο sha256 στο
  `images.json`. Έχουν τα tiles του stock, και το maxfuse είναι χωρίς tiling.
- **Η μόνη αλλαγή:** `__attribute__((aligned(128)))` στις δηλώσεις των πινάκων, σε αντίγραφο του `main.c` που
  χρησιμοποίησαν εκείνα τα builds ([build.py](build.py)). Το κοινό `fc/minivggnet/_shared/unrolled_test/main.c` δεν άλλαξε.
- **Έλεγχος στο τελικό ELF** ([ALIGNMENT.txt](ALIGNMENT.txt)): κάθε πίνακας έχει `address % 128 == 0`.
- **Κοινό χειρότερο set:** μετρημένο με τον ανεξάρτητο έλεγχο, με το tiling του κάθε binary και τις πραγματικές
  διευθύνσεις.
  - Forward **11**, πριν 11.
  - dW pet 4, πριν 4.
  - dW rar **35**, πριν 35.

  Αρχεία: `actual_*_old.txt`, `actual_*_aligned.txt`. Το alignment δεν κάνει να χωρέσουν tiles που δεν χωράνε. Η
  μέτρηση στο board θα δείξει μόνο την επίδρασή του.
- **Υποθετικός έλεγχος:** τα αρχεία `joint_*.txt` δείχνουν τα tiles του v3.1 πάνω σε αυτές τις διευθύνσεις. Είναι
  υπόθεση, όχι αυτά τα binaries.
