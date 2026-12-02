connect -url tcp:127.0.0.1:3121
after 500
targets -set -filter {name =~ "PSU"}
mwr -force -bin -file {/home/stavros/pluto_work/conv/minivggnet/_shared/dweights/direct_gather/fpga_single_sweep/retry20/board_runs/g0027/payload.bin} 0x4E000000 4591
disconnect
