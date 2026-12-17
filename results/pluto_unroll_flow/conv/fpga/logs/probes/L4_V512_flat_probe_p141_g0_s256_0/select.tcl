connect -url tcp:127.0.0.1:3121
targets 5
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/logs/probes/L4_V512_flat_probe_p141_g0_s256_0/dse_pluto_kernels.bin} 0x40223980 1692
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/logs/probes/L4_V512_flat_probe_p141_g0_s256_0/dse_pluto_kernels.readback.bin} 0x40223980 1692
disconnect
