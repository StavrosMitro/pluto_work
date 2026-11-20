# FC1 standalone update με velocity

- [Reference input](reference/pluto_fc_update_input.c)
- [Τελικό tiled scalar C: 256×512](flow/scalar/tiles_256_512/out.c)
- [Cache-first RVV update: tiles 4096×32](rvv/cache_first/rvv.c)
- [Vector-aware RVV update: tiles 256×512, συνεχόμενο tile stream](rvv/vector_aware/rvv.c)
- [RVV οδηγίες, LMUL και checks](rvv/README.md)
- [TileMind model](flow/tilemind/model.json)
- [VLEN/LMUL matrix](flow/result.json)
- [Audit](AUDIT.json)
- [Αναφορά και έλεγχοι](../UPDATE_FLOW.md)

Έτοιμο gradient → velocity update/clipping → weights update. Δύο scalar tilings και δύο RVV policies, χωρίς unrolling: 21/21 επιλέξιμα Spike profiles PASS και έξι FPGA ABI variants compiled. [Τρέχον run plan](rvv/run_plan.json). Χωρίς FPGA εκτέλεση.
