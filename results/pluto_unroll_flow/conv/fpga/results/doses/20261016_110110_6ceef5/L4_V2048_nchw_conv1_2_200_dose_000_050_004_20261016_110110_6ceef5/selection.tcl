connect -url tcp:127.0.0.1:3121
targets 5
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_110110_6ceef5/L4_V2048_nchw_conv1_2_200_dose_000_050_004_20261016_110110_6ceef5/dse_pluto_kernels.bin} 0x400827F8 600
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_110110_6ceef5/L4_V2048_nchw_conv1_2_200_dose_000_050_004_20261016_110110_6ceef5/dse_pluto_kernels.readback.bin} 0x400827F8 600
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_110110_6ceef5/L4_V2048_nchw_conv1_2_200_dose_000_050_004_20261016_110110_6ceef5/dse_pluto_kernels_count.bin} 0x40083A58 1
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_110110_6ceef5/L4_V2048_nchw_conv1_2_200_dose_000_050_004_20261016_110110_6ceef5/dse_pluto_kernels_count.readback.bin} 0x40083A58 1
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_110110_6ceef5/L4_V2048_nchw_conv1_2_200_dose_000_050_004_20261016_110110_6ceef5/dse_gen_kernels_count.bin} 0x400827F0 1
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_110110_6ceef5/L4_V2048_nchw_conv1_2_200_dose_000_050_004_20261016_110110_6ceef5/dse_gen_kernels_count.readback.bin} 0x400827F0 1
disconnect
