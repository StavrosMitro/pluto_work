#!/usr/bin/env python3
import argparse,json,subprocess,tempfile
from pathlib import Path
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[5]
def main():
 p=argparse.ArgumentParser();p.add_argument('--layer',required=True);a=p.parse_args()
 base=ROOT/'conv/patched_pluto_flow/minivggnet'/a.layer/'dWeights/NCHW/history/packed_tiled/n32_fp32'
 row=json.loads((base/'kernels/v1024/metadata.json').read_text())
 with tempfile.TemporaryDirectory(prefix='packed_native_') as tmp:
  exe=Path(tmp)/'check';cmd=['gcc','-O3','-fno-fast-math','-ffp-contract=off','-DDW_HOST=1']+[f'-D{x}={row[x]}' for x in ['C','K','H','W']]+['-DENTRY='+row['entry'],str(ROOT/row['source']),str(base/'flow/pluto/out.c'),str(HERE/'check_native.c'),'-o',str(exe)]
  subprocess.run(cmd,check=True)
  expected=HERE.parent/'direct_gather/fpga_single_sweep/expected'/f'{a.layer}.bin'
  text=subprocess.check_output([exe,expected],text=True,timeout=300)
  assert text.count('PASS data=')==2
  report=dict(layer=a.layer,scalar_pluto_and_panel_lowering='PASS',full_batch_datasets=2,integer_oracle='previous independent NumPy bytes',second_oracle='direct FP64 convolution sum',output_poison_checked=True,source_sha256=row['rvv_sha256'],commands=[cmd],log=text)
  (base/'native_validation.json').write_text(json.dumps(report,indent=2)+'\n');print(a.layer,text.strip())
if __name__=='__main__':main()
