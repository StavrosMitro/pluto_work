# FC2 MiniVGGNet — full / CIFAR-100, 512→100, batch32

**Νεότερη κατάσταση:** [ολοκληρώθηκε το build των τελικών FPGA measurement binaries και ο worker](../fpga_single_sweep/READINESS.md). Η παρακάτω αναφορά καταγράφει το προγενέστερο στάδιο παραγωγής kernels/offline checks. Η σάρωση στο FPGA δεν έχει ξεκινήσει.

[Πλήρης αναφορά και tail handling](TILEMIND.md).

| Pass | Scalar C | Unrolls | Model / config |
|---|---|---|---|
| Forward | [out.c](fwd/flow/scalar/tiles_32_512_100/out.c) | [13 kernels](fwd/unrolls/INDEX.md) | [model](fwd/flow/tilemind/model.json) · [params](fwd/flow/tilemind/ilp_params.py) |
| dWeights | [out.c](dweights/flow/scalar/tiles_512_32_100/out.c) | [13 kernels](dweights/unrolls/INDEX.md) | [model](dweights/flow/tilemind/model.json) · [params](dweights/flow/tilemind/ilp_params.py) |

Footprint283136 bytes εντός 2MiB budget. Ολόκληρο το FC2 χωρά στο μοντέλο: τα selected sizes είναι full extents, χωρίς περιττά εξωτερικά tile loops. Ο vector άξονας 100 χειρίζεται με main strips και χωριστή τελική element-tail φάση.

26 physical RVV sources,38 architecture entries, μόνο L4_V512/L2_V1024/L4_V2048/L2_V4096. [Run plan CSV](run_plan.csv) · [JSON](run_plan.json) · [Offline audit](OFFLINE_AUDIT.json) · [Validation READY](../../../results/fc/fc2_tilemind_20261114/READY.json).

Scalar2/2, host38/38, Spike38/38 PASS με δύο datasets και όλα τα outputs. Όλα compiled με FPGA ABI. Δεν έγιναν FPGA measurement binaries ή board runs. Τα προηγούμενα FC1 C outputs και native reference δεδομένα αναπαράχθηκαν αμετάβλητα.
