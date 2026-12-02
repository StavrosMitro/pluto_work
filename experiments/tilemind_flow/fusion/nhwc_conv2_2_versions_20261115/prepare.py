#!/usr/bin/env python3
"""Package three comparable scalar NHWC conv2_2 fusion versions."""
from pathlib import Path
import concurrent.futures
import importlib.util
import json
import re
import shutil

ROOT = Path(__file__).resolve().parents[4]
HERE = Path(__file__).resolve().parent
OUT = ROOT/'conv/tilemind_flow/minivggnet/conv2_2/fwd_fused_conv_relu_bn/NHWC/fusion_versions_20261115'
BASE = ROOT/'conv/tilemind_flow/minivggnet/conv2_2/fwd_fused_conv_relu_bn/NHWC/pluto_fusion_20261115/from_vector_relu'
TYPED = HERE.parent/'nhwc_policy_20261115/conv2_2/typedfuse'
spec = importlib.util.spec_from_file_location('staged',HERE.parent/'flat_staged_bn_20261115/run.py')
staged = importlib.util.module_from_spec(spec)
spec.loader.exec_module(staged)
FLAGS = ['--pet','--lastwriter','--maxfuse','--notile','--prevector',
         '--noparallel','--nounrolljam','--debug']


def parts(code):
    match=re.search(r'void\s+forward_relu_bn\(void\)\s*\{',code)
    assert match
    return code[:match.start()],code[match.end():code.rfind('}')]


def prior_check(report,source):
    rows=json.loads((ROOT/report).read_text())['checks']
    row=next(r for r in rows if r.get('source_path',r.get('source'))==str(source.relative_to(ROOT)))
    assert row['validation']=='PASS' and row['source_sha256']==staged.sha(source)
    return dict(report=report,source_sha256=row['source_sha256'],datasets=row['datasets'],
                validation='PASS',bounds_sanitizer=row.get('bounds_sanitizer',False),
                evidence='reused previous native verification; copied C is byte-identical')


def main():
    OUT.mkdir(parents=True,exist_ok=True)
    assert (BASE/'input.c').read_bytes()==(TYPED/'input.c').read_bytes()
    manifest=dict(layer='conv2_2',layout='NHWC',batch=32,channels=64,outputs=64,height=16,
                  arithmetic='FP32 forward -> ReLU -> training spatial BN',
                  common_input=str((BASE/'input.c').relative_to(ROOT)),
                  common_input_sha256=staged.sha(BASE/'input.c'),
                  cache_tiling=False,rvv_generated=False,fpga_executed=False,versions=[])
    for name,source,report in [
        ('maxfuse_all',BASE/'out.c','results/tilemind_flow/fusion/vector_review_20261115/CHECKS.json'),
        ('typedfuse_all',TYPED/'out.c','results/tilemind_flow/fusion/nhwc_policy_20261115/CHECKS.json')]:
        target=OUT/(name+'.c');shutil.copyfile(source,target)
        row=dict(name=name,file=target.name,source_sha256=staged.sha(target),
                 origin=str(source.relative_to(ROOT)),
                 command=json.loads((source.parent/'command.json').read_text()),
                 verification=prior_check(report,source))
        manifest['versions'].append(row)

    code=(BASE/'input.c').read_text()
    head,body=parts(code)
    declarations,scop=body.split('#pragma scop',1)
    scop=scop.split('#pragma endscop',1)[0]
    split=scop.index('for(int k=0;k<64;k++)')
    conv,bn=scop[:split],scop[split:]
    tasks=[]
    for name,region in [('conv_relu',conv),('batchnorm',bn)]:
        d=HERE/name;d.mkdir(parents=True,exist_ok=True)
        region=re.sub(r'(?m)^[ \t]*#pragma (?:ivdep|vector always)[^\n]*$','',region)
        (d/'input.c').write_text(head+'void forward_relu_bn(void) {\n'+declarations+
                               '\n#pragma scop\n'+region+'\n#pragma endscop\n}\n')
        tasks.append(d)
    with concurrent.futures.ThreadPoolExecutor(max_workers=2) as pool:
        list(pool.map(lambda d: staged.invoke(d,FLAGS),tasks))
    assert re.search(r'Number of statements:\s*3\b',(HERE/'conv_relu/pluto.log').read_text())
    assert re.search(r'Number of statements:\s*11\b',(HERE/'batchnorm/pluto.log').read_text())

    # Separate C compound blocks scope generated scalar iterators locally.
    # Global buffers are shared, and each actual Pluto body is unchanged.
    _,conv_body=parts((HERE/'conv_relu/out.c').read_text())
    _,bn_body=parts((HERE/'batchnorm/out.c').read_text())
    target=OUT/'maxfuse_separate.c'
    combined_head=re.sub(r'/\*.*?\*/','',head,flags=re.S)
    target.write_text('/* NHWC conv2_2 FP32 N32: two independently maxfused regions. */\n'+
                      combined_head+'void forward_relu_bn(void) {\n'
                      '  /* Independently maxfused convolution + ReLU. */\n  {\n'+conv_body+'\n  }\n'
                      '  /* Independently maxfused training batch normalization. */\n  {\n'+bn_body+'\n  }\n}\n')
    manifest['versions'].insert(1,dict(name='maxfuse_separate',file=target.name,
        source_sha256=staged.sha(target),
        origin=[str((d/'out.c').relative_to(ROOT)) for d in tasks],
        preparation='actual independent Pluto outputs, unchanged bodies, separate compound blocks',
        verification=dict(validation='pending',scope='new combined program must pass full native oracle')))
    for row in manifest['versions']:
        audit=staged.audit((OUT/row['file']).read_text())
        audit['source_sha256']=row['source_sha256']
        (OUT/(row['name']+'.audit.json')).write_text(json.dumps(audit,indent=2)+'\n')
        print(row['name'],'pragmas',audit['vector_pragmas'],'MAC',audit['mac_vector_loops'],
              'ReLU',audit['relu_vector_loops'],flush=True)
    (OUT/'manifest.json').write_text(json.dumps(manifest,indent=2)+'\n')
    case=next(c for c in json.loads((HERE.parent/'nhwc_policy_20261115/cases.json').read_text())
              if c['layer']=='conv2_2' and c['policy']=='typedfuse')
    case.update(policy='maxfuse_separate',directory=str(OUT.relative_to(ROOT)))
    (HERE/'case.json').write_text(json.dumps(case,indent=2)+'\n')


if __name__=='__main__':main()
