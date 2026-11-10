#!/usr/bin/env python3
"""Lower verified batch-only Pluto dW schedules to direct RVV kernels.

NCHW/Flat: lane-private spatial partial sums, one horizontal sum per output
and batch tile. Optional full s=3 output unroll with shared G and input slides.
NHWC: channel vectors retained across the n,h,w reduction, no horizontal sum.
"""
import copy
import hashlib
from pathlib import Path
import re
from pycparser import c_ast as ca,c_parser,c_generator
GEN=c_generator.CGenerator()

def code(n):return GEN.visit(n)
def nodes(n):
    yield n
    for _,child in n.children():yield from nodes(child)
def header(loop):return f'for ({code(loop.init)}; {code(loop.cond)}; {code(loop.next)})'
def var(loop):return loop.init.lvalue.name
def shifted(text,name,delta):return re.sub(r'\b'+re.escape(name)+r'\b',f'({name}+{delta})',text) if delta else text
def asm(text,outputs='',inputs='',clobbers='"memory"'):
    return f'asm volatile("{text}" : {outputs} : {inputs} : {clobbers});'

def generate(path,meta,lmul=1,unroll_s=1,mode='ld',host=False):
    assert lmul in (1,2,4,8) and unroll_s in (1,3)
    layout=meta['layout'];nhwc=layout=='nhwc'
    assert not nhwc or (unroll_s==1 and mode=='ld')
    assert mode in ('ld','sl') and (mode!='sl' or unroll_s==3)
    assert (unroll_s+3)*lmul<=32
    text=Path(path).read_text()
    clean='\n'.join(x for x in text.splitlines() if not x.lstrip().startswith('#'))
    ast=c_parser.CParser().parse(clean)
    function=next(x for x in ast.ext if isinstance(x,ca.FuncDef))
    coords=meta['final_schedule'].strip('()').split(', ')
    axes={f't{i+1}':c for i,c in enumerate(coords) if c in ('n','c','k','r','s','h','w','t')}
    loops={axes[var(x)]:x for x in nodes(function) if isinstance(x,ca.For) and isinstance(x.init,ca.Assignment) and var(x) in axes}
    assert all(a in loops for a in ('n','c','k','r','s'))
    nloop=loops['n'];inner=loops['c' if nhwc else 't' if layout=='flat' else 'w']
    hloop=None if layout=='flat' else loops['h']
    macs=[x for x in nodes(nloop) if isinstance(x,ca.Assignment) and x.op=='+=']
    assert len(macs)==1
    mac=macs[0];assert isinstance(mac.rvalue,ca.BinaryOp) and mac.rvalue.op=='*'
    output=code(mac.lvalue);ip=code(mac.rvalue.left);gp=code(mac.rvalue.right)
    assert ip.startswith('I[') and gp.startswith('G[') and output.startswith('O[')
    sname=var(loops['s']);iv=var(inner)
    if unroll_s==3:
        assert code(loops['s'].init.rvalue)=='0' and code(loops['s'].cond.right)=='2'
        loops['s'].next=ca.Assignment('+=',ca.ID(sname),ca.Constant('int','3'))
        loops['s'].cond.right=ca.Constant('int','0')
    acc=[(i+1)*lmul for i in range(unroll_s)]
    xr=(unroll_s+1)*lmul;gr=(unroll_s+2)*lmul
    clobber=','.join(f'"v{r}"' for r in sorted({0}|{b+j for b in [*acc,xr,gr] for j in range(lmul)}))+',"memory"'
    setvl=lambda avl,out='dw_vl',policy='tu':asm(f'vsetvli %0, %1, e32, m{lmul}, {policy}, ma',f'"=r"({out})',f'"r"((size_t)({avl}))')
    lines=['{','size_t dw_vl;']
    if nhwc:
        # Pluto prevector assigns lbv/ubv inside the subtree being replaced.
        # Batch-only tiling retains the full channel span by construction.
        lo='0';hi=str(meta['shape']['C']-1)
        lines += [f'for ({iv}={lo}; {iv}<={hi};) {{']
        first=code(nloop.init.rvalue)+' == 0'
        if host:lines += [f'dw_vl=DW_HOST_VLMAX<({hi})-{iv}+1?DW_HOST_VLMAX:({hi})-{iv}+1;',
                         'float dw_a[DW_HOST_VLMAX]={0};',
                         f'if(!({first}))for(size_t dw_j=0;dw_j<dw_vl;dw_j++)dw_a[dw_j]=(&{output})[dw_j];']
        else:lines += [setvl(f'({hi})-{iv}+1'),f'if({first}) {{',
                      asm(f'vmv.v.i v{acc[0]}, 0',clobbers=clobber),'} else {',
                      asm(f'vle32.v v{acc[0]}, (%0)',inputs=f'"r"(&{output})',clobbers=clobber),'}']
        lines += [header(nloop)+' {',header(hloop)+' {',header(loops['w'])+' {']
        if host:
            lines += [f'for(size_t dw_j=0;dw_j<dw_vl;dw_j++) dw_a[dw_j]=__builtin_fmaf((&{ip})[dw_j],{gp},dw_a[dw_j]);']
        else:
            lines += [asm(f'vle32.v v{xr}, (%0)\n\tvfmacc.vf v{acc[0]}, %1, v{xr}',inputs=f'"r"(&{ip}), "f"({gp})',clobbers=clobber)]
        lines += ['}}}']
        if host:lines += [f'for(size_t dw_j=0;dw_j<dw_vl;dw_j++) (&{output})[dw_j]=dw_a[dw_j];']
        else:
            lines += [asm(f'vse32.v v{acc[0]}, (%0)',inputs=f'"r"(&{output})',clobbers=clobber)]
        lines += [f'{iv}+=(int)dw_vl;','}']
    else:
        lo=code(inner.init.rvalue);hi=code(inner.cond.right)
        if host:lines += ['size_t dw_max=DW_HOST_VLMAX;',f'float dw_a[{unroll_s}][DW_HOST_VLMAX]={{0}};']
        else:
            lines += ['size_t dw_max;',setvl('(size_t)-1','dw_max'),
                      asm('\\n\\t'.join(f'vmv.v.i v{r}, 0' for r in acc),clobbers=clobber)]
        lines += [header(nloop)+' {']
        if hloop:lines += [header(hloop)+' {']
        lines += [f'for ({iv}={lo}; {iv}<={hi};) {{']
        if host:
            lines += [f'dw_vl=dw_max<({hi})-{iv}+1?dw_max:({hi})-{iv}+1;']
            for j in range(unroll_s):
                inp=shifted(ip,sname,j)
                lines += [f'for(size_t dw_j=0;dw_j<dw_vl;dw_j++) dw_a[{j}][dw_j]=__builtin_fmaf((&{inp})[dw_j],(&{gp})[dw_j],dw_a[{j}][dw_j]);']
        else:
            lines += [setvl(f'({hi})-{iv}+1'),asm(f'vle32.v v{gr}, (%0)',inputs=f'"r"(&{gp})',clobbers=clobber)]
            for j,r in enumerate(acc):
                inp=shifted(ip,sname,j)
                if mode=='sl' and j:
                    lines += [asm(f'vfslide1down.vf v{xr}, v{xr}, %0',inputs=f'"f"(*(&{ip}+dw_vl+{j-1}))',clobbers=clobber)]
                else:lines += [asm(f'vle32.v v{xr}, (%0)',inputs=f'"r"(&{inp})',clobbers=clobber)]
                lines += [asm(f'vfmacc.vv v{r}, v{xr}, v{gr}',clobbers=clobber)]
        lines += [f'{iv}+=(int)dw_vl;','}']
        if hloop:lines += ['}']
        lines += ['}']
        if not host:lines += [setvl('dw_max')]
        for j,r in enumerate(acc):
            dest=shifted(output,sname,j)
            if host:lines += [f'float dw_sum{j}=0; for(size_t dw_j=0;dw_j<dw_max;dw_j++) dw_sum{j}+=dw_a[{j}][dw_j];',f'{dest}+=dw_sum{j};']
            else:
                lines += [f'float dw_sum{j};',asm(f'vmv.s.x v0, zero\n\tvfredusum.vs v0, v{r}, v0\n\tvfmv.f.s %0, v0',outputs=f'"=f"(dw_sum{j})',clobbers=clobber),f'{dest}+=dw_sum{j};']
    lines += ['}']
    # Escape newlines in asm strings (C generator is used only for scalar AST).
    replacement='\n'.join(lines).replace('\n\t','\\n\\t')
    def replace(node):
        for name,child in list(node.children()):
            if child is nloop:
                marker=ca.FuncCall(ca.ID('DW_VECTOR_REGION'),None)
                if '[' in name:
                    field,index=name[:-1].split('[');getattr(node,field)[int(index)]=marker
                else:setattr(node,name,marker)
            else:replace(child)
    replace(function)
    if nhwc:
        # First-batch vmv initialization replaces the scalar output-zero nest.
        zero_nests=[x for x in function.body.block_items if isinstance(x,ca.For) and var(x)=='k']
        assert len(zero_nests)==1
        function.body.block_items=[x for x in function.body.block_items if x is not zero_nests[0]]
    rendered=code(function)
    assert rendered.count('DW_VECTOR_REGION();')==1
    rendered=rendered.replace('DW_VECTOR_REGION();',replacement)
    prefix=text[:text.index('void dweight(void) {')]
    result='/* RVV lowered from batch-only Pluto schedule; numerical checks sampled. */\n#include <stddef.h>\n'
    if host:result+='#ifndef DW_HOST_VLMAX\n#define DW_HOST_VLMAX 7\n#endif\n'
    result+=prefix+rendered+'\n'
    info=dict(layout=layout,lmul=lmul,unroll_s=unroll_s,mode=mode,
              vector_axis='c' if nhwc else 't' if layout=='flat' else 'w',
              horizontal_reduction=not nhwc,tail_policy='dynamic channel strip mining' if nhwc else 'tu; reduce all initialized VLMAX lanes',
              batch_tile=meta['batch_tile'],registers_reserved=(unroll_s+3)*lmul,
              source_sha256=hashlib.sha256(Path(path).read_bytes()).hexdigest(),
              lowering='AST replacement of original n reduction subtree; outer Pluto tile/output loops retained')
    return result,info
