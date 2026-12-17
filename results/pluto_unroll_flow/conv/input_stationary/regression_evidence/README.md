# Tail regression found during preparation

These files record an intentionally retained FAILED host-model check before the fix.
They are not current kernels and must not be deployed.

Two faults: (1) iterator mutation through ++ was missing from the invariant-input proof;
(2) loop interchange must not move a state-carrying `for (; i<=end; i++)` cleanup loop
inside a SIMD strip. Its iterator would be consumed by the first strip only.

Fix: account for every For iterator/++ mutation and leave cleanup loops in their original scope.
The current full host validation is the acceptance gate for all deployable sources.

`host_inline_model.py` is an exception: it is the CORRECT earlier scalar RVV model,
retained to reconstruct the exact hashes of already successful native checks after
the host compiler optimization. It is not a failing FPGA kernel.
