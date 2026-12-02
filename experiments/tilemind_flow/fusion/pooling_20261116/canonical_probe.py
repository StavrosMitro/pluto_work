#!/usr/bin/env python3
"""Bounded control: same full arithmetic, no generated skew/peeling on input."""
from pathlib import Path
import concurrent.futures
import importlib.util
import json
import re
HERE=Path(__file__).resolve().parent
spec=importlib.util.spec_from_file_location('compact',HERE/'compact_pool.py')
compact=importlib.util.module_from_spec(spec);spec.loader.exec_module(compact)
exp=compact.exp


def main():
    cases=[]
    for original in json.loads((HERE/'cases.json').read_text()):
        case=dict(original);layout=case['layout'];base=exp.ROOT/case['directory']
        d=base/'canonical';d.mkdir(exist_ok=True)
        decl=exp.pool(layout)[0];pooling=compact.compact(layout)
        if layout=='NHWC':
            source=HERE.parent/'nhwc_conv2_2_versions_20261115/batchnorm/input.c'
            head,body=exp.parts(source.read_text())
            body=body.split('#pragma scop',1)[1].split('#pragma endscop',1)[0]
            transform=d/'bn_pool';transform.mkdir(exist_ok=True)
            code=head+decl+'void forward_relu_bn_pool(void) {\n#pragma scop\n'+body+pooling+'#pragma endscop\n}\n'
            (transform/'input.c').write_text(code)
            (d/'input.c').write_text(exp.compose(exp.ROOT/case['conv_source'],code))
        else:
            source=exp.ROOT/('conv/tilemind_flow/minivggnet/conv2_2/fwd_fused_conv_relu_bn/NCHW/pluto_fusion_20261115/from_vector_relu/input.c'
                              if layout=='NCHW' else
                              'conv/tilemind_flow/minivggnet/conv2_2/fwd_fused_conv_relu_bn/FLAT/pluto_staged_20261115/03_bn_direct/input.c')
            head,body=exp.parts(source.read_text())
            body=body.split('#pragma scop',1)[1].split('#pragma endscop',1)[0]
            bn=body[body.index('for(int k=0;k<64;k++)'):]
            if layout=='NCHW':
                conv='''for(int n=0;n<32;n++)for(int k=0;k<64;k++)for(int y=0;y<16;y++)for(int x=0;x<16;x++) {
 O[n][k][y][x]=bias[k];
 for(int c=0;c<64;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++)
  O[n][k][y][x]+=I[n][c][y+r][x+s]*W[k][c][r][s];
 R[n][k][y][x]=O[n][k][y][x]>0.0f?O[n][k][y][x]:0.0f;
}
'''
            else:
                conv='''for(int n=0;n<32;n++)for(int k=0;k<64;k++)for(int t=0;t<288;t++) {
 O[n][k][t]=bias[k];
 for(int c=0;c<64;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++)
  O[n][k][t]+=I[n][c][t+r*18+s]*W[k][c][r][s];
 R[n][k][t]=O[n][k][t]>0.0f?O[n][k][t]:0.0f;
}
'''
            transform=d
            head=re.sub(r'/\*.*?\*/','',head,flags=re.S)
            (d/'input.c').write_text(head+decl+'void forward_relu_bn_pool(void) {\n#pragma scop\n'+conv+bn+pooling+'#pragma endscop\n}\n')
        case.update(directory=str(d.relative_to(exp.ROOT)),pluto_directory=str(transform.relative_to(exp.ROOT)),
                    cpu_limit=60,control='canonical natural scalar loops, compact pooling; no generated skew/peeling on input',
                    bn_source=str(source.relative_to(exp.ROOT)),bn_source_sha256=exp.staged.sha(source))
        case.pop('status',None);case.pop('output_sha256',None)
        (d/'provenance.json').write_text(json.dumps(case,indent=2)+'\n');cases.append(case)
    (HERE/'cases_canonical.json').write_text(json.dumps(cases,indent=2)+'\n')
    with concurrent.futures.ThreadPoolExecutor(max_workers=2) as pool:
        for case in pool.map(exp.invoke,cases):
            (exp.ROOT/case['directory']/'provenance.json').write_text(json.dumps(case,indent=2)+'\n')
    (HERE/'cases_canonical.json').write_text(json.dumps(cases,indent=2)+'\n')


if __name__=='__main__':main()
