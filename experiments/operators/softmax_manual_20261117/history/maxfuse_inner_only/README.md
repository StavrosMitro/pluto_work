# Maxfuse of inner work only

The maximum-search loop and outer batch loop were removed in this diagnostic.
The p index was first retained as a function argument. All other calculations
were preserved. The original scalar.c is unchanged.

- input.c: p parameter, original p*units offsets. PET reports "not an access expression" and crashes.
- sample0/: specialize only the sample selection to p=0. Pluto returns 0, but emitted C has undeclared temporaries and omits the sum/softmax calculations. REJECTED.
- sample0_declarations_outside_scop/: same single sample, temporary declarations outside the SCoP; explicit --notile --nointratileopt for fusion-only. Emitted C compiles but still drops the sum and softmax assignment. REJECTED as non-equivalent. This is not usable fused Softmax.

Every directory retains input.c, command.json, raw output/logs and status.json.
No transformed code was installed as the active implementation.
