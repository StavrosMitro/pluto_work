# tools/conv/history

Ιστορικό, δεν χρησιμοποιείται από τη ροή.

- `batch_tiling.py`: batch-only tiling για dInput/dWeights (μεγέθη batch υπολογισμένα σε Python,
  χειροκίνητο `tile.sizes`, Pluto με `--identity`). Έτρεχε με τον private patched Pluto
  (`toolchains/dinput`, διαγράφηκε 2026-12-02). Μεταφέρθηκε εδώ στις 2026-12-02. Τα scripts που το
  κάνουν `import batch_tiling` (π.χ. `conv/minivggnet/_shared/dweights/produce_direct.py`) δεν τρέχουν πια.
