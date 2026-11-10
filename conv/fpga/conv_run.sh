#!/bin/sh
# Board side (ZCU102 PS Linux): run one convolution test binary on CVA6/Ara and
# keep its output on the SD card. The FPGA must have been programmed just
# before (host side), as run_in_Fpga.md asks for every run.
#
#   sh /mnt/sd/conv/conv_run.sh <name> <timeout_s> <tag>
#     <name>  a binary /mnt/sd/conv/<name>.fpga.bin (e.g. nchwc_conv1_2_B16)
#     <tag>   the bitstream, e.g. L4_V2048 -> /mnt/sd/conv/results/<tag>_<name>.txt
#
# It checks the reset line, stages the binary (k4_app_prep.sh), runs it
# (k4_app_poll.sh), dumps registers and console with condump, parks the core
# in reset and prints a short summary.
NAME="$1"; WAIT="$2"; TAG="$3"
D=/mnt/sd/conv
BIN="$D/$NAME.fpga.bin"
OUT="$D/results/${TAG}_${NAME}.txt"
mkdir -p "$D/results"
echo "RUN_START $TAG $NAME"
[ -d /sys/class/gpio/gpio412 ] || echo 412 > /sys/class/gpio/export
echo out > /sys/class/gpio/gpio412/direction
echo "gpio412 direction: $(cat /sys/class/gpio/gpio412/direction)"
md5sum "$BIN"
sh /mnt/sd/k4_app_prep.sh "$BIN" > "$D/results/${TAG}_${NAME}.prep.txt" 2>&1
grep -E "LOAD_EXIT|K4_APP_PREP_DONE|FATAL" "$D/results/${TAG}_${NAME}.prep.txt"
sh /mnt/sd/k4_app_poll.sh "$WAIT"
# condump reads the console in one process; if it fails, the md's
# word-by-word k4_console.sh does the same, slower.
if ! "$D/condump" > "$OUT" 2> "$D/results/${TAG}_${NAME}.condump_err.txt"; then
  echo "condump failed, using k4_console.sh"
  { echo "sentinel $(devmem 0x5FFFF010)"; echo "bytes $(devmem 0x50000004)"; echo "trap_flag $(devmem 0x50000050)"
    sh /mnt/sd/k4_console.sh; } > "$OUT"
fi
echo 1 > /sys/class/gpio/gpio412/value
sync
head -6 "$OUT"
grep "^== " "$OUT" | tail -2
echo "RUN_END $TAG $NAME"
