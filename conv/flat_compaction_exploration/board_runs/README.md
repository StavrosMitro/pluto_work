# Flat correction FPGA measurements

The exact requested order is in `ordered_plan.json`: L4_V512, L2_V1024,
L4_V2048, L2_V4096; forward conv1_2/conv2_2 then dInput conv1_2/conv2_2;
separate followed by split. 32 binary executions, two datasets each.

Forward N=1; dInput N=32. The supplied binaries are unchanged and checked
against run_plan.json SHA256 before deployment. The compressed transfer and
each SD binary are MD5-verified. All results use the new padding + compute +
dense-output timing; no earlier measurements are imported.

Fresh PL at each separate/split pair. Reset and reload each binary. A 20-second
watchdog bounds the entire two-dataset executable, including setup/validation;
it does not assign a cycle value to an incomplete run. Core reset is asserted
before collecting console output. A timeout, trap or numerical failure stops
for inspection. There are no automatic class exclusions or retries.

Live state: `status.json`. Per-dataset measured cycles, output counts and bad
counts: `measurements.csv`. Original console logs: `NN_result.txt`, with
MD5-verified fetch logs. `STOP` requests a pause after the current execution.
Active worker log: `worker_retry.log`; `worker.log` records a pre-run helper
path error caused by the workspace reorganization. The local copies of server
and fetch helpers correct those paths without changing shared tools.
