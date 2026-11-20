#!/usr/bin/env python3
"""Generate a separate split candidate, preserving all measured sources/artifacts.

Ara's NP2 SLDU path is bypassed: all nonzero offsets are powers of two.
Intermediate VL = final length + shifts still to be applied. Two dead operand
groups alternate; source accumulators are never overwritten.
"""
import copy
import hashlib
import json
from pathlib import Path
import prepare

HERE=Path(__file__).resolve().parent


def generate(text,m):
    lines=text.splitlines();out=[];i=0
    while i<len(lines):
        hit=prepare.STORE.fullmatch(lines[i])
        if not hit:out.append(lines[i]);i+=1;continue
        stores=[]
        while i<len(lines) and (hit:=prepare.STORE.fullmatch(lines[i])):
            stores.append(hit.groupdict());i+=1
        regs={int(s['reg']) for s in stores}
        free=[r for r in range(32-m,-1,-m) if r not in regs]
        assert len(free)>=2,'Two dead operand groups required'
        a,b=free[:2];origin=stores[0]['x'];indent=stores[0]['indent']
        assert all(s['x']==origin for s in stores)
        body=['{',f'  size_t fc_start=(size_t)({origin});','  size_t fc_off=0;',
            '  while(fc_off<vl) {','    size_t fc_t=fc_start+fc_off;',
            '    size_t fc_col=fc_t%FC_WP;',
            '    size_t fc_len=FC_WP-fc_col;',
            '    if(fc_len>vl-fc_off)fc_len=vl-fc_off;',
            '    if(fc_col>=FC_H){fc_off+=fc_len;continue;}',
            '    if(fc_len>FC_H-fc_col)fc_len=FC_H-fc_col;']
        def setvl(expr):return f'asm volatile("vsetvli zero, %0, e32, m{m}, ta, ma" :: "r"((size_t)({expr})) : "memory");'
        def slide(dst,src):
            clobbers=', '.join(f'"v{r}"' for r in range(dst,dst+m))+', "memory"'
            return f'asm volatile("vslidedown.vx v{dst}, v{src}, %0" :: "r"(fc_shift) : {clobbers});'
        def store(reg,s):return f'asm volatile("vse32.v v{reg}, (%0)" :: "r"(&D[{s["n"]}][{s["c"]}][fc_t/FC_WP][fc_col]) : "memory");'
        for s in stores:
            body+=['    {','      size_t fc_pending=fc_off;',
                   '      if(!fc_pending) {','        '+setvl('fc_len'),
                   '        '+store(int(s['reg']),s),'      } else {',
                   '        size_t fc_shift=fc_pending & -fc_pending;',
                   '        fc_pending-=fc_shift;',
                   '        '+setvl('fc_len+fc_pending'),
                   '        '+slide(a,int(s['reg'])),
                   '        unsigned fc_bank=0;',
                   '        while(fc_pending) {',
                   '          fc_shift=fc_pending & -fc_pending;',
                   '          fc_pending-=fc_shift;',
                   '          '+setvl('fc_len+fc_pending'),
                   '          if(!fc_bank) { '+slide(b,a)+' }',
                   '          else { '+slide(a,b)+' }',
                   '          fc_bank^=1;', '        }',
                   '        if(!fc_bank) { '+store(a,s)+' }',
                   '        else { '+store(b,s)+' }',
                   '      }','    }']
        body+=['    fc_off+=fc_len;','  }','  '+setvl('vl'),'}']
        out.extend(indent+s for s in body)
    return '\n'.join(out)+'\n'


suite=copy.deepcopy(json.loads((HERE/'selection.json').read_text()))
folder=HERE/'candidate_p2';folder.mkdir(exist_ok=True)
for c in suite['cases']:
    base=HERE/c['directory'];original=(base/'separate.c').read_text()
    text=original.replace('void run_case(void) { compute(); compact_output(); }','void run_case(void) { compute(); }')
    assert text!=original
    source=generate(text,c['lmul'])
    path=base/'split_p2.c';path.write_text(source)
    c['sources']['split_p2.c']=hashlib.sha256(path.read_bytes()).hexdigest()
suite['policy']='NP2 workaround candidate, not FPGA validated; original measured sources/binaries untouched'
(folder/'selection.json').write_text(json.dumps(suite,indent=2)+'\n')
print('Created',len(suite['cases']),'power-of-two split candidates')
