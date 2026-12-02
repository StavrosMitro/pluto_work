from pathlib import Path
import importlib.util,json
ROOT=Path(__file__).resolve().parents[4];HERE=Path(__file__).resolve().parent
s=importlib.util.spec_from_file_location('flow',HERE.parent/'flat_staged_bn_20261115/run.py');m=importlib.util.module_from_spec(s);s.loader.exec_module(m)
cases=[]
for old in json.loads((HERE.parent/'minivggnet_forward_relu_20261115/cases.json').read_text()):
 if old['layout']!='FLAT':continue
 h=old['height'];k=old['outputs'];d=HERE/old['layer'];d.mkdir(exist_ok=True)
 src=ROOT/old['directory']/'vectorization/out.c';decl,bn=m.bn(k,h)
 compact=f'for(int n=0;n<32;n++)for(int k=0;k<{k};k++)for(int y=0;y<{h};y++)for(int x=0;x<{h};x++) D[n][k][y][x]=R[n][k][y*{h+2}+x];\n'
 (d/'input.c').write_text(m.wrap(src,'forward_relu_compact_bn',f'float D[32][{k}][{h}][{h}];\n'+decl,compact+bn))
 c=dict(old,directory=str(d.relative_to(ROOT)),stage='02_bn',function='forward_relu_compact_bn',policy='full_max_compaction',incoming_source=str(src.relative_to(ROOT)),incoming_sha256=m.sha(src))
 try:m.invoke(d,m.FUSION);c['status']='generated'
 except RuntimeError as e:c['status']=str(e)
 cases.append(c);(HERE/'cases.json').write_text(json.dumps(cases,indent=2)+'\n')
