# FC initial FPGA measurements

Scope: the 238 entries of `../../../fc/run_list.csv` for L2_V1024 and
L4_V2048, excluding Forward RAR. Forward PET and dWeights PET run on both;
dWeights RAR runs only on L2_V1024, where its 32-element SIMD axis fits m1.

The original generated FC kernel sources are compiled unchanged. The existing
FC test harness retains its integer reference, poisoned outputs, elementwise
checks, and kernel-only fence/rdcycle timing. Its FPGA copy adds progress stores
outside the measured interval and a start index for recovery after a timeout.

Three architecture-independent images serve five group/architecture runs.
Each group starts with fresh PL programming. The watchdog allows ten seconds
for each kernel, sampled once per second, and separately bounds initialization,
poisoning and validation at sixty seconds per phase. Progress uses reserved
DDR at 0x50000060/64; the recovery start index is at 0x50000070.
After a timeout the core is reset, partial results are saved, and the next
variant starts from a freshly programmed PL. Infrastructure/check-phase errors
stop the worker for inspection. A timeout is never recorded as a cycle result.

Deployment uses reserved PSU DDR staging, compressed transfer with MD5 checks,
and the existing temporary alignment wrapper. Loaded image MD5 is also checked
before execution. Existing shared loader scripts remain unchanged.

Live state: `status.json`; measurements: `measurements.csv`; worker log:
`worker.log`. Per-attempt folders retain programming logs, board logs and
MD5-verified result text. `images.json` records source hashes and binary MD5s.

The worker runs in a detached session and holds the shared FPGA controller
lock throughout build, deployment and execution.
