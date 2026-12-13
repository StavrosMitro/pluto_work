from concurrent.futures import ThreadPoolExecutor
from itertools import product
from pathlib import Path
import json
import math
import os
import re
import resource
import shlex
import subprocess

ROOT = Path('/home/stavros/pluto_work')
WORK = Path(__file__).parent
LAYERS = tuple(sorted(p.parent.relative_to(ROOT) for name in ('conv', 'fc', 'operators')
                      for p in (ROOT / name / 'pluto_flow/minivggnet').glob('**/pluto_command.txt')))
LOOP = re.compile(r'(?m)^([ \t]*)for\s*\(\s*(?:int\s+)?(\w+)\s*=\s*0\s*;\s*\2\s*<\s*(\w+)\s*;\s*(?:\+\+\2|\2\+\+)\s*\)([ \t]*\{)?[ \t]*\n')
CHAIN = re.compile(f'(?:{LOOP.pattern.replace(chr(92) + "2", chr(92) + "2").replace("(?m)", "")})', re.M)
FAMILIES = ('reduction_join',)
resource.setrlimit(resource.RLIMIT_CORE, (0, 0))

def substitute(text, expressions):
    return re.sub(r'\b(?:' + '|'.join(expressions) + r')\b', lambda m: expressions[m[0]], text)

def decoded_indices(axes, q):
    sizes = [size for _, size in axes]
    answer = {}
    for i, (name, size) in enumerate(axes):
        stride = math.prod(sizes[i+1:])
        if size == 1:
            answer[name] = '0'
            continue
        expression = q if stride == 1 else f'({q} / {stride})'
        if i:
            expression = f'({expression} % {size})'
        answer[name] = expression
    return answer

def join_conv(body, flavor):
    loops = list(LOOP.finditer(body))
    mac = next(m for m in re.finditer(r'(?m)^.*\+=.*;$', body))
    before = [m for m in loops if m.end() <= mac.start()]
    nest = []
    end = mac.start()
    lhs = mac.group().split('+=')[0]
    for m in reversed(before):
        if m.end() != end or m[4] or re.search(r'\b' + m[2] + r'\b', lhs):
            break
        nest.insert(0, m)
        end = m.start()
    assert len(nest) >= 2, (nest, mac)
    if flavor == 'inner_join':
        nest = nest[-2:]
    if flavor == 'outer_join':
        assert len(nest) == 3
        nest = nest[:2]
    axes = [(m[2], int(m[3])) for m in nest]
    q = 'q'
    new = f'{nest[0][1]}for (int {q} = 0; {q} < {math.prod(size for _, size in axes)}; ++{q})\n'
    if flavor == 'outer_join':
        last = before[-1]
        assert last[2] not in dict(axes)
        new += nest[0][1] + '    ' + last[0].strip() + '\n'
        new += nest[0][1] + '        ' + substitute(mac[0].strip(), decoded_indices(axes, q))
    else:
        new += nest[0][1] + '    ' + substitute(mac[0].strip(), decoded_indices(axes, q))
    return body[:nest[0].start()] + new + body[mac.end():], axes

def join_fc(body):
    matches = list(LOOP.finditer(body))
    chunks = []
    i = 0
    axes = None
    reduction = None
    while i < len(matches):
        starts = i
        while i + 1 < len(matches) and matches[i].end() == matches[i+1].start():
            i += 1
        nest = matches[starts:i+1]
        assert len(nest) in (2, 3) and not any(m[4] for m in nest), nest
        end = body.index('\n', nest[-1].end())
        statement = body[nest[-1].end():end].strip()
        lhs = statement.split('=')[0]
        output = [(m[2], int(m[3])) for m in nest if re.search(r'\b' + m[2] + r'\b', lhs)]
        assert len(output) == 2, (output, statement)
        if axes is None:
            axes = output
        assert axes == output, (axes, output, statement)
        indent = nest[0][1]
        replacement = f'{indent}for (int q = 0; q < {math.prod(s for _,s in axes)}; ++q)\n'
        if len(nest) == 3:
            red = next(m for m in nest if m[2] not in dict(axes))
            reduction = [(red[2], int(red[3]))]
            indent += '    '
            replacement += indent + red[0].strip() + '\n'
        replacement += indent + '    ' + substitute(statement, decoded_indices(axes, 'q'))
        chunks.append((nest[0].start(), end, replacement))
        i += 1
    assert reduction
    for start, end, replacement in reversed(chunks):
        body = body[:start] + replacement + body[end:]
    return body, axes

def join_bn(body, source):
    defines = {name: int(size) for name,size in re.findall(r'(?m)^#define\s+(\w+)\s+(\d+)\s*$', source)}
    loops = list(LOOP.finditer(body))
    axes = [('n', defines['N']), ('s', defines['S'])]
    pairs = [(a,b) for a,b in zip(loops,loops[1:]) if (a[2], b[2]) == ('n','s') and a.end() == b.start()]
    assert len(pairs) in (2, 3), pairs
    for a,b in reversed(pairs):
        start = b.end()
        if b[4]:
            remaining = body[start:]
            depth = 1
            for token in re.finditer(r'[{}]', remaining):
                depth += 1 if token[0] == '{' else -1
                if depth == 0:
                    end = start + token.end()
                    break
        else:
            end = body.index(';', start) + 1
        statement = substitute(body[start:end], decoded_indices(axes, 'q'))
        statement = re.sub(r'(?m)^    ', '', statement)
        replacement = f'{a[1]}for (int q = 0; q < {math.prod(s for _,s in axes)}; ++q)'
        replacement += ' {\n' if b[4] else '\n'
        body = body[:a.start()] + replacement + statement + body[end:]
    return body, axes

def join_pool(body):
    loops = list(LOOP.finditer(body))
    a,b = next((a,b) for a,b in zip(loops, loops[1:]) if (a[2], b[2]) == ('out_y','out_x'))
    assert a.end() == b.start() and a[4] and b[4]
    axes = [(a[2], int(a[3])), (b[2], int(b[3]))]
    end = None
    depth = 1
    for token in re.finditer(r'[{}]', body[b.end():]):
        depth += 1 if token[0] == '{' else -1
        if depth == 0:
            end = b.end() + token.start()
            break
    assert end is not None
    outer_close = re.match(r'}\s*}', body[end:])
    assert outer_close
    statement = substitute(body[b.end():end], decoded_indices(axes, 'q')).rstrip()
    statement = re.sub(r'(?m)^    ', '', statement)
    replacement = f'{a[1]}for (int q = 0; q < {math.prod(s for _,s in axes)}; ++q) {{\n'
    return body[:a.start()] + replacement + statement + '\n' + a[1] + '}' + body[end + outer_close.end():], axes

def prepare(rel, flavor):
    cell = ROOT / rel
    source = (cell / 'scalar.c').read_text()
    prefix, rest = source.split('#pragma scop', 1)
    body, suffix = rest.split('#pragma endscop', 1)
    if rel.parts[0] == 'conv':
        modified, axes = join_conv(body, flavor)
    elif rel.parts[0] == 'fc':
        modified, axes = join_fc(body)
    elif rel.parts[3].startswith('bn'):
        modified, axes = join_bn(body, source)
    else:
        modified, axes = join_pool(body)
    joined = prefix + '#pragma scop' + modified + '#pragma endscop' + suffix
    command = shlex.split((cell / 'pluto_command.txt').read_text().replace('\\\n',' '))
    assert command[1] == 'scalar.c' and command[-2:] == ['-o','tiled.c'] and '--determine-tile-size' in command
    folder = WORK / 'runs' / flavor / rel
    folder.mkdir(parents=True, exist_ok=True)
    (folder / 'scalar.c').write_text(joined)
    (folder / 'command.txt').write_text(shlex.join(command) + '\n')
    (folder / 'joined_axes.json').write_text(json.dumps(axes))
    for parent in tuple(cell.parents)[:3]:
        for header in parent.glob('*.h'):
            target = WORK / 'runs' / flavor / header.relative_to(ROOT)
            target.parent.mkdir(parents=True, exist_ok=True)
            try:
                target.symlink_to(header)
            except FileExistsError:
                pass
    return folder, command

def run(job):
    rel, flavor = job
    folder, command = prepare(rel, flavor)
    def execute(flags, log_name):
        with (folder / log_name).open('w') as log:
            try:
                proc = subprocess.run(flags, cwd=folder, stdout=log, stderr=subprocess.STDOUT, timeout=100)
                return proc.returncode
            except subprocess.TimeoutExpired:
                return 124
    result = execute(command, 'pluto.log')
    (folder / 'returncode').write_text(f'{result}\n')
    print(f'{flavor}\t{rel}\t{result}', flush=True)

if __name__ == '__main__':
    jobs = [(rel, flavor) for flavor,rel in product(FAMILIES,LAYERS)]
    with ThreadPoolExecutor(max_workers=4) as pool:
        list(pool.map(run, jobs))
