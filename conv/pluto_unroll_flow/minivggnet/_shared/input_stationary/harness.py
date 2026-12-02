"""Isolated copies of established integer-reference harnesses."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/pluto_unroll_flow/minivggnet/_shared/input_stationary'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

from pathlib import Path
import re
import threading
from pilot import ROOT,ROOTS,LAYERS
_lock=threading.Lock()
_prepared={}

def prepare(variant,layer,b):
    with _lock:
        key=(variant,layer,b)
        if key not in _prepared:_prepared[key]=_prepare(variant,layer,b)
        return _prepared[key]

def _prepare(variant,layer,b):
    c,p,ref=LAYERS[layer];group=layer+(f'_B{b}' if b else '')
    out=_ws.resource(_ws.resource(ROOTS[variant]/'harness')/group);out.mkdir(parents=True,exist_ok=True)
    old=_ws.resource(ROOT/('nchw' if variant=='nchw' else 'nchwc'))
    header=(_ws.resource(old/'dse.h')).read_text();main=(_ws.resource(old/'main.c')).read_text()
    if variant=='nchw':
        for key,value in [('C',c),('K',c),('P',p),('Q',p)]:header=re.sub(r'#define '+key+r' \d+',f'#define {key} {value}',header)
        header=header.replace('int min_vl;', 'int max_avl;')
        main=main.replace('#define PLUTO_CHECKSUM (-6895)',f'#define PLUTO_CHECKSUM ({ref})')
        start=main.index('    return k->min_vl');end=main.index('\n}',start)
        main=main[:start]+'    return k->lmul == 1 || vlmax[k->lmul/2] < (unsigned long)k->max_avl;'+main[end:]
    else:
        header=header.replace('int lmul, rbp, rbq;', 'int lmul, max_avl, axis_step;')
        # Existing NCHWc eligibility is B-dependent; the cc/kk stride changes actual AVL.
        main=main.replace('!lmul_adds_vl(dse_kernels[i].lmul, vlmax1)',
            '!(dse_kernels[i].lmul == 1 || vlmax1 * (unsigned long)(dse_kernels[i].lmul/2) < (unsigned long)dse_kernels[i].max_avl)')
        start=main.index('    for (int lmul = 1; lmul <= 8; lmul *= 2)')
        end=main.index('\n    return v1;',start)
        main=main[:start]+'''    for (int lmul = 1; lmul <= 8; lmul *= 2)
        printf("LMUL=%d VLMAX=%lu; eligibility uses each kernel's measured maximum AVL\\n",
               lmul, v1 * (unsigned long)lmul);'''+main[end:]
    (_ws.resource(out/'dse.h')).write_text(header);(_ws.resource(out/'is.h')).write_text('#include "dse.h"\n')
    (_ws.resource(out/'main.c')).write_text(main)
    return out

def hostmain(source):
    source=source.replace('asm volatile("fence; csrr %0, cycle" : "=r"(c) :: "memory");', 'c=0;')
    source=source.replace('asm volatile("fence; csrr %0, cycle" : "=r"(c));', 'c=0;')
    source=re.sub(r'asm volatile\("vsetvli %0, zero, e" SEWS ", m(\d), ta, ma" : "=r"\(([^)]+)\)\);', lambda m:f'{m[2]}=HOST_VLEN/32*{m[1]};',source)
    if 'static int runs_here(' in source:
        start=source.index('static int runs_here(');end=source.index('\n}',start)+2
        source=source[:start]+'static int runs_here(const dse_kernel_t *k) { (void)k; return 1; }'+source[end:]
    source=re.sub(r'skipped\[i\] = .*;', 'skipped[i] = 0;', source)
    if 'asm volatile' in source:raise ValueError('untranslated harness assembly')
    return source

def table(rows,variant,header='dse.h'):
    lines=[f'#include "{header}"']+[f'void dse_{r["kernel"]}(void);' for r in rows]
    if variant=='nchw':
        lines+=['const dse_kernel_t dse_pluto_kernels[]={']
        lines+=['{"%s",dse_%s,%d,0,0,0,0,0,%d,%d},'%(r['kernel'],r['kernel'],r['lmul'],r['mode']=='sl',r.get('max_avl',10000)) for r in rows]
        lines+=['};',f'const int dse_num_pluto_kernels={len(rows)};', 'const dse_kernel_t dse_gen_kernels[1]={{0}};', 'const int dse_num_gen_kernels=0;']
    else:
        lines+=['const dse_kernel_t dse_kernels[]={']
        lines+=['{"%s",dse_%s,%d,%d,%d,%d},'%(r['kernel'],r['kernel'],r['lmul'],r.get('max_avl',10000),r.get('max_axis_step',1),r['mode']=='db') for r in rows]
        lines+=['};',f'const int dse_num_kernels={len(rows)};']
    return '\n'.join(lines)+'\n'
