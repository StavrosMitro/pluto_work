#!/usr/bin/env python3
"""Read CP2108 UART channels after a power cycle; no programming or resets."""
import fcntl,os,select,subprocess,termios,time
from pathlib import Path
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[6]
with (ROOT/'results/pluto_unroll_flow/conv/fpga/logs/FPGA_CONTROLLER.lock').open('a') as lock:
 fcntl.flock(lock,fcntl.LOCK_EX|fcntl.LOCK_NB)
 subprocess.run(['screen','-S','board','-X','quit'],check=False)
 ports=[]
 for device in sorted(Path('/dev').glob('ttyUSB*')):
  parent=(Path('/sys/class/tty')/device.name/'device').resolve()
  while parent!=parent.parent and not (parent/'idVendor').exists():parent=parent.parent
  if not (parent/'idVendor').exists() or (parent/'idVendor').read_text().strip()!='10c4':continue
  fd=os.open(device,os.O_RDWR|os.O_NOCTTY|os.O_NONBLOCK)
  saved=termios.tcgetattr(fd);attrs=termios.tcgetattr(fd)
  attrs[0]=0;attrs[1]=0;attrs[2]=termios.CS8|termios.CREAD|termios.CLOCAL;attrs[3]=0
  attrs[4]=termios.B115200;attrs[5]=termios.B115200;attrs[6][termios.VMIN]=0;attrs[6][termios.VTIME]=0
  termios.tcsetattr(fd,termios.TCSANOW,attrs);ports.append((device,fd,saved,bytearray()))
 for device,fd,_,_ in ports:os.write(fd,b'\r')
 deadline=time.monotonic()+5
 while time.monotonic()<deadline:
  ready,_,_=select.select([p[1] for p in ports],[],[],0.2)
  for device,fd,_,data in ports:
   if fd in ready:
    try:data.extend(os.read(fd,8192))
    except BlockingIOError:pass
 for device,fd,saved,data in ports:
  print(str(device),repr(bytes(data)))
  termios.tcsetattr(fd,termios.TCSANOW,saved);os.close(fd)
