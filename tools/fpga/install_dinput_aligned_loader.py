#!/usr/bin/env python3
"""Install suite-local loading alignment helpers; never change source binaries."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'tools/fpga'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import argparse
import datetime
import hashlib
import json
from pathlib import Path
import re
from workspace_paths import subprocess

from deploy_uart_jtag import BASE, XSDB, step

HERE=_ws.resource(_workspace_root / 'tools/fpga')
ROOT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared')
OUT=_ws.resource(_workspace_root / 'experiments/fpga/dinput_n32_exhaustive')


def main():
    global OUT
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--suite',choices=('dinput_n32_exhaustive','dweights_n32_exhaustive'),default='dinput_n32_exhaustive')
    OUT=_ws.resource(HERE/parser.parse_args().suite)
    assert '\nRESET=1\n' in step('echo RESET=$(cat /sys/class/gpio/gpio412/value)')
    memory=step('cat /proc/iomem')
    for first,last in re.findall(r'^([0-9a-f]+)-([0-9a-f]+) : System RAM$',memory,re.M):
        assert not (int(first,16)<0x4f000000 and int(last,16)>=BASE)
    reply=step('echo PREP_BEGIN; cat /mnt/sd/k4_app_prep.sh; echo PREP_END')
    original=re.search(r'^PREP_BEGIN\n(.*?)^PREP_END$',reply,re.M|re.S)[1]
    assert original.count('/mnt/sd/load "$BIN"')==1
    folder=_ws.resource(OUT/'loader_alignment');folder.mkdir(exist_ok=True)
    (_ws.resource(folder/'k4_app_prep.original.sh')).write_text(original)
    prepared=original.replace('/mnt/sd/load "$BIN"','sh /mnt/sd/conv/load_aligned.sh "$BIN"')
    (_ws.resource(folder/'k4_app_prep_aligned.sh')).write_text(prepared)
    files=[(_ws.resource(_workspace_root / 'tools/fpga/load_aligned.sh'),'/mnt/sd/conv/load_aligned.sh'),
           (_ws.resource(folder/'k4_app_prep_aligned.sh'),'/mnt/sd/conv/k4_app_prep_aligned.sh')]
    payload=bytearray();entries=[]
    for local,remote in files:
        payload.extend(bytes(-len(payload)%4));offset=len(payload);data=local.read_bytes();payload.extend(data)
        entries.append(dict(remote=remote,address=BASE+offset,size=len(data),md5=hashlib.md5(data).hexdigest()))
    payload.extend(bytes(-len(payload)%4))
    stamp=datetime.datetime.now().strftime('%Y%m%d_%H%M%S');directory=_ws.resource(folder/stamp);directory.mkdir()
    bundle=_ws.resource(directory/'helpers.bin');bundle.write_bytes(payload)
    script=_ws.resource(directory/'helpers.tcl');script.write_text('connect -url tcp:127.0.0.1:3121\nafter 500\n'
        'targets -set -filter {name =~ "PSU"}\n'
        f'mwr -force -bin -file {{{bundle}}} 0x{BASE:X} {len(payload)//4}\n'
        'disconnect\n')
    with (_ws.resource(directory/'xsdb.log')).open('w') as log:
        subprocess.run([XSDB,'-no-ini',str(script)],stdout=log,stderr=subprocess.STDOUT,check=True,timeout=120)
    for entry in entries:
        remote=entry['remote']
        reply=step(f'/tmp/conv_memread 0x{entry["address"]:X} {entry["size"]} > {remote}; chmod 700 {remote}; md5sum {remote}')
        assert entry['md5']+'  '+remote in reply
        print('ALIGNED_HELPER_INSTALLED',remote,flush=True)
    first=json.loads((_ws.resource(OUT/'images.json')).read_text())['images'][0]
    remote='/mnt/sd/conv/'+OUT.name+'/'+first['sd_name']
    reply=step('sh /mnt/sd/conv/k4_app_prep_aligned.sh '+remote+
        ' > /tmp/aligned_prep 2>&1; grep -E "LOAD_EXIT|K4_APP_PREP_DONE|FATAL" /tmp/aligned_prep; echo RESET=$(cat /sys/class/gpio/gpio412/value)',45)
    assert 'LOAD_EXIT=0 ' in reply and 'K4_APP_PREP_DONE' in reply and '\nRESET=1\n' in reply
    (_ws.resource(directory/'prep.log')).write_text(reply)
    reply=step(f'/tmp/conv_memread 0x40000000 {first["binary_size"]} | md5sum',40)
    assert first['binary_md5'] in reply
    (_ws.resource(directory/'readback.log')).write_text(reply)
    (_ws.resource(OUT/'loader_alignment_installed.json')).write_text(json.dumps(dict(installed=True,
        at=datetime.datetime.now().astimezone().isoformat(timespec='seconds'),
        original_sd_binaries_unchanged=True,original_global_prep_unchanged=True,
        temporary_padding_only=True,first_full_ddr_md5=first['binary_md5'],
        prep_script='/mnt/sd/conv/k4_app_prep_aligned.sh',helpers=entries),indent=2)+'\n')
    print('ALIGNED_LOADER_VERIFIED: original payload matches DDR in full',flush=True)


if __name__=='__main__':main()
