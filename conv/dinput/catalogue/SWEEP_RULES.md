# Current dInput kernel rules

FP32; conv1_2/conv2_2; batches16/32/64; NCHW/Flat/NHWC.
Only batch is cache-tiled under the2 MiB logical footprint bound.
Full spatial r/s exposure (3x3); independent output blocking; Uk1/2/3/4/8.
Main output blocks use28–32 vector registers and at least75% coverage.
Useful LMUL1/2/4/8 combinations only. Prefer slides wherever feasible;
Flat m8 uses the register-budget loads fallback. NHWC uses channel buffering.
Keep the documented55 controls. Compile/check representative samples only.
Never program or execute on FPGA without an explicit user request.
