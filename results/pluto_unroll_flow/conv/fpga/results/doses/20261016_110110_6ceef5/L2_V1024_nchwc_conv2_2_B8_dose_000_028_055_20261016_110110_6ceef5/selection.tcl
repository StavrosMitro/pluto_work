connect -url tcp:127.0.0.1:3121
targets 5
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_110110_6ceef5/L2_V1024_nchwc_conv2_2_B8_dose_000_028_055_20261016_110110_6ceef5/dse_kernels.bin} 0x40012AA0 224
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_110110_6ceef5/L2_V1024_nchwc_conv2_2_B8_dose_000_028_055_20261016_110110_6ceef5/dse_kernels.readback.bin} 0x40012AA0 224
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_110110_6ceef5/L2_V1024_nchwc_conv2_2_B8_dose_000_028_055_20261016_110110_6ceef5/dse_kernels_count.bin} 0x40012E20 1
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_110110_6ceef5/L2_V1024_nchwc_conv2_2_B8_dose_000_028_055_20261016_110110_6ceef5/dse_kernels_count.readback.bin} 0x40012E20 1
disconnect
