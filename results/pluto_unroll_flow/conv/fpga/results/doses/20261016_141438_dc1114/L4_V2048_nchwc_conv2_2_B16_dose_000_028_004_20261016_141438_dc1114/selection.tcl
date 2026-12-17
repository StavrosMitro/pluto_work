connect -url tcp:127.0.0.1:3121
after 1000
targets -set -filter {name =~ "PSU"}
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_141438_dc1114/L4_V2048_nchwc_conv2_2_B16_dose_000_028_004_20261016_141438_dc1114/dse_kernels.bin} 0x400155E0 224
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_141438_dc1114/L4_V2048_nchwc_conv2_2_B16_dose_000_028_004_20261016_141438_dc1114/dse_kernels.readback.bin} 0x400155E0 224
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_141438_dc1114/L4_V2048_nchwc_conv2_2_B16_dose_000_028_004_20261016_141438_dc1114/dse_kernels_count.bin} 0x40015960 1
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_141438_dc1114/L4_V2048_nchwc_conv2_2_B16_dose_000_028_004_20261016_141438_dc1114/dse_kernels_count.readback.bin} 0x40015960 1
disconnect
