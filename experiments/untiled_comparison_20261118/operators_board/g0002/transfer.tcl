connect -url tcp:127.0.0.1:3121
after 500
targets -set -filter {name =~ "PSU"}
mwr -force -bin -file {/home/stavros/pluto_work/experiments/untiled_comparison_20261118/operators_board/g0002/payload.bin} 0x4E000000 375200
disconnect
