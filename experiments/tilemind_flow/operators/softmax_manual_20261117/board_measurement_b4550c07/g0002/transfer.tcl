connect -url tcp:127.0.0.1:3121
after 500
targets -set -filter {name =~ "PSU"}
mwr -force -bin -file {/home/stavros/pluto_work/experiments/operators/softmax_manual_20261117/board_measurement_b4550c07/g0002/payload.bin} 0x4E000000 5611
disconnect
