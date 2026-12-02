#!/usr/bin/env bash

# Locate the canonical workspace and resolve split source/build resources.
WORKSPACE="$(dirname "$(readlink -f "$0")")"
while [ ! -f "$WORKSPACE/.workspace-root" ] && [ ! -d "$WORKSPACE/.git" ]; do
  [ "$WORKSPACE" != / ] || exit 1
  WORKSPACE="$(dirname "$WORKSPACE")"
done
ws_path() { python3 "$WORKSPACE/lib/workspace_paths.py" path "$1"; }
ws_group() { python3 "$WORKSPACE/lib/workspace_paths.py" group "$1"; }
export WORKSPACE
export -f ws_path ws_group 2>/dev/null || true

# Host side: run the convolution test binaries on the ZCU102 (Cheshire + CVA6 +
# Ara), following run_in_Fpga.md. The SD card (with /mnt/sd/conv/ from the
# host copy) must be in the board, the board powered, and both USB cables
# (FT232H JTAG 0403:6014, CP2108 console 10c4:ea71) connected.
#
#   ./run_board.sh check                       find the console, open screen, mount the SD, check md5
#   ./run_board.sh run <tag> <name> [timeout]  program the FPGA with <tag>'s bitstream, run one binary
#   ./run_board.sh program <tag>              program only, for controlled diagnostic staging
#   ./run_board.sh all [tags...]               every binary on every bitstream (default: all six)
#
# <tag>: L2_V256 L2_V1024 L2_V4096 L4_V512 L4_V2048 L4_V8192 (FPUS = FP32
# vector FPU, LLC 2 MB; bitstreams/ holds md5-checked copies).
# The FPGA is reprogrammed before every run (run_in_Fpga.md, section 3).
# Each run's board output goes to logs/<tag>_<name>.board.txt; the full test
# output stays on the SD in /mnt/sd/conv/results/ (read it after the card
# comes back to the host).
set -u
HERE="$WORKSPACE/tools/fpga"
VIVADO=/tools/Xilinx/Vivado_Lab/2021.1/bin/vivado_lab
SESSION=board
LOG="$WORKSPACE/results/pluto_unroll_flow/conv/fpga/logs/screen.log"
mkdir -p "$WORKSPACE/results/pluto_unroll_flow/conv/fpga/logs"
NAMES="nchwc_conv1_2_B8 nchwc_conv1_2_B16 nchwc_conv1_2_B32 nchwc_conv2_2_B8 nchwc_conv2_2_B16 nchwc_conv2_2_B32 nchwc_conv2_2_B64 flat_conv1_2_200 nchw_conv1_2_200"
TAGS="L2_V256 L2_V1024 L2_V4096 L4_V512 L4_V2048 L4_V8192"

timeout_of() { case "$1" in flat_*|nchw_conv*) echo 3600 ;; *) echo 600 ;; esac; }

console_tty() { # the lowest-numbered CP2108 (10c4) node
  for n in $(ls /dev/ttyUSB* 2>/dev/null | sort -V); do
    p=$(readlink -f "/sys/class/tty/$(basename "$n")/device")
    while [ -n "$p" ] && [ "$p" != / ] && [ ! -e "$p/idVendor" ]; do p=$(dirname "$p"); done
    [ -e "$p/idVendor" ] && [ "$(cat "$p/idVendor")" = 10c4 ] && { echo "$n"; return; }
  done
}

send() { screen -S "$SESSION" -X stuff "$1$(printf '\r')"; sleep 1.1; }

wait_for() { # $1 = text in the screen log, $2 = timeout in s
  local t=0
  while [ $t -lt "$2" ]; do
    grep -q -- "$1" "$LOG" 2>/dev/null && return 0
    sleep 5; t=$((t + 5))
  done
  return 1
}

open_console() {
  lsusb | grep -qi 10c4:ea71 || { echo "console CP2108 (10c4:ea71) not on USB: reseat its cable"; exit 1; }
  lsusb | grep -qi 0403:6014 || { echo "JTAG FT232H (0403:6014) not on USB: reseat its cable"; exit 1; }
  if ! screen -ls | grep -q "\.$SESSION\b"; then
    tty=$(console_tty)
    [ -n "$tty" ] || { echo "no 10c4 tty node"; exit 1; }
    screen -dmS "$SESSION" "$tty" 115200
    echo "screen session '$SESSION' on $tty"
    sleep 1
  fi
  : > "$LOG"
  screen -S "$SESSION" -X logfile "$LOG"
  # UART helpers wait for markers in this file. screen's default 10-second
  # flush interval adds a delay to every host/board handshake.
  screen -S "$SESSION" -X logfile flush 1
  screen -S "$SESSION" -X log on
}

program() { # $1 = tag
  local bit
  bit=$(ls "$WORKSPACE/artifacts/conv/fpga/bitstreams/cheshire_top_xilinx_""$1"_LLC2M_FPUS_*.bit | tail -1)
  [ -f "$bit" ] || { echo "no bitstream for $1"; return 1; }
  cat > "$WORKSPACE/results/pluto_unroll_flow/conv/fpga/logs/prog.tcl" <<EOF
open_hw_manager
connect_hw_server
set t [lindex [get_hw_targets] 0]
open_hw_target \$t
set_property PARAM.FREQUENCY 15000000 \$t
set d [get_hw_devices xczu9_0]
current_hw_device \$d
set_property PROGRAM.FILE {$bit} \$d
program_hw_devices \$d
puts "PROGRAM_DONE"
close_hw_target
disconnect_hw_server
exit
EOF
  ( cd "$WORKSPACE/results/pluto_unroll_flow/conv/fpga/logs" && "$VIVADO" -mode batch -source "$WORKSPACE/results/pluto_unroll_flow/conv/fpga/logs/prog.tcl" -nojournal -nolog > "$(ws_path "$WORKSPACE/results/pluto_unroll_flow/conv/fpga/logs/program_$1.log")" 2>&1 )
  grep -q "End of startup status: HIGH" "$(ws_path "$WORKSPACE/results/pluto_unroll_flow/conv/fpga/logs/program_$1.log")" || { echo "programming $1 FAILED (logs/program_$1.log)"; return 1; }
  echo "FPGA programmed with $1 ($(basename "$bit"))"
}

check() {
  open_console
  send "umount -l /mnt/sd 2>/dev/null; mkdir -p /mnt/sd; mount -t vfat /dev/mmcblk0p1 /mnt/sd"
  send "cd /mnt/sd/conv && md5sum -c md5sums.txt; cd /"
  send "echo CHECK_DONE"
  wait_for CHECK_DONE 120 || { echo "the board did not answer (see $LOG)"; exit 1; }
  sleep 2
  grep -E "OK|FAILED|No such" "$LOG" | tail -12
}

run_one() { # $1 = tag, $2 = name, $3 = timeout
  program "$1" || return 1
  local mark=$(( $(wc -l < "$LOG") ))
  send "sh /mnt/sd/conv/conv_run.sh $2 $3 $1"
  if wait_for "RUN_END $1 $2" $(( $3 + 600 )); then
    sleep 2
    tail -n +"$mark" "$LOG" > "$(ws_path "$WORKSPACE/results/pluto_unroll_flow/conv/fpga/logs/$1_$2.board.txt")"
    grep -E "DONE after|still running|sentinel|^== " "$(ws_path "$WORKSPACE/results/pluto_unroll_flow/conv/fpga/logs/$1_$2.board.txt")" | sed "s/^/  $1 $2: /"
  else
    echo "  $1 $2: no RUN_END after $(( $3 + 600 )) s (see $LOG)"
    tail -n +"$mark" "$LOG" > "$(ws_path "$WORKSPACE/results/pluto_unroll_flow/conv/fpga/logs/$1_$2.board.txt")"
  fi
}

case "${1:-}" in
  console) open_console ;;
  check) check ;;
  program) open_console; program "$2" ;;
  run) open_console; run_one "$2" "$3" "${4:-$(timeout_of "$3")}" ;;
  all)
    shift
    open_console
    for tag in ${*:-$TAGS}; do
      for name in $NAMES; do
        run_one "$tag" "$name" "$(timeout_of "$name")"
      done
    done
    send "echo 1 > /sys/class/gpio/gpio412/value; sync"
    ;;
  *) sed -n '2,20p' "$0"; exit 1 ;;
esac
