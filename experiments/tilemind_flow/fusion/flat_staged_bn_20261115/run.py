#!/usr/bin/env python3
"""FLAT: append compaction, then BN to actual prior Pluto outputs."""
from pathlib import Path
import argparse, hashlib, importlib.util, json, re, subprocess

ROOT=Path(__file__).resolve().parents[4]
HERE=Path(__file__).resolve().parent
spec=importlib.util.spec_from_file_location('vector_review',HERE.parent/'vector_review_20261115/prepare.py')
vector=importlib.util.module_from_spec(spec);spec.loader.exec_module(vector)
FUSION=['--pet','--lastwriter','--maxfuse','--notile','--prevector','--noparallel','--nounrolljam','--debug']


def sha(path): return hashlib.sha256(path.read_bytes()).hexdigest()


def audit(source):
    # Compaction introduces floor/modulo indices. Record actual statements
    # under their closest loop; do not apply the permutation-only affine
    # coefficient checker to this more general generated code.
    clean=re.sub(r'/\*.*?\*/',lambda m:'\n'*m[0].count('\n'),source,flags=re.S)
    clean=re.sub(r'(?m)^[ \t]*#[^\n]*$','',clean)
    ast=vector.c_parser.CParser().parse(clean);gen=vector.c_generator.CGenerator()
    rows=[]
    class Visitor(vector.c_ast.NodeVisitor):
        def __init__(self): self.stack=[]
        def visit_For(self,node):
            line=node.coord.line
            row=dict(line=line,iterator=node.init.lvalue.name,condition=gen.visit(node.cond),
                     vector_pragma='#pragma vector always' in '\n'.join(source.splitlines()[max(0,line-4):line-1]),
                     statements=[])
            rows.append(row);self.stack.append(row);self.generic_visit(node);self.stack.pop()
        def visit_Assignment(self,node):
            if self.stack and isinstance(node.lvalue,vector.c_ast.ArrayRef):
                self.stack[-1]['statements'].append(gen.visit(node))
            self.generic_visit(node)
    Visitor().visit(ast)
    marked=[r for r in rows if r['vector_pragma']]
    assert len(marked)==source.count('#pragma vector always')
    result=dict(vector_pragmas=len(marked),loops=rows,
                access_analysis='statement/loop placement; floor/modulo present, no affine stride claim')
    phases=[('mac',r'^O\[.*\+='),('relu',r'^R\[.*\?'),('compaction',r'^D\['),
            ('mean',r'^bn_sum\[.*\+='),('variance',r'^bn_sqsum\[.*\+='),('normalization',r'^Xnorm\[')]
    for name,pattern in phases:
        result[name+'_loops']=[r for r in rows if any(re.search(pattern,s) for s in r['statements'])]
        result[name+'_vector_loops']=sum(r['vector_pragma'] for r in result[name+'_loops'])
    return result


def wrap(src, function, globals_='', extra=''):
    text=src.read_text();match=re.search(r'void\s+forward_\w+\(void\)\s*\{',text)
    assert match,src
    head=text[:match.start()];body=text[match.end():text.rfind('}')]
    body=re.sub(r'\b((?:prior_)*(?:t\d+|lbv|ubv))\b',lambda m:'prior_'+m[1],body)
    # Pragmas describe the old schedule. Re-extraction must recompute them
    # after fusion; retain all arithmetic/accesses of the prior actual output.
    body=re.sub(r'(?m)^[ \t]*#pragma (?:ivdep|vector always)[^\n]*$', '',body)
    declarations=re.findall(r'(?m)^[ \t]*(?:register[ \t]+)?int[ \t]+[^;\n]+;[ \t]*$',body)
    body=re.sub(r'(?m)^[ \t]*(?:register[ \t]+)?int[ \t]+[^;\n]+;[ \t]*$', '',body)
    return head+globals_+'void '+function+'(void) {\n'+'\n'.join(declarations)+'\n#pragma scop\n'+body+'\n'+extra+'\n#pragma endscop\n}\n'


def invoke(d, flags, pluto=None):
    cmd=[str(pluto or Path.home()/'pluto/polycc'),'input.c',*flags,'-o','out.c']
    (d/'command.json').write_text(json.dumps(cmd,indent=2)+'\n')
    (d/'out.c').unlink(missing_ok=True)
    with (d/'pluto.log').open('w') as f:
        r=subprocess.run(['/usr/bin/time','-v','-o','resources.log','prlimit',
                          '--as=1073741824','--cpu=60','--core=0','--',*cmd],cwd=d,stdout=f,
                         stderr=subprocess.STDOUT,timeout=90)
    if r.returncode!=0:
        (d/'FAILURE.json').write_text(json.dumps(dict(exit_code=r.returncode,cpu_limit_seconds=60,
                                                    address_space_limit_bytes=1073741824),indent=2)+'\n')
        raise RuntimeError('Pluto failed in '+str(d))
    result=audit((d/'out.c').read_text())
    result.update(source_sha256=sha(d/'out.c'),numeric_validation='pending')
    (d/'AUDIT.json').write_text(json.dumps(result,indent=2)+'\n')
    print(d.relative_to(ROOT),'pragmas',result['vector_pragmas'],
          'MAC',result['mac_vector_loops'],'ReLU',result['relu_vector_loops'],flush=True)
    return result


def stage(case, name, source, function, globals_, extra):
    parent=ROOT/'conv/tilemind_flow/minivggnet'/case['layer']/'fwd_fused_conv_relu_bn/FLAT/pluto_staged_20261115'/name
    parent.mkdir(parents=True,exist_ok=True)
    (parent/'input.c').write_text(wrap(source,function,globals_,extra))
    provenance=dict(source=str(source.relative_to(ROOT)),source_sha256=sha(source),
                    preprocessing='alpha-rename prior iterators; remove stale pragmas; retain arithmetic',
                    added_phase=name,function=function)
    (parent/'provenance.json').write_text(json.dumps(provenance,indent=2)+'\n')
    row=dict(case,stage=name,function=function,directory=str(parent.relative_to(ROOT)),
             incoming_source=str(source.relative_to(ROOT)),incoming_sha256=sha(source))
    (parent/'case.json').write_text(json.dumps(row,indent=2)+'\n')
    invoke(parent,FUSION)
    vd=parent/'vectorization';vd.mkdir(exist_ok=True)
    (vd/'input.c').write_text(wrap(parent/'out.c',function))
    (vd/'tile.sizes').write_text((str(vector.ENVELOPE)+'\n')*64)
    invoke(vd,vector.FLAGS)
    body=(vd/'out.c').read_text().split('void '+function,1)[1]
    # Compaction can legitimately generate floor/modulo for stream-to-row
    # mapping; those are distinct from an active envelope-sized tile loop.
    assert str(vector.ENVELOPE) not in body
    return row


def bn(k,h):
    n=32*h*h
    declarations=f'''float bn_mean[{k}],bn_var[{k}],bn_gamma[{k}],bn_beta[{k}],bn_running_mean[{k}],bn_running_var[{k}];
float bn_sum[{k}],bn_sqsum[{k}],bn_invstd[32][{k}],Xnorm[32][{k}][{h}][{h}],Y[32][{k}][{h}][{h}];
'''
    code=f'''for(int k=0;k<{k};k++) {{
 bn_sum[k]=0.0f;
 for(int n=0;n<32;n++) for(int y=0;y<{h};y++) for(int x=0;x<{h};x++)
  bn_sum[k]+=D[n][k][y][x];
 bn_mean[k]=bn_sum[k]*(1.0f/{n});
 bn_sqsum[k]=0.0f;
 for(int n=0;n<32;n++) for(int y=0;y<{h};y++) for(int x=0;x<{h};x++)
  bn_sqsum[k]+=(D[n][k][y][x]-bn_mean[k])*(D[n][k][y][x]-bn_mean[k]);
 bn_var[k]=bn_sqsum[k]*(1.0f/{n});
}}
for(int k=0;k<{k};k++) {{
 bn_running_mean[k]=(1.0f-0.1f)*bn_running_mean[k]+0.1f*bn_mean[k];
 bn_running_var[k]=(1.0f-0.1f)*bn_running_var[k]+0.1f*(bn_var[k]*((float){n}/((float){n}-1.0f)));
}}
for(int n=0;n<32;n++) for(int k=0;k<{k};k++) {{
 bn_invstd[n][k]=1.0f/sqrtf(bn_var[k]+0.00001);
 for(int y=0;y<{h};y++) for(int x=0;x<{h};x++) {{
  Xnorm[n][k][y][x]=(D[n][k][y][x]-bn_mean[k])*bn_invstd[n][k];
  Y[n][k][y][x]=bn_gamma[k]*Xnorm[n][k][y][x]+bn_beta[k];
 }}
}}
'''
    return declarations,code


def main():
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--direct',action='store_true')
    args=parser.parse_args()
    previous=json.loads((HERE.parent/'minivggnet_forward_relu_20261115/cases.json').read_text())
    cases=[]
    if args.direct:
        for c in previous:
            if c['layout']!='FLAT':continue
            h=c['height'];k=c['outputs'];src=ROOT/c['directory']/'vectorization/out.c'
            declarations,code=bn(k,h)
            code=code.replace('D[n][k][y][x]',f'R[n][k][y*{h+2}+x]')
            try:
                row=stage(c,'03_bn_direct',src,'forward_relu_bn_direct',declarations,code)
            except RuntimeError as error:
                d=ROOT/'conv/tilemind_flow/minivggnet'/c['layer']/'fwd_fused_conv_relu_bn/FLAT/pluto_staged_20261115/03_bn_direct'
                row=json.loads((d/'case.json').read_text());row['pluto_status']=str(error)
                print(row['pluto_status'],flush=True)
            cases.append(row)
            (HERE/'cases_direct.json').write_text(json.dumps(cases,indent=2)+'\n')
        return
    for c in previous:
        if c['layout']!='FLAT':continue
        h=c['height'];k=c['outputs'];src=ROOT/c['directory']/'vectorization/out.c'
        compact=f'''for(int n=0;n<32;n++) for(int k=0;k<{k};k++)
 for(int y=0;y<{h};y++) for(int x=0;x<{h};x++)
  D[n][k][y][x]=R[n][k][y*{h+2}+x];
'''
        first=stage(c,'01_compaction',src,'forward_relu_compact',f'float D[32][{k}][{h}][{h}];\n',compact)
        cases.append(first);(HERE/'cases.json').write_text(json.dumps(cases,indent=2)+'\n')
        declarations,code=bn(k,h)
        second=stage(c,'02_bn',ROOT/first['directory']/'vectorization/out.c',
                     'forward_relu_compact_bn',declarations,code)
        cases.append(second);(HERE/'cases.json').write_text(json.dumps(cases,indent=2)+'\n')


if __name__=='__main__':main()
