connect -url tcp:127.0.0.1:3121
targets 5
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_122701_73cb98/L2_V4096_flat_conv1_2_200_dose_012_050_029_20261016_122701_73cb98/dse_pluto_kernels.bin} 0x40077E98 600
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_122701_73cb98/L2_V4096_flat_conv1_2_200_dose_012_050_029_20261016_122701_73cb98/dse_pluto_kernels.readback.bin} 0x40077E98 600
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_122701_73cb98/L2_V4096_flat_conv1_2_200_dose_012_050_029_20261016_122701_73cb98/dse_pluto_kernels_count.bin} 0x40079E48 1
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_122701_73cb98/L2_V4096_flat_conv1_2_200_dose_012_050_029_20261016_122701_73cb98/dse_pluto_kernels_count.readback.bin} 0x40079E48 1
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_122701_73cb98/L2_V4096_flat_conv1_2_200_dose_012_050_029_20261016_122701_73cb98/dse_gen_kernels_count.bin} 0x40077E90 1
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_122701_73cb98/L2_V4096_flat_conv1_2_200_dose_012_050_029_20261016_122701_73cb98/dse_gen_kernels_count.readback.bin} 0x40077E90 1
disconnect
