connect -url tcp:127.0.0.1:3121
after 1000
targets -set -filter {name =~ "PSU"}
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_145642_578265/L2_V1024_nchw_conv2_2_100_dose_000_050_010_20261016_145642_578265/dse_pluto_kernels.bin} 0x4004EEB8 540
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_145642_578265/L2_V1024_nchw_conv2_2_100_dose_000_050_010_20261016_145642_578265/dse_pluto_kernels.readback.bin} 0x4004EEB8 540
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_145642_578265/L2_V1024_nchw_conv2_2_100_dose_000_050_010_20261016_145642_578265/dse_pluto_kernels_count.bin} 0x4004F728 1
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_145642_578265/L2_V1024_nchw_conv2_2_100_dose_000_050_010_20261016_145642_578265/dse_pluto_kernels_count.readback.bin} 0x4004F728 1
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_145642_578265/L2_V1024_nchw_conv2_2_100_dose_000_050_010_20261016_145642_578265/dse_gen_kernels.bin} 0x4004E460 60
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_145642_578265/L2_V1024_nchw_conv2_2_100_dose_000_050_010_20261016_145642_578265/dse_gen_kernels.readback.bin} 0x4004E460 60
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_145642_578265/L2_V1024_nchw_conv2_2_100_dose_000_050_010_20261016_145642_578265/dse_gen_kernels_count.bin} 0x4004EEB0 1
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/results/doses/20261016_145642_578265/L2_V1024_nchw_conv2_2_100_dose_000_050_010_20261016_145642_578265/dse_gen_kernels_count.readback.bin} 0x4004EEB0 1
disconnect
