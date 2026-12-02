import fcntl,sys,pathlib
sys.path.insert(0,str(pathlib.Path(__file__).resolve().parent))
import retry_split_incomplete as io
io.mark=lambda t:'echo; echo "'+t[:len(t)//2]+'""'+t[len(t)//2:]+'"'
lock=open('/home/stavros/pluto_work/results/pluto_unroll_flow/conv/fpga/logs/FPGA_CONTROLLER.lock','a');fcntl.flock(lock,fcntl.LOCK_EX|fcntl.LOCK_NB)
for c in ['df -h /mnt/sd','du -sm /mnt/sd/* 2>/dev/null | sort -n | tail -n 20','du -sm /mnt/sd/conv/* 2>/dev/null | sort -n | tail -n 25']:
 print(io.step(c,120),flush=True)
