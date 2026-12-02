import fcntl,glob,json,pathlib,sys
sys.path.insert(0,str(pathlib.Path(__file__).resolve().parent))
import retry_split_incomplete as io
io.mark=lambda t:'echo; echo "'+t[:len(t)//2]+'""'+t[len(t)//2:]+'"'
lock=open('/home/stavros/pluto_work/results/pluto_unroll_flow/conv/fpga/logs/FPGA_CONTROLLER.lock','a');fcntl.flock(lock,fcntl.LOCK_EX|fcntl.LOCK_NB)
ids=[]
for f in glob.glob('flat_compaction_exploration/next_stages/id*/FINAL.json'):
 d=json.load(open(f)); ids.append(int(d['id']))
for start in range(0,len(ids),8):
 paths=' '.join('/mnt/sd/conv/next_id%04d/study.bin'%i for i in ids[start:start+8])
 io.step('rm -f '+paths,60)
print('cleaned',len(ids),'completed staging files');print(io.step('sync; df -h /mnt/sd',60))
