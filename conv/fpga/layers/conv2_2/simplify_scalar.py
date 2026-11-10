#!/usr/bin/env python3
"""Emit scalar C from the existing NCHW translator's simplified Pluto AST.

Only removes proven-dead loops / expands <=3 taps using the same established
simplifier as RVV lowering. Preserves for initializers and cleanup branches.
Used when raw, unreachable unroll expansions exceed the compiler memory cap.
"""
import hashlib
import json
from pathlib import Path
import sys

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE/'nchw'))
import pluto2rvv as p

def main():
    d=Path(sys.argv[1]).resolve()
    tree,decl,tile=p.load_pluto(str(d),'dynamic')
    source=(d/'out.c').read_text()
    start=source.index('void conv_nchw')
    end=source.index('int printf',start)
    lines=['void conv_nchw(void) {','  '+decl,'  int lbv, ubv;']
    def put(indent,text):lines.append('  '*indent+text)
    def emit(n,indent):
        if isinstance(n,p.Init):put(indent,f'{n.var}={n.val};')
        elif isinstance(n,p.If):
            put(indent,f'if ({n.cond}) {{')
            for child in n.body:emit(child,indent+1)
            put(indent,'}')
        elif isinstance(n,p.Loop):
            # This single-trip wrapper was introduced for whole-row strips;
            # scalar code already has explicit vector-loop bounds below.
            synthetic=n.is_strip and n.lbv=='0' and n.ubv==str(p.ROW-1)
            put(indent,'{' if synthetic else f'for ({n.init};{n.cond};{n.step}) {{')
            for child in n.body:emit(child,indent+1)
            put(indent,'}')
        else:
            put(indent,f'lbv={n.lbv}; ubv={n.ubv};')
            put(indent,f'for ({n.var}=lbv;{n.var}<=ubv;{n.var}++) {{')
            for st in n.stmts:
                target=f'O[0][{st["k"]}][{st["p"]}][{st["tv"]}]'
                if st['kind']=='bias':put(indent+1,f'{target}=bias[{st["k"]}];')
                else:put(indent+1,f'{target} += I[0][{st["c"]}][{st["row"]}][{st["col"]}] * W[{st["k"]}][{st["c"]}][{st["r"]}][{st["s"]}];')
            put(indent,'}')
    for node in tree:emit(node,1)
    lines.append('}')
    out=d/'out_simplified.c'
    out.write_text(source[:start]+'\n'.join(lines)+'\n'+source[end:])
    (d/'simplification.json').write_text(json.dumps(dict(original_sha256=hashlib.sha256(source.encode()).hexdigest(),simplified_sha256=hashlib.sha256(out.read_bytes()).hexdigest(),transform='existing NCHW load_pluto/simplify AST, no schedule replacement'),indent=2)+'\n')
    print(out)

if __name__=='__main__':main()
