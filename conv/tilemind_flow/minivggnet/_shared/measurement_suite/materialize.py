#!/usr/bin/env python3
"""Decompress one prepared image and verify it. Never deploys or executes it."""
import argparse
import gzip
import hashlib
import json
from pathlib import Path


def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--prepared',type=Path,required=True)
    ap.add_argument('--group',required=True);ap.add_argument('--output',type=Path)
    args=ap.parse_args();root=args.prepared.resolve()
    images=json.loads((root/'images.json').read_text())
    image=next((r for r in images if r['group']==args.group),None)
    if image is None and Path(args.group).name==args.group:
        selection=root/'selections'/(args.group+'.json')
        if selection.exists():image=json.loads(selection.read_text())
    if image is None:ap.error('Unknown group: '+args.group)
    metadata=json.loads((root/image['manifest']).read_text())
    compressed=root/image['binary']
    if hashlib.sha256(compressed.read_bytes()).hexdigest()!=metadata['compressed_sha256']:
        raise ValueError('Compressed-image hash mismatch')
    target=args.output or Path('/tmp/minivgg_prepared')/root.name/args.group/'study.bin'
    target=target.resolve();target.parent.mkdir(parents=True,exist_ok=True)
    if target.exists():
        if hashlib.sha256(target.read_bytes()).hexdigest()!=metadata['binary_sha256']:
            raise FileExistsError('Different output exists: '+str(target))
    else:
        temp=target.with_suffix('.bin.tmp');digest=hashlib.sha256();count=0
        with gzip.open(compressed,'rb') as source,temp.open('wb') as dest:
            while True:
                chunk=source.read(1024*1024)
                if not chunk:break
                dest.write(chunk);digest.update(chunk);count+=len(chunk)
                if count>metadata['binary_bytes']:raise ValueError('Image exceeds declared length')
        if count!=metadata['binary_bytes'] or digest.hexdigest()!=metadata['binary_sha256']:
            temp.unlink();raise ValueError('Decompressed-image hash/length mismatch')
        temp.replace(target)
    print(json.dumps(dict(binary=str(target),sha256=metadata['binary_sha256'],
         bitstream=metadata['group']['bitstream'],case=metadata['group']['case'],
         kernel_ids=[r['id'] for r in metadata['group']['rows']],executed=False),indent=2))


if __name__=='__main__':main()
