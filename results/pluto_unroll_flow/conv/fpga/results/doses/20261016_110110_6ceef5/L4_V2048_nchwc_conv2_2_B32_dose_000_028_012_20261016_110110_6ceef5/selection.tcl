connect -url tcp:127.0.0.1:3121
targets 5
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_110110_6ceef5/L4_V2048_nchwc_conv2_2_B32_dose_000_028_012_20261016_110110_6ceef5/dse_kernels.bin} 0x40017140 224
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_110110_6ceef5/L4_V2048_nchwc_conv2_2_B32_dose_000_028_012_20261016_110110_6ceef5/dse_kernels.readback.bin} 0x40017140 224
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_110110_6ceef5/L4_V2048_nchwc_conv2_2_B32_dose_000_028_012_20261016_110110_6ceef5/dse_kernels_count.bin} 0x400174C0 1
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_110110_6ceef5/L4_V2048_nchwc_conv2_2_B32_dose_000_028_012_20261016_110110_6ceef5/dse_kernels_count.readback.bin} 0x400174C0 1
disconnect
