# FC1 scalar update — native έλεγχοι

[Πλήρης αναφορά](../../../fc/minivggnet/fc1/UPDATE_FLOW.md) · [CHECKS.json](CHECKS.json) · [tool tests](tool_tests.log)

Standalone update και fused dWeights + update με velocity. 8/8 native programs PASS, τέσσερα datasets × δύο steps, bitwise FP32 έλεγχος όλων των weights/velocities/gradients. Τα executable binaries παρέμειναν στον coroni. Δεν παράχθηκαν RVV unrolls και δεν έγινε Spike ή FPGA εκτέλεση.

Το `diagnostics/` κρατά τις απορριφθείσες probes κατά την επέκταση του δικού μας adapter. Δεν είναι ενεργές ή αριθμητικά αποτυχημένες τελικές υλοποιήσεις.
