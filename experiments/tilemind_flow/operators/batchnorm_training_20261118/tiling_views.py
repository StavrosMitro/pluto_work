from run import *
import sys
import copy
import sympy as sp
sys.path.insert(0,str(ROOT/'tools/tilemind'))
from fusion import run as fusion_flow
from kernel import parse_c, affine
from pycparser import c_ast,c_generator
GEN=c_generator.CGenerator()

def reshape(text,C,S):
    ast=parse_c(text);audit=[]
    fn=next(n for n in ast.ext if isinstance(n,c_ast.FuncDef))
    for decl in fn.decl.type.args.params:
        if decl.name in ('input','output','x_norm'):
            base=decl.type.type
            decl.type=c_ast.ArrayDecl(c_ast.ArrayDecl(c_ast.ArrayDecl(base,c_ast.Constant('int',str(S)),[]),c_ast.Constant('int',str(C)),[]),c_ast.Constant('int','32'),['restrict'])
    def transform(node):
        if isinstance(node,c_ast.ArrayRef) and isinstance(node.name,c_ast.ID) and node.name.name in ('input','output','x_norm'):
            flat=sp.expand(affine(node.subscript));coords=[sp.Integer(0)]*3
            constant=int(flat.subs({v:0 for v in flat.free_symbols}))
            terms=[(v,int(sp.diff(flat,v))) for v in flat.free_symbols]+[(sp.Integer(1),constant)]
            for var,coefficient in terms:
                n,rest=divmod(coefficient,C*S);c,s=divmod(rest,S)
                for j,value in enumerate((n,c,s)):coords[j]+=value*var
            assert sp.expand(coords[0]*C*S+coords[1]*S+coords[2]-flat)==0
            refs=node.name.name+''.join('['+sp.ccode(x)+']' for x in coords)
            parsed=parse_c('void dummy(void) {float x; x='+refs+';}')
            audit.append(dict(flat=GEN.visit(node),view=refs,linear_offset_identity=True))
            return parsed.ext[0].body.block_items[1].rvalue
        for attr in node.__slots__:
            if attr in ('coord','__weakref__'):continue
            value=getattr(node,attr,None)
            if isinstance(value,c_ast.Node):setattr(node,attr,transform(value))
            elif isinstance(value,list):setattr(node,attr,[transform(x) if isinstance(x,c_ast.Node) else x for x in value])
        return node
    ast=transform(ast)
    return '#include <math.h>\n#include <stddef.h>\n'+GEN.visit(ast)+'\n',audit

rows=[]
for name,C,S in [('bn1_bn2',32,1024),('bn3_bn4',64,256)]:
    folder=HERE/name/'tilemind_views';folder.mkdir(exist_ok=False)
    text,audit=reshape((cell(name,'pluto')/'reordered_vector.c').read_text(),C,S)
    src=folder/'retained_view.c';src.write_text(text)
    (folder/'RESHAPE_AUDIT.json').write_text(json.dumps(audit,indent=2)+'\n')
    viewcheck=check(cell(name,'scalar')/'scalar.c',src,C,S,True)
    assert viewcheck['passed']
    spec=dict(source=str(src),source_sha256=hashlib.sha256(src.read_bytes()).hexdigest(),function='kernel',layout='NCHW',group=name)
    (folder/'spec.json').write_text(json.dumps(spec,indent=2)+'\n')
    row=dict(shape=name,viewcheck=viewcheck)
    try:
        result=fusion_flow(folder/'spec.json',folder/'flow',PLUTO,cache_bytes=2097152,timeout=60)
        result['check']=check(cell(name,'scalar')/'scalar.c',Path(result['tiled_source']),C,S,True)
        row['result']=result
        if result['check']['passed']:
            import shutil
            shutil.copyfile(src,cell(name,'pluto')/'tilemind_input.c')
            shutil.copyfile(result['tiled_source'],cell(name,'pluto')/'tiled.c')
            formatter=Path.home()/'.vscode/extensions/ms-vscode.cpptools-1.35.6-linux-x64/LLVM/bin/clang-format'
            subprocess.run([str(formatter),'-style=LLVM','-i',str(cell(name,'pluto')/'tiled.c'),str(cell(name,'pluto')/'tilemind_input.c')],check=True,timeout=10)
            row['formatted_check']=check(cell(name,'scalar')/'scalar.c',cell(name,'pluto')/'tiled.c',C,S,True)
            assert row['formatted_check']['passed']
    except Exception as exc:row['error']=str(exc)
    rows.append(row);(HERE/'TILING_VIEWS_RESULTS.json').write_text(json.dumps(rows,indent=2)+'\n')
    print(name,json.dumps(row),flush=True)
