# Maximal fusion without the maximum-search loop

Only the i=1..units-1 maximum-search loop was removed in this diagnostic.
The max_val=preds[p*units] seed and all remaining code were retained.
The original scalar.c is unchanged. This is not a replacement Softmax.

PET + --maxfuse: exit code 1, "not an access expression", then segmentation fault.
No out.c produced. command.json and pluto.stderr.log preserve the exact run.

Clan fallback on identical input: syntax error at line 11, column 13 (local float declaration).
No output produced. See clan/.
