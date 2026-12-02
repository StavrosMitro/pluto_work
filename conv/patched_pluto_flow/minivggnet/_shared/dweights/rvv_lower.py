#!/usr/bin/env python3
"""Lower verified batch-only Pluto dW schedules to direct RVV kernels.

NCHW/Flat: lane-private spatial partial sums, one horizontal sum per output
and batch tile. Optional full s=3 output unroll with shared G and input slides.
NHWC: channel vectors retained across the n,h,w reduction, no horizontal sum.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/patched_pluto_flow/minivggnet/_shared/dweights'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import copy
import hashlib
import json
from pathlib import Path
import re
from pycparser import c_ast as ca,c_parser,c_generator
import format_rvv
# CGenerator keeps indentation state: one per call, safe across worker threads.
def code(n):return c_generator.CGenerator().visit(n)
def nodes(n):
    yield n
    for _,child in n.children():yield from nodes(child)
def header(loop):return f'for ({code(loop.init)}; {code(loop.cond)}; {code(loop.next)})'
def var(loop):return loop.init.lvalue.name
def shifted(text,name,delta):return re.sub(r'\b'+re.escape(name)+r'\b',f'({name}+{delta})',text) if delta else text
def asm(text,outputs='',inputs='',clobbers='"memory"'):
    """One instruction per source line; keep one ordered scheduling block.

    Adjacent C string literals concatenate without changing the assembler
    template. Constraints describe compiler-visible effects, not instructions.
    """
    instructions=text.replace('\\n\\t','\n').splitlines()
    lines=['asm volatile (']
    for i,instruction in enumerate(instructions):
        lines.append('  '+json.dumps(instruction.strip()+('\n\t' if i+1<len(instructions) else '')))
    lines += [f'  : {outputs}',f'  : {inputs}']
    if clobbers:
        registers=[r.strip() for r in clobbers.split(',')]
        for i in range(0,len(registers),4):
            lines.append(('  : ' if i==0 else '    ')+', '.join(registers[i:i+4])+(',' if i+4<len(registers) else ''))
    lines.append(');')
    return '\n'.join(lines)

def generate(path,meta,lmul=1,unroll_s=1,mode='ld',host=False):
    assert lmul in (1,2,4,8) and unroll_s in (1,3)
    layout=meta['layout'];nhwc=layout=='nhwc'
    full_span=meta['shape']['C'] if nhwc else meta['shape']['Q']
    fixed_vl=layout!='flat' and full_span>0 and full_span&(full_span-1)==0
    assert not nhwc or (unroll_s==1 and mode=='ld')
    assert mode in ('ld','sl') and (mode!='sl' or unroll_s==3)
    assert (unroll_s+3)*lmul<=32
    text=_ws.resource(Path(path)).read_text()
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
    def writes(*starts):return ','.join(f'"v{r}"' for r in sorted({b+j for b in starts for j in range(lmul)}))
    def setvl(avl,out='dw_vl',policy='tu',state_only=False):
        return asm(f'vsetvli %0, %1, e32, m{lmul}, {policy}, ma',f'"=r"({out})',
                   f'"r"((size_t)({avl}))',clobbers='' if state_only else '"memory"')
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
        else:lines += [*(['dw_vl=dw_fixed_vl;'] if fixed_vl else [setvl(f'({hi})-{iv}+1')]),f'if({first}) {{',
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
        span=meta['shape']['P']*(meta['shape']['Q']+2) if layout=='flat' else meta['shape']['Q']
        assert lo=='0' and int(hi)==span-1,'Full, zero-based SIMD axis required'
        if host:lines += [f'float dw_a[{unroll_s}][DW_HOST_VLMAX]={{0}};']
        else:
            # The previous region's final reduction restored the initialized
            # lane span. All lanes of each new accumulator must start at zero.
            if fixed_vl:lines += ['dw_vl=dw_max;']
            lines += [asm('\\n\\t'.join(f'vmv.v.i v{r}, 0' for r in acc),clobbers=writes(*acc))]
        lines += [header(nloop)+' {']
        if hloop:lines += [header(hloop)+' {']
        chunk=[]
        if host:
            for j in range(unroll_s):
                inp=shifted(ip,sname,j)
                chunk += [f'for(size_t dw_j=0;dw_j<dw_vl;dw_j++) dw_a[{j}][dw_j]=__builtin_fmaf((&{inp})[dw_j],(&{gp})[dw_j],dw_a[{j}][dw_j]);']
        else:
            # One scheduling block: exact written-register clobbers and one
            # memory barrier for the actual I/G reads. Persistent seed v0 is
            # read only by reductions, never destroyed by a chunk.
            operands=[f'"r"(&{gp})',f'"r"(&{ip})']
            instructions=[f'vle32.v v{gr}, (%0)',f'vle32.v v{xr}, (%1)']
            for j,r in enumerate(acc):
                inp=shifted(ip,sname,j)
                if mode=='sl' and j:
                    operands.append(f'"f"(*(&{ip}+dw_vl+{j-1}))')
                    instructions.append(f'vfslide1down.vf v{xr}, v{xr}, %{len(operands)-1}')
                elif j:
                    operands.append(f'"r"(&{inp})')
                    instructions.append(f'vle32.v v{xr}, (%{len(operands)-1})')
                instructions.append(f'vfmacc.vv v{r}, v{xr}, v{gr}')
            chunk += [asm('\\n\\t'.join(instructions),inputs=', '.join(operands),
                          clobbers=writes(*acc,xr,gr)+',"memory"')]
        # A single dynamic strip-mining body handles every returned VL,
        # including the last partial vector. No static full/tail split.
        lines += [f'for ({iv}={lo}; {iv}<={hi}; {iv}+=(int)dw_vl) {{']
        if host:lines += [f'dw_vl=dw_max<({hi})-{iv}+1?dw_max:({hi})-{iv}+1;']
        elif not fixed_vl:lines += [setvl(f'({hi})-{iv}+1',state_only=True)]
        lines += ['/* DW_STRIP_CHUNK_BEGIN */',*chunk,'/* DW_STRIP_CHUNK_END */','}']
        if hloop:lines += ['}']
        lines += ['}']
        if not host and not fixed_vl:lines += [setvl('dw_max',state_only=True)]
        for j,r in enumerate(acc):
            dest=shifted(output,sname,j)
            if host:lines += [f'float dw_sum{j}=0; for(size_t dw_j=0;dw_j<dw_max;dw_j++) dw_sum{j}+=dw_a[{j}][dw_j];',f'{dest}+=dw_sum{j};']
            else:
                # The input temporary is dead after the span. Use it for the
                # scalar reduction result; persistent v0 remains a zero seed.
                lines += [f'float dw_sum{j};',asm(f'vfredusum.vs v{xr}, v{r}, v0\n\tvfmv.f.s %0, v{xr}',outputs=f'"=f"(dw_sum{j})',clobbers=f'"v{xr}"'),f'{dest}+=dw_sum{j};']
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
    if not nhwc:
        first=next(i for i,n in enumerate(function.body.block_items)
                   if isinstance(n,ca.For) and re.fullmatch(r't\d+',var(n)))
        function.body.block_items.insert(first,ca.FuncCall(ca.ID('DW_VECTOR_SETUP'),None))
    if nhwc:
        # First-batch vmv initialization replaces the scalar output-zero nest.
        zero_nests=[x for x in function.body.block_items if isinstance(x,ca.For) and var(x)=='k']
        assert len(zero_nests)==1
        function.body.block_items=[x for x in function.body.block_items if x is not zero_nests[0]]
        if fixed_vl and not host:
            first=next(i for i,n in enumerate(function.body.block_items)
                       if isinstance(n,ca.For) and re.fullmatch(r't\d+',var(n)))
            function.body.block_items.insert(first,ca.FuncCall(ca.ID('DW_VECTOR_SETUP'),None))
    rendered=code(function)
    assert rendered.count('DW_VECTOR_REGION();')==1
    rendered=rendered.replace('DW_VECTOR_REGION();',replacement)
    if not nhwc:
        if host:setup=f'size_t dw_max=DW_HOST_VLMAX<{span}?DW_HOST_VLMAX:{span};'
        else:
            setup='size_t dw_max;\n'
            if fixed_vl:setup+=setvl(str(span),'dw_max',state_only=True)+'\n'
            else:setup+=(setvl('(size_t)-1','dw_max',state_only=True)+
                         f'\nif(dw_max>{span}) {{\n'+setvl(str(span),'dw_max',state_only=True)+'\n}\n')
            setup+=asm('vmv.s.x v0, zero',clobbers='"v0"')
        rendered=rendered.replace('DW_VECTOR_SETUP();',setup)
    elif fixed_vl and not host:
        rendered=rendered.replace('DW_VECTOR_SETUP();','size_t dw_fixed_vl;\n'+setvl(str(full_span),'dw_fixed_vl',state_only=True))
    prefix=text[:text.index('void dweight(void) {')]
    result='/* RVV lowered from batch-only Pluto schedule; numerical checks sampled. */\n#include <stddef.h>\n'
    if host:result+='#ifndef DW_HOST_VLMAX\n#define DW_HOST_VLMAX 7\n#endif\n'
    result+=prefix+rendered+'\n'
    info=dict(layout=layout,lmul=lmul,unroll_s=unroll_s,mode=mode,
              vector_axis='c' if nhwc else 't' if layout=='flat' else 'w',
              horizontal_reduction=not nhwc,tail_policy='dynamic channel strip mining' if nhwc else 'tu; reduce all initialized VLMAX lanes',
              batch_tile=meta['batch_tile'],registers_reserved=(unroll_s+3)*lmul,
              source_sha256=hashlib.sha256(_ws.resource(Path(path)).read_bytes()).hexdigest(),
              lowering='AST replacement of original n reduction subtree; outer Pluto tile/output loops retained')
    if not nhwc:info.update(vector_setup='One VLMAX query; initialized lane span=min(VLMAX,spatial span); persistent zero seed',
        strip_mining='Single dynamic vsetvli loop; no full/tail duplication or inner tail conditional',
        reduction_seed='v0 immutable; result in dead input temporary',chunk_paths=1,
        clobbers='Written vector registers only; one memory clobber per load/FMA/slide chunk',
        input_schedule='s3 reuse; forward next-stream early-load pipeline requires additional output unrolling')
    if fixed_vl:
        info.update(vector_configuration='Once per function; power-of-two full axis; dynamic returned-VL step retained',
                    invariant_vl=True,final_vl_restore=False)
        if not nhwc:info.update(vector_setup='One full-axis AVL setup; persistent zero seed',
                               strip_mining='Dynamic returned-VL step with invariant hardware configuration')
    result=format_rvv.present(result,meta,lmul,dict(k=1,c=1,r=1,s=unroll_s),1,info,'host' if host else 'rvv')
    return result,info
