import sys,json,subprocess,hashlib,re,tarfile,fcntl
from pathlib import Path
ROOT=Path('/home/stavros/pluto_work');BASE=Path('/home/stavros/pluto_work/conv/flat_correction');HERE=Path(__file__).resolve().parent;OUT=HERE/'board_run';OUT.mkdir(exist_ok=True)
sys.path.insert(0,str(BASE));import retry_split_incomplete as io
io.mark=lambda t:'echo; echo "'+t[:len(t)//2]+'""'+t[len(t)//2:]+'"'
def step(c,t=30):return io.step('echo; '+c,t)
def call(args,name,timeout=120):
 with (OUT/name).open('w') as f:subprocess.run(list(map(str,args)),stdout=f,stderr=subprocess.STDOUT,check=True,timeout=timeout)
def md5(p):return hashlib.md5(p.read_bytes()).hexdigest()
lock=(ROOT/'results/conv/fpga/logs/FPGA_CONTROLLER.lock').open('a');fcntl.flock(lock,fcntl.LOCK_EX|fcntl.LOCK_NB)
rows=json.loads((HERE/'source_rows.json').read_text());row=rows[0];binary=HERE/'study.bin'
report={'phase':'deploying','source_rows':rows,'binary_sha256':hashlib.sha256(binary.read_bytes()).hexdigest(),'dataset_count':1,'kernel_count':1,'bitstream':'L4_V2048','prepared_driver':'/home/stavros/pluto_work/conv/tilemind_prepared_20261113/cases/conv2_1_flat_dweights/driver.c','driver_change':'Outer loop selects four kernels; FPGA executes dataset0 once per kernel; native reference uses unmodified original driver','new_kernel_generation':False}
def save():
 (OUT/'status.json').write_text(json.dumps(report,indent=2))
 if report.get('phase')=='finished':
  subprocess.run([sys.executable,str(BASE/'report_groups.py')],check=True)
  subprocess.run([sys.executable,str(BASE/'clean_build_intermediates.py')],check=True)
save()
try:
 call([sys.executable,BASE/'ensure_xilinx_servers.py'],'servers.log',90);call(['bash',BASE/'board_helper.sh','console'],'console.log',30)
 r=step('stty -echo; mkdir -p /mnt/sd; mountpoint -q /mnt/sd || mount -t vfat /dev/mmcblk0p1 /mnt/sd; test -d /sys/class/gpio/gpio412 || echo 412 > /sys/class/gpio/export; echo out > /sys/class/gpio/gpio412/direction; echo 1 > /sys/class/gpio/gpio412/value; cat /proc/iomem')
 for a,b in re.findall(r'^([0-9a-f]+)-([0-9a-f]+) : System RAM$',r,re.M):assert not(int(a,16)<0x4f000000 and int(b,16)>=0x4e000000)
 helper=ROOT/'experiments/fpga/memread'
 if md5(helper) not in step('md5sum /tmp/conv_memread 2>/dev/null'):
  step(': > /tmp/conv_memread');data=helper.read_bytes()
  for i in range(0,len(data),40):step("printf '"+''.join('\\\\%03o'%v for v in data[i:i+40])+"' >> /tmp/conv_memread")
  assert md5(helper) in step('md5sum /tmp/conv_memread');step('chmod 700 /tmp/conv_memread')
 with tarfile.open(OUT/'package.tar.gz','w:gz') as tar:tar.add(binary,arcname='study.bin')
 data=(OUT/'package.tar.gz').read_bytes();assert len(data)<12<<20
 payload=OUT/'payload.bin';payload.write_bytes(data+bytes(-len(data)%4));tcl=OUT/'transfer.tcl'
 tcl.write_text(f'connect -url tcp:127.0.0.1:3121\nafter 500\ntargets -set -filter {{name =~ "PSU"}}\nmwr -force -bin -file {{{payload}}} 0x4E000000 {payload.stat().st_size//4}\ndisconnect\n')
 call(['/tools/Xilinx/Vivado_Lab/2021.1/bin/xsdb','-no-ini',tcl],'transfer.log',180)
 step(f'/tmp/conv_memread 0x4E000000 {len(data)} > /tmp/four2048.tar.gz',60)
 remote='/mnt/sd/conv/diagnostic_id2402'
 r=step(f'mkdir -p {remote}; tar -xzf /tmp/four2048.tar.gz -C {remote}; echo EXTRACT=$?; sync',90);assert '\nEXTRACT=0\n' in r
 if __import__('os').environ.get('PROGRAM_PL')=='1':call(['bash',BASE/'board_helper.sh','program','L4_V2048'],'program.log')
 r=step(f'sh /mnt/sd/conv/k4_app_prep_aligned.sh {remote}/study.bin > /tmp/four_prep 2>&1; grep -E "LOAD_EXIT|K4_APP_PREP_DONE|FATAL" /tmp/four_prep; echo RESET=$(cat /sys/class/gpio/gpio412/value)',90);assert 'LOAD_EXIT=0 ' in r and '\nRESET=1\n' in r
 reads=[f'/tmp/conv_memread 0x{0x40000000+offset:X} {min(16<<20,binary.stat().st_size-offset)}' for offset in range(0,binary.stat().st_size,16<<20)]
 step('devmem 0x50000050 32 0')
 report['phase']='running';save()
 r=step('sh /mnt/sd/k4_app_poll.sh 8; echo 1 > /sys/class/gpio/gpio412/value; /mnt/sd/conv/condump',80);(OUT/'result.txt').write_text(r);assert 'POLL_DONE' in r
 if 'still running/hung' not in r:
  capture=OUT/'dump.tcl';capture.write_text('connect -url tcp:127.0.0.1:3121\nafter 500\ntargets -set -filter {name =~ \"PSU\"}\nmrd -force -bin -file {'+str(OUT/'actual.bin')+'} 0x%x %d\ndisconnect\n' % (1075177088,18432));call(['/tools/Xilinx/Vivado_Lab/2021.1/bin/xsdb','-no-ini',capture],'dump.log',180)
 values=re.findall(r'^RESULT kernel=(\d+) data=(\d+) total=(\d+) outputs=(\d+) bad=(\d+)$',r,re.M)
 report['result']='TIMEOUT' if 'still running/hung' in r else 'PASS' if 'CHECK PASS' in r and len(values)==1 and {v[0] for v in values}=={'0'} and all(v[4]=='0' for v in values) else 'FAIL_OR_INCOMPLETE';report['values']=values;report['phase']='finished';save();print(r);print('FOUR_V2048',report['result'])
except BaseException as e:report.update(phase='error',error=repr(e));save();raise
