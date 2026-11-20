"""Cheap affine-output lower bound before parsing very large Pluto unroll output.
This is a register-budget proof for the chosen simultaneous-accumulator lowering,
not a claim that an arbitrary alternative implementation cannot spill/split a block.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import ast,re

def affine(s):
    def visit(n):
        if isinstance(n,ast.Name):return {n.id:1}
        if isinstance(n,ast.Constant) and isinstance(n.value,int):return {'':n.value}
        if isinstance(n,ast.UnaryOp) and isinstance(n.op,(ast.USub,ast.UAdd)):
            return {k:v*(-1 if isinstance(n.op,ast.USub) else 1) for k,v in visit(n.operand).items()}
        if isinstance(n,ast.BinOp):
            a,b=visit(n.left),visit(n.right)
            if isinstance(n.op,(ast.Add,ast.Sub)):
                out=dict(a)
                for k,v in b.items():out[k]=out.get(k,0)+v*(-1 if isinstance(n.op,ast.Sub) else 1)
                return {k:v for k,v in out.items() if v}
            if isinstance(n.op,ast.Mult):
                if not a.keys()-{''}:return {k:v*a.get('',0) for k,v in b.items() if v*a.get('',0)}
                if not b.keys()-{''}:return {k:v*b.get('',0) for k,v in a.items() if v*b.get('',0)}
        raise ValueError('not affine')
    return tuple(sorted((k,v) for k,v in visit(ast.parse(s,mode='eval').body).items() if v))

def output_lower_bound(source,limit):
    # Prove reachability of the FIRST MAC block by following the first iteration
    # of its enclosing loop nest. Never count an unreachable unrolled main body:
    # ufactor > trip count can leave such a body before a valid cleanup loop.
    begin=re.search(r'\bint t1\b',source)
    if begin is None:return 0
    env={};seen=set();started=False
    def evaluate(expr):
        if not re.fullmatch(r'[\w\s+*/(),.\-]+',expr):raise ValueError('expression')
        names=set(re.findall(r'[A-Za-z_]\w*',expr))
        if names-set(env)-{'min','max','ceild','floord'}:raise ValueError('unknown variable')
        return int(eval(expr,{'__builtins__':{},'min':min,'max':max,'ceild':lambda a,b:-(-a//b),'floord':lambda a,b:a//b},env))
    for line in source[begin.start():].splitlines():
        match=re.match(r'\s*(O(?:\[[^\]]+\])+)\s*\+=',line)
        if not match:
            if started:return 0
            text=line.strip()
            if text in ('',';',';;') or text.startswith('#pragma') or re.match(r'(register\s+)?int\b',text):continue
            loop=re.fullmatch(r'for\s*\(\s*(t\d+)\s*=\s*(.*?);\s*\1\s*<=\s*(.*?);.*\)\s*\{',text)
            cleanup=re.fullmatch(r'for\s*\(\s*;\s*(t\d+)\s*<=\s*(.*?);.*\)\s*\{',text)
            assign=re.fullmatch(r'(\w+)\s*=\s*(.*);',text)
            try:
                if loop:
                    env[loop[1]]=evaluate(loop[2])
                    if env[loop[1]]>evaluate(loop[3]):return 0
                elif cleanup:
                    if cleanup[1] not in env or env[cleanup[1]]>evaluate(cleanup[2]):return 0
                elif assign:env[assign[1]]=evaluate(assign[2])
                else:return 0
            except (ValueError,TypeError,SyntaxError,ZeroDivisionError):return 0
            continue
        started=True
        try:key=tuple(affine(dim) for dim in re.findall(r'\[([^\]]+)\]',match[1]))
        except (ValueError,SyntaxError):continue
        seen.add(key)
        if len(seen)>limit:return len(seen)
    return 0


def strip_empty_loops(source):
    """Remove affine-provably-empty braced Pluto loops, preserving initializers."""
    lines=source.splitlines(keepends=True);out=[];i=0;removed=0
    pattern=re.compile(r'^(\s*)for\s*\(\s*(t\d+)\s*=\s*(.*?);\s*\2\s*(<=|<)\s*(.*?);.*\)\s*\{\s*$')
    while i<len(lines):
        line=lines[i];match=pattern.fullmatch(line.rstrip('\n'))
        empty=False
        if match:
            try:
                lo=dict(affine(match[3]));delta=dict(affine(match[5]))
                if match[2] in lo or match[2] in delta:raise ValueError('self-dependent iterator bound')
                for k,v in lo.items():delta[k]=delta.get(k,0)-v
                empty=not any(v for k,v in delta.items() if k) and delta.get('',0)-int(match[4]=='<')<0
            except (ValueError,SyntaxError):pass
        if empty:
            depth=line.count('{')-line.count('}');j=i+1
            while depth and j<len(lines):depth+=lines[j].count('{')-lines[j].count('}');j+=1
            if depth:raise ValueError('unterminated generated loop')
            out.append(match[1]+match[2]+' = '+match[3]+';\n');removed+=1;i=j
        else:out.append(line);i+=1
    return ''.join(out),removed
