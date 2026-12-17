connect -url tcp:127.0.0.1:3121
after 1000
targets -set -filter {name =~ "PSU"}
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_144740_c164b9/L4_V2048_flat_conv2_2_100_dose_000_050_000_20261016_144740_c164b9/dse_pluto_kernels.bin} 0x4005E740 600
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_144740_c164b9/L4_V2048_flat_conv2_2_100_dose_000_050_000_20261016_144740_c164b9/dse_pluto_kernels.readback.bin} 0x4005E740 600
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_144740_c164b9/L4_V2048_flat_conv2_2_100_dose_000_050_000_20261016_144740_c164b9/dse_pluto_kernels_count.bin} 0x4005F6D0 1
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_144740_c164b9/L4_V2048_flat_conv2_2_100_dose_000_050_000_20261016_144740_c164b9/dse_pluto_kernels_count.readback.bin} 0x4005F6D0 1
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_144740_c164b9/L4_V2048_flat_conv2_2_100_dose_000_050_000_20261016_144740_c164b9/dse_gen_kernels_count.bin} 0x4005E738 1
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_144740_c164b9/L4_V2048_flat_conv2_2_100_dose_000_050_000_20261016_144740_c164b9/dse_gen_kernels_count.readback.bin} 0x4005E738 1
disconnect
