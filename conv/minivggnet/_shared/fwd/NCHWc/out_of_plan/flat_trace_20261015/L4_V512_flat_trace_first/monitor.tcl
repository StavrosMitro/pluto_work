connect -url tcp:127.0.0.1:3121
targets 5
puts [mrd -force 0x50000090 4]
puts [mrd -force 0x5FFFF010]
disconnect
