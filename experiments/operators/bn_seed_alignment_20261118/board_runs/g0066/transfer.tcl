connect -url tcp:127.0.0.1:3121
after 500
targets -set -filter {name =~ "PSU"}
mwr -force -bin -file {/home/stavros/pluto_work/experiments/operators/bn_seed_alignment_20261118/board_runs/g0066/payload.bin} 0x4E000000 375219
disconnect
