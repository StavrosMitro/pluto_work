#!/usr/bin/env python3
import argparse,json,subprocess,tempfile
from pathlib import Path
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[5]
def main():
 p=argparse.ArgumentParser();p.add_argument('--layer',choices=['conv1_2','conv2_2'],required=True);a=p.parse_args()
 base=ROOT/f'conv/patched_pluto_flow/minivggnet/{a.layer}/dWeights/NCHW/history/packed_full_batch/n32_fp32'
 row=json.loads((base/'kernels/v1024/metadata.json').read_text())
 with tempfile.TemporaryDirectory(prefix='full_batch_native_') as d:
  exe=Path(d)/'test';flags=['-DDW_HOST=1','-DNO_PLUTO=1','-DENTRY='+row['entry']]+[f'-D{x}={row[x]}' for x in ['C','K','H','W']]
  subprocess.run(['gcc','-O3','-fno-fast-math','-ffp-contract=off',*flags,ROOT/row['source'],HERE.parent/'packed_tiled/check_native.c','-o',exe],check=True)
  expected=HERE.parent/'direct_gather/fpga_single_sweep/expected'/f'{a.layer}.bin'
  text=subprocess.check_output([exe,expected],text=True,timeout=300);assert text.count('PASS data=')==2
  report=dict(result='PASS',layer=a.layer,batch_tile=32,full_N32_datasets=2,oracles=['independent existing NumPy bytes','direct FP64 convolution'],source_sha256=row['rvv_sha256'],log=text)
  (base/'native_validation.json').write_text(json.dumps(report,indent=2)+'\n');print(a.layer,text.strip())
if __name__=='__main__':main()
