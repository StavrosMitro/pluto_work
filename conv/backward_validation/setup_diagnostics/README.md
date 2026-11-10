# Resolved validation setup issues

The installed older Spike does not recognize a named Zvfh extension in --isa. Its supported rv64imafcv_zfh setting executes the actual tested FP16 vector instructions; the final suites pass. Native Clang14 rejects _Float16 for this host; the native GEMM model now uses GCC13. Actual RVV compilation uses the existing Ara Clang20 toolchain. The archived initial combined-invocation log concerns setup, not a remaining kernel mismatch. Final records are ../direct_summary.json and ../gemm_summary.json. No FPGA runs.
