# Current correctness evidence

Current source fingerprints retain4 host samples and8 Spike checks at
VLEN256/4096 with one bounded dataset. Kernel C bytes were preserved by cleanup.
These are sampled checks, not exhaustive numerical validation.

Compiled objects, executables, repeated source copies and reference buffers
were removed. compiled=false in the catalogue reflects their removal.
Explicit future validation rebuilds only the requested specimens.
check.c and ../scalar/flat/check_flat.c are the independent checkers.
No FPGA access was performed.
