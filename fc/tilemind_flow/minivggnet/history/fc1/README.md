# FC1 MiniVGGNet — Pluto/TileMind scalar και RVV παραγωγή

**Νεότερη κατάσταση:** [ολοκληρώθηκε το build των τελικών FPGA measurement binaries και ο worker](../fpga_single_sweep/READINESS.md). Η παρακάτω αναφορά καταγράφει το προγενέστερο στάδιο παραγωγής kernels/offline checks. Η σάρωση στο FPGA δεν έχει ξεκινήσει.

[Πλήρης αναφορά, πολιτική vector tile και scripts](TILEMIND.md).

[FC1 dInput με backward ReLU: fused μηδενισμός και ReLU, tiled GEMM](dinput_relu/README.md).

[Standalone update με velocity και fused dWeights + update](UPDATE_FLOW.md): δύο επιπλέον scalar flows, με native checks. Το [standalone update έχει δύο RVV policies](update/rvv/README.md), cache-first και vector-aware, χωρίς unrolling, με δικό του 21-entry run plan και Spike checks. Το root run plan αφορά τα forward/dWeights.

| Pass | Tiled scalar C | RVV kernels | TileMind model | TileMind params |
|---|---|---|---|---|
| Forward | [out.c](fwd/flow/scalar/tiles_32_512_512/out.c) | [55 kernels](fwd/unrolls/INDEX.md) | [model.json](fwd/flow/tilemind/model.json) | [ilp_params.py](fwd/flow/tilemind/ilp_params.py) |
| dWeights | [out.c](dweights/flow/scalar/tiles_512_32_512/out.c) | [55 kernels](dweights/unrolls/INDEX.md) | [model.json](dweights/flow/tilemind/model.json) | [ilp_params.py](dweights/flow/tilemind/ilp_params.py) |

- [132 architecture entries, CSV](run_plan.csv) · [JSON](run_plan.json)
- [Offline audit](OFFLINE_AUDIT.json)
- [Validation READY](../../../results/fc/tilemind_20261114/READY.json)

Vector tile512, LLC budget2MiB, χωρίς reserve, χωρίς upstream patches. Μόνο L4_V512/L2_V1024/L4_V2048/L2_V4096. Forward tiles32,512,512· dWeights512,32,512. Footprint1179648 bytes ανά tile στο μοντέλο.

Δύο scalar cases και 132 host/132 Spike architecture checks PASS, με δύο datasets και όλα τα outputs. Όλα τα 110 physical RVV sources μεταγλωττίστηκαν με FPGA ABI. Δεν έγιναν FPGA measurement binaries ή FPGA runs.
