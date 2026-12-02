connect -url tcp:127.0.0.1:3121
after 500
targets -set -filter {name =~ "PSU"}
mwr -force -bin -file {/home/stavros/pluto_work/conv/flat_correction/split_p2_measurements/board_runs/payload.bin} 0x4E000000 273037
disconnect
