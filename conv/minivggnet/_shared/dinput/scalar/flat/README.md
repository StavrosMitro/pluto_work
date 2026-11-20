# Flat dInput with loop coalescing and overcomputing

Adapted from the existing forward physical-stream representation in
`conv_nchw_stream.c` / `pluto_conv_flat_input.c`, with backward-data weights.
The spatial loop is manually coalesced before Pluto: t=h*(Q+2)+w.
Pluto does not perform this coalescing for us.

The scalar stream has P*(Q+2) outputs per channel, including two garbage
columns per row. All real outputs are compared against the same independent
original-weight scatter reference as NCHW/NHWC. Garbage outputs are computed,
but never treated as dX or used in the valid-output checksum. The two trailing
input guard elements must be allocated and zeroed for the last garbage positions.

For conv1_2(Q32), overcomputing is6.25%; for conv2_2(Q16),12.5%. This is the
arithmetic overhead, not a predicted performance penalty. Coalescing permits
strips spanning rows, which can improve vector utilization and amortize loop
control. A later RVV implementation must distinguish stream compute from
compaction (mask/vcompress or equivalent). Neither compaction timing nor FPGA
performance is claimed by scalar generation/validation.

The old layouts and manifests are retained separately. This family is included
in the paired skewed/non-skewed automatic-tiling stage for N16/32/64.
