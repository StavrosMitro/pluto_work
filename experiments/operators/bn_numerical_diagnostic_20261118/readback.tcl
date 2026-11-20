connect -url tcp:127.0.0.1:3121
targets 5
mrd -force -bin -file /tmp/bn_actual.bin 0x4008c200 35328
mrd -force -bin -file /tmp/bn_expected.bin 0x40003a00 35328
disconnect
