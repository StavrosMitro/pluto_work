connect -url tcp:127.0.0.1:3121
after 1000
targets -set -filter {name =~ "PSU"}
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_142533_0f54b7/L4_V8192_nchwc_conv1_2_B16_dose_001_014_023_20261016_142533_0f54b7/dse_kernels.bin} 0x40018C60 112
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_142533_0f54b7/L4_V8192_nchwc_conv1_2_B16_dose_001_014_023_20261016_142533_0f54b7/dse_kernels.readback.bin} 0x40018C60 112
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_142533_0f54b7/L4_V8192_nchwc_conv1_2_B16_dose_001_014_023_20261016_142533_0f54b7/dse_kernels_count.bin} 0x40018FE0 1
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_142533_0f54b7/L4_V8192_nchwc_conv1_2_B16_dose_001_014_023_20261016_142533_0f54b7/dse_kernels_count.readback.bin} 0x40018FE0 1
disconnect
