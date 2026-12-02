"""Scalar RVV semantics for correctness, never FPGA cycle estimates."""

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

import re
from pathlib import Path

def scalarize(source):
    source=source.replace('  size_t avl, vl;', '  size_t avl, vl;\n  float hv[32][72];\n  unsigned char seen[sizeof(O)/sizeof(elem_t)]={0};\n  size_t observed_avl=0;\n  unsigned long long ni=0,nw=0,nb=0,no_read=0,no_write=0,nmac=0,nred=0;')
    source='#include <assert.h>\n#include <stdio.h>\n'+source
    source=source.replace('#include "is.h"','#include "is.h"\n'+_ws.resource(_ws.resource(Path(__file__)).with_name('host_helpers.h')).read_text())
    name=re.search(r'void dse_(\w+)\(void\)',source)[1]
    end=source.rfind('}')
    source=source[:end]+'for(size_t i=0;i<sizeof(O)/sizeof(elem_t);i++) assert(seen[i]);\n'+f'printf("HOST_AVL {name} %lu\\n",(unsigned long)observed_avl);\n'+f'printf("HOST_TRAFFIC {name} %llu %llu %llu %llu %llu %llu %llu\\n",ni,nw,nb,no_read,no_write,nmac,nred);\n'+source[end:]
    out=[]
    for line in source.splitlines():
        if 'asm volatile' not in line:
            if '// IS_INPUT_SCALAR_LOAD' in line:out.append('ni++;')
            if re.search(r'= bias\[',line):out.append('nb++;')
            if '// IS_PARTIAL_OUTPUT_LOAD' in line:
                ref=line.split('=',1)[1].split(';')[0].strip()
                out.append(f'assert(seen[&{ref}-(elem_t*)O]);')
                out.append('no_read++;')
            if '// IS_PARTIAL_OUTPUT_STORE' in line:
                ref=line.split('=',1)[0].strip()
                out.append(f'seen[&{ref}-(elem_t*)O]=1;')
                out.append('no_write++;')
            out.append(line);continue
        s=line.strip().replace(' : "memory");', ');')
        m=re.fullmatch(r'asm volatile\("vsetvli %0, %1, e32, m(\d), ta, ma" : "=r"\(vl\) : "r"\(avl\)\);',s)
        if m:out.append(f'if(avl>observed_avl) observed_avl=avl; vl = avl < HOST_VLEN/32*{m[1]} ? avl : HOST_VLEN/32*{m[1]}; assert(vl<=64);');continue
        m=re.fullmatch(r'asm volatile\("v(l|s)(s?)e32.v v(\d+), \(%0\)(?:, %1)?" :: "r"\((.*?)\)(?:, "r"\(\(long\)(\d+)\))?\);',s)
        if m:
            stride=int(m[5] or 4)//4;r=m[3];ptr=m[4]
            kind='ni' if ptr.startswith('&I[') else 'nw' if ptr.startswith('&W[') else 'nb' if ptr.startswith('&bias[') else 'no_read' if m[1]=='l' else 'no_write'
            out.append(f'{kind}+=vl;')
            if m[1]=='l':out.append(f'hl(hv[{r}],{ptr},vl,{stride},'+('seen' if ptr.startswith('&O[') else '0')+');')
            else:out.append(f'hs({ptr},hv[{r}],vl,{stride},seen);')
            continue
        m=re.fullmatch(r'asm volatile\("vfmv.v.f v(\d+), %0" :: "f"\((.*)\)\);',s)
        if m:
            if m[2].startswith('bias['):out.append('nb++;')
            out.append(f'hfill(hv[{m[1]}],{m[2]},vl);');continue
        m=re.fullmatch(r'asm volatile\("vmv.v.v v(\d+), v(\d+)"\);',s)
        if m:out.append(f'hcopy(hv[{m[1]}],hv[{m[2]}],vl);');continue
        m=re.fullmatch(r'asm volatile\("vfmacc.vf v(\d+), %0, v(\d+)" :: "f"\((.*)\)\);',s)
        if m:
            out.append('nmac+=vl;'+('nw++;' if m[3].startswith('W[') else ''))
            out.append(f'hfma(hv[{m[1]}],({m[3]}),hv[{m[2]}],vl);');continue
        m=re.fullmatch(r'asm volatile\("vfslide1down.vf v(\d+), v(\d+), %0" :: "f"\((.*)\)\);',s)
        if m:out.append(f'ni++; hslide(hv[{m[1]}],hv[{m[2]}],{m[3]},vl);');continue
        m=re.fullmatch(r'asm volatile\("vfmul.vv v(\d+), v(\d+), v(\d+)"\);',s)
        if m:out.append(f'nmac+=vl; hmul(hv[{m[1]}],hv[{m[2]}],hv[{m[3]}],vl);');continue
        m=re.fullmatch(r'asm volatile\("vfmacc.vv v(\d+), v(\d+), v(\d+)"\);',s)
        if m:out.append(f'nmac+=vl; hvfma(hv[{m[1]}],hv[{m[2]}],hv[{m[3]}],vl);');continue
        m=re.fullmatch(r'asm volatile\("vfmv.s.f v(\d+), %0" :: "f"\((.*)\)\);',s)
        if m:out.append(f'hv[{m[1]}][0]={m[2]};');continue
        m=re.fullmatch(r'asm volatile\("vfredosum.vs v(\d+), v(\d+), v(\d+)"\);',s)
        if m:out.append(f'nred++; hv[{m[1]}][0]=hred(hv[{m[3]}][0],hv[{m[2]}],vl);');continue
        m=re.fullmatch(r'asm volatile\("vfmv.f.s %0, v(\d+)" : "=f"\((.*)\)\);',s)
        if m:out.append(f'{m[2]}=hv[{m[1]}][0];');continue
        raise ValueError('unmodelled instruction: '+s)
    return '\n'.join(out)+'\n'
