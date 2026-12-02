import re,json,hashlib,subprocess,difflib
from pathlib import Path
root=Path('/home/stavros/pluto_work');p=root/'conv/flat_compaction_exploration';out=p/'board_runs';results=[]
objdump='/home/stavros/ara/install/riscv-llvm/bin/llvm-objdump'
def body(s,name):
 start=re.search(r'void '+re.escape(name)+r'\(void\)\s*\{',s).end();depth=1;i=start
 while depth:
  depth+=(s[i]=='{')-(s[i]=='}');i+=1
 return s[start:i-1]
def instructions(text,name):
 match=re.search(r'^[0-9a-fA-F]+ <'+re.escape(name)+r'>:\s*\n(.*?)(?=^[0-9a-fA-F]+ <[A-Za-z_]|\Z)',text,re.M|re.S)
 if not match:return None
 vs=[]
 for line in match[1].splitlines():
  # Match the opcode, not bytes or an address operand. Scalar address register allocation is recorded separately.
  m=re.search(r'\b(v(?:setvli|setivli|le32\.v|se32\.v|fmacc\.vf|mv\.v\.i|fslide1down\.vf|slidedown\.vx))\b',line)
  if m:vs.append(m[1])
 return vs
for case in sorted((p/'cases/dinput').glob('*/*')):
 meta=json.loads((case/'metadata.json').read_text());old=(case/'original.c').read_text();new=(case/'separate.c').read_text()
 source=root/meta['source'];assert source.read_bytes()==(case/'original.c').read_bytes()
 fn=re.search(r'void (dp_\w+)\(void\)\s*\{',old)[1]
 a=body(old,fn);b=body(new,'compute')
 b=re.sub(r'\bB\b','O',b)
 # The only permitted body change is memory clobbers on vsetvli.
 b=re.sub(r'(asm volatile\("vsetvli[^\n]*?) : "memory"\);',r'\1);',b)
 same=a==b
 diff=''.join(difflib.unified_diff(a.splitlines(True),b.splitlines(True)))
 (out/(meta['layer']+'_'+meta['kernel']+'_source.diff')).write_text(diff)
 olddir=root/'artifacts/conv/fpga/dinput_n32_exhaustive/build'/('flat_'+meta['layer']+'_n32')/meta['kernel']
 od=subprocess.check_output([objdump,'--mattr=+v','-d','--no-show-raw-insn',str(olddir/(meta['kernel']+'.o'))],text=True)
 nd=(p/'build/fpga/dinput'/meta['layer']/meta['kernel']/'separate/disassembly.txt').read_text()
 oi=instructions(od,fn);ni=instructions(nd,'compute')
 results.append(dict(layer=meta['layer'],kernel=meta['kernel'],original_source=meta['source'],original_matches_production=True,
  body_equal_after_buffer_rename_and_vsetvli_memory_clobber=same,old_vector_instruction_count=len(oi) if oi else None,new_vector_instruction_count=len(ni) if ni else None,vector_opcode_sequence_equal=oi==ni if oi and ni else None,old_function=fn,source_body_diff=diff))
print(json.dumps(results,indent=2));(out/'DINPUT_CODE_COMPARISON.json').write_text(json.dumps(results,indent=2)+'\n')
