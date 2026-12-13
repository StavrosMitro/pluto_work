from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import math
import re
import subprocess
import sys
from pycparser import c_ast, c_generator, c_parser
from sweep import LAYERS, ROOT, WORK

GEN = c_generator.CGenerator()
FLAGS = ['-std=gnu11','-O3','-fno-fast-math','-ffp-contract=off','-fno-common']

def ast(path):
    text = re.sub(r'(?m)^\s*#include[^\n]*', '', path.read_text())
    cooked = subprocess.check_output(['cc','-E','-P','-x','c','-'], input=text, text=True)
    return c_parser.CParser().parse(cooked, filename=str(path))

def decl_array(node):
    cur = node.type
    dims = []
    while isinstance(cur, c_ast.ArrayDecl):
        expression = GEN.visit(cur.dim)
        assert not re.search(r'[^0-9+*() /-]', expression), expression
        dims.append(int(eval(expression, {'__builtins__':{}})))
        cur = cur.type
    assert dims and isinstance(cur, c_ast.TypeDecl), node
    dtype = GEN.visit(cur.type)
    assert dtype in ('float','int')
    return node.name, dtype, dims

def info(path):
    arrays, funcs, params = {}, {}, {}
    for item in ast(path).ext:
        if isinstance(item, c_ast.Decl):
            name, dtype, dims = decl_array(item)
            arrays[name] = (dtype,dims)
        elif isinstance(item, c_ast.FuncDef):
            name = item.decl.name
            funcs[name] = GEN.visit(item.decl)
            params[name] = {n:(t,d) for n,t,d in (decl_array(param) for param in item.decl.type.args.params
                                                  if not isinstance(param,c_ast.Typename))}
    return arrays, funcs, params

def allocate(name, dtype, dims, storage='static'):
    return f'{storage} {dtype} {name}' + ''.join(f'[{side}]' for side in dims) + ';'

SCAFFOLD = '''
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
static void fill(void *buffer, size_t count, int integral, int positive, uint32_t seed, int dataset) {
    for (size_t i = 0; i < count; ++i) {
        seed = 1664525u * seed + 1013904223u;
        if (integral) {
            ((int *)buffer)[i] = (seed >> 30) & 3;
        } else {
            float value = ((int)(seed >> 8) - 8388608) * 0x1p-24f;
            if (dataset == 1 && (i & 1)) value *= 64.0f;
            if (dataset == 2) value = ((int)(seed >> 28) % 4 - 2) * 0.125f;
            if (positive && value < 0.0f) value = -value;
            ((float *)buffer)[i] = value;
        }
    }
}
'''

def driver(reference, candidate):
    g1, f1, p1 = info(reference)
    g2, f2, p2 = info(candidate)
    assert list(g1) == list(g2)
    assert list(f1) == list(f2)
    declarations, commands, compares, calls = [], [], [], []
    def add(name, t1, t2, storage):
        dtype, dims = t1
        assert t2[0] == dtype and math.prod(t2[1]) == math.prod(dims), (name, t1, t2)
        left = 'ref_' + name
        right = 'out_' + name
        declarations.extend((allocate(left, *t1, storage), allocate(right, *t2, storage)))
        seed = 17 + 12345 * len(declarations)
        for obj in (left,right):
            commands.append(f'fill({obj}, {math.prod(dims)}, {int(dtype=="int")}, {int("variance" in name)}, {seed} + 71u * dataset, dataset);')
        compares.append(f'if (memcmp({left}, {right}, sizeof {left}) != 0) {{ printf("FAIL dataset=%d array={name}\\n", dataset); bad = 1; }}')
    for name in g1:
        add(name, g1[name], g2[name], 'extern')
    for name in f1:
        pars = p1[name]
        assert list(pars) == list(p2[name])
        for arg in pars:
            add(name + '_' + arg, pars[arg], p2[name][arg], 'static')
        for side, typ in (('ref_',f1),('out_',f2)):
            declarations.append(re.sub(r'\b'+name+r'\s*\(',side+name+'(',typ[name],count=1) + ';')
            calls.append(f'{side}{name}(' + ', '.join(side + name + '_' + arg for arg in pars) + ');')
    source = SCAFFOLD + '\n'.join(declarations)
    source += '\nint main(void) {\n    int bad = 0;\n    for (int dataset = 0; dataset < 3; ++dataset) {\n'
    source += ''.join('        '+line+'\n' for group in (commands, calls, compares) for line in group)
    source += '    }\n    if (!bad) puts("PASS bitwise on 3 datasets");\n    return bad;\n}\n'
    return source, g1.keys() | f1.keys(), g2.keys() | f2.keys()

def verify(job):
    flavor, rel, directory, candidate, installed = job
    directory.mkdir(parents=True, exist_ok=True)
    reference = ROOT / rel / 'scalar.c'
    with (directory / 'check.log').open('w') as log:
        try:
            model, ref_parts, out_parts = driver(reference, installed)
            (directory / 'driver.c').write_text(model)
            for original, names, name in ((reference,ref_parts,'ref_'),(candidate,out_parts,'out_')):
                subprocess.run(['cc',*FLAGS,*(f'-D{n}={name}{n}' for n in sorted(names)),
                                '-c',original,'-o',directory/(name+'.o')],check=True,stdout=log,stderr=subprocess.STDOUT,timeout=60)
            subprocess.run(['cc',*FLAGS,directory/'driver.c',directory/'ref_.o',directory/'out_.o',
                            '-lm','-o',directory/'check'],check=True,stdout=log,stderr=subprocess.STDOUT,timeout=60)
            status = subprocess.run([directory/'check'],stdout=log,stderr=subprocess.STDOUT,timeout=80).returncode
        except subprocess.CalledProcessError:
            status = 2
        except subprocess.TimeoutExpired:
            status = 124
        except Exception as error:
            import traceback
            traceback.print_exc(file=log)
            status = 3
    (directory / 'validation_status').write_text(f'{status}\n')
    print(f'{flavor}\t{rel}\t{status}', flush=True)

if __name__ == '__main__':
    jobs = []
    for flavor in sys.argv[1:]:
        for rel in LAYERS:
            if flavor == 'baseline':
                dir = WORK / 'checks' / flavor / rel
                jobs.append((flavor,rel,dir,ROOT/rel/'tiled.c',ROOT/rel/'scalar.c'))
                continue
            dir = WORK / 'runs' / flavor / rel
            if (dir / 'returncode').exists() and (dir / 'returncode').read_text().strip() == '0':
                jobs.append((flavor,rel,dir,dir/'tiled.c',dir/'scalar.c'))
    with ThreadPoolExecutor(max_workers=4) as pool:
        list(pool.map(verify, jobs))
