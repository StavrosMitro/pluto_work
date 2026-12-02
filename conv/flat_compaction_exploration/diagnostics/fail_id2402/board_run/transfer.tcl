connect -url tcp:127.0.0.1:3121
after 500
targets -set -filter {name =~ "PSU"}
mwr -force -bin -file {/home/stavros/pluto_work/conv/flat_correction/diagnostics/fail_id2402/board_run/payload.bin} 0x4E000000 6350
disconnect
