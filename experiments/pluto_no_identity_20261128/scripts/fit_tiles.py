#!/usr/bin/env python3
"""Exact LLC footprint of every tile that Pluto's emitted out.c executes.

    fit.py RUN_DIR [RUN_DIR ...]     (RUN_DIR holds input.c, log, out.c)

The S1 statement of out.c is replaced by a probe; the loop nest stays Pluto's. Original iterators are read back from
the statement's subscripts, the tile id from the tiled schedule in the log. Arrays are laid out back to back in
declaration order, each on a 128-byte boundary (an assumption: board addresses differ).
Footprint = distinct lines a tile touches in all arrays; lines/set for 2 MiB 8-way with 64 B (4096 sets) / 128 B (2048).
"""
import re, subprocess, sys, tempfile, os
from pathlib import Path

TPL = r'''
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define min(x,y) ((x)<(y)?(x):(y))
#define max(x,y) ((x)>(y)?(x):(y))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) floord((n)+(d)-1,d)
#define NARR %(narr)d
static const long base[NARR]={%(bases)s}, total=%(total)dL;
static unsigned *st64,*st128,*vis,*vst; static unsigned cur=0; static long curid=-1;
static unsigned char *seen; static long nt=0,it=0,itmin=1L<<60,itmax=0,tot=0,again=0;
static long l64[NARR],l128[NARR],mx64=0,mx128=0,mxarr[NARR],sum64=0,set64max=0,set128max=0,ge64=0,bad64=0;
static int s64[4096],s128[2048],sa[NARR][4096];static long amax[NARR];
static void fin(void){ if(curid<0)return; long a=0,b=0,c=0,d=0;
 for(int i=0;i<NARR;i++){a+=l64[i];b+=l128[i];} for(int i=0;i<4096;i++)c=max(c,s64[i]); for(int i=0;i<2048;i++)d=max(d,s128[i]);
 for(int a2=0;a2<NARR;a2++)for(int i=0;i<4096;i++)amax[a2]=max(amax[a2],sa[a2][i]); nt++; tot+=it; itmin=min(itmin,it); itmax=max(itmax,it); sum64+=a;
 if(a*64>mx64){mx64=a*64;for(int i=0;i<NARR;i++)mxarr[i]=l64[i]*64;} mx128=max(mx128,b*128);
 set64max=max(set64max,c); set128max=max(set128max,d); if(c>8)bad64++; if(a*64>2097152)ge64++; }
static inline void touch(int arr,long off){ long p=base[arr]+off*4; long x=p>>6,y=p>>7;
 if(st64[x]!=cur){st64[x]=cur;l64[arr]++;s64[x&4095]++;sa[arr][x&4095]++;} if(st128[y]!=cur){st128[y]=cur;l128[arr]++;s128[y&2047]++;} }
static inline void probe(long id,%(args)s){
 if(id!=curid){ fin(); if(seen[id])again++; seen[id]=1; curid=id; cur++; it=0; memset(l64,0,sizeof l64);memset(l128,0,sizeof l128);memset(s64,0,sizeof s64);memset(s128,0,sizeof s128);memset(sa,0,sizeof sa);}
 it++; %(touches)s
 if(vst[%(out)s]!=cur){vst[%(out)s]=cur;vis[%(out)s]++;} }
int main(){ st64=calloc(total/64+2,4);st128=calloc(total/128+2,4);vis=calloc(%(nout)d,4);vst=calloc(%(nout)d,4);seen=calloc(%(nid)dL,1);
 register int lbv,ubv; int %(tv)s;
%(nest)s
 fin(); double v=0; for(long i=0;i<%(nout)d;i++)v+=vis[i];
 printf("%%ld %%ld %%ld %%ld %%ld %%ld %%ld %%.0f %%ld %%ld %%ld %%ld %%.1f",nt,again,tot,itmin,itmax,mx64,mx128,(double)sum64*64/nt,set64max,set128max,ge64,bad64,v/%(nout)d);
 for(int i=0;i<NARR;i++)printf(" %%ld",mxarr[i]); for(int i=0;i<NARR;i++) printf(" %%ld",amax[i]); printf("\n"); }
'''
def subs(expr):
    out=[]; d=0; cur=''
    for ch in expr:
        if ch=='[':
            if d: cur+=ch
            d+=1
        elif ch==']':
            d-=1
            if d: cur+=ch
            else: out.append(cur.strip()); cur=''
        elif d: cur+=ch
    return out
REF=re.compile(r'([A-Za-z]\w*)((?:\[[^\[\]]*\])+)')

def run(d):
    d=Path(d); inp=(d/'input.c').read_text(); out=(d/'out.c').read_text(); log=(d/'log').read_text(errors='replace')
    stmt=[l for l in inp.split('#pragma scop')[1].splitlines() if '+=' in l][0]; refs=REF.findall(stmt)
    dims={m[0]:[eval(x) for x in re.findall(r'\[([\d +*]+)\]',m[1])] for m in re.findall(r'^float (\w+)((?:\[[\d +*]+\])+);',inp,re.M)}
    bound=dict((a,int(b)) for a,b in re.findall(r'for\s*\((\w+)\s*=\s*0;\s*\w+\s*<\s*(\d+);',inp.split('#pragma scop')[1]))
    lines=out.splitlines(); body=[i for i,l in enumerate(lines) if '+=' in l]; assert len(body)==1,body
    orefs=REF.findall(lines[body[0]]); assert [r[0] for r in refs]==[r[0] for r in orefs]
    itx={}
    for (a,s),(b,o) in zip(refs,orefs):
        for x,y in zip(subs(s),subs(o)):
            if x in bound and x not in itx: itx[x]=y
    assert set(itx)==set(bound),(itx,bound)
    t=None; L=log.splitlines()
    for i,l in enumerate(L):
        if 'After tiling' in l: t=next(x[len('T(S1): '):] for x in L[i+1:i+3] if x.startswith('T(S1): ')); break
    rows=re.findall(r'\(?([^,()]+|\([^()]*\))\/(\d+)',t[1:-1])
    hyp=[]
    for e,sz in rows:
        e=e.strip().strip('()').strip(); terms=re.findall(r'(\d*)([a-z])',e); hyp.append(([(int(c) if c else 1,v) for c,v in terms],int(sz)))
    nid=1; idx='0'
    for terms,sz in hyp:
        mxv=sum(c*(bound[v]-1) for c,v in terms); n=mxv//sz+1
        idx=f'(({idx})*{n}L+('+'+'.join(f'{c}L*({itx[v]})' for c,v in terms)+f')/{sz})'; nid*=n
    names=[r[0] for r in refs]; order=sorted(set(names),key=lambda a: inp.index(f'float {a}['))
    pos=0; bases=[]; size={}
    for a in order:
        n=1
        for x in dims[a]: n*=x
        size[a]=n; bases.append(pos); pos=(pos+n*4+127)//128*128
    def lin(a,s):
        e='0'
        for x,y in zip(dims[a],subs(s)): e=f'(({e})*{x}L+({y}))'
        return e
    args=','.join(f'long p{i}' for i in range(len(names)))
    touches=' '.join(f'touch({order.index(a)},p{i});' for i,a in enumerate(names))
    lines[body[0]]='probe('+','.join([idx]+[lin(a,o) for a,o in orefs])+');'
    start=next(i for i,l in enumerate(lines) if re.match(r'\s*for \(t',l) or 'int t1' in l)
    s0=next(i for i,l in enumerate(lines) if re.match(r'\s*for \(t',l)); e0=max(i for i,l in enumerate(lines) if l.strip()=='}')
    nest=[l for l in lines[s0:] if not l.startswith('/* End') and not l.startswith('#pragma') ]
    depth=0; keep=[]
    for l in nest:
        keep.append(l); depth+=l.count('{')-l.count('}')
        if depth==0 and '}' in l: break
    tv=','.join(sorted(set(re.findall(r'\bt\d+\b','\n'.join(keep))),key=lambda x:int(x[1:])))
    src=TPL%dict(narr=len(order),bases=','.join(map(str,bases)),total=pos,args=args,touches=touches,out='p0',nout=size[names[0]],nid=nid,tv=tv,nest='\n'.join(keep))
    with tempfile.TemporaryDirectory(dir='.') as td:
        Path(td,'x.c').write_text(src)
        subprocess.run(['gcc','-O2','-w','-o',f'{td}/x',f'{td}/x.c'],check=True)
        r=subprocess.run([f'{td}/x'],capture_output=True,text=True,check=True).stdout.split()
    total=1
    for b in bound.values(): total*=b
    assert int(r[2])==total,(r,total)
    return t,order,r,total

if __name__=='__main__':
    print('\t'.join('kernel tiled tiles revisited_tiles MACs it_min it_max max_bytes64 max_bytes128 mean_bytes64 max_lines_set_64B_4096 max_lines_set_128B_2048 tiles_over_2MiB tiles_over_8way out_visits arrays(bytes_at_max) max_lines_set_per_array_alone'.split(' ')))
    for d in sys.argv[1:]:
        t,order,r,total=run(d)
        print('\t'.join([Path(d).parent.name,t]+r[:13]+[' '.join(f'{a}={b}' for a,b in zip(order,r[13:])),' '.join(f'{a}={b}' for a,b in zip(order,r[13+len(order):]))]),flush=True)
