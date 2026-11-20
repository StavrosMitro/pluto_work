connect -url tcp:127.0.0.1:3121
after 500
targets -set -filter {name =~ "PSU"}
mwr -force -bin -file {/home/stavros/pluto_work/conv/cache_order_probe_20261113/dweights/separate_binaries/stress_100/run_001/payload.bin} 0x4E000000 5259
disconnect
