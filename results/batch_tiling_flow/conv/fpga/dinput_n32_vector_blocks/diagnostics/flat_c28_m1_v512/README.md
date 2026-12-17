# One sampled Spike check of the FPGA kernel object

Flat conv1_2, N=32, Un=1, Uc=28, Uk=1, LMUL=1, VLEN=512.
The exact FPGA object was linked with the existing Spike driver/runtime.
All 1,048,576 outputs passed; the independent reference bytes match the FPGA reference.
This establishes sampled ISA-level correctness, not FPGA cycle counts or absence of RTL stalls.
