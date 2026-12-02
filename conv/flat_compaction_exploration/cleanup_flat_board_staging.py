import fcntl,glob,json,pathlib,sys
sys.path.insert(0,str(pathlib.Path(__file__).resolve().parent))
import retry_split_incomplete as io
io.mark=lambda t:'echo; echo "'+t[:len(t)//2]+'""'+t[len(t)//2:]+'"'
lock=open('/home/stavros/pluto_work/results/pluto_unroll_flow/conv/fpga/logs/FPGA_CONTROLLER.lock','a');fcntl.flock(lock,fcntl.LOCK_EX|fcntl.LOCK_NB)
ids=[]
for f in glob.glob('flat_compaction_exploration/single_sweep/g*/board_run/status.json'):
 try:
  d=json.load(open(f)); group=pathlib.Path(f).parents[1].name
  if d.get('phase')=='finished' and d.get('binary_sha256') and d.get('kernel_count')==1:ids.append(group)
 except (OSError,ValueError):pass
for start in range(0,len(ids),8):
 paths=' '.join('/mnt/sd/conv/groups_%s/study.bin'%i for i in ids[start:start+8]);io.step('rm -f '+paths,60)
print('completed staging candidates',len(ids)); print(io.step('sync; df -h /mnt/sd',60))
