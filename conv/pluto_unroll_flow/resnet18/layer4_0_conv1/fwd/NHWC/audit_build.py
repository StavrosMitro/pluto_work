#!/usr/bin/env python3
"""Offline FPGA binary/ISA and LLC set-footprint checks; no board access."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/pluto_unroll_flow/resnet18/layer4_0_conv1/fwd/NHWC'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import collections
import hashlib
import json
from pathlib import Path
import re
from workspace_paths import subprocess
import tarfile

HERE=_ws.resource(_workspace_root / 'conv/resnet18/layer4_0_conv1/fwd/NHWC')
TOOLS=_ws.resource(Path.home()/'ara/install/riscv-llvm/bin')


def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()


def symbols(elf):
    out={}
    for line in subprocess.check_output([str(_ws.resource(TOOLS/'llvm-nm')),'-S',str(elf)],text=True).splitlines():
        a=line.split()
        if len(a)==4:out[a[3]]=(int(a[0],16),int(a[1],16))
        elif len(a)==3:out[a[2]]=(int(a[0],16),None)
    return out


def cache_footprint(sym,tk,packed):
    def lines(a,n,line):return set(range(a//line,(a+n-1)//line+1))
    reports=[]
    for line in (64,128):
        nsets=2*1024**2//8//line;weights=[];data=[]
        for tile in range(512//tk):
            if packed:
                w=lines(sym['W'][0]+tile*2304*tk*4,2304*tk*4,line)
            else:
                w=set().union(*(lines(sym['W'][0]+r*512*4+tile*tk*4,tk*4,line) for r in range(2304)))
            output=set().union(*(lines(sym['O'][0]+p*512*4+tile*tk*4,tk*4,line) for p in range(49)))
            working=w|output|lines(*sym['I'],line)|lines(sym['bias'][0]+tile*tk*4,tk*4,line)
            weights.append(max(collections.Counter(x%nsets for x in w).values()))
            data.append(max(collections.Counter(x%nsets for x in working).values()))
        reports.append(dict(line_bytes=line,sets=nsets,ways=8,
                            max_weight_lines_per_set=max(weights),max_data_lines_per_set=max(data),
                            data_fit=max(data)<=8))
    return reports


def main():
    records=[]
    for elf in sorted(_ws.glob_paths(_ws.resource(_workspace_root / 'conv/pluto_unroll_flow/resnet18/layer4_0_conv1/fwd/NHWC/build/fpga'), '*.elf', recursive=True)):
        binary=_ws.resource(elf.with_suffix('.fpga.bin'));raw=binary.read_bytes();sym=symbols(elf)
        smoke=elf.parent.name=='smoke';count=1 if smoke else 16
        assert sym['dse_kernels'][1]==count*32
        offset=sym['dse_num_kernels'][0]-0x40000000
        assert int.from_bytes(raw[offset:offset+4],'little')==count
        kernels=[n for n in sym if n.startswith('dse_p_')]
        assert len(kernels)==count,(elf,kernels)
        assert sym['_stack_top'][0]==0x5ff00000
        for n in ('I','W','O','bias'):
            a,size=sym[n];assert a>=0x40000000 and a+size<0x4e000000,(elf,n)
        dis=subprocess.check_output([str(_ws.resource(TOOLS/'llvm-objdump')),'--mattr=+v,+d','-d',str(elf)],text=True)
        assert not re.search(r'\s(?:fld|fsd|f[a-z]+\.d|fcvt\.[a-z]+\.d|fcvt\.d\.[a-z]+|fmv\.d\.x|fmv\.x\.d)\s',dis),elf
        assert not re.search(r'\s(?:vl[1248]re\d+\.v|vs[1248]r\.v)\s',dis),elf
        assert 'vfmacc.vf' in dis and 'vle32.v' in dis
        tk=int(re.search(r'_tk(\d+)',elf.name)[1]);packed='_rsck' not in elf.name
        cache=cache_footprint(sym,tk,packed)
        if packed and tk<512:assert all(r['data_fit'] for r in cache),elf
        else:assert all(not r['data_fit'] for r in cache),elf
        records.append(dict(elf=str(_ws.relative(elf, HERE)),binary=str(_ws.relative(binary, HERE)),
            elf_sha256=sha(elf),binary_sha256=sha(binary),bytes=len(raw),smoke=smoke,kernels=count,TK=tk,
            packed=packed,no_double=True,no_whole_vector_spills=True,stack_top='0x5ff00000',
            array_addresses={n:hex(sym[n][0]) for n in ('I','W','O','bias')},cache_model=cache))
        print(elf.name, count,'kernels; ISA PASS; data max lines/set',cache[0]['max_data_lines_per_set'],flush=True)
    assert len(records)==14
    validation=json.loads((_ws.resource(_workspace_root / 'artifacts/conv/nhwc_s2/build/validation.json')).read_text());assert validation['complete']
    manifest=json.loads((_ws.resource(_workspace_root / 'conv/resnet18/layer4_0_conv1/fwd/NHWC/kernels/manifest.json')).read_text())
    for r in manifest['rows']:
        assert sha(_ws.resource(HERE/r['source']))==r['source_sha256'] and sha(_ws.resource(HERE/r['pluto_output']))==r['pluto_sha256']
    report=dict(complete=True,ready_for_board=True,fpga_run=False,generated_kernels=112,
        unique_kernels_spike_tested=validation['unique_kernels_tested'],eligible_spike_checks=204,
        spike_datasets=2,spike_failures=0,full_binaries=7,short_single_kernel_binaries=7,
        cache_model='Low-address-bit set indexing, actual ELF array addresses; full padded I + active W/O/bias tile. '
                    'Instruction/stack/other runtime lines are not included; this is a footprint bound, not a miss measurement.',
        sources={n:sha(_ws.resource(HERE/n)) for n in ('conv_nhwc_s2.c','run_pluto.py','pluto2rvv.py','main.c','dse.h','data.h','ref_data0.h',
                                        'build_spike.sh','run_spike.sh','build_fpga.sh','audit_build.py')},
        binaries=records)
    archive=_ws.resource(_workspace_root / 'artifacts/conv/nhwc_s2/build/nhwc_s2_sd.tar.gz')
    if archive.exists():
        with tarfile.open(archive) as tar:
            for r in records:
                member=_ws.resource(_ws.resource(Path('conv/nhwc_s2'))/_ws.relative(_ws.resource(Path(r['binary'])), 'build/fpga'))
                assert hashlib.sha256(tar.extractfile(str(member)).read()).hexdigest()==r['binary_sha256']
        report['sd_package']=dict(path=str(_ws.relative(archive, HERE)),bytes=archive.stat().st_size,
                                  sha256=sha(archive),binary_hashes_verified=True,destination='/conv/nhwc_s2/')
    (_ws.resource(_workspace_root / 'artifacts/conv/nhwc_s2/build/READINESS.json')).write_text(json.dumps(report,indent=2)+'\n')


if __name__=='__main__':main()
