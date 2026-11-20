# Ιστορικό τεκμήριο power-of-two διόρθωσης

Η υλοποίηση προήχθη στα κανονικά `cases/.../split.c` και `build/.../split/`.
Χρησιμοποιούμε πλέον μόνο το [κανονικό run plan](../run_plan.json).
Αυτός ο φάκελος διατηρεί τα αρχικά candidate reports/binaries ως τεκμήρια των
16 Spike PASS και των FPGA builds· δεν αποτελεί επιπλέον ενεργό σύνολο runs.

- [Πλήρης διάγνωση και σειρά tests](../../../docs/conv/FLAT_SPLIT_NP2_BUG.md).
- [Ιστορικό Spike report](build/spike/report.json).
- [Ιστορικό FPGA build report](build/fpga/report.json).
- [Ιστορικό candidate plan](historical_run_plan.json).
- [Αρχειοθετημένος πειραματικός generator](../archive/20261112_np2_failure/make_p2_candidate.py).

Τα παλιά manifest paths αναφέρονται στην οργάνωση πριν από την προαγωγή.
Τα source bytes των candidates υπάρχουν τώρα στα κανονικά `split.c` και
ως snapshots στο `archive/20261112_np2_failure/cases/`.
Η επιβεβαίωση του διορθωμένου split στο FPGA εξακολουθεί να εκκρεμεί.
