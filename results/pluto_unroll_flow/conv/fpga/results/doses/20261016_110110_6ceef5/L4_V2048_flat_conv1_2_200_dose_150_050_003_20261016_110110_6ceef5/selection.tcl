connect -url tcp:127.0.0.1:3121
targets 5
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_110110_6ceef5/L4_V2048_flat_conv1_2_200_dose_150_050_003_20261016_110110_6ceef5/dse_pluto_kernels.bin} 0x40077E98 228
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_110110_6ceef5/L4_V2048_flat_conv1_2_200_dose_150_050_003_20261016_110110_6ceef5/dse_pluto_kernels.readback.bin} 0x40077E98 228
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_110110_6ceef5/L4_V2048_flat_conv1_2_200_dose_150_050_003_20261016_110110_6ceef5/dse_pluto_kernels_count.bin} 0x40079E48 1
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_110110_6ceef5/L4_V2048_flat_conv1_2_200_dose_150_050_003_20261016_110110_6ceef5/dse_pluto_kernels_count.readback.bin} 0x40079E48 1
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_110110_6ceef5/L4_V2048_flat_conv1_2_200_dose_150_050_003_20261016_110110_6ceef5/dse_gen_kernels.bin} 0x400778C0 372
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_110110_6ceef5/L4_V2048_flat_conv1_2_200_dose_150_050_003_20261016_110110_6ceef5/dse_gen_kernels.readback.bin} 0x400778C0 372
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_110110_6ceef5/L4_V2048_flat_conv1_2_200_dose_150_050_003_20261016_110110_6ceef5/dse_gen_kernels_count.bin} 0x40077E90 1
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_110110_6ceef5/L4_V2048_flat_conv1_2_200_dose_150_050_003_20261016_110110_6ceef5/dse_gen_kernels_count.readback.bin} 0x40077E90 1
disconnect
