connect -url tcp:127.0.0.1:3121
after 1000
targets -set -filter {name =~ "PSU"}
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_144740_c164b9/L4_V2048_nchw_conv2_2_100_dose_000_050_002_20261016_144740_c164b9/dse_pluto_kernels.bin} 0x4004F2C8 540
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_144740_c164b9/L4_V2048_nchw_conv2_2_100_dose_000_050_002_20261016_144740_c164b9/dse_pluto_kernels.readback.bin} 0x4004F2C8 540
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_144740_c164b9/L4_V2048_nchw_conv2_2_100_dose_000_050_002_20261016_144740_c164b9/dse_pluto_kernels_count.bin} 0x4004FB38 1
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_144740_c164b9/L4_V2048_nchw_conv2_2_100_dose_000_050_002_20261016_144740_c164b9/dse_pluto_kernels_count.readback.bin} 0x4004FB38 1
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_144740_c164b9/L4_V2048_nchw_conv2_2_100_dose_000_050_002_20261016_144740_c164b9/dse_gen_kernels.bin} 0x4004E870 60
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_144740_c164b9/L4_V2048_nchw_conv2_2_100_dose_000_050_002_20261016_144740_c164b9/dse_gen_kernels.readback.bin} 0x4004E870 60
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_144740_c164b9/L4_V2048_nchw_conv2_2_100_dose_000_050_002_20261016_144740_c164b9/dse_gen_kernels_count.bin} 0x4004F2C0 1
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_144740_c164b9/L4_V2048_nchw_conv2_2_100_dose_000_050_002_20261016_144740_c164b9/dse_gen_kernels_count.readback.bin} 0x4004F2C0 1
disconnect
