connect -url tcp:127.0.0.1:3121
targets 5
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/logs/probes/middle128.bin} 0x40223980 1536
mrd -force -bin -file {/home/stavros/pluto_work/conv/fpga/logs/probes/middle128.readback.bin} 0x40223980 1536
mwr -force 0x402283F0 128
mwr -force 0x40223978 0
puts [mrd -force 0x402283F0]
puts [mrd -force 0x40223978]
disconnect
