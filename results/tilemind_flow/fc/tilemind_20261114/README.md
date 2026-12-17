# FC1 Pluto/TileMind offline validation

[Πλήρης αναφορά](../../../fc/minivggnet/fc1/TILEMIND.md) · [Sources και run plan](../../../experiments/tilemind/fc1_20261114/README.md).

- [READY](READY.json):110 physical sources,132 architecture entries,2 full-output datasets ανά check.
- [Scalar](scalar.json):2/2 cases PASS.
- [Host](host.json):132/132 architecture entries PASS.
- [Spike](spike.json):132/132 architecture entries PASS.
- [FPGA/Spike object compilation](objects.json):220 ABI objects, από 110 διαφορετικά sources.
- [Native references](references.json).

Τα paths μέσα στα summaries είναι relative ως προς αυτό το output root. Τα per-check `info.json` και `result.log` βρίσκονται στους αντίστοιχους υποφακέλους. Όλα τα στοιχεία εδώ προέρχονται από offline εκτέλεση στον coroni. Δεν είναι FPGA αποτελέσματα.

Τα μεγάλα ELF, objects και expected data δεν μεταφέρθηκαν τοπικά. Παραμένουν στο `coroni:/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/artifacts/fc/fc1_tilemind_20261114`.
