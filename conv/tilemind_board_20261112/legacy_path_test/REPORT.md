# Existing path test — no rebuild

Same already-built tm0000 binary, fresh L4_V512, prior aligned prep script,
standard k4_app_poll.sh with 40 seconds for the full 4-kernel binary. Full
SD/DDR MD5 verification. No custom progress watchdog was used. Raw diagnostics
were read only after asserting reset at the end of the standard poll.

Outcome: TIMEOUT, sentinel DEADDEAD, trap_flag=0. Console contains the case
header only; no BEGIN or CASE. Final index=0, phase=32 (0x20), located after
O poisoning and before completing D poisoning. This is not a measured timeout
of a supplied kernel. It reproduces the pre-kernel problem with the old host
execution path; the custom watchdog alone does not explain it.

A separate preceding control used the unchanged previously successful Flat
forward conv1_2 separate binary on L4_V512 and the old execution path. Both
datasets passed with bad=0 (1895472 and 1893821 cycles). Evidence is in
../known_good_control/.

No global claim about hardware health follows from one smaller control; it
shows that the old deploy/run path still works for that binary. The new
4-kernel executable/harness needs build-side investigation before its captures
can enter a production sweep. No source kernel was compiled or modified for
this specific legacy-path test.
