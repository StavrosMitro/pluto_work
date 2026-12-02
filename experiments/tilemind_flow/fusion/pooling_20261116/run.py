#!/usr/bin/env python3
"""Append exact 2x2/stride2 max-pooling+argmax and test stock maxfusion."""
from pathlib import Path
import concurrent.futures
import importlib.util
import json
import re
import subprocess

ROOT=Path(__file__).resolve().parents[4]
HERE=Path(__file__).resolve().parent
OUT=ROOT/'conv/tilemind_flow/minivggnet/conv2_2/fwd_fused_conv_relu_bn_pool'
spec=importlib.util.spec_from_file_location('staged',HERE.parent/'flat_staged_bn_20261115/run.py')
staged=importlib.util.module_from_spec(spec);spec.loader.exec_module(staged)
FLAGS=['--pet','--lastwriter','--maxfuse','--notile','--prevector',
       '--noparallel','--nounrolljam','--debug']


def parts(code):
    match=re.search(r'void\s+forward_\w+\(void\)\s*\{',code)
    assert match
    return code[:match.start()],code[match.end():code.rfind('}')]


def pool(layout):
    dims='[32][8][8][64]' if layout=='NHWC' else '[32][64][8][8]'
    declaration='float P'+dims+';\nint PoolIdx'+dims+';\n'
    p='P[n][py][px][k]' if layout=='NHWC' else 'P[n][k][py][px]'
    idx=p.replace('P[','PoolIdx[')
    y=lambda dy,dx: (f'Y[n][2*py+{dy}][2*px+{dx}][k]' if layout=='NHWC'
                     else f'Y[n][k][2*py+{dy}][2*px+{dx}]')
    loops=('for(int n=0;n<32;n++) for(int py=0;py<8;py++) for(int px=0;px<8;px++) for(int k=0;k<64;k++)'
           if layout=='NHWC' else
           'for(int n=0;n<32;n++) for(int k=0;k<64;k++) for(int py=0;py<8;py++) for(int px=0;px<8;px++)')
    body=f'{p}={y(0,0)};\n{idx}=0;\n'
    # Strict >, first winner, scalar reference scan x-outer/y-inner:
    # P0 (row0,col0), P2 (row1,col0), P1 (row0,col1), P3 (row1,col1).
    for dy,dx,which in [(1,0,2),(0,1,1),(1,1,3)]:
        value=y(dy,dx)
        body+=f'{idx}=({value}>{p})?{which}:{idx};\n'
        body+=f'{p}=({value}>{p})?{value}:{p};\n'
    return declaration,loops+' {\n'+body+'}\n'


def compose(conv_source,bn_code):
    head,bn_body=parts(bn_code)
    _,conv_body=parts(conv_source.read_text())
    # The two actual regions have independent local generated iterators.
    return (head+'void forward_relu_bn_pool(void) {\n'
            '/* Independently fused conv+ReLU: retained unchanged. */\n{\n'+conv_body+'\n}\n'
            '/* Only this BN+pool region participates in the new fusion. */\n{\n'+bn_body+'\n}\n}\n')


def prepare():
    original=json.loads((HERE.parent/'minivggnet_forward_relu_bn_20261115/cases_staged.json').read_text())
    flat=next(c for c in json.loads((HERE.parent/'flat_staged_bn_20261115/cases_direct.json').read_text())
              if c['layer']=='conv2_2')
    cases=[]
    for layout in ['NCHW','FLAT','NHWC']:
        case=dict(flat if layout=='FLAT' else next(c for c in original if c['layer']=='conv2_2' and c['layout']==layout))
        d=OUT/layout/'pluto_fusion_20261116';d.mkdir(parents=True,exist_ok=True)
        declaration,pooling=pool(layout)
        if layout=='NHWC':
            source=HERE.parent/'nhwc_conv2_2_versions_20261115/batchnorm/input.c'
            conv_source=HERE.parent/'nhwc_conv2_2_versions_20261115/conv_relu/out.c'
            target=d/'bn_pool';target.mkdir(exist_ok=True)
            # Existing input has SCoP delimiters; wrap only actual body here.
            header,body=parts(source.read_text())
            body=re.sub(r'(?m)^\s*#pragma (?:end)?scop\s*$','',body)
            bn_input=header+declaration+'void forward_relu_bn_pool(void) {\n#pragma scop\n'+body+pooling+'#pragma endscop\n}\n'
            (target/'input.c').write_text(bn_input)
            (d/'input.c').write_text(compose(conv_source,bn_input))
            case.update(conv_source=str(conv_source.relative_to(ROOT)),conv_sha256=staged.sha(conv_source))
        else:
            source=ROOT/case['directory']/'out.c'
            target=d
            (d/'input.c').write_text(staged.wrap(source,'forward_relu_bn_pool',declaration,pooling))
        case.update(directory=str(d.relative_to(ROOT)),pluto_directory=str(target.relative_to(ROOT)),
                    function='forward_relu_bn_pool',pool_size=2,pool_stride=2,
                    incoming_source=str(source.relative_to(ROOT)),incoming_sha256=staged.sha(source),
                    scope='BN+pool only; conv+ReLU separate' if layout=='NHWC' else 'whole fused conv+ReLU+BN+pool',
                    pooling_tie_order=[0,2,1,3],
                    flat_contract='direct BN on valid R stream positions; dense Xnorm/Y; no separate D buffer' if layout=='FLAT' else None)
        (d/'provenance.json').write_text(json.dumps(case,indent=2)+'\n')
        cases.append(case)
    (HERE/'cases.json').write_text(json.dumps(cases,indent=2)+'\n')
    return cases


def invoke(case):
    d=ROOT/case['pluto_directory']
    glpk=case.get('solver')=='glpk'
    cmd=[str(Path.home()/('pluto_glpk/polycc' if glpk else 'pluto/polycc')),
         'input.c',*FLAGS,*(['--glpk'] if glpk else []),'-o','out.c']
    cpu=case.get('cpu_limit',180)
    (d/'command.json').write_text(json.dumps(cmd,indent=2)+'\n')
    (d/'out.c').unlink(missing_ok=True)
    with (d/'pluto.log').open('w') as log:
        try:
            result=subprocess.run(['/usr/bin/time','-v','-o','resources.log','prlimit',
                                   '--as=1073741824','--cpu='+str(cpu),'--core=0','--',*cmd],
                                  cwd=d,stdout=log,stderr=subprocess.STDOUT,timeout=cpu+30)
            returncode=result.returncode
        except subprocess.TimeoutExpired:
            returncode='wall_timeout_'+str(cpu+30)+'s'
    if returncode!=0:
        case['status']='transformation_failed'
        (d/'FAILURE.json').write_text(json.dumps(dict(exit_code=returncode,cpu_limit=cpu,wall_limit=cpu+30),indent=2)+'\n')
        print(case['layout'],'FAILED',returncode,flush=True)
        return case
    (d/'FAILURE.json').unlink(missing_ok=True)
    if case['layout']=='NHWC':
        final=ROOT/case['directory']/'out.c'
        final.write_text(compose(ROOT/case['conv_source'],(d/'out.c').read_text()))
    final=ROOT/case['directory']/'out.c'
    audit=staged.audit(final.read_text())
    audit['pool_loops']=[r for r in audit['loops'] if any(re.match(r'^(?:P|PoolIdx)\[',s) for s in r['statements'])]
    audit['pool_vector_loops']=sum(r['vector_pragma'] for r in audit['pool_loops'])
    audit.update(source_sha256=staged.sha(final),numeric_validation='pending')
    (final.parent/'AUDIT.json').write_text(json.dumps(audit,indent=2)+'\n')
    case.update(status='generated',output_sha256=staged.sha(final))
    print(case['layout'],'generated','pragmas',audit['vector_pragmas'],
          'pool vector loops',audit['pool_vector_loops'],flush=True)
    return case


def main():
    cases=prepare()
    with concurrent.futures.ThreadPoolExecutor(max_workers=2) as pool_:
        for case in pool_.map(invoke,cases):
            (ROOT/case['directory']/'provenance.json').write_text(json.dumps(case,indent=2)+'\n')
    (HERE/'cases.json').write_text(json.dumps(cases,indent=2)+'\n')


if __name__=='__main__':main()
