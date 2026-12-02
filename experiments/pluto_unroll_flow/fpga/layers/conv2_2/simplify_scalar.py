#!/usr/bin/env python3
"""Emit scalar C from the existing NCHW translator's simplified Pluto AST.

Only removes proven-dead loops / expands <=3 taps using the same established
simplifier as RVV lowering. Preserves for initializers and cleanup branches.
Used when raw, unreachable unroll expansions exceed the compiler memory cap.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'experiments/pluto_unroll_flow/fpga/layers/conv2_2'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import hashlib
import json
from pathlib import Path
import sys

HERE=_ws.resource(_workspace_root / 'experiments/fpga/layers/conv2_2')
sys.path.insert(0,str(_ws.resource(_workspace_root / 'experiments/fpga/layers/conv2_2/nchw')))
import pluto2rvv as p

def main():
    d=_ws.resource(_ws.resource(Path(sys.argv[1])).resolve())
    tree,decl,tile=p.load_pluto(str(d),'dynamic')
    source=(_ws.resource(d/'out.c')).read_text()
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
    out=_ws.resource(d/'out_simplified.c')
    out.write_text(source[:start]+'\n'.join(lines)+'\n'+source[end:])
    (_ws.resource(d/'simplification.json')).write_text(json.dumps(dict(original_sha256=hashlib.sha256(source.encode()).hexdigest(),simplified_sha256=hashlib.sha256(out.read_bytes()).hexdigest(),transform='existing NCHW load_pluto/simplify AST, no schedule replacement'),indent=2)+'\n')
    print(out)

if __name__=='__main__':main()
