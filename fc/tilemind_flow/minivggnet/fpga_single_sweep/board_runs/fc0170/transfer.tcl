connect -url tcp:127.0.0.1:3121
after 500
targets -set -filter {name =~ "PSU"}
mwr -force -bin -file {/home/stavros/pluto_work/fc/minivggnet/fpga_single_sweep/board_runs/fc0170/payload.bin} 0x4E000000 1476103
disconnect
