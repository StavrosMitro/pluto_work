from run import *
rows=[]
for name,C,S in [('bn1_bn2',32,1024),('bn3_bn4',64,256)]:
    folder=HERE/name/'global_arrays';folder.mkdir(exist_ok=True)
    text=(HERE/name/'explicit_dependencies/input.c').read_text()
    start=text.index('void kernel(');end=text.index('#pragma scop')
    names=['input','output','x_norm','gamma','beta','mean','variance','running_mean','running_var','sum','sq','inv']
    declarations='/* GLOBAL_ARRAY_PROBE */\n'+''.join(f'float {a}[{32*C*S if i<3 else C}];\n' for i,a in enumerate(names))
    text=text[:start]+declarations+'void kernel(void) {\n'+text[end:]
    text=text.replace('gamma','bn_gamma')
    (folder/'input.c').write_text(text)
    cmd=[str(PLUTO),'input.c','--pet','--maxfuse','--intratileopt','--prevector','--nounrolljam','--noparallel','--debug','-o','out.c']
    (folder/'command.json').write_text(json.dumps(cmd,indent=2)+'\n')
    with (folder/'pluto.log').open('w') as log:r=subprocess.run(cmd,cwd=folder,stdout=log,stderr=subprocess.STDOUT,timeout=60)
    row=dict(shape=name,returncode=r.returncode)
    if not r.returncode:
        row['input_check']=check(cell(name,'scalar')/'scalar.c',folder/'input.c',C,S,True)
        row['check']=check(cell(name,'scalar')/'scalar.c',folder/'out.c',C,S,True)
    rows.append(row);(HERE/'GLOBAL_RESULTS.json').write_text(json.dumps(rows,indent=2)+'\n');print(name,row,flush=True)
