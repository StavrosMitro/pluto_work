# FC2 offline validation

[Πλήρης αναφορά](../../../fc/minivggnet/fc2/TILEMIND.md) · [Sources](../../../experiments/tilemind/fc2_20261114/README.md).

- [READY](READY.json):26 physical kernels,38 architecture entries, δύο datasets ανά check.
- [Scalar](scalar.json):2/2 cases PASS.
- [Host](host.json):38/38 entries PASS.
- [Spike](spike.json):38/38 entries PASS.
- [Objects](objects.json):26 FPGA-ABI και 26 Spike-ABI compilations.
- [FC1 native reference regression](fc1_reference_regression/REGRESSION.json): byte-identical παλιά reference δεδομένα.

Ανά dataset ελέγχθηκαν 3200 forward και 51200 dWeights outputs. Τα μεγάλα ELF/objects/data παραμένουν στο `coroni:/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/artifacts/fc/fc2_tilemind_20261114`.

Τα summaries χρησιμοποιούν relative log paths από αυτό το output root. Όλα είναι offline checks, χωρίς FPGA εκτέλεση ή performance μέτρηση.
