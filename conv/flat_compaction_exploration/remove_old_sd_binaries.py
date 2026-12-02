import fcntl,pathlib,sys
sys.path.insert(0,str(pathlib.Path(__file__).resolve().parent))
import retry_split_incomplete as io
io.mark=lambda t:'echo; echo "'+t[:len(t)//2]+'""'+t[len(t)//2:]+'"'
lock=open('/home/stavros/pluto_work/results/pluto_unroll_flow/conv/fpga/logs/FPGA_CONTROLLER.lock','a');fcntl.flock(lock,fcntl.LOCK_EX|fcntl.LOCK_NB)
for name in ('dinput_n32_single','dinput_n32_exhaustive','dinput_n32_vblocks','dinput_nhwc_taps','flat_correction_20261112','dinput_forward_unroll'):
 p='/mnt/sd/conv/'+name
 print(name,io.step("find "+p+" -type f -name '*.bin' -exec rm -f {} \\; ; echo DELETE_EXIT=$?",180),flush=True)
print('old groups',io.step("rm -f /mnt/sd/conv/groups_g*/study.bin; echo DELETE_EXIT=$?",90),flush=True)
print('root binaries',io.step("find /mnt/sd -maxdepth 1 -type f -name '*.bin' -exec rm -f {} \\; ; echo DELETE_EXIT=$?",90),flush=True)
print(io.step('sync; df -h /mnt/sd',90),flush=True)
