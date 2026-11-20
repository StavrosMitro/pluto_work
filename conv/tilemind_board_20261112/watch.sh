#!/bin/sh
set -eu
result="$1"
last=''; age=0
# The host has already selected start_index and cleared diagnostics.
echo 0 > /sys/class/gpio/gpio412/value
while :; do
 index=$(devmem 0x50000060 32); phase=$(devmem 0x50000064 32)
 trap=$(devmem 0x50000050 32)
 key="$index:$phase"
 if [ "$key" != "$last" ]; then last="$key"; age=0; echo "PROGRESS index=$((index)) phase=$((phase))"; fi
 if [ "$((phase))" -eq 4 ]; then sleep 1; echo BINARY_DONE; break; fi
 if [ "$trap" = 0x7A7A7A7A ] || [ "$trap" = 0x7a7a7a7a ]; then echo BINARY_TRAP; break; fi
 limit=60
 [ "$((phase))" -ne 1 ] || limit=10
 if [ "$age" -ge "$limit" ]; then echo "BINARY_TIMEOUT index=$((index)) phase=$((phase))"; break; fi
 sleep 1; age=$((age+1))
done
echo 1 > /sys/class/gpio/gpio412/value
/mnt/sd/conv/condump > "$result"
sync
