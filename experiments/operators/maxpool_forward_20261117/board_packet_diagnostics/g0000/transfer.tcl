connect -url tcp:127.0.0.1:3121
after 500
targets -set -filter {name =~ "PSU"}
mwr -force -bin -file {/home/stavros/pluto_work/experiments/operators/maxpool_forward_20261117/board_packet_diagnostics/g0000/payload.bin} 0x4E000000 8740
disconnect
