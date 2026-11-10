#!/bin/sh
# Loading only: preserve source bytes, pad the temporary copy to 16 bytes.
set -eu
[ "$(cat /sys/class/gpio/gpio412/value)" = 1 ] || exit 2
source_bin="$1"
size=$(wc -c < "$source_bin")
padding=$(( (16 - size % 16) % 16 ))
if [ "$padding" -eq 0 ]; then
    exec /mnt/sd/load "$source_bin"
fi
staging=/tmp/conv_load_aligned.bin
cp "$source_bin" "$staging"
dd if=/dev/zero bs=1 count="$padding" >> "$staging" 2>/dev/null
set +e
/mnt/sd/load "$staging"
result=$?
rm -f "$staging"
exit "$result"
