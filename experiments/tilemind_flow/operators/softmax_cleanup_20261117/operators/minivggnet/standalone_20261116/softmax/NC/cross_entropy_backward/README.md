# softmax_NC_cross_entropy_backward

[scalar](scalar.c) · [tiled](tiled.c) · [simple RVV assembly](simple.c) · [provenance](provenance.json)

Native oracle + Spike VLEN512: PASS, 3 datasets. Both ABI compilations/machine audits PASS.

No register unrolling or FPGA execution. Host model is a separate validation artifact.
