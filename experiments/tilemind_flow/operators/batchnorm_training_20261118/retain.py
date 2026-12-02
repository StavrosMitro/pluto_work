from run import *
import shutil
formatter=Path.home()/'.vscode/extensions/ms-vscode.cpptools-1.35.6-linux-x64/LLVM/bin/clang-format'
rows=[]
for name,C,S in [('bn1_bn2',32,1024),('bn3_bn4',64,256)]:
    folder=cell(name,'pluto');targets={'pluto_input.c':cell(name,'scalar')/'pluto_input.c','fused.c':folder/'fused.c','reordered_vector.c':folder/'reordered_vector.c'}
    for source_name,target in [('explicit_dependencies/input.c','pluto_input.c'),('fusion_only/out.c','fused.c'),('fusion_vector_order/out.c','reordered_vector.c')]:
        targets[target].parent.mkdir(parents=True,exist_ok=True);shutil.copyfile(HERE/name/source_name,targets[target])
    for file in targets.values():
        subprocess.run([str(formatter),'-style=LLVM','-i',str(file)],check=True,timeout=10)
    checks={}
    for target in ('pluto_input.c','fused.c','reordered_vector.c'):
        checks[target]=check(cell(name,'scalar')/'scalar.c',targets[target],C,S,True)
        assert checks[target]['passed'],(name,target)
    provenance=dict(batch=32,channels=C,spatial=S,layout='NCHW',mode='training',accumulation='FP32',
        epsilon='original double literal 0.00001 retained before sqrtf conversion',
        maxfusion=True,tiling=False,rvv_assembly_generated=False,fpga_executed=False,
        scratch='Three explicit per-channel arrays expose local sum, sq and inv_std to PET; no full-size temporary arrays.',
        source_hashes={p.name:hashlib.sha256(p.read_bytes()).hexdigest() for p in [cell(name,'scalar')/'scalar.c',*targets.values()]},
        raw_fused=str((HERE/name/'fusion_only/out.c').relative_to(ROOT)),
        raw_reordered=str((HERE/name/'fusion_vector_order/out.c').relative_to(ROOT)),
        command=json.loads((HERE/name/'fusion_vector_order/command.json').read_text()),checks=checks)
    (folder/'provenance.json').write_text(json.dumps(provenance,indent=2)+'\n')
    rows.append(dict(shape=name,checks=checks)); print(name,'retained PASS',flush=True)
(HERE/'RETAINED_CHECKS.json').write_text(json.dumps(rows,indent=2)+'\n')
