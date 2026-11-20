#!/usr/bin/env python3
"""Same measurement executable/runtime for tiled and untiled direct gather."""
import importlib.util
from pathlib import Path
HERE=Path(__file__).resolve().parent;SOURCE=HERE.parents[1]/'direct_gather/fpga_single_sweep/matched/prepare.py'
spec=importlib.util.spec_from_file_location('paired_builder',SOURCE);b=importlib.util.module_from_spec(spec);spec.loader.exec_module(b)
b.HERE=HERE;b.ROOT=HERE.parents[5];b.SHARED=HERE.parents[1]/'direct_gather'
original=b.audit
def audit(a,elf,row,binary):
 result=original(a,elf,row,binary);syms=b.symbols(a,elf)
 assert not {'packed_a','packed_b','packed_partial','dw_a','dw_b','dw_partial'}.intersection(syms)
 result['no_packed_workspace']=True
 result['cache_tiling']=row['cache_tiling']
 return result
b.audit=audit
if __name__=='__main__':b.main()
