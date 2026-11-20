connect -url tcp:127.0.0.1:3121
after 500
targets -set -filter {name =~ "PSU"}
mwr -force -bin -file {/home/stavros/pluto_work/conv/minivggnet/_shared/dweights/packed_full_batch/fpga_single_sweep/board_runs/g0007/payload.bin} 0x4E000000 16538
disconnect
