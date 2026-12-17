connect -url tcp:127.0.0.1:3121
after 1000
targets -set -filter {name =~ "PSU"}
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_145642_578265/L2_V1024_flat_conv2_2_100_dose_050_050_009_20261016_145642_578265/dse_pluto_kernels.bin} 0x4005E330 396
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_145642_578265/L2_V1024_flat_conv2_2_100_dose_050_050_009_20261016_145642_578265/dse_pluto_kernels.readback.bin} 0x4005E330 396
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_145642_578265/L2_V1024_flat_conv2_2_100_dose_050_050_009_20261016_145642_578265/dse_pluto_kernels_count.bin} 0x4005F2C0 1
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_145642_578265/L2_V1024_flat_conv2_2_100_dose_050_050_009_20261016_145642_578265/dse_pluto_kernels_count.readback.bin} 0x4005F2C0 1
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_145642_578265/L2_V1024_flat_conv2_2_100_dose_050_050_009_20261016_145642_578265/dse_gen_kernels.bin} 0x4005DFF8 204
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_145642_578265/L2_V1024_flat_conv2_2_100_dose_050_050_009_20261016_145642_578265/dse_gen_kernels.readback.bin} 0x4005DFF8 204
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_145642_578265/L2_V1024_flat_conv2_2_100_dose_050_050_009_20261016_145642_578265/dse_gen_kernels_count.bin} 0x4005E328 1
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_145642_578265/L2_V1024_flat_conv2_2_100_dose_050_050_009_20261016_145642_578265/dse_gen_kernels_count.readback.bin} 0x4005E328 1
disconnect
