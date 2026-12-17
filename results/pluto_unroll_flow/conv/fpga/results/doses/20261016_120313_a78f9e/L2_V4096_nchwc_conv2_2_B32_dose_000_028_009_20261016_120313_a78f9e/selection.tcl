connect -url tcp:127.0.0.1:3121
targets 5
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_120313_a78f9e/L2_V4096_nchwc_conv2_2_B32_dose_000_028_009_20261016_120313_a78f9e/dse_kernels.bin} 0x40017140 224
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_120313_a78f9e/L2_V4096_nchwc_conv2_2_B32_dose_000_028_009_20261016_120313_a78f9e/dse_kernels.readback.bin} 0x40017140 224
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_120313_a78f9e/L2_V4096_nchwc_conv2_2_B32_dose_000_028_009_20261016_120313_a78f9e/dse_kernels_count.bin} 0x400174C0 1
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_120313_a78f9e/L2_V4096_nchwc_conv2_2_B32_dose_000_028_009_20261016_120313_a78f9e/dse_kernels_count.readback.bin} 0x400174C0 1
disconnect
