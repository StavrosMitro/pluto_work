# conv/batch_tiling_flow

Batch tiling: κόβεται μόνο το batch, με μέγεθος από Python (closed form για 2 MiB), χειροκίνητο `tile.sizes` και Pluto με `--identity` (έτρεχε με το patched binary, που διαγράφηκε): dInput/dWeights conv1_2/conv2_2. Εδώ είναι και τα TSS (μοντέλο μεγεθών του patched Pluto) και τα fc v3.1.

- [`minivggnet/`](minivggnet/)
