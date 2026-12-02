#!/usr/bin/env python3
"""Build the original GEMM with N32 panels; verify no batch split in final run."""
import importlib.util,re
from pathlib import Path
HERE=Path(__file__).resolve().parent;SOURCE=HERE.parents[1]/'direct_gather/fpga_single_sweep/matched/prepare.py'
spec=importlib.util.spec_from_file_location('baseline_builder',SOURCE);b=importlib.util.module_from_spec(spec);spec.loader.exec_module(b)
b.HERE=HERE;b.ROOT=HERE.parents[6];b.SHARED=HERE.parents[1]/'direct_gather'
original_audit=b.audit;original_build=b.build
def audit(a,elf,row,binary):
 result=original_audit(a,elf,row,binary);syms=b.symbols(a,elf)
 for name,size in row['scratch_buffers'].items():
  address,actual=syms[name];assert actual==size and address%64==0
  assert result['bss_start']<=address and address+size<=result['bss_end']
 assert row['batch_tile']==32 and row['batch_panels']==1
 result['full_batch_scratch_buffers']=row['scratch_buffers'];result['full_batch_memory_audit_pass']=True
 return result
def build(a,row):
 result=original_build(a,row);log=(a.out_dir/'tasks'/result['image_key']/'spike_result.log').read_text()
 profile=re.findall(r'^PROFILE pack=(\d+) gemm=(\d+) combine=(\d+) panels=(\d+)$',log,re.M)
 assert len(profile)==1 and profile[0][3]=='1','Expected one full-batch packing/GEMM panel'
 result['single_full_batch_panel_validated']=True;b.save(result['manifest'],result);return result
b.audit=audit;b.build=build
if __name__=='__main__':b.main()
