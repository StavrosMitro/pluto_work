"""Older conv1_2/conv2_2 winners: preserve assembly and remove batch cache loops."""
from pathlib import Path
import re,json,math,shutil
import dense
from operators import remove_loop
ROOT=dense.ROOT;HERE=dense.HERE
BASE=ROOT/'conv/tilemind_prepared_20261113_baseline_sources'
def untile(code,op):
 changes=[]
 if op=='dinput':
  m=re.search(r'for \(t2 = 0; t2 <= \d+; t2\+\+\)\s*\{',code);assert m
  point=re.search(r'for \((t\d+) = (\d+) \* t2;',code);assert point
  T=int(point[2])
  code,count=re.subn(r'min\(31, \('+str(T)+r' \* t2\) \+ '+str(T-1)+r'\)', '31',code);assert count>=1
  code=code.replace(str(T)+' * t2','0')
  code=remove_loop(code,r'for \(t2 = 0; t2 <= \d+; t2\+\+\)\s*\{');changes=['Removed N cache loop, preserved output/register-unroll loops and assembly']
 elif op=='dweights':
  if '#define DW_TN ' in code:
   code,n=re.subn(r'#define DW_TN \d+','#define DW_TN 32',code);assert n==1;changes=['Full-batch packing panel DW_TN=32; unchanged GEMM blocking']
  elif re.search(r'for \(nb =',code):
   pattern=r'for \(n = \d+ \* nb; n <= min\(31, \(?\d+ \* nb\)? \+ \d+\); n\+\+\)'
   code,count=re.subn(pattern,'for (n = 0; n <= 31; n++)',code)
   assert count>=1,'Unsupported n panel loop'
   code=remove_loop(code,r'for \(nb = 0; nb <= \d+; nb\+\+\)\s*\{')
   # nb also guards first-panel accumulator seeds in the NHWC packets.
   # With one full reduction panel those guards must be true, including tails.
   def declaration(match):
    names=[v.strip() for v in match[1].split(',') if v.strip()!='nb']
    return 'int '+', '.join(names)+';'
   code=re.sub(r'\bint ([A-Za-z_][A-Za-z_0-9, ]*);',declaration,code)
   code=re.sub(r'\bnb\b','0',code)
   assert not re.search(r'\bnb\b',code)
   changes=[f'Removed N cache loop; extended all {count} main/cleanup reduction loops to N=32; first-panel guards fixed to panel zero; same microkernel/unroll']
 return code,changes

def main():
 rows=[r for g in json.loads((ROOT/'conv/tilemind_prepared_20261113_baselines/group_plan.json').read_text()) for r in g['rows'] if r['bitstream']!='L4_V512']
 rows += [dict(r,bitstream='L4_V4096',lanes=4,profile_selection='Reuse VLEN4096 measured L2 profile; no prior L4 winner') for r in rows if r['bitstream']=='L2_V4096']
 plans=[];errors=[];ident=2000
 for row in rows:
  old=BASE/row['source'];case=json.loads((BASE/row['case']/'case.json').read_text());original=old.read_text()
  try:code,changes=untile(original,case['operation'])
  except Exception as e:errors.append(dict(case=row['case'],architecture=row['bitstream'],error=repr(e)));continue
  variants=[('untiled',code)]
  if changes:variants.append(('tiled_control',original))
  for variant,text in variants:
   d=HERE/'dense_sources'/str(ident);d.mkdir(parents=True,exist_ok=True)
   for p in old.parent.glob('*.h'):shutil.copyfile(p,d/p.name)
   dense.put(d,'kernel.c',text)
   for p in row.get('extra_sources',[]):shutil.copyfile(BASE/p,d/Path(p).name)
   prefix=dense.drivergen.driver(case).split('int main(void){')[0]
   alias='B' if case['layout']=='flat' and case['operation']!='dweights' else 'ONE' if case.get('kernel_batch')==1 else 'D'
   defines='\n'.join('#define '+v[2:].replace('=',' ',1) for v in row.get('extra_defines',[]))
   source='#ifdef NATIVE_REFERENCE\n#define FC_REFERENCE 1\n#endif\n'+prefix+'\nvoid initialize_data(int data){initialize(data);}\n#ifndef NATIVE_REFERENCE\n#define '+row.get('output_symbol','O')+' '+alias+'\n'+defines+'\n#include "kernel.c"\n'
   for extra in row.get('extra_sources',[]):source+='#include "'+Path(extra).name+'"\n'
   source+='\n#undef '+row.get('output_symbol','O')+'\n#endif\nvoid kernel(void){\n#ifdef NATIVE_REFERENCE\nreference(0);\n#else\n'
   source+=('for(int sample=0;sample<32;sample++){prepare(sample);'+row['entry']+'();dense_output(sample);}' if case.get('kernel_batch')==1 else 'prepare();'+row['entry']+'();dense_output();')
   source+='\n#endif\n}\nfloat observe(size_t i){return ((float*)D)[i];}\n'
   count=case['shape']['K']*case['shape']['C']*9 if case['operation']=='dweights' else 32*(case['shape']['C'] if case['operation']=='dinput' else case['shape']['K'])*case['shape']['H']**2
   dense.pack(d,source,count)
   plans.append(dict(comparison_id=ident,family='legacy_conv',case=row['case']+'_'+variant,logical_case=row['case'],architecture=row['bitstream'],directory=str(d.relative_to(ROOT)),outputs=count,untiled_source=str((d/'kernel.c').relative_to(ROOT)),untiled_sha256=dense.sha(d/'kernel.c'),row=row,original_source=str(old.relative_to(ROOT)),original_sha256=dense.sha(old),changes=changes,already_untiled=not changes,variant=variant,cache_tiling=variant=='tiled_control',historical_cycles=row.get('historical_cycles'),historical_timing_comparable=False));ident+=1
 (HERE/'LEGACY_PLAN.json').write_text(json.dumps(plans,indent=2)+'\n');(HERE/'LEGACY_ERRORS.json').write_text(json.dumps(errors,indent=2)+'\n');print('Legacy jobs',len(plans),'errors',len(errors));print(errors[:4])
if __name__=='__main__':main()
