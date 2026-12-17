connect -url tcp:127.0.0.1:3121
targets 5
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_122701_73cb98/L4_V8192_flat_conv1_2_200_dose_156_041_019_20261016_122701_73cb98/dse_pluto_kernels.bin} 0x40077E98 144
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_122701_73cb98/L4_V8192_flat_conv1_2_200_dose_156_041_019_20261016_122701_73cb98/dse_pluto_kernels.readback.bin} 0x40077E98 144
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_122701_73cb98/L4_V8192_flat_conv1_2_200_dose_156_041_019_20261016_122701_73cb98/dse_pluto_kernels_count.bin} 0x40079E48 1
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_122701_73cb98/L4_V8192_flat_conv1_2_200_dose_156_041_019_20261016_122701_73cb98/dse_pluto_kernels_count.readback.bin} 0x40079E48 1
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_122701_73cb98/L4_V8192_flat_conv1_2_200_dose_156_041_019_20261016_122701_73cb98/dse_gen_kernels.bin} 0x400778C0 348
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_122701_73cb98/L4_V8192_flat_conv1_2_200_dose_156_041_019_20261016_122701_73cb98/dse_gen_kernels.readback.bin} 0x400778C0 348
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_122701_73cb98/L4_V8192_flat_conv1_2_200_dose_156_041_019_20261016_122701_73cb98/dse_gen_kernels_count.bin} 0x40077E90 1
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_122701_73cb98/L4_V8192_flat_conv1_2_200_dose_156_041_019_20261016_122701_73cb98/dse_gen_kernels_count.readback.bin} 0x40077E90 1
disconnect
