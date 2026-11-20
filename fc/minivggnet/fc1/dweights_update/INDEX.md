# FC1 fused dWeights + update με velocity

- [Reference input](reference/pluto_fc_dweights_update_input.c)
- [Τελικό tiled scalar C: 256×512×32](flow/scalar/tiles_256_512_32/out.c)
- [TileMind model](flow/tilemind/model.json)
- [VLEN/LMUL matrix](flow/result.json)
- [Audit](AUDIT.json)
- [Αναφορά και έλεγχοι](../UPDATE_FLOW.md)

Batch reduction ολόκληρη, και μετά velocity update/clipping και weights update. Native checks PASS. Χωρίς RVV unrolls ή FPGA εκτέλεση.
