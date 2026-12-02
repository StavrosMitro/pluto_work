#!/usr/bin/env python3
"""Register-block only the four inner RVV loops of the hand-maintained simple.c.

Keep TileMind tiles, scalar phases, outer loops and ordered reduction arithmetic.
Full strip unroll with paired ping-pong input banks; no cross-phase product.
"""
from pathlib import Path
import hashlib
import json
import re
import subprocess
import sys

HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[3]
DEST=ROOT/'operators/tilemind_flow/minivggnet'
def cell(name,sub):return DEST/name/'fwd'/'NCHW'/sub
sys.path.insert(0,str(ROOT/'conv/tilemind_flow/minivggnet/_shared/tilemind_suite'))
from blocking import useful_lmul
VLENS=(1024,2048,4096)
FORMAT=Path.home()/'.vscode/extensions/ms-vscode.cpptools-1.35.6-linux-x64/LLVM/bin/clang-format'

def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def end_brace(text,start):
    level=0
    for i in range(start,len(text)):
        if text[i]=='{':level+=1
        elif text[i]=='}':
            level-=1
            if level==0:return i+1
    raise ValueError('Unclosed loop')

def asm(instructions,inputs='',regs=(),output=''):
    return 'asm volatile(\n'+''.join(json.dumps(i+'\n\t')+'\n' for i in instructions)+': '+output+'\n: '+inputs+'\n: '+', '.join(json.dumps(x) for x in [*dict.fromkeys(regs),'memory'])+');\n'

def members(base,m):return ['v'+str(i) for i in range(base,base+m)]
def group_for(span,vlen,requested):
    return max(m for m in (1,2,4,8) if m<=requested and useful_lmul(span,vlen,m))

def bank_width(kind,q,m):
    available=32//m-int(kind in ('sum','variance'))
    return min(2,max(1,(q+1)//2),max(1,available//2))

def packet(kind,q,m,addresses,channel):
    seed=32-m
    width=bank_width(kind,q,m)
    groups=[list(range(j,min(j+width,q))) for j in range(0,q,width)]
    text=f'/* Two alternating banks, up to {width} SIMD chunks per bank. */\n'
    def load(g):
        code=''
        for slot,j in enumerate(groups[g]):
            reg=((g%2)*width+slot)*m
            code+=asm([f'vle32.v v{reg}, (%[src])'],f'[src] "r"({addresses["src"]} + {j} * vl)',members(reg,m))
        return code
    text+=load(0)
    for g,indices in enumerate(groups):
        # Prefetch the next group into the other bank before consuming this one.
        if g+1<len(groups):text+=load(g+1)
        regs=[((g%2)*width+slot)*m for slot in range(len(indices))]
        if kind in ('sum','variance'):
            if kind=='variance':
                for reg in regs:
                    text+=asm([f'vfsub.vf v{reg}, v{reg}, %[avg]',f'vfmul.vv v{reg}, v{reg}, v{reg}'],f'[avg] "f"(mean[{channel}])',members(reg,m))
            text+=asm([f'vfredosum.vs v{seed}, v{reg}, v{seed}' for reg in regs],regs=members(seed,m))
        else:
            for reg in regs:
                text+=asm([f'vfsub.vf v{reg}, v{reg}, %[avg]',f'vfmul.vf v{reg}, v{reg}, %[inverse]'],f'[avg] "f"(mean[{channel}]), [inverse] "f"(inv[{channel}])',members(reg,m))
            # Store x_norm for this small group, then reuse its bank for affine Y.
            for reg,j in zip(regs,indices):
                text+=asm([f'vse32.v v{reg}, (%[dst])'],f'[dst] "r"({addresses["norm"]} + {j} * vl)')
            for reg in regs:
                text+=asm([f'vfmul.vf v{reg}, v{reg}, %[gamma]',f'vfadd.vf v{reg}, v{reg}, %[beta]'],f'[gamma] "f"(gamma[{channel}]), [beta] "f"(beta[{channel}])',members(reg,m))
            for reg,j in zip(regs,indices):
                text+=asm([f'vse32.v v{reg}, (%[dst])'],f'[dst] "r"({addresses["dst"]} + {j} * vl)')
    return text

INNER=re.compile(r'for \(size_t (t[79]) = ([^;]+); \1 < ([^;]+); \1 \+= vl\) \{')

def emit(simple,C,S,vlen,requested):
    text=simple;edits=[];phases=[]
    matches=list(INNER.finditer(simple));assert len(matches)==4,len(matches)
    for number,match in enumerate(matches):
        idx,start,stop=match.groups();end=end_brace(simple,match.end()-1);body=simple[match.end():end-1]
        kind=('sum' if 'vfsub.vf' not in body else 'variance') if 'vfredosum.vs' in body else ('normalization_first' if number==2 else 'normalization_rest')
        span=128 if C==32 and number==2 else S
        m=group_for(span,vlen,requested);vl=min(span,vlen*m//32);strips=span//vl
        q=strips
        width=bank_width(kind,q,m)
        live_groups=min(q,2*width)
        peak=(live_groups+int(kind in ('sum','variance')))*m
        assert peak<=32
        addresses={key:re.search(r'\['+key+r'\] "r"\((\&[a-z_]+[^,\n]+?)\)',body).group(1) for key in (['src'] if number<2 else ['src','norm','dst'])}
        channel='t2' if C==32 else 't5'
        replacement=f'size_t {idx} = {start};\n'
        if q>1:
            replacement+=f'for (; {idx} + {q} * vl <= {stop}; {idx} += {q} * vl) {{\n'+packet(kind,q,m,addresses,channel)+'}\n'
        replacement+=f'for (; {idx} < {stop}; {idx} += vl) {{\n'+packet(kind,1,m,addresses,channel)+'}\n'
        edits.append((match.start(),end,replacement))
        phases.append(dict(loop=kind,span=span,lmul=m,vl=vl,strips=strips,unroll=q,full_strip_tail=0,peak_registers=peak,bank_width=width,banks=min(2,len(range(0,q,width))),seed_register='v'+str(32-m) if number<2 else None,seed_group_registers=members(32-m,m) if number<2 else [],maximal=True,scheduling='Paired ping-pong banks; next group loads before current group arithmetic/stores'))
    for a,b,code in reversed(edits):text=text[:a]+code+text[b:]
    # Ara checks reduction seed/destination alignment using the current LMUL.
    reduction_m=group_for(S,vlen,requested)
    reduction_seed=32-reduction_m
    for initial,last,acc in [(0,31,'sum_acc'),(31,62,'sq_acc')]:
        match=re.search(r'for \(int t7 = '+str(initial)+r'; t7 <= '+str(last)+r'; t7\+\+\) \{',text);assert match
        end=end_brace(text,match.end()-1)
        seed=asm([f'vfmv.s.f v{reduction_seed}, %[acc]'],f'[acc] "f"({acc})',members(reduction_seed,reduction_m))
        finish=asm([f'vfmv.f.s %[acc], v{reduction_seed}'],regs=[],output=f'[acc] "=f"({acc})')
        text=text[:match.start()]+seed+text[match.start():end]+'\n'+finish+text[end:]
    # Every retained configuration gets only the useful LMUL for its actual span.
    cfg=re.compile(r'asm volatile\("vsetvli %0, %1, e32, m1, ta, ma"\s*: "=r"\(vl\)\s*: "r"\(\(size_t\)\((\d+)\)\)\);')
    text,count=cfg.subn(lambda mat:mat[0].replace('e32, m1,',f'e32, m{group_for(int(mat[1]),vlen,requested)},'),text)
    assert count==(3 if C==32 else 2),count
    return text.replace('Hand-maintained simple RVV m1','Generated inner-loop register blocking from hand-maintained simple.c'),phases

def main():
    rows=[]
    for shape,C,S in [('bn1_bn2',32,1024),('bn3_bn4',64,256)]:
        simple=cell(shape,'generated')/'simple.c'
        if not simple.exists():simple=cell(shape,'rvv')/'simple.c'
        baseline=dict(shape=shape,channels=C,spatial=S,batch=32,kind='simple',source=str(simple.relative_to(ROOT)),source_sha256=sha(simple),lmul=1,vlens=list(VLENS),factors={})
        rows.append(baseline)
        for vlen in VLENS:
            for m in (1,2,4,8):
                if not useful_lmul(S,vlen,m):continue
                code,phases=emit(simple.read_text(),C,S,vlen,m)
                folder=cell(shape,'generated')/'unrolls'/f'v{vlen}_m{m}';folder.mkdir(parents=True,exist_ok=True)
                source=folder/'kernel.c';source.write_text(code)
                subprocess.run([str(FORMAT),'-style=LLVM','-i',source],check=True,timeout=10)
                row=dict(baseline,kind='unroll',source=str(source.relative_to(ROOT)),source_sha256=sha(source),simple_sha256=sha(simple),lmul=m,vlens=[vlen],phases=phases,factors={p['loop']:p['unroll'] for p in phases})
                rows.append(row);print(shape,vlen,m,row['factors'],flush=True)
    (HERE/'UNROLL_CATALOGUE.json').write_text(json.dumps(rows,indent=2)+'\n')
    plan=dict(sources=len(rows),unrolls=sum(r['kind']=='unroll' for r in rows),runs=sum(2 if v==4096 else 1 for r in rows for v in r['vlens']),excluded_bitstreams=['L4_V512'],policy='Full inner-strip unroll using two alternating banks of up to two chunks. Prefetch next bank before current arithmetic/stores. LMUL8 reduction banks fall back to one chunk each to reserve the ordered seed. No outer unroll or cross-phase product. Per-loop useful LMUL only.',cache_tiles_unchanged=True)
    (HERE/'UNROLL_PLAN.json').write_text(json.dumps(plan,indent=2)+'\n');print(plan,flush=True)

if __name__=='__main__':main()
