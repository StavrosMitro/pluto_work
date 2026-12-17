connect -url tcp:127.0.0.1:3121
after 1000
targets -set -filter {name =~ "PSU"}
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_142533_0f54b7/L4_V8192_nchwc_conv2_2_B32_dose_001_014_027_20261016_142533_0f54b7/dse_kernels.bin} 0x40017160 112
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_142533_0f54b7/L4_V8192_nchwc_conv2_2_B32_dose_001_014_027_20261016_142533_0f54b7/dse_kernels.readback.bin} 0x40017160 112
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_142533_0f54b7/L4_V8192_nchwc_conv2_2_B32_dose_001_014_027_20261016_142533_0f54b7/dse_kernels_count.bin} 0x400174E0 1
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_142533_0f54b7/L4_V8192_nchwc_conv2_2_B32_dose_001_014_027_20261016_142533_0f54b7/dse_kernels_count.readback.bin} 0x400174E0 1
disconnect
