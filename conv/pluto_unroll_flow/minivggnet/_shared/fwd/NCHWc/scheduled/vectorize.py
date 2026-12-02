#!/usr/bin/env python3
"""RVV lowering of scheduler-generated NCHWc ASTs; never unrolls spatial loops."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHWc/scheduled'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import copy
import ast
import hashlib
import importlib.util
from pathlib import Path
import re

HERE = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/scheduled')
spec = importlib.util.spec_from_file_location('nchwc_rb_lowering', _ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/pluto2rvv.py'))
v = importlib.util.module_from_spec(spec)
spec.loader.exec_module(v)

class Loop:
    def __init__(self, init, cond, step, body):
        self.init, self.cond, self.step, self.body = init, cond, step, body
        m = re.fullmatch(r'(t\d+)<=(.*)', cond)
        if not m or (init and not init.startswith(m[1]+'=')):
            raise v.Unsupported('loop '+str((init,cond,step)))
        self.var, self.hi = m.groups()
        self.lo = init.split('=',1)[1] if init else None
        if not re.fullmatch(self.var+r'(?:\+\+|\+=\d+)', step):
            raise v.Unsupported('loop step '+step)
    def trips(self):
        lo, hi = v.const(self.lo or 'x'), v.const(self.hi)
        if lo is None or hi is None:
            return None
        step = int(self.step.split('+=')[1]) if '+=' in self.step else 1
        return max(0,(hi-lo)//step+1)

v.Loop = Loop
COVERAGE_CACHE = {}

class Init:
    def __init__(self, var, value):
        self.var, self.value = var, value

def affine(node):
    """Exact affine coefficients; unsupported expressions return None."""
    if isinstance(node, ast.Constant) and isinstance(node.value, int):
        return {'': node.value}
    if isinstance(node, ast.Name) and re.fullmatch(r't\d+', node.id):
        return {node.id: 1}
    if isinstance(node, ast.UnaryOp) and isinstance(node.op, ast.USub):
        val = affine(node.operand)
        return None if val is None else {k: -v for k, v in val.items()}
    if isinstance(node, ast.BinOp):
        left, right = affine(node.left), affine(node.right)
        if left is None or right is None: return None
        if isinstance(node.op, (ast.Add, ast.Sub)):
            sign = -1 if isinstance(node.op, ast.Sub) else 1
            out = dict(left)
            for k, value in right.items(): out[k] = out.get(k, 0) + sign*value
            return {k: value for k, value in out.items() if value}
        if isinstance(node.op, ast.Mult):
            if not (left.keys()-{''}): return {k: left.get('',0)*value for k,value in right.items()}
            if not (right.keys()-{''}): return {k: right.get('',0)*value for k,value in left.items()}
    return None

def upper_difference(lo, hi):
    """A proven constant upper bound for hi-lo, including min bounds."""
    start = affine(ast.parse(lo, mode='eval').body)
    def bound(node):
        linear = affine(node)
        if start is not None and linear is not None:
            delta = dict(linear)
            for k,value in start.items(): delta[k] = delta.get(k,0)-value
            if not any(value for k,value in delta.items() if k): return delta.get('',0)
        if isinstance(node,ast.Call) and isinstance(node.func,ast.Name) and node.func.id=='min':
            found = [x for arg in node.args if (x:=bound(arg)) is not None]
            return min(found) if found else None
        if isinstance(node,ast.BinOp) and isinstance(node.op,(ast.Add,ast.Sub)):
            constant = affine(node.right)
            if constant is not None and not (constant.keys()-{''}):
                value = bound(node.left)
                if value is not None: return value + (-1 if isinstance(node.op,ast.Sub) else 1)*constant.get('',0)
        return None
    return bound(ast.parse(hi,mode='eval').body)

def parse(lines):
    pos = 0
    def block():
        nonlocal pos
        nodes, lb, ub = [], None, None
        while pos < len(lines):
            s=lines[pos].strip();pos+=1
            if not s or s.startswith('#pragma'):continue
            if s=='}':return nodes
            m=v.LBV.fullmatch(s)
            if m:lb=m[1];continue
            m=v.UBV.fullmatch(s)
            if m:ub=m[1];continue
            m=v.VEC.fullmatch(s)
            if m:
                if v.const(lb or 'x')!=0 or v.const(ub or 'x') is None:
                    raise v.Unsupported('nonconstant channel strip '+str((lb,ub)))
                tv=m[1];stmts=[]
                while pos<len(lines):
                    t=lines[pos].strip();pos+=1
                    if t=='}':break
                    a=v.ACC.fullmatch(t)
                    if not a or a[4]!=tv or a[10]!=tv:
                        raise v.Unsupported('non-kk vector statement '+t)
                    g=a.groups()
                    stmts.append(dict(kind='acc',k=g[0],oj=g[1],oi=g[2],wk=g[4],wc=g[5],r=g[6],s=g[7],cc=g[8],icb=g[10],row=g[11],col=g[12],icc=g[13]))
                nodes.append(v.Vec(stmts,v.const(ub)+1));continue
            m=v.FOR.fullmatch(s)
            if m:
                n=Loop(*m.groups(),block())
                diff = upper_difference(n.lo,n.hi) if n.lo else None
                if diff is not None and diff < 0:
                    # C executes a for-loop initializer even for zero trips;
                    # the following cleanup loop can depend on its value.
                    nodes.append(Init(n.var,n.lo))
                else:
                    nodes.append(n)
                continue
            raise v.Unsupported('unhandled AST line '+s)
        return nodes
    return block()

def load(path):
    lines=path.read_text().splitlines()
    a=next(i for i,l in enumerate(lines) if re.match(r'\s*int t1\b',l))
    decl=lines[a].strip()
    b=next(i for i in range(a,len(lines)) if lines[i].startswith('int printf'))
    body=lines[a+1:b]
    first=next(i for i,l in enumerate(body) if l.strip().startswith('for ('))
    last=max(i for i,l in enumerate(body) if l.strip()=='}')
    return parse(body[first:last]),decl

class Emitter(v.Emitter):
    def __init__(self,lmul,mode,channels,block):
        super().__init__(lmul,mode)
        self.region_sizes=[]
        self.channels,self.block=channels,block
        self.needs_bias_pass=False
        self.direct_bias_regions=0

    def full_reduction(self,node,targets):
        """Prove exact coverage; unknown/external loop bounds use partial O.

        Only reduction coordinates are evaluated. Output indices are opaque
        keys because candidate() already proves they are invariant here.
        A tuple must occur exactly once for every output, not merely have the
        correct count. Thus tiles and unroll cleanup cannot reset partial sums.
        """
        def structure(n):
            if isinstance(n,Init):return ('init',n.var,n.value)
            if isinstance(n,Loop):return ('loop',n.init,n.cond,n.step,tuple(structure(c) for c in n.body))
            return ('vec',tuple(tuple(sorted(st.items())) for st in n.stmts))
        key=(self.channels,self.block,hashlib.sha256(repr(structure(node)).encode()).digest())
        if key in COVERAGE_CACHE:return COVERAGE_CACHE[key]
        expected={(cb,r,s,c) for cb in range(self.channels//self.block)
                  for r in range(3) for s in range(3) for c in range(self.block)}
        found={t:set() for t in targets}
        env={}
        def value(expr):
            if not re.fullmatch(r'[0-9A-Za-z_+*/(), \-]+',expr):raise ValueError('unsupported bound')
            tokens=re.findall(r'[A-Za-z_]\w*',expr)
            if any(not re.fullmatch(r't\d+|min|max|floord|ceild',t) for t in tokens):
                raise ValueError('unsupported bound')
            out=eval(expr,{'__builtins__':{},'min':min,'max':max,
                          'floord':lambda n,d:n//d,'ceild':lambda n,d:-((-n)//d)},env)
            if int(out)!=out:raise ValueError('noninteger bound')
            return int(out)
        def visit(n):
            if isinstance(n,Init):
                env[n.var]=value(n.value)
            elif isinstance(n,Loop):
                if n.lo is not None:env[n.var]=value(n.lo)
                if n.var not in env:raise ValueError('external cleanup value')
                step=int(n.step.split('+=')[1]) if '+=' in n.step else 1
                trips=0
                while env[n.var]<=value(n.hi):
                    for child in n.body:visit(child)
                    env[n.var]+=step;trips+=1
                    if trips>4096:raise ValueError('coverage enumeration limit')
            else:
                for st in n.stmts:
                    coord=tuple(value(st[k]) for k in ('wc','r','s','cc'))
                    values=found[v.target(st)]
                    if coord not in expected or coord in values:raise ValueError('nonunique reduction')
                    values.add(coord)
        try:
            visit(node)
            result=all(values==expected for values in found.values())
        except (ValueError,NameError,KeyError,TypeError,ZeroDivisionError):
            result=False
        COVERAGE_CACHE[key]=result
        return result
    def region(self,n,ind):
        av=v.acc_vecs(n)
        targets=list(dict.fromkeys(v.target(s) for x in av for s in x.stmts))
        if (len(targets)+v.MODES[self.mode])*self.lmul>32:
            raise v.NoFit(f'{len(targets)} sums + {v.MODES[self.mode]} weights at m{self.lmul}')
        self.max_sums=max(self.max_sums,len(targets));self.region_sizes.append(len(targets))
        reg={t:i for i,t in enumerate(targets)}
        direct=self.full_reduction(n,targets)
        self.needs_bias_pass |= not direct
        self.direct_bias_regions += int(direct)
        kexpr={v.target(st):st['k'] for x in av for st in x.stmts}
        self.strip_open(ind,av[0].block)
        loaded={}
        for t,i in reg.items():
            if direct:
                key=kexpr[t]
                if key in loaded:
                    self.e(ind+1,'asm volatile("vmv.v.v %s, %s");'%(self.reg(i),loaded[key]))
                else:
                    self.e(ind+1,'asm volatile("vle" SEWS ".v %s, (%%0)" :: "r"(&bias[%s][lbv]) : "memory");'%(self.reg(i),key))
                    loaded[key]=self.reg(i)
            else:
                self.e(ind+1,'asm volatile("vle" SEWS ".v %s, (%%0)" :: "r"(&%s[lbv]) : "memory");'%(self.reg(i),t))
        self.node(n,ind+1,reg)
        for t,i in reg.items():
            self.e(ind+1,'asm volatile("vse" SEWS ".v %s, (%%0)" :: "r"(&%s[lbv]) : "memory");'%(self.reg(i),t))
        self.e(ind,'}')
    def node(self,n,ind,region):
        if isinstance(n,Init):
            self.e(ind,f'{n.var}={n.value};')
        elif isinstance(n,Loop):
            self.e(ind,f'for ({n.init};{n.cond};{n.step}) {{')
            self.nodes(n.body,ind+1,region)
            self.e(ind,'}')
        else:
            if region is None:raise v.Unsupported('accumulation outside a register region')
            self.vec(n,ind,region)

def emit(path,name,lmul,mode):
    tree,decl=load(path)
    shape=re.search(r'conv([12])_2_B(\d+)',str(path))
    if not shape:raise v.Unsupported('unknown layer shape')
    channels=32 if shape[1]=='1' else 64
    em=Emitter(lmul,mode,channels,int(shape[2]));em.nodes(tree,1,None)
    if not em.max_sums:raise v.Unsupported('no convolution vector work')
    # Bias remains in the timed kernel, before the scheduler-generated SCoP.
    bias=['  for (int bk=0;bk<LKB;++bk)', '    for (int by=0;by<LP;++by)',
          '      for (int bx=0;bx<LQ;++bx)', '        for (lbv=0;lbv<BLK;lbv+=(long)vl) {',
          '          avl=(size_t)(BLK-lbv);',
          '          asm volatile("vsetvli %%0, %%1, e" SEWS ", m%d, ta, ma" : "=r"(vl) : "r"(avl));'%lmul,
          '          asm volatile("vle" SEWS ".v v0, (%0)" :: "r"(&bias[bk][lbv]) : "memory");',
          '          asm volatile("vse" SEWS ".v v0, (%0)" :: "r"(&O[0][bk][by][bx][lbv]) : "memory");', '        }']
    source=['// GENERATED by scheduled/vectorize.py; original Pluto loop schedule retained.',
            f'// Pluto source: {_ws.relative(path, HERE)}; LMUL={lmul}; weights={mode}; max sums={em.max_sums}.',
            '#include "../../dse.h"',
            '#define ceild(n,d) (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))',
            '#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))',
            '#define max(x,y) ((x)>(y)?(x):(y))', '#define min(x,y) ((x)<(y)?(x):(y))',
            '#pragma GCC diagnostic ignored "-Wunused-variable"',
            f'void dse_{name}(void) {{','  '+decl,'  long lbv;', '  size_t avl, vl;',
            *(bias if em.needs_bias_pass else []),*em.lines,'}']
    return '\n'.join(source)+'\n',dict(max_sums=em.max_sums,registers=(em.max_sums+v.MODES[mode])*lmul,
            regions=sorted(set(em.region_sizes)),bias_pass=em.needs_bias_pass,direct_bias_regions=em.direct_bias_regions)
