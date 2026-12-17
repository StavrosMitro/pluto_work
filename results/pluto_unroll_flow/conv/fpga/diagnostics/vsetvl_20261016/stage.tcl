connect -url tcp:127.0.0.1:3121
targets 5
mwr -force -bin -file {/home/stavros/pluto_work/conv/fpga/diagnostics/vsetvl_20261016/vl_select_diag.fpga.bin} 0x4E000000 3174
disconnect
