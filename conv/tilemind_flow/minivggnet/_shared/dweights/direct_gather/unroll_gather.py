#!/usr/bin/env python3
"""FC1-style maximal row/strip blocking of verified Pluto gather-dW loops.

Adapted from fc/tilemind_flow/minivggnet/_shared/unroll.py (maximal_blocks, output stationary
blocking, two shared operand buffers, separate element-tail phase). A third
shared group holds u32 gather indices. The FC generator is not modified.
Supported scalar form: actual (k,n) cache tiles, full h,w,c,r,s point loops.
Other schedules fail closed, rather than silently changing cache tiling.
"""
import argparse
import hashlib
import json
from pathlib import Path
import sys

ROOT=Path(__file__).resolve().parents[6]
sys.path.insert(0,str(ROOT/'tools/tilemind'))
from kernel import parse_c
from pycparser import c_ast, c_generator
import sympy as sp

CG=c_generator.CGenerator()
VLENS=(512,1024,2048,4096)
LMULS=(1,2,4,8)

def sha(path): return hashlib.sha256(Path(path).read_bytes()).hexdigest()
def require(ok,message):
    if not ok: raise ValueError(message)

def refs(node):
    indices=[]
    while isinstance(node,c_ast.ArrayRef):
        indices.insert(0,CG.visit(node.subscript)); node=node.name
    require(isinstance(node,c_ast.ID),'Unsupported array reference')
    return node.name,indices

def expression(value):
    # Only arithmetic/identifiers emitted by the verified rectangular Pluto C.
    import re
    require(re.fullmatch(r'[A-Za-z0-9_+*() -]+',value) is not None,'Unsupported bound')
    return sp.sympify(value)

def read_schedule(flow,contract):
    result=json.loads((flow/'result.json').read_text())
    source=flow/'pluto/out.c'
    require(result['validation']=='PASS' and result['output_sha256']==sha(source),'Unverified scalar C')
    require(result['source_contract_sha256']==sha(contract),'Changed scalar contract')
    shape=json.loads(contract.read_text())
    ast=parse_c(source.read_text())
    declared={}
    for node in ast.ext:
        if isinstance(node,c_ast.Decl) and isinstance(node.type,c_ast.ArrayDecl):
            dims=[];typ=node.type
            while isinstance(typ,c_ast.ArrayDecl):
                dims.append(int(CG.visit(typ.dim)));typ=typ.type
            declared[node.name]=dims
    require(declared=={'X':[shape['N'],shape['C'],shape['H']+2,shape['W']+2],
                       'dY':[shape['N'],shape['K'],shape['H'],shape['W']],
                       'dW':[shape['K'],shape['C'],3,3]},'Scalar arrays differ from geometry contract')
    fns=[x for x in ast.ext if isinstance(x,c_ast.FuncDef)]
    require(len(fns)==1,'Expected one scalar kernel')
    loops=[]; assignments=[]
    def walk(node):
        if isinstance(node,c_ast.Compound):
            for x in node.block_items or []:walk(x)
        elif isinstance(node,c_ast.For):
            require(isinstance(node.init,c_ast.Assignment) and node.init.op=='=','Unexpected loop init')
            var=CG.visit(node.init.lvalue);lo=CG.visit(node.init.rvalue)
            require(isinstance(node.cond,c_ast.BinaryOp) and node.cond.op=='<=' and
                    CG.visit(node.cond.left)==var,'Unexpected loop condition')
            require(isinstance(node.next,c_ast.UnaryOp) and node.next.op in ('p++','++') and
                    CG.visit(node.next.expr)==var,'Unexpected step')
            loops.append((var,lo,CG.visit(node.cond.right)));walk(node.stmt)
        elif isinstance(node,c_ast.Assignment):assignments.append(node)
        elif isinstance(node,(c_ast.Decl,c_ast.Pragma,c_ast.EmptyStatement)):pass
        else:raise ValueError('Unsupported scalar AST node '+type(node).__name__)
    walk(fns[0].body)
    mac=[a for a in assignments if a.op=='+=']
    require(len(mac)==1,'Expected single MAC')
    m=mac[0]; name,oi=refs(m.lvalue)
    require(name=='dW' and len(oi)==4 and isinstance(m.rvalue,c_ast.BinaryOp) and m.rvalue.op=='*','Unexpected MAC')
    operands=dict(refs(x) for x in (m.rvalue.left,m.rvalue.right))
    require(set(operands)=={'X','dY'},'Expected direct X/dY operands')
    ki,ci,ri,si=oi
    ni,yk,hi,wi=operands['dY'];xi=operands['X']
    require(yk==ki and len(xi)==4 and xi[:2]==[ni,ci],'Unexpected NCHW mapping')
    require(sp.expand(expression(xi[2])-expression(hi)-expression(ri))==0 and
            sp.expand(expression(xi[3])-expression(wi)-expression(si))==0,'Unexpected spatial mapping')
    require(len(loops)>=7 and [x[0] for x in loops[-7:]]==[ki,ni,hi,wi,ci,ri,si],
            'Only output-stationary k,n,h,w,c,r,s point order is supported')
    bound_values={CG.visit(a.lvalue):CG.visit(a.rvalue) for a in assignments if a.op=='='}
    require(set(bound_values)<= {'lbv','ubv'},'Extra scalar assignments')
    normalized=[]
    for var,lo,upper in loops:
        lo=bound_values.get(lo,lo); upper=bound_values.get(upper,upper)
        normalized.append((var,lo,upper))
    loops=normalized
    widths={var:int(sp.expand(expression(upper)-expression(lo)+1)) for var,lo,upper in loops[-7:]}
    for var,extent in [(hi,shape['H']),(wi,shape['W']),(ci,shape['C']),(ri,3),(si,3)]:
        row=next(x for x in loops if x[0]==var)
        require(row[1]=='0' and widths[var]==extent,'Partial feature/spatial cache tiles unsupported')
    require(widths[ki]==result['tiles_original']['k'] and widths[ni]==result['TN'],'Tile mismatch')
    for var,lo,upper in loops[:-7]:
        require(lo=='0' and not expression(upper).free_symbols,'Nonrectangular cache loop')
    # Independently prove that original cache loops cover each (k,n) exactly
    # once. Lowering may move point loops for register reuse, not change tiles.
    coverage=set()
    def integer_at(expr,env):
        value=expression(expr).subs({sp.Symbol(v):x for v,x in env.items()})
        require(not value.free_symbols and value.is_Integer,'Unresolved cache coordinate')
        return int(value)
    def cover(depth,env):
        if depth<len(loops)-7:
            var,lo,hi=loops[depth]
            for value in range(integer_at(lo,env),integer_at(hi,env)+1):cover(depth+1,dict(env,**{var:value}))
            return
        _,klo,khi=loops[-7];_,nlo,nhi=loops[-6]
        for kk in range(integer_at(klo,env),integer_at(khi,env)+1):
            for nn in range(integer_at(nlo,env),integer_at(nhi,env)+1):
                require((kk,nn) not in coverage,'Overlapping cache tiles')
                coverage.add((kk,nn))
    cover(0,{})
    require(coverage=={(kk,nn) for kk in range(shape['K']) for nn in range(shape['N'])},'Incomplete cache tiles')
    return dict(shape=shape,loops=loops,rows=widths[ki],batch=widths[ni],result=result,
                scalar_sha256=sha(source),contract_sha256=sha(contract))

def maximal_blocks(rows,strips,lmul):
    # Same componentwise maximality algorithm as FC1; reserve index + 2 operands.
    capacity=32//lmul-3
    return [(r,s) for r in range(1,min(rows,capacity)+1)
            for s in range(1,min(strips,capacity//r)+1)
            if not (r<rows and (r+1)*s<=capacity)
            and not (s<strips and r*(s+1)<=capacity)]

class Emitter:
    def __init__(self,schedule,vlen,lmul,row,strips,host=False):
        self.schedule=schedule; self.vlen=vlen;self.m=lmul;self.R=row;self.S=strips;self.host=host
        self.shape=schedule['shape'];self.D=self.shape['C']*9;self.Q=self.shape['H']*self.shape['W']
        self.V=min(self.D,vlen*lmul//32);self.lines=[]
    def emit(self,depth,text):self.lines.append('  '*depth+text)
    def reg(self,g):return 'v'+str(g*self.m)
    def clobber(self,g):return ', '.join('"v%d"'%(g*self.m+j) for j in range(self.m))
    def load(self,depth,g,ref):
        if self.host:self.emit(depth,f'for(size_t z=0;z<vl;z++) vr[{g}][z]=({ref})[z];')
        else:self.emit(depth,f'asm volatile("vle32.v {self.reg(g)}, (%0)" :: "r"({ref}) : {self.clobber(g)}, "memory");')
    def store(self,depth,g,ref):
        if self.host:self.emit(depth,f'for(size_t z=0;z<vl;z++) ({ref})[z]=vr[{g}][z];')
        else:self.emit(depth,f'asm volatile("vse32.v {self.reg(g)}, (%0)" :: "r"({ref}) : "memory");')
    def gather(self,depth,g,index,red,vector):
        q=f'(q+{red})';c=self.shape['C'];h=self.shape['H'];w=self.shape['W']
        base=f'xp+({self.n})*{c*(h+2)*(w+2)}'
        table=f'offsets+{q}*{self.D}+({vector})'
        if self.host:
            self.emit(depth,f'for(size_t z=0;z<vl;z++) vr[{g}][z]=({base})[({table})[z]/4];')
        else:
            self.emit(depth,f'asm volatile("vle32.v {self.reg(index)}, (%0)\\n\\tvluxei32.v {self.reg(g)}, (%1), {self.reg(index)}" :: "r"({table}), "r"({base}) : {self.clobber(index)}, {self.clobber(g)}, "memory");')
    def mac(self,depth,acc,g,row,red):
        scalar=f'dy[((({self.n})*{self.shape["K"]}+({self.k})+{row})*{self.Q})+q+{red}]'
        if self.host:self.emit(depth,f'for(size_t z=0;z<vl;z++) vr[{acc}][z]+={scalar}*vr[{g}][z];')
        else:self.emit(depth,f'asm volatile("vfmacc.vf {self.reg(acc)}, %0, {self.reg(g)}" :: "f"({scalar}) : {self.clobber(acc)});')
    def inner(self,depth,rows,strips):
        vectors=['s' if j==0 else f'(s+{j*self.V})' for j in range(strips)]
        self.emit(depth,f'if(({self.nlo})==0) {{')
        for j in range(strips):
            for r in range(rows):
                g=j*rows+r
                if self.host:self.emit(depth+1,f'for(size_t z=0;z<vl;z++) vr[{g}][z]=0;')
                else:self.emit(depth+1,f'asm volatile("vmv.v.i {self.reg(g)}, 0" ::: {self.clobber(g)});')
        self.emit(depth,'} else {')
        for j,vector in enumerate(vectors):
            for r in range(rows):self.load(depth+1,j*rows+r,f'out+(({self.k})+{r})*{self.D}+({vector})')
        self.emit(depth,'}')
        self.emit(depth,f'for({self.n}={self.nlo};{self.n}<=({self.nhi});{self.n}++) {{')
        self.emit(depth+1,f'for(q=0;q+1<{self.Q};q+=2) {{')
        a,b,index=rows*strips,rows*strips+1,rows*strips+2
        for j,vector in enumerate(vectors):
            self.gather(depth+2,a,index,0,vector)
            self.mac(depth+2,j*rows,a,0,0)
            self.gather(depth+2,b,index,1,vector)
            for r in range(1,rows):self.mac(depth+2,j*rows+r,a,r,0)
            for r in range(rows):self.mac(depth+2,j*rows+r,b,r,1)
        self.emit(depth+1,'}')
        if self.Q%2:
            self.emit(depth+1,f'q={self.Q-1};')
            for j,vector in enumerate(vectors):
                self.gather(depth+1,a,index,0,vector)
                for r in range(rows):self.mac(depth+1,j*rows+r,a,r,0)
        self.emit(depth,'}')
        for j,vector in enumerate(vectors):
            for r in range(rows):self.store(depth,j*rows+r,f'out+(({self.k})+{r})*{self.D}+({vector})')
    def block(self,depth,rows,element):
        if element:
            self.emit(depth,'s=full_width;');self.inner(depth,rows,1);return
        if self.S==1:
            self.emit(depth,'for(s=0;s+vl<=full_width;s+=vl) {');self.inner(depth+1,rows,1);self.emit(depth,'}')
        else:
            step=self.S*self.V
            self.emit(depth,f'for(s=0;s+{step}<=full_width;s+={step}) {{')
            self.inner(depth+1,rows,self.S);self.emit(depth,'}')
            tail=(self.D//self.V)%self.S
            if tail:
                self.emit(depth,f's={(self.D//self.V-tail)*self.V};')
                self.inner(depth,rows,tail)
    def body(self,element):
        depth=1;loops=self.schedule['loops'];rowloop=loops[-7];nloop=loops[-6]
        self.k,klo,khi=rowloop;self.n,self.nlo,self.nhi=nloop
        for v,lo,hi in loops[:-7]:
            self.emit(depth,f'for({v}={lo};{v}<=({hi});{v}++) {{');depth+=1
        self.emit(depth,f'for({self.k}={klo};{self.k}+{self.R-1}<=({khi});{self.k}+={self.R}) {{')
        self.block(depth+1,self.R,element);self.emit(depth,'}')
        rem=self.schedule['rows']%self.R
        if rem:
            self.emit(depth,f'{self.k}=({klo})+{self.schedule["rows"]-rem};')
            self.emit(depth,'{');self.block(depth+1,rem,element);self.emit(depth,'}')
        for _ in loops[:-7]:depth-=1;self.emit(depth,'}')
    def source(self,entry):
        self.emit(0,'/* Generated from verified Pluto cache loops; FC1-style gather blocking. */')
        self.emit(0,'#include <stddef.h>');self.emit(0,'#include <stdint.h>')
        self.emit(0,f'void {entry}(const float *xp,const float *dy,const uint32_t *offsets,float *out) {{')
        vars=[x[0] for x in self.schedule['loops'][:-5]]
        self.emit(1,'int '+','.join(vars)+';')
        self.emit(1,'size_t s,q,vl;')
        if self.host:
            self.emit(1,f'float vr[{32//self.m}][{self.D}];')
            self.emit(1,f'vl={self.V};')
        else:
            avl=self.D if self.S==1 else self.V
            self.emit(1,f'asm volatile("vsetvli %0, %1, e32, m{self.m}, ta, ma" : "=r"(vl) : "r"((size_t){avl}) : "memory");')
        self.emit(1,f'size_t full_width={self.D}/vl*vl, element_tail={self.D}-full_width;')
        self.body(False)
        self.emit(1,'if(element_tail) {')
        if self.host:self.emit(2,'vl=element_tail;')
        else:self.emit(2,f'asm volatile("vsetvli %0, %1, e32, m{self.m}, ta, ma" : "=r"(vl) : "r"(element_tail) : "memory");')
        # body indentation is cosmetic; braces preserve the actual scope.
        self.body(True);self.emit(1,'}');self.emit(0,'}')
        return '\n'.join(self.lines)+'\n'

def write_same(path,text):
    if path.exists():require(path.read_text()==text,'Existing generated source differs: '+str(path))
    else:path.write_text(text)

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--flow',type=Path,required=True)
    p.add_argument('--reference',type=Path,required=True)
    p.add_argument('--out-dir',type=Path,required=True)
    p.add_argument('--vlens',nargs='+',type=int,choices=VLENS,default=VLENS)
    a=p.parse_args();flow=a.flow.resolve();reference=a.reference.resolve();out=a.out_dir.resolve()
    schedule=read_schedule(flow,reference/'contract.json');D=schedule['shape']['C']*9
    out.mkdir(parents=True,exist_ok=True);entries=[];physical={};skips=[]
    for vlen in a.vlens:
        for m in LMULS:
            if m>1 and vlen*(m//2)//32>=D:
                skips.append(dict(vlen=vlen,lmul=m,reason='smaller LMUL already covers feature axis'));continue
            V=min(D,vlen*m//32)
            for R,S in maximal_blocks(schedule['rows'],D//V,m):
                suffix=f'm{m}_uk{R}_uvd{S}_upq2_db_gather'
                # S1 currently retains VLEN in host code, so no portability claim.
                name=f'v{vlen}_'+suffix;entry=schedule['shape']['layer']+'_dweights_'+name
                folder=out/name;folder.mkdir(exist_ok=True)
                rvv=Emitter(schedule,vlen,m,R,S).source(entry)
                host=Emitter(schedule,vlen,m,R,S,True).source(entry)
                write_same(folder/'rvv.c',rvv);write_same(folder/'host.c',host)
                row=dict(name=name,entry=entry,vlen=vlen,lmul=m,rows=R,strips=S,
                         registers=(R*S+3)*m,feature_width=D,main_vl=V,
                         scalar_sha256=schedule['scalar_sha256'],
                         rvv_sha256=sha(folder/'rvv.c'),host_sha256=sha(folder/'host.c'),
                         compiled=False,numerically_validated=False)
                entries.append(row);physical[name]=row
    manifest=dict(layer=schedule['shape']['layer'],architecture_entries=len(entries),
                  physical_sources=len(physical),variants=entries,skipped=skips,
                  generator_sha256=sha(Path(__file__)),
                  adapted_from='fc/tilemind_flow/minivggnet/_shared/unroll.py',
                  fc_generator_sha256=sha(ROOT/'fc/tilemind_flow/minivggnet/_shared/unroll.py'),
                  scalar_sha256=schedule['scalar_sha256'],cache_result=schedule['result'],
                  policy='all componentwise-maximal rows x full strips; 3 shared groups',
                  all_numerically_validated=False,board_run=False)
    (out/'manifest.json').write_text(json.dumps(manifest,indent=2)+'\n')
    (out/'INDEX.md').write_text('# Gather dWeights unrolls\n\n'+''.join(
        f'- [{r["name"]}]({r["name"]}/rvv.c) · [host]({r["name"]}/host.c)\n' for r in entries))
    print(json.dumps({k:v for k,v in manifest.items() if k not in ('variants','cache_result','skipped')}))

if __name__=='__main__':main()
