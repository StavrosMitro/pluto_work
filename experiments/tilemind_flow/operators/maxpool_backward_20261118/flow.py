#!/usr/bin/env python3
"""Batch32 backward pooling, fixed complete 2x2 windows, LLC-only scalar flow."""
import hashlib
import json
from pathlib import Path
import subprocess

HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[3]
DEST=ROOT/'operators/tilemind_flow/minivggnet'
LAYOUTS=('NCHW','NHWC_to_NCHW','NHWC')

def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()

def make(layer,C,H,layout):
    O=H//2;ni=32*C*H*H;no=32*C*O*O
    axes=('c','out_y','out_x') if layout=='NCHW' else ('out_y','out_x','c')
    dims=dict(n=32,c=C,out_y=O,out_x=O)
    src=(f'n*{C*O*O}+c*{O*O}+out_y*{O}+out_x' if layout=='NCHW' else
         f'n*{C*O*O}+(out_y*{O}+out_x)*{C}+c')
    destinations=[]
    for ry,rx in ((0,0),(0,1),(1,0),(1,1)):
        destinations.append(f'n*{C*H*H}+c*{H*H}+(2*out_y+{ry})*{H}+2*out_x+{rx}' if layout!='NHWC' else
            f'n*{C*H*H}+((2*out_y+{ry})*{H}+2*out_x+{rx})*{C}+c')
    function=f'mp_{layer}_{layout.lower()}_backward_batch32'
    header=f'void {function}(const float d_output[restrict {no}], const int indices[restrict {no}], float d_input[restrict {ni}]) {{\n'
    loops=''.join('    '*(i+1)+f'for (int {a}=0; {a}<{dims[a]}; {a}++) {{\n' for i,a in enumerate(('n',*axes)))
    body=''.join('                    '+f'd_input[{d}] = (indices[{src}] == {k}) ? d_output[{src}] : 0.0f;\n' for k,d in enumerate(destinations))
    close=''.join('    '*(i+1)+'}\n' for i in reversed(range(4)))
    routing=loops+body+close
    reference=header+'    /* Literal zero-then-route semantics of the supplied backward. */\n'+f'    for (int z=0; z<{ni}; z++) d_input[z]=0.0f;\n'+routing+'}\n'
    # For these exact shapes every input position belongs to exactly one window.
    # The four assignments overwrite the entire destination, even for invalid idx.
    specialized=header+'    /* Full 2x2 coverage: the separate zero pass is redundant. */\n#pragma scop\n'+routing+'#pragma endscop\n}\n'
    folder=DEST/layer/'bwd'/layout/'scalar';folder.mkdir(parents=True,exist_ok=True)
    for name,text in (('scalar.c',reference),('pluto_input.c',specialized)):
        if (folder/name).exists() and (folder/name).read_text()!=text:raise RuntimeError('Refusing to overwrite edited source: '+str(folder/name))
        (folder/name).write_text(text)
    return dict(layer=layer,layout=layout,channels=C,height=H,batch=32,function=function,
        input_elements=no,indices_elements=no,output_elements=ni,whole_batch_bytes=4*(ni+2*no),
        source=str((folder/'pluto_input.c').relative_to(ROOT)),source_sha256=sha(folder/'pluto_input.c'),
        scalar_reference=str((folder/'scalar.c').relative_to(ROOT)),reference_sha256=sha(folder/'scalar.c'),
        flow=str((HERE/layer/layout/'flow').relative_to(ROOT)),zero_pass_removed_by_coverage_proof=True,
        pluto_zero_route_fusion_claimed=False)

def main():
    rows=[make(layer,C,H,layout) for layer,C,H in [('pool1',32,32),('pool2',64,16)] for layout in LAYOUTS]
    (HERE/'CASES.json').write_text(json.dumps(rows,indent=2)+'\n')
    for row in rows:
        folder=ROOT/row['flow'];folder.parent.mkdir(parents=True,exist_ok=True)
        cmd=[str(Path.home()/'.venvs/tilemind/bin/python'),'-B',str(ROOT/'tools/tilemind/flow.py'),
             '--input',str(ROOT/row['source']),'--function',row['function'],'--out-dir',str(folder),
             '--cache-bytes','2097152','--vector-policy','none','--timeout','45']
        with (folder.parent/'flow.log').open('w') as log:
            r=subprocess.run(cmd,cwd=ROOT,stdout=log,stderr=subprocess.STDOUT,timeout=240)
        print(row['layer'],row['layout'],r.returncode,flush=True)
        if r.returncode:print((folder.parent/'flow.log').read_text()[-1600:],flush=True)

if __name__=='__main__':main()
