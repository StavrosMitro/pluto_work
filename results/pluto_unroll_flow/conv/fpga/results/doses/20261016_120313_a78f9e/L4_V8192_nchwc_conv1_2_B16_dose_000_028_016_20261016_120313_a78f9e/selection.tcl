connect -url tcp:127.0.0.1:3121
targets 5
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_120313_a78f9e/L4_V8192_nchwc_conv1_2_B16_dose_000_028_016_20261016_120313_a78f9e/dse_kernels.bin} 0x40018BC0 224
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_120313_a78f9e/L4_V8192_nchwc_conv1_2_B16_dose_000_028_016_20261016_120313_a78f9e/dse_kernels.readback.bin} 0x40018BC0 224
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_120313_a78f9e/L4_V8192_nchwc_conv1_2_B16_dose_000_028_016_20261016_120313_a78f9e/dse_kernels_count.bin} 0x40018F40 1
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_120313_a78f9e/L4_V8192_nchwc_conv1_2_B16_dose_000_028_016_20261016_120313_a78f9e/dse_kernels_count.readback.bin} 0x40018F40 1
disconnect
