#!/usr/bin/env python3
"""Experiment-only alpha-renaming/affine-lower-bound normalization of fused C.

No loop interchange, fusion or statement changes. Keep the loop visit order,
substitute old_iterator = affine_lower_bound + zero_based_iterator.
"""
from pathlib import Path
import copy,hashlib,json,sys
ROOT=Path(__file__).resolve().parents[4]
sys.path[:0]=[str(ROOT/'lib'),str(ROOT/'tools/tilemind')]
from kernel import parse_c,affine,require
from pycparser import c_ast,c_parser,c_generator
import sympy as sp


def main():
    here=Path(__file__).resolve().parent
    source=ROOT/'conv/tilemind_flow/minivggnet/conv1_2/fwd_fused_conv_relu/NHWC/pluto_fusion_20261115/out.c'
    ast=parse_c(source.read_text());fn=next(n for n in ast.ext if isinstance(n,c_ast.FuncDef))
    loopmap=[]
    def expr(value):
        code=sp.ccode(sp.expand(value))
        return c_parser.CParser().parse('void f(void){v='+code+';}').ext[0].body.block_items[0].rvalue
    def integer_value(value):
        require(not value.free_symbols and value.is_Integer,'Nonconstant trip count')
        return int(value)
    def rewrite(node,env):
        if isinstance(node,c_ast.For):
            require(isinstance(node.init,c_ast.Assignment),'Expected generated assignment loop')
            old=node.init.lvalue.name
            low=sp.expand(affine(node.init.rvalue).subs(env,simultaneous=True))
            high=sp.expand(affine(node.cond.right).subs(env,simultaneous=True))
            require(node.cond.op=='<=','Expected inclusive loop bound')
            extent=integer_value(sp.expand(high-low+1));require(extent>0,'Empty loop')
            name='a'+str(len(loopmap));loopmap.append(dict(old=old,new=name,lower=str(low),extent=extent))
            local=dict(env);local[sp.Symbol(old)]=low+sp.Symbol(name)
            out=copy.deepcopy(node)
            out.init=c_ast.DeclList([c_ast.Decl(name,[],None,[],[],c_ast.TypeDecl(name,[],None,c_ast.IdentifierType(['int'])),c_ast.Constant('int','0'),None)])
            out.cond=c_ast.BinaryOp('<',c_ast.ID(name),c_ast.Constant('int',str(extent)))
            out.next=c_ast.UnaryOp('p++',c_ast.ID(name));out.stmt=rewrite(node.stmt,local)
            return out
        if isinstance(node,c_ast.ArrayRef):
            out=copy.deepcopy(node);out.name=rewrite(node.name,env)
            out.subscript=expr(affine(node.subscript).subs(env,simultaneous=True));return out
        if isinstance(node,c_ast.ID) and sp.Symbol(node.name) in env:
            return expr(env[sp.Symbol(node.name)])
        out=copy.deepcopy(node)
        for slot in node.__slots__:
            if slot in ('coord','__weakref__'):continue
            value=getattr(node,slot)
            if isinstance(value,c_ast.Node):setattr(out,slot,rewrite(value,env))
            elif isinstance(value,list):setattr(out,slot,[rewrite(x,env) if isinstance(x,c_ast.Node) else x for x in value])
        return out
    body=[n for n in fn.body.block_items if not isinstance(n,(c_ast.Decl,c_ast.Pragma))]
    fn.body.block_items=[c_ast.Pragma('scop'),*[rewrite(n,{}) for n in body],c_ast.Pragma('endscop')]
    (here/'input.c').write_text(c_generator.CGenerator().visit(ast)+'\n')
    (here/'normalization.json').write_text(json.dumps(dict(source=str(source.relative_to(ROOT)),source_sha256=hashlib.sha256(source.read_bytes()).hexdigest(),loop_mapping=loopmap,operation='Only affine-lower-bound substitution; preserve visitation and statement order'),indent=2)+'\n')
    print(here/'input.c')


if __name__=='__main__':main()
