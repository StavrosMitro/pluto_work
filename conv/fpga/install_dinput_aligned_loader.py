#!/usr/bin/env python3
"""Install suite-local loading alignment helpers; never change source binaries."""
import argparse
import datetime
import hashlib
import json
from pathlib import Path
import re
import subprocess

from deploy_uart_jtag import BASE, XSDB, step

HERE=Path(__file__).resolve().parent
ROOT=HERE.parent
OUT=HERE/'dinput_n32_exhaustive'


def main():
    global OUT
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--suite',choices=('dinput_n32_exhaustive','dweights_n32_exhaustive'),default='dinput_n32_exhaustive')
    OUT=HERE/parser.parse_args().suite
    assert '\nRESET=1\n' in step('echo RESET=$(cat /sys/class/gpio/gpio412/value)')
    memory=step('cat /proc/iomem')
    for first,last in re.findall(r'^([0-9a-f]+)-([0-9a-f]+) : System RAM$',memory,re.M):
        assert not (int(first,16)<0x4f000000 and int(last,16)>=BASE)
    reply=step('echo PREP_BEGIN; cat /mnt/sd/k4_app_prep.sh; echo PREP_END')
    original=re.search(r'^PREP_BEGIN\n(.*?)^PREP_END$',reply,re.M|re.S)[1]
    assert original.count('/mnt/sd/load "$BIN"')==1
    folder=OUT/'loader_alignment';folder.mkdir(exist_ok=True)
    (folder/'k4_app_prep.original.sh').write_text(original)
    prepared=original.replace('/mnt/sd/load "$BIN"','sh /mnt/sd/conv/load_aligned.sh "$BIN"')
    (folder/'k4_app_prep_aligned.sh').write_text(prepared)
    files=[(HERE/'load_aligned.sh','/mnt/sd/conv/load_aligned.sh'),
           (folder/'k4_app_prep_aligned.sh','/mnt/sd/conv/k4_app_prep_aligned.sh')]
    payload=bytearray();entries=[]
    for local,remote in files:
        payload.extend(bytes(-len(payload)%4));offset=len(payload);data=local.read_bytes();payload.extend(data)
        entries.append(dict(remote=remote,address=BASE+offset,size=len(data),md5=hashlib.md5(data).hexdigest()))
    payload.extend(bytes(-len(payload)%4))
    stamp=datetime.datetime.now().strftime('%Y%m%d_%H%M%S');directory=folder/stamp;directory.mkdir()
    bundle=directory/'helpers.bin';bundle.write_bytes(payload)
    script=directory/'helpers.tcl';script.write_text('connect -url tcp:127.0.0.1:3121\nafter 500\n'
        'targets -set -filter {name =~ "PSU"}\n'
        f'mwr -force -bin -file {{{bundle}}} 0x{BASE:X} {len(payload)//4}\n'
        'disconnect\n')
    with (directory/'xsdb.log').open('w') as log:
        subprocess.run([XSDB,'-no-ini',str(script)],stdout=log,stderr=subprocess.STDOUT,check=True,timeout=120)
    for entry in entries:
        remote=entry['remote']
        reply=step(f'/tmp/conv_memread 0x{entry["address"]:X} {entry["size"]} > {remote}; chmod 700 {remote}; md5sum {remote}')
        assert entry['md5']+'  '+remote in reply
        print('ALIGNED_HELPER_INSTALLED',remote,flush=True)
    first=json.loads((OUT/'images.json').read_text())['images'][0]
    remote='/mnt/sd/conv/'+OUT.name+'/'+first['sd_name']
    reply=step('sh /mnt/sd/conv/k4_app_prep_aligned.sh '+remote+
        ' > /tmp/aligned_prep 2>&1; grep -E "LOAD_EXIT|K4_APP_PREP_DONE|FATAL" /tmp/aligned_prep; echo RESET=$(cat /sys/class/gpio/gpio412/value)',45)
    assert 'LOAD_EXIT=0 ' in reply and 'K4_APP_PREP_DONE' in reply and '\nRESET=1\n' in reply
    (directory/'prep.log').write_text(reply)
    reply=step(f'/tmp/conv_memread 0x40000000 {first["binary_size"]} | md5sum',40)
    assert first['binary_md5'] in reply
    (directory/'readback.log').write_text(reply)
    (OUT/'loader_alignment_installed.json').write_text(json.dumps(dict(installed=True,
        at=datetime.datetime.now().astimezone().isoformat(timespec='seconds'),
        original_sd_binaries_unchanged=True,original_global_prep_unchanged=True,
        temporary_padding_only=True,first_full_ddr_md5=first['binary_md5'],
        prep_script='/mnt/sd/conv/k4_app_prep_aligned.sh',helpers=entries),indent=2)+'\n')
    print('ALIGNED_LOADER_VERIFIED: original payload matches DDR in full',flush=True)


if __name__=='__main__':main()
