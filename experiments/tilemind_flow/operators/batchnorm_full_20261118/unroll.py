#!/usr/bin/env python3
"""Register block only verified handwritten RVV; paired banks, ordered seeds."""
from pathlib import Path
import hashlib,json,re,subprocess,sys,math
HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[3];DEST=ROOT/'operators/tilemind_flow/minivggnet'
def cell(name,sub):
 m=re.match(r'(bn\d(?:_bn\d)?)_(NCHW|NC)_(forward|backward_full)$',name);return DEST/m[1]/('fwd' if m[3]=='forward' else 'bwd')/m[2]/sub
def simple_path(name):
 p=cell(name,'generated')/'simple.c';return p if p.exists() else cell(name,'rvv')/'simple.c'
sys.path.insert(0,str(ROOT/'conv/tilemind_flow/minivggnet/_shared/tilemind_suite'))
from blocking import useful_lmul
VLENS=(1024,2048,4096);FORMAT=Path.home()/'.vscode/extensions/ms-vscode.cpptools-1.35.6-linux-x64/LLVM/bin/clang-format'
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def asm(ins,inputs='',regs=()):return 'asm volatile(\n'+''.join(json.dumps(x+'\n\t')+'\n' for x in ins)+':\n: '+inputs+'\n: '+', '.join(json.dumps(x) for x in [*dict.fromkeys(regs),'memory'])+');\n'
def members(base,m):return ['v'+str(i) for i in range(base,base+m)]
def end_brace(text,start):
 level=0
 for i in range(start,len(text)):
  if text[i]=='{':level+=1
  elif text[i]=='}':
   level-=1
   if level==0:return i+1
 raise ValueError('Unclosed loop')
def red_group(S,vlen,requested):
 m=requested
 while True:
  q=S//min(S,vlen*m//32);reserved=4*m
  # Four distinct aligned seeds, two input groups per live chunk, product scratch.
  required=reserved+(3 if q==1 else 5)*m
  if required<=32:return m
  assert m>1
  m//=2

def seed_registers(m):
 assert 7*m<=32, 'Four aligned seeds plus operands cannot fit at this LMUL'
 return tuple(32-4*m+i*m for i in range(4))

def spatial_packet(kind,q,m):
 reserved=4*m if kind=='coupled' else 0
 cap=(32-reserved-m)//(4*m) if kind=='coupled' else 32//(4*m)
 width=min(2,max(1,(q+1)//2),max(1,cap));groups=[list(range(j,min(j+width,q))) for j in range(0,q,width)]
 banks=min(2,len(groups));scratch=2*banks*width*m;peak=scratch+(m+reserved if kind=='coupled' else 0);assert peak<=32
 text=f'/* Ping-pong banks, up to {width} chunks each. */\n'
 def load(g):
  code=''
  for k,j in enumerate(groups[g]):
   a=((g%2)*width+k)*2*m;b=a+m
   first='d_output' if kind=='coupled' else 'dxnorm'
   code+=asm([f'vle32.v v{a}, (%[a])',f'vle32.v v{b}, (%[b])'],f'[a] "r"(&{first}[n][c][s]+{j}*vl), [b] "r"(&x_norm[n][c][s]+{j}*vl)',members(a,m)+members(b,m))
  return code
 text+=load(0)
 for g,indices in enumerate(groups):
  if g+1<len(groups):text+=load(g+1)
  for k,j in enumerate(indices):
   a=((g%2)*width+k)*2*m;b=a+m
   if kind=='coupled':
    dg,db,s1,s2=seed_registers(m)
    ins=[f'vfmul.vv v{scratch}, v{b}, v{a}',f'vfredosum.vs v{dg}, v{scratch}, v{dg}',f'vfredosum.vs v{db}, v{a}, v{db}',f'vfmul.vf v{a}, v{a}, %[gamma]',f'vse32.v v{a}, (%[dst])',f'vfredosum.vs v{s1}, v{a}, v{s1}',f'vfmul.vv v{scratch}, v{a}, v{b}',f'vfredosum.vs v{s2}, v{scratch}, v{s2}']
    text+=asm(ins,f'[dst] "r"(&dxnorm[n][c][s]+{j}*vl), [gamma] "f"(gamma[c])',members(a,m)+members(scratch,m)+['v'+str(r) for r in range(32-reserved,32)])
   else:
    ins=[f'vfmul.vf v{b}, v{b}, %[s2]',f'vfadd.vf v{b}, v{b}, %[s1]',f'vfmul.vf v{b}, v{b}, %[inv_m]',f'vfsub.vv v{a}, v{a}, v{b}',f'vfmul.vf v{a}, v{a}, %[inverse]',f'vse32.v v{a}, (%[dst])']
    text+=asm(ins,f'[dst] "r"(&d_input[n][c][s]+{j}*vl), [s1] "f"(S1[c]), [s2] "f"(S2[c]), [inv_m] "f"(inv_m), [inverse] "f"(inv[c])',members(a,m)+members(b,m))
 return text,dict(unroll=q,lmul=m,bank_width=width,banks=banks,peak_registers=peak,seed_registers=list(seed_registers(m)) if kind=='coupled' else [],seed_reserved_registers=reserved)

def nc_feature_packet(q,m):
 width=min(2,max(1,(q+1)//2),max(1,(32//m-1)//2));groups=[list(range(j,min(j+width,q))) for j in range(0,q,width)];banks=min(2,len(groups));scratch=banks*width*m;peak=scratch+m;assert peak<=32
 def load(g):
  code=''
  for k,j in enumerate(groups[g]):
   reg=((g%2)*width+k)*m;code+=asm([f'vle32.v v{reg}, (%[src])'],f'[src] "r"(&input[0][c]+{j}*vl)',members(reg,m))
  return code
 text=load(0)
 for g,indices in enumerate(groups):
  if g+1<len(groups):text+=load(g+1)
  for k,j in enumerate(indices):
   r=((g%2)*width+k)*m;t=scratch
   ins=[f'vle32.v v{t}, (%[avg])',f'vfsub.vv v{r}, v{r}, v{t}',f'vle32.v v{t}, (%[inverse])',f'vfmul.vv v{r}, v{r}, v{t}',f'vse32.v v{r}, (%[norm])',f'vle32.v v{t}, (%[gamma])',f'vfmul.vv v{r}, v{r}, v{t}',f'vle32.v v{t}, (%[beta])',f'vfadd.vv v{r}, v{r}, v{t}',f'vse32.v v{r}, (%[dst])']
   text+=asm(ins,f'[avg] "r"(mean+c+{j}*vl), [inverse] "r"(inv+c+{j}*vl), [norm] "r"(&x_norm[0][c]+{j}*vl), [gamma] "r"(gamma+c+{j}*vl), [beta] "r"(beta+c+{j}*vl), [dst] "r"(&output[0][c]+{j}*vl)',members(r,m)+members(t,m))
 return text,dict(unroll=q,lmul=m,bank_width=width,banks=banks,peak_registers=peak)

def emit(row,vlen,m):
 source=simple_path(row['name']);text=source.read_text();phases=[];edits=[]
 if row['layout']=='NCHW':
  matches=list(re.finditer(r'for \(size_t s = 0; s < (\d+); s \+= vl\) \{',text));assert len(matches)==2
  red=red_group(row['S'],vlen,m);groups=[red,m]
  for match,kind,g in zip(matches,['coupled','d_input'],groups):
   S=int(match[1]);q=S//min(S,vlen*g//32);body,metadata=spatial_packet(kind,q,g)
   code='size_t s=0;\n'
   if q>1:code+=f'for(;s+{q}*vl<={S};s+={q}*vl){{\n'+body+'}\n'
   tail,_=spatial_packet(kind,1,g);code+=f'for(;s<{S};s+=vl){{\n'+tail+'}\n'
   edits.append((match.start(),end_brace(text,match.end()-1),code));phases.append(dict(metadata,loop=kind,span=S))
  for a,b,code in reversed(edits):text=text[:a]+code+text[b:]
  # Rewrite only seed initialization/extraction, never ordinary data registers.
  mapping=dict(zip((28,29,30,31),seed_registers(red)))
  def rewrite_seed_block(match):
   block=re.sub(r'\bv(28|29|30|31)\b',lambda reg:'v'+str(mapping[int(reg[1])]),match[0])
   if 'vfmv.s.f' in block:
    block=re.sub(r':\s*"v\d+".*?"memory"\);$',': '+', '.join(json.dumps('v'+str(r)) for r in range(32-4*red,32))+', "memory");',block,flags=re.S)
   return block
  text=re.sub(r'asm volatile\(.*?\);',lambda match:rewrite_seed_block(match) if 'vfmv.s.f' in match[0] or 'vfmv.f.s' in match[0] else match[0],text,flags=re.S)
  cfg=list(re.finditer(r'asm volatile\("vsetvli %0, %1, e32, m1, ta, ma"',text));assert len(cfg)==2
  for match,g in reversed(list(zip(cfg,groups))):text=text[:match.start()]+match[0].replace('e32, m1,',f'e32, m{g},')+text[match.end():]
 else:
  match=re.search(r'for \(size_t c = 0; c < 512; c \+= vl\) \{',text);assert match
  q=512//min(512,vlen*m//32);body,metadata=nc_feature_packet(q,m);code='size_t c=0;\n'
  if q>1:code+=f'for(;c+{q}*vl<=512;c+={q}*vl){{\n'+body+'}\n'
  tail,_=nc_feature_packet(1,m);code+='for(;c<512;c+=vl){\n'+tail+'}\n'
  text=text[:match.start()]+code+text[end_brace(text,match.end()-1):]
  cfg=list(re.finditer(r'asm volatile\("vsetvli %0, %1, e32, m1, ta, ma"',text));assert len(cfg)==3
  match=cfg[1];text=text[:match.start()]+match[0].replace('e32, m1,',f'e32, m{m},')+text[match.end():];phases=[dict(metadata,loop='first_sample_features',span=512)]
 return text,phases

def main():
 rows=[]
 for case in json.loads((HERE/'CASES.json').read_text()):
  simple=simple_path(case['name']);base=dict(case,kind='simple',source=str(simple.relative_to(ROOT)),source_sha256=sha(simple),lmul=1,vlens=list(VLENS),factors={});rows.append(base)
  if case['name']=='bn5_NC_backward_full':continue
  span=case['S'] if case['layout']=='NCHW' else 512
  for vlen in VLENS:
   for m in (1,2,4,8):
    if not useful_lmul(span,vlen,m):continue
    code,phases=emit(case,vlen,m);folder=cell(case['name'],'generated')/'unrolls'/f'v{vlen}_m{m}';folder.mkdir(parents=True,exist_ok=True);p=folder/'kernel.c';p.write_text(code);subprocess.run([FORMAT,'-style=LLVM','-i',p],check=True)
    row=dict(base,kind='unroll',source=str(p.relative_to(ROOT)),source_sha256=sha(p),simple_sha256=sha(simple),lmul=m,vlens=[vlen],phases=phases,factors={p['loop']:p['unroll'] for p in phases});rows.append(row);print(case['name'],vlen,m,row['factors'],flush=True)
 (HERE/'UNROLL_CATALOGUE.json').write_text(json.dumps(rows,indent=2)+'\n');plan=dict(sources=len(rows),unrolls=sum(r['kind']=='unroll' for r in rows),runs=sum(2 if v==4096 else 1 for r in rows for v in r['vlens']),excluded_bitstreams=['L4_V512'],policy='Full inner strip expansion; paired ping-pong banks, per-phase useful/feasible LMUL. Four ordered scalar seeds remain live for spatial backward. BN5 backward is already one batch SIMD strip at all selected VLENs, so no redundant variants.',cache_tiles_unchanged=True)
 (HERE/'UNROLL_PLAN.json').write_text(json.dumps(plan,indent=2)+'\n');print(plan,flush=True)
if __name__=='__main__':main()
