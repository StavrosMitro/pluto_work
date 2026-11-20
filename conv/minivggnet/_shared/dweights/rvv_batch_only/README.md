# Direct dWeights RVV, batch-only cache tiling

60 sources; 6 sampled host checks and 6 object audits PASS.

NCHW/Flat use lane-private vector accumulators and a final horizontal sum per batch tile. NCHW/NHWC configure their full power-of-two vector axis once per function and retain the returned-VL loop step. Flat retains dynamic tu strips and restores the initialized lane span before horizontal sums. Spatial variants use s3 and one input vector plus two scalar fills/slides per spatial chunk; no competing s1/s3 ld variants. Flat m8 retains ld because three accumulators plus operand groups do not fit the current generator budget. NHWC retains channel accumulators over n,h,w, without horizontal reduction. Original outer Pluto tile/output loops are retained by AST lowering. NHWC ld denotes channel-vector loads, without this spatial sliding opportunity. This initial set is not an exhaustive dW output/register-unroll sweep. No FPGA runs.
