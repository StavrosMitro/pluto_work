#!/usr/bin/env python3
"""Bounded console recovery after an uncompleted diagnostic wrapper."""
from pathlib import Path
import fcntl,sys,subprocess,json
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[3]
sys.path.insert(0,str(ROOT/'tools/fpga'))
from probe_flat import board_step
lock=(ROOT/'results/pluto_unroll_flow/conv/fpga/logs/FPGA_CONTROLLER.lock').open('a');fcntl.flock(lock,fcntl.LOCK_EX|fcntl.LOCK_NB)
if '--reconnect' in sys.argv:
 log=ROOT/'results/pluto_unroll_flow/conv/fpga/logs/screen.log'
 with log.open('rb') as stream:
  stream.seek(max(0,log.stat().st_size-131072));(HERE/'console_before_reconnect.tail').write_bytes(stream.read())
 subprocess.run(['screen','-S','board','-X','quit'],check=True)
 subprocess.run(['bash',str(ROOT/'conv/flat_compaction_exploration/board_helper.sh'),'console'],check=True)
subprocess.run(['screen','-S','board','-X','stuff','\x03\r'],check=True)
try:
 setup=''
 if '--initialize' in sys.argv:
  setup='test -d /sys/class/gpio/gpio412 || echo 412 > /sys/class/gpio/export; echo out > /sys/class/gpio/gpio412/direction; mkdir -p /mnt/sd; mountpoint -q /mnt/sd || mount -t vfat /dev/mmcblk0p1 /mnt/sd; '
 result=board_step("echo; "+setup+"echo 1 > /sys/class/gpio/gpio412/value; stty -echo; printf 'BN_CONSOLE_%s\\n' 'RECOVERED'; echo RESET=$(cat /sys/class/gpio/gpio412/value); uname -r; ls /mnt/sd/conv/*memread* /tmp/conv_memread 2>/dev/null; printf 'BN_RECOVERY_%s\\n' 'DONE'\r",'BN_RECOVERY_DONE',20)
 (HERE/'console_recovery.log').write_text(result)
 print(result[-1800:])
finally:fcntl.flock(lock,fcntl.LOCK_UN);lock.close()
