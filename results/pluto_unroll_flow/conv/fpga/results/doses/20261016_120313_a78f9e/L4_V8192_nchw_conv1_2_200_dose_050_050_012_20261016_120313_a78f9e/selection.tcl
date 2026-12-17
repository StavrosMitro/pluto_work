connect -url tcp:127.0.0.1:3121
targets 5
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_120313_a78f9e/L4_V8192_nchw_conv1_2_200_dose_050_050_012_20261016_120313_a78f9e/dse_pluto_kernels.bin} 0x400827F8 576
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_120313_a78f9e/L4_V8192_nchw_conv1_2_200_dose_050_050_012_20261016_120313_a78f9e/dse_pluto_kernels.readback.bin} 0x400827F8 576
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_120313_a78f9e/L4_V8192_nchw_conv1_2_200_dose_050_050_012_20261016_120313_a78f9e/dse_pluto_kernels_count.bin} 0x40083A58 1
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_120313_a78f9e/L4_V8192_nchw_conv1_2_200_dose_050_050_012_20261016_120313_a78f9e/dse_pluto_kernels_count.readback.bin} 0x40083A58 1
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_120313_a78f9e/L4_V8192_nchw_conv1_2_200_dose_050_050_012_20261016_120313_a78f9e/dse_gen_kernels.bin} 0x400814D0 24
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_120313_a78f9e/L4_V8192_nchw_conv1_2_200_dose_050_050_012_20261016_120313_a78f9e/dse_gen_kernels.readback.bin} 0x400814D0 24
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_120313_a78f9e/L4_V8192_nchw_conv1_2_200_dose_050_050_012_20261016_120313_a78f9e/dse_gen_kernels_count.bin} 0x400827F0 1
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_120313_a78f9e/L4_V8192_nchw_conv1_2_200_dose_050_050_012_20261016_120313_a78f9e/dse_gen_kernels_count.readback.bin} 0x400827F0 1
disconnect
