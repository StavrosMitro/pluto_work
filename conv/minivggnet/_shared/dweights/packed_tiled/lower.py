#!/usr/bin/env python3
"""Lower a verified three-axis tiled GEMM to materialized cache panels.
Copied FC 16-row arithmetic is unchanged; its row/reduction preconditions
are handled explicitly by zero padding, included in the capacity model.
"""
import argparse,hashlib,json,sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[5];HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT/'tools/tilemind'))
from kernel import parse_c
from pycparser import c_ast,c_generator
CG=c_generator.CGenerator()
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def main():
 p=argparse.ArgumentParser();p.add_argument('--flow',type=Path,required=True);a=p.parse_args();flow=a.flow.resolve();r=json.loads((flow/'result.json').read_text())
 assert r['validation']=='PASS' and sha(flow/'pluto/out.c')==r['output_sha256']
 model=json.loads((flow/'tilemind/model.json').read_text());mapping=model['generated_to_original']
 assert [mapping[x] for x in model['band']]==['k','l','d']
 assert [mapping[x] for x in model['schedule']['1']]==['k','l','d']
 tk,tl,td=[r['tiles_original'][x] for x in ['k','l','d']]
 assert r['K']%tk==0 and (r['N']*r['H']*r['W'])%tl==0 and (r['C']*9)%td==0
 mp=16*((tk+15)//16);lp=2*((tl+1)//2)
 assert r['footprint_by_array']['packed_A']==4*mp*lp
 assert r['footprint_by_array']['packed_B_and_guard']==4*(lp+1)*td
 assert r['footprint_by_array']['partial_output']==4*mp*td
 # Reject extra arithmetic/statements in the retained scalar MAC.
 ast=parse_c((flow/'pluto/out.c').read_text());mac=[]
 class Visitor(c_ast.NodeVisitor):
  def visit_Assignment(self,node):
   if node.op=='+=':mac.append(CG.visit(node))
 Visitor().visit(ast)
 assert len(mac)==1 and mac[0].startswith('O[') and 'A[' in mac[0] and 'B[' in mac[0]
 gemm=HERE.parent/'im2col_gemm/kernel/gemm32.c';template=HERE/'panel_kernel.h';target=flow.parent/'kernels';target.mkdir(exist_ok=True)
 host='''#ifdef DW_HOST
#include <stddef.h>
static void dw_gemm_32(float *o,const float *a,const float *b,unsigned long m,unsigned long l,unsigned long d) {
 for(unsigned long k=0;k<m;k++)for(unsigned long j=0;j<d;j++) {
  float sum=0;for(unsigned long i=0;i<l;i++)sum+=a[k*l+i]*b[i*d+j];o[k*d+j]=sum;
 }
}
#else
'''+gemm.read_text()+'\n#endif\n'
 rows=[]
 for vlen in [512,1024,2048,4096]:
  entry=f'{r["layer"]}_dweights_v{vlen}_packed_tiled';folder=target/f'v{vlen}';folder.mkdir(exist_ok=True)
  code=host+'\n'+''.join(f'#ifndef {name}\n#define {name} {r[name]}\n#endif\n' for name in ['C','K','H','W'])
  code+=f'#define TK {tk}\n#define TL {tl}\n#define TD {td}\n#ifndef ENTRY\n#define ENTRY {entry}\n#endif\n'+template.read_text()
  source=folder/'rvv.c';source.write_text(code)
  meta=dict(layer=r['layer'],entry=entry,source=str(source.relative_to(ROOT)),rvv_sha256=sha(source),vlen=vlen,lmul=1,rows=16,strips=1,
   tiles_original=r['tiles_original'],flow_sha256=sha(flow/'result.json'),scalar_tiled_sha256=r['output_sha256'],gemm_source_sha256=sha(gemm),panel_template_sha256=sha(template),
   actual_scratch_bytes=4*(mp*lp+(lp+1)*td+mp*td),footprint_bytes=r['footprint_bytes'],cache_budget_bytes=r['budget_bytes'],packing_inside_timed_call=True,
   N=r['N'],C=r['C'],K=r['K'],H=r['H'],W=r['W'],outputs=r['K']*r['C']*9)
  (folder/'metadata.json').write_text(json.dumps(meta,indent=2)+'\n');rows.append(meta)
 (target/'manifest.json').write_text(json.dumps(rows,indent=2)+'\n');print(r['layer'],r['tiles_original'],r['footprint_bytes'])
if __name__=='__main__':main()
