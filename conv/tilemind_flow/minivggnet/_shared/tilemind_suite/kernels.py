"""FP32 MiniVGGNet full-variant convolution contracts and independent checks.

FLAT is the historical padded spatial stream. dInput receives padded dY and
spatially flipped/transposed weights; NHWC dWeights uses RSCK output weights.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/tilemind_flow/minivggnet/_shared/tilemind_suite'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import itertools
import json
from pathlib import Path

LAYERS = {'conv1_1': dict(N=32, C=3, K=32, H=32),
          'conv2_1': dict(N=32, C=32, K=64, H=16)}
LAYOUTS = ('nchw', 'flat', 'nhwc')
PASSES = ('fwd', 'dinput', 'dweights')


def spec(layer, layout, operation):
    dims = dict(LAYERS[layer]); n,c,k,h = (dims[x] for x in ('N','C','K','H'))
    di = operation == 'dinput'; dw = operation == 'dweights'
    ci,co = (k,c) if di else (c,k)
    ranges = dict(n=n,c=ci,k=co,h=h,w=h,r=3,s=3,t=h*(h+2))
    if dw:
        ranges.update(c=c,k=k)
        shapes = (dict(I=[n,c,(h+2)*(h+2)+2],W=[n,k,h*(h+2)],O=[k,c,3,3]) if layout=='flat'
                  else dict(I=[n,c,h+2,h+2],W=[n,k,h,h],O=[k,c,3,3]) if layout=='nchw'
                  else dict(I=[n,h+2,h+2,c],W=[n,h,h,k],O=[3,3,c,k]))
        out = 'O[r][s][c][k]' if layout=='nhwc' else 'O[k][c][r][s]'
        inp = 'I[n][h+r][w+s][c]' if layout=='nhwc' else f'I[n][c][t+r*{h+2}+s]' if layout=='flat' else 'I[n][c][h+r][w+s]'
        weight = 'W[n][h][w][k]' if layout=='nhwc' else 'W[n][k][t]' if layout=='flat' else 'W[n][k][h][w]'
        order = ['k','r','s','c','n','h','w'] if layout=='nhwc' else ['k','c','r','s','n','t'] if layout=='flat' else ['k','c','r','s','n','h','w']
        reduction = ['n','t'] if layout=='flat' else ['n','h','w']
        vector = 'k' if layout=='nhwc' else 't' if layout=='flat' else 'w'
        unroll_axis = 'c' if layout=='nhwc' else 's'
    else:
        shapes = (dict(I=[n,ci,(h+2)*(h+2)+2],W=[co,ci,3,3],O=[n,co,h*(h+2)]) if layout=='flat'
                  else dict(I=[n,ci,h+2,h+2],W=[co,ci,3,3],O=[n,co,h,h]) if layout=='nchw'
                  else dict(I=[n,h+2,h+2,ci],W=[3,3,ci,co],O=[n,h,h,co]))
        out = 'O[n][h][w][k]' if layout=='nhwc' else 'O[n][k][t]' if layout=='flat' else 'O[n][k][h][w]'
        inp = 'I[n][h+r][w+s][c]' if layout=='nhwc' else f'I[n][c][t+r*{h+2}+s]' if layout=='flat' else 'I[n][c][h+r][w+s]'
        weight = 'W[r][s][c][k]' if layout=='nhwc' else 'W[k][c][r][s]'
        order = ['n','k','h','w','r','s','c'] if layout=='nhwc' else ['n','k','t','c','r','s'] if layout=='flat' else ['n','k','h','w','c','r','s']
        reduction = ['r','s','c'] if layout=='nhwc' else ['c','r','s']
        vector = 'k' if layout=='nhwc' else 't' if layout=='flat' else 'w'
        unroll_axis = 'w' if layout=='nhwc' else 'k'
        if operation=='fwd': shapes['bias']=[co]
    return dict(name=f'{layer}_{layout}_{operation}',layer=layer,layout=layout,operation=operation,
                shape=dims,arrays=shapes,ranges=ranges,order=order,reduction_axes=reduction,
                vector_axis=vector,vector_kind='reduction' if dw and layout!='nhwc' else 'output',
                unroll_axis=unroll_axis,statement=f'{out} += {inp} * {weight};')


def source(case):
    declarations = ['float '+name+''.join(f'[{n}]' for n in shape)+';' for name,shape in case['arrays'].items()]
    lines = declarations+['void kernel(void) {','  int '+','.join(case['order'])+';', '#pragma scop']
    lines += ['  '*i+f'for ({axis}=0; {axis}<{case["ranges"][axis]}; {axis}++)'
              for i,axis in enumerate(case['order'],1)]
    return '\n'.join(lines+['  '*(len(case['order'])+1)+case['statement'],'#pragma endscop','}'])+'\n'


def cases():
    return [spec(*args) for args in itertools.product(LAYERS,LAYOUTS,PASSES)]


def write_inputs(root):
    for case in cases():
        directory = root/case['name']; directory.mkdir(parents=True)
        (_ws.resource(directory/'input.c')).write_text(source(case))
        (_ws.resource(directory/'case.json')).write_text(json.dumps(case,indent=2)+'\n')


def harness(case, include, call='kernel', poison=False):
    """Check mathematical convolution/adjoints, independent of Pluto order.

    Flat padding outputs are checked too; dW G padding is explicitly zero.
    dInput checks gather against the unflipped-weight adjoint definition.
    """
    n,c,k,h = (case['shape'][x] for x in ('N','C','K','H'))
    layout,op = case['layout'],case['operation']
    ci,co = (k,c) if op=='dinput' else (c,k)
    def ref(name, indices):return name+''.join(f'[{x}]' for x in indices)
    def xref(nn,cc,yy,xx):
        return ref('I',[nn,yy,xx,cc] if layout=='nhwc' else [nn,cc,f'({yy})*{h+2}+({xx})'] if layout=='flat' else [nn,cc,yy,xx])
    def wref(oo,cc,rr,ss):return ref('W',[rr,ss,cc,oo] if layout=='nhwc' else [oo,cc,rr,ss])
    def oref(nn,oo,yy,xx):return ref('O',[nn,yy,xx,oo] if layout=='nhwc' else [nn,oo,f'({yy})*{h+2}+({xx})'] if layout=='flat' else [nn,oo,yy,xx])
    pre = f'#include "{include}"\n#include <stdio.h>\n#include <math.h>\n'
    pre += 'static float xv(int n,int c,int y,int x){return (float)((n*3+c*5+y*7+x*2)%11-5);}\n'
    pre += 'static float wv(int k,int c,int r,int s){return (float)((k*3+c*2+r*5+s*4)%7-3);}\n'
    lines = [pre,'int main(void) {','int bad=0; long checked=0; double maxerr=0;']
    # Raw arrays start at zero, including all padding/guards.
    for name,shape in case['arrays'].items():
        size=1
        for length in shape:size*=length
        lines.append(f'for(long q=0;q<{size};q++) ((float*){name})[q]=0;')
    lines += [f'for(int n=0;n<{n};n++) for(int c=0;c<{ci if op!="dweights" else c};c++)',
              f'for(int y=0;y<{h};y++) for(int x=0;x<{h};x++) '+xref('n','c','y+1','x+1')+'=xv(n,c,y,x);']
    if op=='dweights':
        grad=ref('W',['n','y','x','k'] if layout=='nhwc' else ['n','k',f'y*{h+2}+x'] if layout=='flat' else ['n','k','y','x'])
        lines += [f'for(int n=0;n<{n};n++) for(int k=0;k<{k};k++) for(int y=0;y<{h};y++) for(int x=0;x<{h};x++) {grad}=xv(n,k,y,x);']
        out=ref('O',['r','s','c','k'] if layout=='nhwc' else ['k','c','r','s'])
        lines += [f'{call}();',f'for(int k=0;k<{k};k++) for(int c=0;c<{c};c++) for(int r=0;r<3;r++) for(int s=0;s<3;s++) {{',
                  'double reference=0;',f'for(int n=0;n<{n};n++) for(int y=0;y<{h};y++) for(int x=0;x<{h};x++) {{',
                  'int iy=y+r-1, ix=x+s-1;',f'if(iy>=0&&iy<{h}&&ix>=0&&ix<{h}) reference+=(double)xv(n,c,iy,ix)*xv(n,k,y,x);','}',
                  f'double error=fabs((double){out}-reference);']
    else:
        init = '(float)(k%3-1)' if op=='fwd' else '0.0f'
        if op=='fwd':lines += [f'for(int k=0;k<{co};k++) bias[k]=(float)(k%3-1);']
        lines += [f'for(int k=0;k<{co};k++) for(int c=0;c<{ci};c++) for(int r=0;r<3;r++) for(int s=0;s<3;s++)',
                  wref('k','c','r','s')+'='+('wv(c,k,2-r,2-s);' if op=='dinput' else 'wv(k,c,r,s);')]
        xmax=h+2 if layout=='flat' else h
        lines += [f'for(int n=0;n<{n};n++) for(int k=0;k<{co};k++) for(int y=0;y<{h};y++) for(int x=0;x<{xmax};x++) '+oref('n','k','y','x')+'='+init+';',
                  f'{call}();',f'for(int n=0;n<{n};n++) for(int k=0;k<{co};k++) for(int y=0;y<{h};y++) for(int x=0;x<{xmax};x++) {{',
                  f'double reference={init};',f'for(int c=0;c<{ci};c++) for(int r=0;r<3;r++) for(int s=0;s<3;s++) {{',
                  ('int iy=y-r+1, ix=x-s+1;' if op=='dinput' else 'int iy=y+r-1, ix=x+s-1;')]
        # Flat's extra two output columns are stream positions, not image pixels.
        # Use the padded-stream definition there, and the true adjoint elsewhere.
        if layout=='flat':
            lines += ['if(x<'+str(h)+') {',f'if(iy>=0&&iy<{h}&&ix>=0&&ix<{h}) reference+=(double)xv(n,c,iy,ix)*'+('wv(c,k,r,s);' if op=='dinput' else 'wv(k,c,r,s);'),
                      '} else {',f'reference+=(double){xref("n","c","y+r","x+s")}*{wref("k","c","r","s")};','}']
        else:
            lines += [f'if(iy>=0&&iy<{h}&&ix>=0&&ix<{h}) reference+=(double)xv(n,c,iy,ix)*'+('wv(c,k,r,s);' if op=='dinput' else 'wv(k,c,r,s);')]
        lines += ['}',f'double error=fabs((double){oref("n","k","y","x")}-reference);']
    lines += ['if(error>maxerr)maxerr=error; if(error!=0)bad++; checked++;','}',
              'printf("CHECK outputs=%ld bad=%d max_error=%.1f\\n",checked,bad,maxerr);',
              'return bad!=0;','}']
    result='\n'.join(lines)+'\n'
    if poison:
        result=result.replace(f'{call}();',f'for(size_t q=0;q<sizeof(O)/sizeof(float);q++) ((float*)O)[q]=12345.0f;\n{call}();')
    return result
