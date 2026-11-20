#!/usr/bin/env python3
"""Original backward, with predicated branches; approximate FP32 exp forward."""
import copy
import importlib.util
import json
from pathlib import Path

spec=importlib.util.spec_from_file_location('original_softmax_task',Path(__file__).with_name('flow.py'))
f=importlib.util.module_from_spec(spec);spec.loader.exec_module(f)
base=f.shared.legacy.oldrun.load_module('normal_layer_operator_lowering',f.REORDER/'vectorize.py')
prior=base.prior
v=prior.v;ca=v.ca;a=prior.a

HOST='''
static inline fv f_index(int first,size_t n){fv r;for(size_t j=0;j<n;j++)r.x[j]=(float)(first+(int)j);return r;}
static inline fv f_msub(fv x,fv y,mv mask,size_t n){fv r={0};for(size_t j=0;j<n;j++)if(mask.x[j])r.x[j]=x.x[j]-y.x[j];return r;}
static inline fv f_mmul(fv x,fv y,mv mask,size_t n){fv r={0};for(size_t j=0;j<n;j++)if(mask.x[j])r.x[j]=x.x[j]*y.x[j];return r;}
'''


class Packet(prior.Packet):
    def typ(self,node):
        if isinstance(node,ca.FuncCall) and node.name.name=='exp':return 'f'
        return super().typ(node)

    def value(self,node,want=None):
        if isinstance(node,ca.ID) and node.name==self.axis:
            key=(node.name,'f')
            if key not in self.cache:self.cache[key]=self.emit('fv',f'f_index({self.axis},{self.vl})')
            return self.cache[key]
        if isinstance(node,ca.FuncCall) and node.name.name=='exp':
            key=(v.GEN.visit(node),'f')
            if key not in self.cache:
                value=self.value(node.args.exprs[0],'f')
                self.cache[key]=self.emit('fv',f'f_exp({value},{self.vl})')
            return self.cache[key]
        return super().value(node,want)

    def masked(self,node,mask):
        if isinstance(node,ca.BinaryOp) and node.op in ('+','-','*'):
            left=self.masked(node.left,mask);right=self.masked(node.right,mask)
            fn={'+':'f_maskadd','-':'f_msub','*':'f_mmul'}[node.op]
            return self.emit('fv',f'{fn}({left},{right},{mask},{self.vl})')
        return self.value(node,'f')

    def assignment(self,node):
        rhs=node.rvalue;target=v.GEN.visit(node.lvalue)
        condition=rhs.cond if isinstance(rhs,ca.TernaryOp) else None
        while (isinstance(condition,ca.TernaryOp) and isinstance(condition.iftrue,ca.Constant)
               and condition.iftrue.value=='1' and isinstance(condition.iffalse,ca.Constant) and condition.iffalse.value=='0'):
            condition=condition.cond
        if isinstance(rhs,ca.TernaryOp) and isinstance(condition,ca.BinaryOp) and condition.op=='==':
            assert isinstance(rhs.iftrue,ca.BinaryOp) and rhs.iftrue.op=='+'
            assert isinstance(rhs.iffalse,ca.BinaryOp) and rhs.iffalse.op=='-'
            assert v.GEN.visit(rhs.iftrue.left)==v.GEN.visit(rhs.iffalse.left)==target
            mask=self.value(condition,'m');inverse=self.emit('mv',f'm_not({mask},{self.vl})')
            yes=self.masked(rhs.iftrue,mask);no=self.masked(rhs.iffalse,inverse)
            value=self.emit('fv',f'f_sel({no},{yes},{mask},{self.vl})')
            self.lines.append(f'f_store(&{target},{self.stride(node.lvalue)},{value},{self.vl});')
            self.stores+=1;self.cache={};self.loads={}
            return
        if (isinstance(rhs,ca.BinaryOp) and rhs.op=='/' and v.GEN.visit(rhs.left)==target
                and self.scalar(rhs.right) and self.stride(node.lvalue)!=0):
            value=self.value(rhs,'f')
            self.lines.append(f'f_store(&{target},{self.stride(node.lvalue)},{value},{self.vl});')
            self.stores+=1;self.cache={};self.loads={}
            return
        return super().assignment(node)


class Assembly(prior.Assembly):
    def __init__(self,lines,seeds):
        super().__init__(lines,seeds)
        self.special={}
        for i,(name,typ,fn,args) in enumerate(self.ops):
            if fn in ('f_msub','f_mmul','f_index'):
                self.special[i]=(fn,args)
                self.ops[i]=(name,typ,'f_splat' if fn=='f_index' else 'f_maskadd',args)

    def emit(self):
        super().emit()
        for i,(fn,args) in self.special.items():
            if fn in ('f_msub','f_mmul'):
                self.lines[i]=self.lines[i].replace('vfadd.vv','vfsub.vv' if fn=='f_msub' else 'vfmul.vv')
            else:
                import re
                dest=re.search(r'vfmv\.v\.f v(\d+)',self.lines[i])[1]
                ins=f'vid.v v{dest}\\n\\tvadd.vx v{dest}, v{dest}, %0\\n\\tvfcvt.f.x.v v{dest}, v{dest}'
                self.lines[i]=a.assembly(ins,inputs='"r"((long)('+args[0]+'))',writes=[(int(dest),1)])
        return '\n'.join(self.lines)


class Lower(base.Lower):
    def packet(self,statements,axis,step,vl):
        packet=Packet(self,axis,step,vl)
        for stmt in statements:
            if not isinstance(stmt,ca.EmptyStatement):packet.assignment(stmt)
        self.rows.append(dict(axis=axis,stores=packet.stores,reductions=packet.reductions))
        if self.host:return '{\n'+'\n'.join(packet.lines)+'\n}'
        assembler=Assembly(packet.lines,self.seeds);text=assembler.emit()
        self.packet_peak=max(self.packet_peak,assembler.peak)
        return '{\n'+text+'\n}'

    def statement(self,node):
        # exp is a lowered vector primitive here, not an external scalar call.
        if isinstance(node,ca.For) and not self.seeds:
            aa=v.nodes(node.stmt,ca.Assignment)
            calls=v.nodes(node,ca.FuncCall)
            internal={f.shared.legacy.oldrun.iterator(x) for x in [node]+v.nodes(node.stmt,ca.For)}
            if (aa and all(x.op=='+=' for x in aa) and calls and all(x.name.name=='exp' for x in calls)
                    and all(not f.shared.legacy.oldrun.names(x.lvalue).intersection(internal) for x in aa)):
                targets=list(dict.fromkeys(v.GEN.visit(x.lvalue) for x in aa))
                self.seeds={target:31-i for i,target in enumerate(targets)}
                self.retained.append(dict(seeds=targets,scope_iterator=f.shared.legacy.oldrun.iterator(node)))
                body=self.for_loop(node)
                if self.host:self.seeds={};return body
                setup=a.assembly('vsetivli zero, 16, e32, m1, ta, ma')
                seed='\n'.join(a.assembly(f'vfmv.s.f v{r}, %0',inputs='"f"('+t+')',writes=[(r,1)]) for t,r in self.seeds.items())
                finish='\n'.join(a.assembly(f'vfmv.f.s %0, v{r}',outputs='"=f"('+t+')') for t,r in self.seeds.items())
                self.seeds={}
                return '{'+setup+seed+body+finish+'}'
        return super().statement(node)

    def generate(self):
        text,motion=super().generate()
        if self.host:text=text.replace('void kernel(void)',HOST+'\nvoid kernel(void)')
        return text,motion


def main():
    rows=json.loads((f.HERE/'cases.json').read_text())
    for row in rows:
        folder=f.ROOT/row['directory'];tree=f.parse_tree((folder/'tiled.c').read_text())
        lower=Lower(copy.deepcopy(tree));text,motion=lower.generate();(folder/'simple.c').write_text(text)
        host=Lower(copy.deepcopy(tree),host=True);model,_=host.generate();(folder/'host_model.c').write_text(model)
        row.update(simple_sha256=f.sha(folder/'simple.c'),host_sha256=f.sha(folder/'host_model.c'),
                   packet_register_peak=lower.packet_peak,config_motion=motion,retained_reductions=lower.retained,
                   masked_backward_arithmetic=row['mode']=='backward',register_unrolling=False,overcomputation=False,
                   minimum_vlen=512,lmul=1)
        f.write(folder/'provenance.json',row)
        print(row['identity'],'RVV',lower.packet_peak,'registers',flush=True)
    f.write(f.HERE/'cases.json',rows)


if __name__=='__main__':main()
