#!/usr/bin/env python3
"""NCHW conv1_2: stock maxfuse with .precut or .fst, one Pluto pass."""
from pathlib import Path
import importlib.util,json,re,shutil
ROOT=Path(__file__).resolve().parents[4];HERE=Path(__file__).resolve().parent
spec=importlib.util.spec_from_file_location('staged_flow',HERE.parent/'flat_staged_bn_20261115/run.py')
flow=importlib.util.module_from_spec(spec);spec.loader.exec_module(flow)


def statements(source):
    clean=re.sub(r'/\*.*?\*/',lambda m:'\n'*m[0].count('\n'),source,flags=re.S)
    clean=re.sub(r'(?m)^[ \t]*#[^\n]*$','',clean)
    ast=flow.vector.c_parser.CParser().parse(clean);gen=flow.vector.c_generator.CGenerator();rows=[]
    class Visit(flow.vector.c_ast.NodeVisitor):
        def __init__(self):self.loops=[]
        def visit_For(self,node):
            var=node.init.decls[0].name if isinstance(node.init,flow.vector.c_ast.DeclList) else node.init.lvalue.name
            self.loops.append(var);self.visit(node.stmt);self.loops.pop()
        def visit_Assignment(self,node):
            if isinstance(node.lvalue,flow.vector.c_ast.ArrayRef):
                rows.append(dict(id=len(rows),loops=list(self.loops),statement=gen.visit(node)))
    Visit().visit(ast)
    assert len(rows)==14
    return rows


def precut(rows):
    # Explicit legal schedule skeleton, not an automatically inferred order.
    # All bounds stay in input.c; r/s coordinates retain the input's affine
    # representation, so per-output reduction order remains unchanged.
    roles={'orig_t15':'n','orig_t17':'k','orig_t19':'y','orig_t22':'c',
           'orig_t24':'rp','orig_t26':'sp','orig_t27':'x'}
    plans=[]
    for row in rows:
        sid=row['id'];loops=row['loops'];available={roles.get(v,v):v for v in loops}
        # k, channel phase, n, sample phase, y, row phase, c,rp,sp,x,op
        phase={3:0,6:0,0:1,1:1,2:1,4:1,5:2,9:3,7:4,8:5,10:6,11:7,12:7,13:7}[sid]
        sample_phase=1 if sid in [12,13] else 0
        row_phase={0:0,1:1,2:2,4:3}.get(sid,0)
        plan=['k',phase,'n',sample_phase,'y',row_phase,'c','rp','sp','x',int(sid==13)]
        plan=[available.get(v,0) if isinstance(v,str) else v for v in plan]
        # Scalars do not acquire artificial loops in missing dimensions.
        if sid not in [0,1,2,4,7,12,13]:
            plan[4]=0;plan[9]=0
        plans.append(plan)
    lines=['14','1'];details=[]
    for row,plan in zip(rows,plans):
        loops=row['loops'];lines.append(f'{len(plan)} {len(loops)+2}')
        for coordinate in plan:
            coeff=[int(coordinate==v) for v in loops] if isinstance(coordinate,str) else [0]*len(loops)
            constant=coordinate if isinstance(coordinate,int) else 0
            lines.append(' '.join(map(str,[0,*coeff,constant])))
        # One initialized component tile flag; --notile means it is inactive.
        lines+=['1','1'];details.append(dict(row,schedule=plan))
    return '\n'.join(lines)+'\n',details


def main():
    all_cases=json.loads((HERE.parent/'minivggnet_forward_relu_bn_20261115/cases_staged.json').read_text())
    baseline=next(c for c in all_cases if c['layer']=='conv1_2' and c['layout']=='NCHW')
    source=ROOT/baseline['directory']/'input.c';rows=statements(source.read_text());cases=[]
    text,plan=precut(rows)
    groups=[[0,1,2],[3,4,5,9],[6,7,8,10],[11,12,13]]
    assert sorted(sum(groups,[]))==list(range(14))
    fst='\n'.join(['4',*(item for group in groups for item in [str(len(group)),' '.join(map(str,group)),'1'])])+'\n'
    for policy in ['precut','fst']:
        d=HERE/'conv1_2'/policy;d.mkdir(parents=True,exist_ok=True);shutil.copyfile(source,d/'input.c')
        (d/('.'+policy)).write_text(text if policy=='precut' else fst)
        (d/'STATEMENTS.json').write_text(json.dumps(plan if policy=='precut' else rows,indent=2)+'\n')
        c=dict(baseline,directory=str(d.relative_to(ROOT)),policy=policy,input_sha256=flow.sha(source),
               baseline_directory=baseline['directory'],configuration='.'+policy)
        (d/'provenance.json').write_text(json.dumps(c,indent=2)+'\n')
        flags=list(flow.FUSION)
        if policy=='precut':flags.insert(-2,'--nointratileopt')
        try:
            flow.invoke(d,flags)
            log=(d/'pluto.log').read_text();assert 'Forced custom fusion structure from .fst/.precut' in log
            assert re.search(r'Number of statements:\s*14\b',log)
            c['pluto_status']='completed'
        except RuntimeError as error:
            c['pluto_status']=str(error);print(c['pluto_status'],flush=True)
        cases.append(c);(HERE/'cases.json').write_text(json.dumps(cases,indent=2)+'\n')


if __name__=='__main__':main()
