# Slides preferred: 2 slides + 1 input vector load

Current spatial access policy: expose all three adjacent s taps and use one vector input load followed by two vfslide1down operations, each filled by a scalar input element. dW also loads the G vector; that independent operand is not part of the three shifted input loads being replaced.

Removed current-pool spatial ld alternatives whenever the same layout/LMUL has the sliding implementation. dInput3480 sources (previous5122); dW60 sources (previous126). New generation follows this rule, so pruned variants are not recreated.

Exceptions in the current implementations: NHWC vectorizes channels and does not use this spatial-slide pattern. Flat m8 retains ld: the current dInput pipeline reserves four operand groups and dW s3 requires three accumulators plus operand groups. These are current generator/register-budget limits, not a proof that every possible m8 sliding algorithm is impossible. No competing ld version remains for spatial m1/m2/m4.

Before.json retains parameter/metadata history only; removed.json records deletion of1708 redundant generated kernel directories after hash verification. Old comparison pools remain explicitly historical. No GEMM changes. No retained kernel arithmetic changed. One previously unsampled dW conv2_2 s3-slide kernel was checked natively/compiled to replace its removed ld sample; existing Spike specimens remain valid and are not rerun.
