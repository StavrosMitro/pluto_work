# Sampled review of backward RVV setup and reductions

Initial review on 2026-10-29, before generator changes. Its original JSON is
retained under `optimization/before/`. The subsequent
[implementation and validation](optimization/README.md) hoists invariant
configuration in the production generators and kernels. The review command
itself performs no FPGA access, compilation, or numerical kernel execution.

`python3 backward_setup_review/check_samples.py` inspects 11 source kernels:
the six retained dW Spike specimens, the NCHW conv2_2 kernel discussed in the
chat, and four retained dInput specimens. It reads six linked dW executables
and four dInput objects. Source/binary provenance is checked against retained
records where available. Results and exact source scopes are in
[summary.json](summary.json).

**A correct control scope is not a proof of minimum setup overhead.**

## Accumulators and horizontal reductions

- dInput: configure VL, zero independent output accumulators, perform the
  complete channel/filter reduction, then store. No repeated initialization,
  output reload, or horizontal sum was found inside the sampled MAC loops.
  Each lane is an independent output; horizontal reduction is not needed.
- NHWC dW: configure a channel strip; initialize accumulators on the first
  batch tile or load partial O on later tiles; perform the complete n/h/w
  reduction; store. The first-tile condition is outside the MAC loops.
  No horizontal reduction is needed because lanes are independent channels.
- NCHW/Flat dW: zero lane partial sums before n/h/spatial loops; accumulate
  throughout the batch tile; restore the initialized lane span, create one
  scalar zero seed in a dead input operand, then horizontally reduce each
  output accumulator and combine its partial result with O. Neither vector
  accumulator zeroing nor horizontal reductions are inside the MAC loops.
  Reusing the dead input operand means its scalar seed must be reinitialized
  after that operand was used for input data; this is not a redundant zero.
- Batch-tile partial-output updates are consistent with keeping nb outermost.
  Keeping all lane partial sums live across different output blocks would
  require a different schedule/storage strategy.

## Performance findings

### 1. Repeated configuration in spatial dW: confirmed in linked code

All four linked spatial dW specimens retain one `vsetvli` in their selected
innermost vector-MAC loop. Both linked NHWC specimens have zero configurations,
accumulator zeros, and horizontal reductions in that selected inner loop.
The loop interval heuristic and instruction counts are recorded in the JSON;
it is not a full control-flow proof.

Example: `nchw_conv1_2_n16/k1c2r1s3_n1_m4_sl` has six vector FMAs and one
configuration instruction in its main spatial strip loop. Q=32 and the
smallest current VLEN=256 already gives e32/m4 VLMAX=32. VL is therefore
always 32 in this kernel on the current targets. Its repeated strip
configuration and the final VL restore do not change VL or VTYPE.

Its source executes 32*(32/2)*3*16*32 = **786,432 strip configurations**
per invocation. The user-discussed conv2_2 N16 m2 Uk1/Uc2/Ur1/Us3/Un2
kernel executes 64*(64/2)*3*16*16 = **1,572,864 strip configurations**
when each Q=16 row fits in one vector (including VLEN256/e32/m2).
These are control-flow instruction counts, not measured extra cycles.

### 2. Invariant VL permits hoisting beyond the generic strip header

For the sampled full-axis NCHW/NHWC kernels, Q or C is 16, 32, or 64.
With the current power-of-two VLMAX values, either the axis fits in a single
vector or divides exactly into full vectors. No shorter final strip changes
VL. Each individual kernel also keeps the same SEW, LMUL and tail policy.

After accounting for calls such as initial memset and ensuring no other code
changes vector configuration, VL can be established once and reused across
the output loops. Strip loops can still advance dynamically by the returned
VL. This applies to dInput and NHWC dW as well as spatial NCHW dW. Their
current placement is outside the complete MAC reduction where appropriate,
but it still repeats configuration for subsequent identical output strips.

### 3. Flat needs separate treatment of genuinely changing VL

Flat spans are 1088 or 288. Some span/VLMAX combinations require different
VL values across the stream. Spatial dW accumulators survive those strips,
so `tu` preserves lane partial sums and the final sum must cover the largest
used lane span. Removing the final restore unconditionally can lose sums.
Before the next output block is zeroed, the required initialization span
must also be active. A source assignment such as `vl = vl_acc` changes a C
variable, not the hardware VL.

When a Flat span fits in one vector, or consists entirely of equal full
chunks on a chosen target, the repeated configurations can also be avoided.
The sampled Flat conv2_2 m8 kernel at VLEN4096 has VLMAX1024 and span288:
all its strips have VL288, although the linked loop still sets VL repeatedly.

For general Flat strip mining, moving strip outside n/h is another possible
optimization. It changes scheduling/cache traversal and can change floating
point addition order, so it needs a separate sampled validation. No static
full/tail duplication is needed or proposed.

### 4. Small setup opportunities outside the MAC loops

- Spatial dW initially queries physical VLMAX and conditionally caps it. A
  direct setup using the stream AVL may simplify this, but its returned
  first-chunk VL must become the initialized/reduced span consistently.
- Spatial dW zero-fills O before the first tile and later uses `O += partial`
  even for that first tile. Assigning the first tile's result directly could
  remove that prefill and the first partial-O read. The distinction belongs
  outside the MAC loop. NHWC already initializes the first tile in registers.

## Recommended order of subsequent changes

1. Hoist invariant configuration while retaining the current loop order and
   the dynamic returned-VL step, starting with NCHW/NHWC.
2. Treat Flat combinations that have constant VL separately from those that
   genuinely change VL; preserve `tu` and the accumulator initialization span.
3. Remove avoidable first-tile spatial O initialization/read work if worthwhile.
4. Sample numerical and linked-assembly checks after actual generator changes.

This review establishes no correctness failure in the sampled placement.
It does establish avoidable setup instructions; it does not quantify their
FPGA cycle cost. im2col/GEMM internals were outside this direct-kernel sample.
