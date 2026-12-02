"""RVV lowering of actual Pluto ASTs with proven invariant-input lifetimes."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/pluto_unroll_flow/minivggnet/_shared/input_stationary'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

from collections import Counter
from functools import lru_cache
import copy
import hashlib
import re
from pycparser import c_ast as ca
import ir
import lift


class Pool:
    def __init__(self, m, variant, mode):
        self.m=m; self.used=set(); self.peak=0
        self.seed=31 if variant=='nchwc_input' else None
        if self.seed is not None:self.used.add(self.seed)
        self.weights=[]
        if variant!='nchw':
            for _ in range(2 if mode=='db' else 1):self.weights.append(self.get())
    def get(self):
        for r in range(0,32,self.m):
            slots=set(range(r,r+self.m))
            if not self.used & slots:
                self.used|=slots;self.peak=max(self.peak,len(self.used));return r
        raise ir.NoFit(f'cannot allocate another m{self.m} vector group; {len(self.used)}/32 registers reserved')
    def put(self,r):self.used-=set(range(r,r+self.m))
    def available(self):return sum(not(self.used & set(range(r,r+self.m))) for r in range(0,32,self.m))


def refs(ms,attr):return list({getattr(m,attr).key:getattr(m,attr) for m in ms}.values())


def coords(m,variant):
    return m.weight.dims[1:4] if variant=='nchw' else m.weight.dims[1:5]


def evaluate(expr,env):
    expr=expr.replace('&&',' and ').replace('||',' or ')
    if not re.fullmatch(r'[\w\s+*/(),<>=!&|.\-]+',expr):raise ValueError('unhandled proof expression')
    for name in re.findall(r'[A-Za-z_]\w*',expr):
        if name not in env and name not in ('min','max','ceild','floord','and','or'):raise ValueError('external proof variable '+name)
    return int(eval(expr,{'__builtins__':{},'min':min,'max':max,'ceild':lambda a,b:-(-a//b),'floord':lambda a,b:a//b},env))


class Emitter:
    def __init__(self,variant,m,mode,c,b,first_zero=True):
        self.variant=variant;self.m=m;self.mode=mode;self.c=c;self.b=b
        self.first_zero=first_zero;self.pool=Pool(m,variant,mode)
        self.lines=[];self.uid=0;self.metrics=Counter();self.full_cache={}
    def e(self,n,s):self.lines.append('  '*n+s)
    def fresh(self,prefix):self.uid+=1;return f'is_{prefix}_{self.uid}'
    def full_reduction(self,node):
        identity=id(node)
        if identity in self.full_cache:return self.full_cache[identity]
        ms=ir.macs(node);targets={m.output.key for m in ms}
        expected={(c,r,s) for c in range(self.c) for r in range(3) for s in range(3)} if self.variant=='nchw' else {(cb,r,s,cc) for cb in range(self.c//self.b) for r in range(3) for s in range(3) for cc in range(self.b)}
        found={t:set() for t in targets};env={};budget=[0]
        def visit(n):
            budget[0]+=1
            if budget[0]>250000:raise ValueError('proof budget')
            m=ir.mac(n)
            if m:
                co=tuple(evaluate(ir.code(x),env) for x in coords(m,self.variant))
                if co not in expected or co in found[m.output.key]:raise ValueError('missing or duplicate reduction term')
                found[m.output.key].add(co)
            elif isinstance(n,ca.For):
                var,lo,hi,step=ir.loop(n)
                if lo is not None:env[var]=evaluate(lo,env)
                if var not in env:raise ValueError('unknown initializer')
                trips=0
                while env[var]<=evaluate(hi,env):
                    visit(n.stmt);env[var]+=step;trips+=1
                    if trips>4096:raise ValueError('proof loop budget')
            elif isinstance(n,ca.Assignment) and isinstance(n.lvalue,ca.ID):env[n.lvalue.name]=evaluate(ir.code(n.rvalue),env)
            elif isinstance(n,ca.If):
                if evaluate(ir.code(n.cond),env):visit(n.iftrue)
                elif n.iffalse:visit(n.iffalse)
            elif isinstance(n,ca.Compound):
                for x in ir.children(n):visit(x)
            elif not isinstance(n,(ca.Decl,ca.Pragma,ca.EmptyStatement)):raise ValueError('unknown proof node')
        try:
            visit(node);ok=bool(found) and all(x==expected for x in found.values())
        except (ValueError,TypeError,KeyError,NameError,ZeroDivisionError):ok=False
        self.full_cache[identity]=ok;return ok
    def address_stride(self,ref,ctx):
        if ctx is None:raise ir.Unsupported('vector access outside SIMD scope')
        if self.variant=='nchwc_input' and ref.array=='W':return ctx[1]*self.b*4
        return ctx[1]*4
    def vload(self,ind,r,ref,ctx):
        stride=self.address_stride(ref,ctx)
        if stride==4:self.e(ind,f'asm volatile("vle32.v v{r}, (%0)" :: "r"(&{ref.text}) : "memory");')
        else:self.e(ind,f'asm volatile("vlse32.v v{r}, (%0), %1" :: "r"(&{ref.text}), "r"((long){stride}) : "memory");')
    def vstore(self,ind,r,ref,ctx):
        stride=self.address_stride(ref,ctx)
        if stride==4:self.e(ind,f'asm volatile("vse32.v v{r}, (%0)" :: "r"(&{ref.text}) : "memory");')
        else:self.e(ind,f'asm volatile("vsse32.v v{r}, (%0), %1" :: "r"(&{ref.text}), "r"((long){stride}) : "memory");')
    def bias(self,ref):
        if self.variant=='nchw':return 'bias['+ir.code(ref.dims[1])+']'
        return 'bias['+ir.code(ref.dims[1])+']['+ir.code(ref.dims[4])+']'
    def zero_test(self,m):return ' && '.join('('+ir.code(x)+') == 0' for x in coords(m,self.variant))
    def initialize(self,ind,r,ref,ctx,first=None,full=False,bias_from=None):
        dot=self.variant=='nchwc_input'
        def bias():
            if bias_from is not None and not dot:
                self.e(ind,f'asm volatile("vmv.v.v v{r}, v{bias_from}");')
                self.metrics['bias_register_copies']+=1
            elif dot:self.e(ind,r+' = '+self.bias(ref)+';')
            elif self.variant=='nchw':self.e(ind,f'asm volatile("vfmv.v.f v{r}, %0" :: "f"({self.bias(ref)}));')
            else:
                dims=(ref.dims[1],ref.dims[4]);self.vload(ind,r,ir.Ref('bias',dims),ctx)
        def partial():
            if dot:self.e(ind,r+' = '+ref.text+'; // IS_PARTIAL_OUTPUT_LOAD')
            else:self.vload(ind,r,ref,ctx)
        if full:bias()
        elif self.first_zero and first is not None:
            self.e(ind,'if ('+self.zero_test(first)+') {');ind+=1;bias();ind-=1
            self.e(ind,'} else {');ind+=1;partial();ind-=1;self.e(ind,'}')
        else:partial()
    def load_input(self,ind,ref,ctx,cache):
        if self.variant=='nchwc_output':
            if sum(v[2] for v in cache.values())>=31:raise ir.NoFit('scalar input cache exceeds 31 FP registers')
            r=self.fresh('input');self.e(ind,f'elem_t {r} = {ref.text}; // IS_INPUT_SCALAR_LOAD')
            return (r,ref,True)
        r=self.pool.get()
        previous=None
        if self.variant=='nchw' and self.mode=='sl':
            for value in cache.values():
                rr,rrref,scalar=value
                if scalar:continue
                if all(ir.poly(x)==ir.poly(y) for x,y in zip(ref.dims[:-1],rrref.dims[:-1])):
                    a,b=ir.poly(ref.dims[-1]),ir.poly(rrref.dims[-1])
                    if a is not None and b is not None:
                        delta=dict(a)
                        for k,x in b.items():delta[k]=delta.get(k,0)-x
                        if not any(x for k,x in delta.items() if k) and delta.get('',0)==ctx[1]:previous=rr;break
        if previous is None:self.vload(ind,r,ref,ctx)
        else:
            self.e(ind,f'asm volatile("vfslide1down.vf v{r}, v{previous}, %0" :: "f"(*(&{ref.text} + (vl-1)*{ctx[1]})));')
            self.metrics['slide_instructions']+=1
        return (r,ref,False)
    def release(self,value):
        if not value[2]:self.pool.put(value[0])
    def block(self,ms,ind,ctx,cache,outmap):
        if ctx is None:raise ir.Unsupported('MAC outside recognized SIMD axis')
        self.metrics['mac_statements']+=len(ms)
        if all(m.output.key in outmap for m in ms):self.metrics['mac_statements_with_complete_output_retention']+=len(ms)
        specs={'k':('output',1),'p':('output',2),'q':('output',3),'c':('weight',1),'r':('weight',2),'s':('weight',3)} if self.variant=='nchw' else {'kb':('output',1),'p':('output',2),'q':('output',3),'kk':('output',4),'cb':('weight',1),'r':('weight',2),'s':('weight',3),'cc':('weight',4)}
        for label,(attr,dim) in specs.items():
            offsets={}
            for mac in ms:
                p=ir.poly(getattr(mac,attr).dims[dim])
                if p is not None:
                    key=tuple(sorted((k,v) for k,v in p.items() if k))
                    offsets.setdefault(key,set()).add(p.get('',0))
            value=max(map(len,offsets.values()),default=1)
            metric='actual_unroll_'+label
            self.metrics[metric]=max(self.metrics[metric],value)
        local={};outmap=dict(outmap);cache=dict(cache)
        if self.variant=='nchwc_input' and len({r.key for r in refs(ms,'output')}|set(outmap))>30:
            raise ir.NoFit('more than 30 scalar output accumulators (one FP temporary reserved)')
        bias_cache={}
        for ref in refs(ms,'output'):
            if ref.key in outmap:continue
            r=self.fresh('sum') if self.variant=='nchwc_input' else self.pool.get()
            if self.variant=='nchwc_input':self.e(ind,'elem_t '+r+';')
            first=next(m for m in ms if m.output.key==ref.key)
            key=(self.bias(ref),self.zero_test(first))
            self.initialize(ind,r,ref,ctx,first,bias_from=bias_cache.get(key))
            bias_cache[key]=r
            local[ref.key]=(r,ref);outmap[ref.key]=r
        last={m.input.key:i for i,m in enumerate(ms)}
        # Dot products can sum products in vector registers and reduce once per output
        # when the register/liveness budget permits. Otherwise retain the streaming
        # per-MAC reduction, which leaves more groups for invariant input vectors.
        deferred={}
        if self.variant=='nchwc_input' and len(ms)>len(refs(ms,'output')):
            live=set();peak=0
            for i,mac in enumerate(ms):
                if mac.input.key not in cache:live.add(mac.input.key)
                peak=max(peak,len(live))
                if last[mac.input.key]==i:live.discard(mac.input.key)
            targets=refs(ms,'output')
            if self.pool.available()>=len(targets)+peak:
                deferred={ref.key:self.pool.get() for ref in targets}
                self.metrics['deferred_reduction_blocks']+=1
        products=set()
        local_inputs=set();loaded={}
        def weights(i):
            w=self.pool.weights[i%len(self.pool.weights)]
            self.vload(ind,w,ms[i].weight,ctx);return w
        if self.variant!='nchw':loaded[0]=weights(0)
        for i,m in enumerate(ms):
            if m.input.key not in cache:
                cache[m.input.key]=self.load_input(ind,m.input,ctx,cache);local_inputs.add(m.input.key)
            inp=cache[m.input.key][0];out=outmap[m.output.key]
            if self.variant!='nchw' and i+1<len(ms) and self.mode=='db':
                loaded[i+1]=weights(i+1)
                self.metrics['double_buffered_weight_prefetches']+=1
            if self.variant=='nchw':self.e(ind,f'asm volatile("vfmacc.vf v{out}, %0, v{inp}" :: "f"({m.weight.text}));')
            elif self.variant=='nchwc_output':
                w=loaded[i];self.e(ind,f'asm volatile("vfmacc.vf v{out}, %0, v{w}" :: "f"({inp}));')
            else:
                w=loaded[i];seed=self.pool.seed
                if deferred:
                    product=deferred[m.output.key]
                    op='vfmacc.vv' if m.output.key in products else 'vfmul.vv'
                    self.e(ind,f'asm volatile("{op} v{product}, v{w}, v{inp}");')
                    products.add(m.output.key)
                else:
                    self.e(ind,f'asm volatile("vfmul.vv v{w}, v{w}, v{inp}");')
                    self.e(ind,f'asm volatile("vfmv.s.f v{seed}, %0" :: "f"({out}));')
                    self.e(ind,f'asm volatile("vfredosum.vs v{seed}, v{w}, v{seed}");')
                    self.e(ind,f'asm volatile("vfmv.f.s %0, v{seed}" : "=f"({out}));')
                    self.metrics['ordered_reduction_instructions']+=1
            if self.variant!='nchw' and i+1<len(ms) and self.mode!='db':loaded[i+1]=weights(i+1)
            if m.input.key in local_inputs and last[m.input.key]==i:
                self.release(cache.pop(m.input.key));local_inputs.remove(m.input.key)
        for key,product in deferred.items():
            out=outmap[key];seed=self.pool.seed
            self.e(ind,f'asm volatile("vfmv.s.f v{seed}, %0" :: "f"({out}));')
            self.e(ind,f'asm volatile("vfredosum.vs v{seed}, v{product}, v{seed}");')
            self.e(ind,f'asm volatile("vfmv.f.s %0, v{seed}" : "=f"({out}));')
            self.pool.put(product);self.metrics['ordered_reduction_instructions']+=1
        for r,ref in local.values():
            if self.variant=='nchwc_input':self.e(ind,ref.text+' = '+r+'; // IS_PARTIAL_OUTPUT_STORE')
            else:self.vstore(ind,r,ref,ctx);self.pool.put(r)
        self.metrics['mac_blocks']+=1
    def nodes(self,nodes,ind,ctx,cache,outmap):
        batch=[]
        for n in nodes:
            m=ir.mac(n)
            if m:batch.append(m);continue
            if batch:self.block(batch,ind,ctx,cache,outmap);batch=[]
            self.node(n,ind,ctx,cache,outmap)
        if batch:self.block(batch,ind,ctx,cache,outmap)
    def node(self,n,ind,ctx,cache,outmap,allow_hoist=True,allow_os=True):
        if isinstance(n,ca.Compound):self.nodes(ir.children(n),ind,ctx,cache,outmap);return
        ms=ir.macs(n)
        if isinstance(n,ca.For) and ms:
            var,lo,hi,step=ir.loop(n);inside=ir.defined(n)
            if allow_hoist and (ctx is not None or self.variant=='nchwc_output'):
                inputs=[r for r in refs(ms,'input') if r.key not in cache]
                output_loop=any(var in m.output.deps for m in ms) and all(var not in m.input.deps for m in ms)
                if inputs and output_loop and all(not r.deps & inside for r in inputs):
                    added={};newcache=dict(cache)
                    self.e(ind,'{ // Invariant input cache across an output-channel loop')
                    for r in inputs:added[r.key]=self.load_input(ind+1,r,ctx,newcache);newcache[r.key]=added[r.key]
                    self.metrics['input_hoists_across_output_loops']+=1
                    self.metrics['max_hoisted_inputs']=max(self.metrics['max_hoisted_inputs'],len(inputs))
                    self.node(n,ind+1,ctx,newcache,outmap,False,allow_os)
                    for v in added.values():self.release(v)
                    self.e(ind,'}');return
            scalar_outputs=self.variant=='nchwc_input'
            if allow_os and not outmap and (ctx is not None or scalar_outputs):
                targets=refs(ms,'output')
                if all(not r.deps & inside for r in targets) and self.full_reduction(n):
                    self.e(ind,'{ // Proven complete reduction: output-stationary convergence')
                    newmap={};held=[]
                    if scalar_outputs and len(targets)>31:raise ir.NoFit('more than 31 scalar output accumulators')
                    bias_cache={}
                    for r in targets:
                        v=self.fresh('os_sum') if scalar_outputs else self.pool.get()
                        if scalar_outputs:self.e(ind+1,'elem_t '+v+';')
                        key=self.bias(r)
                        self.initialize(ind+1,v,r,ctx,full=True,bias_from=bias_cache.get(key));newmap[r.key]=v;held.append((v,r));bias_cache[key]=v
                    self.metrics['complete_output_stationary_regions']+=1
                    self.node(n,ind+1,ctx,cache,newmap,False,False)
                    for v,r in held:
                        if scalar_outputs:self.e(ind+1,r.text+' = '+v+'; // IS_PARTIAL_OUTPUT_STORE')
                        else:self.vstore(ind+1,v,r,ctx);self.pool.put(v)
                    self.e(ind,'}');return
            if ir.axis(n,self.variant):
                if ctx is not None:raise ir.Unsupported('nested SIMD axes')
                initial=f'{var} = {lo}' if lo is not None else ''
                self.e(ind,f'for ({initial}; {var} <= {hi}; {var} += (long)vl*{step}) {{')
                self.e(ind+1,f'avl = (size_t)((({hi})-{var})/{step}+1);')
                self.e(ind+1,f'asm volatile("vsetvli %0, %1, e32, m{self.m}, ta, ma" : "=r"(vl) : "r"(avl));')
                self.metrics['simd_loops']+=1;self.metrics['max_axis_step']=max(self.metrics['max_axis_step'],step)
                self.node(n.stmt,ind+1,(var,step),cache,outmap)
                self.e(ind,'}');return
            self.e(ind,f'for ({ir.code(n.init) if n.init else ""}; {ir.code(n.cond)}; {ir.code(n.next)}) {{')
            self.node(n.stmt,ind+1,ctx,cache,outmap);self.e(ind,'}');return
        if isinstance(n,ca.If):
            self.e(ind,'if ('+ir.code(n.cond)+') {');self.node(n.iftrue,ind+1,ctx,cache,outmap);self.e(ind,'}')
            if n.iffalse:self.e(ind,'else {');self.node(n.iffalse,ind+1,ctx,cache,outmap);self.e(ind,'}')
        elif isinstance(n,(ca.Decl,ca.Assignment,ca.UnaryOp)):self.e(ind,ir.code(n)+';')
        elif isinstance(n,(ca.EmptyStatement,ca.Pragma)):pass
        else:raise ir.Unsupported('unhandled node '+type(n).__name__)


@lru_cache(maxsize=1)
def parse(path,variant):
    ir.analysis_cache(False)
    tree,count=lift.transform(ir.load(path),variant)
    ir.analysis_cache(True)
    return tree,count,{}

def emit(path,name,variant,m,mode,c,b,first_zero=True):
    if not first_zero:raise ir.Unsupported('first contribution is not the all-zero reduction tuple')
    tree,interchanges,proof_cache=parse(path,variant);em=Emitter(variant,m,mode,c,b,first_zero)
    em.full_cache=proof_cache
    em.metrics['independent_output_simd_interchanges']=interchanges
    em.nodes(ir.children(tree),1,None,{}, {})
    if not em.metrics['simd_loops']:raise ir.Unsupported('no eligible vector loop survived Pluto')
    prefix=['// GENERATED by input_stationary/lower.py; actual Pluto AST lowered.',
            f'// variant={variant}; LMUL={m}; mode={mode}; source SHA256={hashlib.sha256(path.read_bytes()).hexdigest()}',
            '#include "is.h"',
            '#define ceild(n,d) (((n)<0) ? -((-(n))/(d)) : ((n)+(d)-1)/(d))',
            '#define floord(n,d) (((n)<0) ? -((-(n)+(d)-1)/(d)) : (n)/(d))',
            '#define min(x,y) ((x)<(y)?(x):(y))','#define max(x,y) ((x)>(y)?(x):(y))',
            '#pragma GCC diagnostic ignored "-Wunused-variable"',
            f'void dse_{name}(void) {{','  size_t avl, vl;']
    # The host RVV model inserts its register storage immediately after avl/vl.
    return '\n'.join(prefix+em.lines+['}'])+'\n',dict(em.metrics,registers_reserved=em.pool.peak,
        input_simd_axis='q' if variant=='nchw' else 'kk' if variant=='nchwc_output' else 'cc',
        arithmetic='vector multiply/FMA + ordered reduction' if variant=='nchwc_input' else 'vector fused multiply-add')
