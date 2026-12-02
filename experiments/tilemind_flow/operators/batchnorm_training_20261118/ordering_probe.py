from run import *
rows=[]
for name,C,S in [('bn1_bn2',32,1024),('bn3_bn4',64,256)]:
    for mode,extra in [('without_intratile',['--nointratileopt']),('full_extent_intratile',['--tile','--intratileopt']),('lastwriter_intratile',['--lastwriter','--intratileopt'])]:
        folder=HERE/name/mode;folder.mkdir(exist_ok=True)
        (folder/'input.c').write_text((HERE/name/'explicit_dependencies/input.c').read_text())
        (folder/'tile.sizes').write_text((str(max(32,C,S))+'\n')*10)
        cmd=[str(PLUTO),'input.c','--pet','--maxfuse',*extra,'--prevector','--nounrolljam','--noparallel','--debug','-o','out.c']
        (folder/'command.json').write_text(json.dumps(cmd,indent=2)+'\n')
        with (folder/'pluto.log').open('w') as log:r=subprocess.run(cmd,cwd=folder,stdout=log,stderr=subprocess.STDOUT,timeout=60)
        row=dict(shape=name,mode=mode,returncode=r.returncode)
        if not r.returncode:row['check']=check(cell(name,'scalar')/'scalar.c',folder/'out.c',C,S,True)
        rows.append(row);(HERE/'ORDERING_RESULTS.json').write_text(json.dumps(rows,indent=2)+'\n');print(name,mode,row.get('check',{}).get('passed'),flush=True)
