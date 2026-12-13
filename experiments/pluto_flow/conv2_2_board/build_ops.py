#!/usr/bin/env python3
"""Build the pluto_flow minivggnet operator kernels (batchnorm bn1_bn2/bn3_bn4/bn5, max pooling pool1/pool2) for the
board, plus a Spike sample. Runs on coroni (Python 3.6), next to build.py.

    python3 build_ops.py --src SRC --out OUT [--jobs 15] [--stage fpga|spike|all] [--sample 0.03] [--cells a,b]

SRC is a copy of operators/pluto_flow/minivggnet. 2026-12-07 (user): measured "fairly" with respect to the conv layers,
so everything that build.py does for conv is kept:
- the same compiler flags, runtime, link script, blob object and Spike (functions imported from build.py);
- one binary per kernel (variant), run on every bitstream of its maximal_vlens;
- board binaries use HOST_EXPECTED and DATASETS=1. The dataset-0 reference is made ONCE per cell on Spike
  (DUMP_EXPECTED, the same harness at VLEN 512) and linked as a blob. Only the timed scope differs from conv: these
  harnesses time the kernel call alone (there is no padding or compaction).
- the 3% Spike sample uses the same seed and rule, with HOST_EXPECTED and DATASETS=1 as on the board.
The reference lives in the harness here (check.h, batchnorm_check.h), so unlike conv no scalar.c object is linked.
Pluto ran with --maxfuse in these cells (conv: --nofuse); the user kept --maxfuse on 2026-12-07.
"""
import argparse, gzip, hashlib, json, random, re, shutil, subprocess, time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from build import NM, OBJCOPY, SPIKE, TAG, CC, blob_obj, flags, link, md5, rows, run, sha


def cells_of(src):
    return sorted(str(p.parent.relative_to(src)) for p in src.glob('*/*/*/measurements.csv'))


def defines(src, cell):
    return dict(re.findall(r'^#define (\w+) (\S+)', (src / cell / 'harness/check.c').read_text(), re.M))


def expected_bytes(src, cell):
    """size of the dataset-0 reference that the harness compares against"""
    d = defines(src, cell)
    if 'POOL' in d:
        out = 32 * int(d['CHANNELS']) * int(d['OUT_WIDTH']) ** 2
        return 4 * 4 * out if 'BACKWARD' in d else 2 * 4 * out        # bwd: d_input; fwd: output + indices
    c, s = int(d['C']), int(d['S'])
    tensor = 32 * c * s * 4
    return 2 * tensor + (9 if 'BACKWARD' in d else 8) * c * 4      # struct Reference: output, saved, per-channel


def objects(src, cell, kernel, mode, out, extra=()):
    """harness + kernel objects for one build (the reference is part of the harness)."""
    d = src / cell; fl = flags(mode == 'spike'); objs = []
    ho = out / 'h.o'; run([CC] + fl + list(extra) + ['-c', d / 'harness/check.c', '-o', ho], out / 'h.log'); objs.append(ho)
    ko = out / 'k.o'; run([CC] + fl + ['-c', d / kernel, '-o', ko], out / 'k.log'); objs.append(ko)
    return objs


def make_expected(src, out, cell):
    d = out / 'expected' / cell.replace('/', '__'); d.mkdir(parents=True, exist_ok=True)
    exp = d / 'expected.bin'
    if exp.exists() and (d / 'expected.json').exists():
        return exp
    objs = objects(src, cell, 'simple.c', 'spike', d, ['-DDUMP_EXPECTED', '-DDATASETS=1'])
    elf = d / 'dump.elf'; link(objs, elf, True, d / 'link.log')
    run([SPIKE, '-m512', '--isa=rv64gcv_zfh', '--varch=vlen:512,elen:64', elf], d / 'spike.log', 7200)
    text = (d / 'spike.log').read_text()
    assert 'DUMP DONE' in text, d
    data = bytes.fromhex(''.join(l[2:].strip() for l in text.splitlines() if l.startswith('X ')))
    assert len(data) == expected_bytes(src, cell), (cell, len(data))
    exp.write_bytes(data)
    (d / 'expected.json').write_text(json.dumps(dict(cell=cell, bytes=len(data), sha256=sha(exp),
        made_by='Spike, harness reference (DUMP_EXPECTED), dataset 0'), indent=1))
    return exp


def fpga_image(src, out, cell, row, expected):
    v = row['variant']; d = out / 'images' / cell.replace('/', '__') / v
    meta = d / 'image.json'
    kernel = row['source']
    sources = [src / cell / kernel, src / cell / 'harness/check.c'] + sorted(src.glob('*.h'))
    bundle = hashlib.sha256(''.join(sha(path) for path in sources).encode('ascii')).hexdigest()
    if meta.exists():
        previous = json.loads(meta.read_text())
        if previous.get('source_bundle_sha256') == bundle and previous.get('expected_sha256') == sha(expected):
            return previous
    d.mkdir(parents=True, exist_ok=True)
    objs = objects(src, cell, kernel, 'fpga', d, ['-DHOST_EXPECTED', '-DDATASETS=1', '-DVARIANT="%s"' % v])
    objs.append(blob_obj(expected, d, False))
    elf = d / 'study.elf'; link(objs, elf, False, d / 'link.log')
    sym = {}
    for line in subprocess.check_output([str(NM), '-n', '-S', str(elf)], universal_newlines=True).splitlines():
        x = line.split()
        if len(x) in (3, 4):
            sym[x[-1]] = int(x[0], 16)
    assert sym.get('_stack_top') == 0x5ff00000 and sym['timer'] < 0x4e000000, d
    binary = d / 'study.bin'; run([OBJCOPY, '-O', 'binary', elf, binary], d / 'copy.log')
    with binary.open('rb') as a, gzip.open(str(d / 'study.bin.gz'), 'wb', compresslevel=3) as b:
        shutil.copyfileobj(a, b)
    vl = [int(x) for x in (row.get('maximal_vlens') or '').split()] or [512, 1024, 2048, 4096]
    m = dict(cell=cell, variant=v, lmul=row.get('lmul'), source=kernel, source_sha256=sha(src / cell / kernel), source_bundle_sha256=bundle,
             harness_sha256=sha(src / cell / 'harness/check.c'), expected_sha256=sha(expected),
             bitstreams=[TAG[x] for x in vl if x in TAG], binary=str(binary), binary_sha256=sha(binary),
             binary_md5=md5(binary), binary_bytes=binary.stat().st_size, gzip=str(d / 'study.bin.gz'),
             gzip_sha256=sha(d / 'study.bin.gz'), elf_sha256=sha(elf), board_check=True)
    meta.write_text(json.dumps(m, indent=1)); return m


def spike_check(src, out, cell, row, expected, vlen):
    v = row['variant']; d = out / 'spike_sample' / cell.replace('/', '__') / ('%s_v%d' % (v, vlen))
    d.mkdir(parents=True, exist_ok=True)
    objs = objects(src, cell, row['source'], 'spike', d, ['-DHOST_EXPECTED', '-DDATASETS=1', '-DVARIANT="%s"' % v])
    objs.append(blob_obj(expected, d, True))
    elf = d / 'check.elf'; link(objs, elf, True, d / 'link.log')
    t = time.time()
    run([SPIKE, '-m512', '--isa=rv64gcv_zfh', '--varch=vlen:%d,elen:64' % vlen, elf], d / 'spike.log', 7200)
    text = (d / 'spike.log').read_text()
    res = re.findall(r'^RESULT variant=\S+ data=0 .*?bad=(\d+)', text, re.M)
    return dict(cell=cell, variant=v, vlen=vlen, bad=res[0] if res else None, check='CHECK PASS' in text,
                seconds=round(time.time() - t, 1), log=str(d / 'spike.log'))


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--src', type=Path, required=True); ap.add_argument('--out', type=Path, required=True)
    ap.add_argument('--jobs', type=int, default=15); ap.add_argument('--stage', default='all')
    ap.add_argument('--sample', type=float, default=0.03); ap.add_argument('--cells', default='')
    a = ap.parse_args(); a.out.mkdir(parents=True, exist_ok=True)
    cells = [c for c in cells_of(a.src) if not a.cells or c in a.cells.split(',')]
    pool = ThreadPoolExecutor(max_workers=a.jobs)
    expected = dict(zip(cells, pool.map(lambda c: make_expected(a.src, a.out, c), cells)))
    print('expected:', {c: str(p) for c, p in expected.items()}, flush=True)
    if a.stage in ('fpga', 'all'):
        jobs = [(c, r) for c in cells for r in rows(a.src, c)]
        done = 0; images = []
        futs = [pool.submit(fpga_image, a.src, a.out, c, r, expected[c]) for c, r in jobs]
        for f in futs:
            images.append(f.result()); done += 1
            if done % 100 == 0:
                print('images %d/%d' % (done, len(jobs)), flush=True)
        (a.out / 'images.json').write_text(json.dumps(images, indent=1))
        tasks = [dict(i, bitstream=b) for i in images for b in i['bitstreams']]
        (a.out / 'tasks.json').write_text(json.dumps(tasks, indent=1))
        print('images', len(images), 'board tasks', len(tasks), flush=True)
    if a.stage in ('spike', 'all'):
        rnd = random.Random(20261203); pick = []          # same seed and rule as build.py
        for c in cells:
            rs = rows(a.src, c); k = max(1, round(len(rs) * a.sample))
            for r in rnd.sample(rs, k):
                vl = [int(x) for x in (r.get('maximal_vlens') or '').split()] or [512, 1024, 2048, 4096]
                pick.append((c, r, rnd.choice(vl)))
        res = list(pool.map(lambda t: spike_check(a.src, a.out, t[0], t[1], expected[t[0]], t[2]), pick))
        (a.out / 'spike_sample.json').write_text(json.dumps(res, indent=1))
        ok = sum(1 for r in res if r['check'] and r['bad'] == '0')
        print('spike sample: %d/%d PASS' % (ok, len(res)), flush=True)


if __name__ == '__main__':
    main()
