from run import *
rows=[]
for name,C,S in [('bn1_bn2',32,1024),('bn3_bn4',64,256)]:
    for mode,flags in [('fusion_only',['--notile','--nointratileopt','--noprevector']),('fusion_vector_order',['--notile','--intratileopt','--prevector']),('simple_hull',['--notile','--intratileopt','--prevector','--cloogsh']),('no_backtrack',['--notile','--intratileopt','--prevector','--nocloogbacktrack'])]:
        folder=HERE/name/mode;folder.mkdir(exist_ok=True)
        (folder/'input.c').write_text((HERE/name/'explicit_dependencies/input.c').read_text())
        cmd=[str(PLUTO),'input.c','--pet','--maxfuse',*flags,'--nounrolljam','--noparallel','--debug','-o','out.c']
        (folder/'command.json').write_text(json.dumps(cmd,indent=2)+'\n')
        with (folder/'pluto.log').open('w') as log:r=subprocess.run(cmd,cwd=folder,stdout=log,stderr=subprocess.STDOUT,timeout=60)
        row=dict(shape=name,mode=mode,returncode=r.returncode)
        if not r.returncode:row['check']=check(cell(name,'scalar')/'scalar.c',folder/'out.c',C,S,True)
        rows.append(row);(HERE/'CODEGEN_RESULTS.json').write_text(json.dumps(rows,indent=2)+'\n');print(name,mode,row.get('check',{}).get('passed'),flush=True)
