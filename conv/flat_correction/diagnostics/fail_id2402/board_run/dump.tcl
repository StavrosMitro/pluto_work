connect -url tcp:127.0.0.1:3121
after 500
targets -set -filter {name =~ "PSU"}
mrd -force -bin -file {/home/stavros/pluto_work/conv/flat_correction/diagnostics/fail_id2402/board_run/actual.bin} 0x4015e680 18432
disconnect
