#!/usr/bin/env python3
"""Reuse the final-source builder, ABIs, runtime audits and Spike checks.
Adds explicit scratch-size audit for the materialized flow-selected panels.
"""
import importlib.util,json
from pathlib import Path
HERE=Path(__file__).resolve().parent
SOURCE=HERE.parents[1]/'direct_gather/fpga_single_sweep/matched/prepare.py'
spec=importlib.util.spec_from_file_location('shared_measurement_builder',SOURCE)
b=importlib.util.module_from_spec(spec);spec.loader.exec_module(b)
b.HERE=HERE;b.ROOT=HERE.parents[6];b.SHARED=HERE.parents[1]/'direct_gather'
original=b.audit
def audit(a,elf,row,binary):
 result=original(a,elf,row,binary);syms=b.symbols(a,elf)
 tk,tl,td=(row['tiles_original'][x] for x in ['k','l','d']);mp=16*((tk+15)//16);lp=2*((tl+1)//2)
 expected={'packed_a':4*mp*lp,'packed_b':4*(lp+1)*td,'packed_partial':4*mp*td}
 for name,size in expected.items():
  address,actual=syms[name];assert actual==size and address%128==0
  assert result['bss_start']<=address and address+actual<=result['bss_end']
 assert sum(expected.values())==row['actual_scratch_bytes']
 assert row['footprint_bytes']<=row['cache_budget_bytes']==2097152
 result['packed_scratch_buffers']=expected;result['packed_capacity_model_pass']=True
 return result
b.audit=audit
if __name__=='__main__':b.main()
