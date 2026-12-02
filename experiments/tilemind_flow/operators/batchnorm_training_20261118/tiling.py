from run import *
import sys
sys.path.insert(0,str(ROOT/'tools/tilemind'))
from fusion import run as fusion_flow
rows=[]
for name,C,S in [('bn1_bn2',32,1024),('bn3_bn4',64,256)]:
    folder=HERE/name/'tilemind_flat';folder.mkdir(exist_ok=False)
    src=cell(name,'pluto')/'reordered_vector.c'
    spec=dict(source=str(src),source_sha256=hashlib.sha256(src.read_bytes()).hexdigest(),function='kernel',layout='NCHW',group=name)
    (folder/'spec.json').write_text(json.dumps(spec,indent=2)+'\n')
    try:
        result=fusion_flow(folder/'spec.json',folder/'flow',PLUTO,cache_bytes=2097152,timeout=60)
        result['check']=check(cell(name,'scalar')/'scalar.c',Path(result['tiled_source']),C,S,True)
        rows.append(dict(shape=name,result=result))
    except Exception as exc:rows.append(dict(shape=name,error=str(exc)))
    (HERE/'TILING_RESULTS.json').write_text(json.dumps(rows,indent=2)+'\n')
    print(rows[-1],flush=True)
