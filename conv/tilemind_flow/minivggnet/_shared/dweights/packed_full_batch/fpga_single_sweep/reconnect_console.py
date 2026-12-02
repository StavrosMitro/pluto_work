#!/usr/bin/env python3
"""Reopen the existing UART after board power loss, under the board lock."""
import fcntl,subprocess,sys,time
from pathlib import Path
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[6]
with (ROOT/'results/pluto_unroll_flow/conv/fpga/logs/FPGA_CONTROLLER.lock').open('a') as lock:
 fcntl.flock(lock,fcntl.LOCK_EX|fcntl.LOCK_NB)
 subprocess.run(['screen','-S','board','-X','quit'],check=False)
 subprocess.run(['bash',str(ROOT/'conv/flat_compaction_exploration/board_helper.sh'),'console'],check=True)
 sys.path.insert(0,str(ROOT/'tools/fpga'));from probe_flat import board_step
 print(board_step('echo; echo UART_READY_20261116','UART_READY_20261116',15))
