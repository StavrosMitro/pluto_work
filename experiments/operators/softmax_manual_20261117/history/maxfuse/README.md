# Direct Pluto maximal fusion attempt

Input: literal train.c cross_entropy_loss with only SCoP pragmas around the batch loop.

Command: see command.json. Flags: --pet --maxfuse --noparallel --noprevector --nounrolljam --debug.
No tiling, automatic RVV or algorithm rewrite was performed.

Result: exit code 1. PET reports `data dependent conditions not supported`,
then Pluto aborts on an assertion. No out.c/fused.c was produced.
See pluto.stderr.log and status.json. The original scalar.c is unchanged.
