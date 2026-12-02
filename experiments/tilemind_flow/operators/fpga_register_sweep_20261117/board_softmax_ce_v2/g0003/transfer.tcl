connect -url tcp:127.0.0.1:3121
after 500
targets -set -filter {name =~ "PSU"}
mwr -force -bin -file {/home/stavros/pluto_work/experiments/operators/fpga_register_sweep_20261117/board_softmax_ce_v2/g0003/payload.bin} 0x4E000000 8420
disconnect
