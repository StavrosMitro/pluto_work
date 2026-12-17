# FC1 standalone update — απλό RVV

**Ιστορικό report της προηγούμενης row-limited υλοποίησης.** Το τρέχον update αντικαταστάθηκε από [δύο tiling/vectorization policies](../../../fc/minivggnet/fc1/update/rvv/README.md), με χωριστά νέα reports και 21-entry run plan. Το παρακάτω 15-profile αποτέλεσμα αφορά αποκλειστικά το παλιό source του προηγούμενου provenance snapshot.

[Κώδικας και οδηγίες](../../../fc/minivggnet/fc1/update/rvv/README.md) · [CHECKS.json](CHECKS.json) · [objects/flags](objects.json)

15/15 επιλέξιμα VLEN/LMUL profiles PASS στον Spike. Δύο datasets × δύο διαδοχικά steps με διατήρηση velocity. Όλα τα 2.097.152 weights και velocities ανά step ελέγχθηκαν bit προς bit έναντι native reference με explicit fused FP32 πράξεις. Ελέγχθηκαν επίσης όλα τα gradients ως αμετάβλητα.

Ένα VLEN-agnostic source, τέσσερα compile-time LMUL variants, χωρίς unrolling. FPGA ABI compilation m1/m2/m4/m8 PASS. Στις τέσσερις FPGA assemblies επιβεβαιώθηκαν δύο static vsetvli sites. Τα expected δεδομένα (64 MiB), ELF και objects έμειναν στον coroni, στο `project/artifacts/fc/fc1_update_rvv_20261114`.

Δεν κατασκευάστηκε FPGA measurement binary, δεν έγινε FPGA εκτέλεση και δεν δηλώνεται αποτέλεσμα επιδόσεων. Η σύγκριση δεν επιβάλλει bitwise ισοδυναμία με non-fused scalar SGD ή NaN/Inf semantics.
