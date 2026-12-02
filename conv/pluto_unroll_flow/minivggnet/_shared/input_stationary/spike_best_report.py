#!/usr/bin/env python3
"""Compare measured best cases, keeping code identity and dataflow distinct."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/pluto_unroll_flow/minivggnet/_shared/input_stationary'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import csv,json
from pathlib import Path
import spike
from pilot import ROOTS
from spike_report import function_fingerprint,write_csv

OUT=_ws.resource(_workspace_root / 'experiments/input_stationary/spike/best_cases')
LABELS={'nchw':'NCHW','nchwc_output':'NCHWc output-channel SIMD','nchwc_input':'NCHWc input-channel SIMD','os_nchw':'Previous NCHW OS','os_nchwc_rb':'Previous NCHWc OS (register blocking)','os_nchwc_scheduled':'Previous NCHWc OS (scheduled)'}

def main():
    data=json.loads((_ws.resource(OUT/'summary.json')).read_text());assert data['complete']
    rows=data['kernels'];by={(r['variant'],r['layer'],r['vlen'],r['kernel']):r for r in rows}
    inventory={(r['variant'],r['group'],r['kernel']):r for r in json.loads((_ws.resource(spike.OUT/'inventory.json')).read_text())}
    fingerprints={}
    for r in rows:
        key=r['variant'],r['group'],r['kernel']
        if key in fingerprints:continue
        # The shortlist uses the unchanged audited object where available.
        obj=_ws.resource(_ws.resource(_ws.resource(ROOTS[r['variant']]/'obj')/r['group'])/(r['kernel']+'.o')) if r['variant'] in ROOTS else None
        if obj is None or not obj.exists():
            candidates=list(_ws.glob_paths(_ws.resource(spike.OUT/'build'), r['variant']+'_'+r['group']+'_*/'+r['kernel']+'.o'))
            assert candidates,key
            fps={function_fingerprint(p,r['kernel']) for p in candidates};assert len(fps)==1,key
            fingerprints[key]=fps.pop()
        else:fingerprints[key]=function_fingerprint(obj,r['kernel'])
        assert fingerprints[key]
    pairs=[]
    for comparison in csv.DictReader((_ws.resource(spike.OUT/'comparisons.csv')).open()):
        if comparison['scope'] not in ('all_new','input_reuse_proven'):continue
        v,layer,vl=comparison['variant'],comparison['layer'],int(comparison['vlen'])
        a=by[v,layer,vl,comparison['new_kernel']];b=by[comparison['baseline'],layer,vl,comparison['old_kernel']]
        pair=dict(path=v,layer=layer,vlen=vl,scope=comparison['scope'],new_kernel=a['kernel'],old_family=b['variant'],old_kernel=b['kernel'],new_stationarity=a['stationarity'],exact_function_code_match=fingerprints[a['variant'],a['group'],a['kernel']]==fingerprints[b['variant'],b['group'],b['kernel']])
        for metric in ('kernel_instructions','load_instructions','store_instructions','load_bytes','store_bytes'):
            pair['new_'+metric]=a[metric];pair['old_'+metric]=b[metric]
            pair['new_over_old_'+metric]=a[metric]/b[metric]
        pairs.append(pair)
    write_csv(_ws.resource(OUT/'comparisons.csv'),pairs)
    (_ws.resource(OUT/'comparisons.json')).write_text(json.dumps(pairs,indent=2)+'\n')
    lines=['# Best-case IS versus unrolled OS: two-VLEN test','',
           f"Complete: {len(rows)} selected kernel/VLEN profiles, one integer dataset, conv1_2 and conv2_2, VLEN256/4096 only. All passed the independent numerical reference and reproduced their original-Spike instruction counts in the identical profiling ELF.",'',
           'Selection: best generated candidate per path/layer/VLEN, best previous NCHW OS, both best previous NCHWc OS families, and the best proven input-reuse candidate when different from the overall generated winner. No top-six or additional-VLEN sweep was run for memory profiling. NCHWc rankings use double-buffering variants.','',
           '## Do the generated kernels become OS?','',
           '- Best generated NCHW and output-channel SIMD NCHWc retain output across the complete reduction: their accumulator lifetime is output stationary.',
           '- This does not make them the best old unrolled OS kernel: output tile size, register allocation, weight/input reuse, filter expansion and traversal/control code differ. None of the measured best-case comparison pairs has identical function bytes plus symbolic relocations.',
           '- Best input-channel SIMD NCHWc retains input across output-channel iterations and performs vector products plus ordered reductions with strided weight loads. It does not become the old output-channel SIMD/FMA kernel.',
           '- A separate matched-tile control already demonstrated full output retention with actual P unroll4 in all three paths. Thus unrolled IS can become OS in lifetime; input reuse and output retention can coexist. See [matched controls](../matched_controls/RESULTS.md).','',
           '## Best generated versus best previous OS','',
           'L and S below are dynamic executed memory instructions (scalar + vector) inside the kernel function, including compiler spills. A vector load counts as one instruction, regardless of active VL. Instructions are retired instructions, not FPGA cycles. NCHWc uses the best register-blocked OS here; scheduled-OS and best-proven-IS comparisons are in comparisons.csv.','',
           '| Path | Layer | VLEN | Instructions new / OS | Loads new / OS | Stores new / OS | New lifetime |',
           '|---|---|---:|---:|---:|---:|---|']
    for r in pairs:
        if r['scope']!='all_new' or r['old_family']=='os_nchwc_scheduled':continue
        lifetime='OS' if r['new_stationarity']=='output-stationary convergence' else 'input reuse / partial output'
        lines.append(f"| {LABELS[r['path']]} | {r['layer']} | {r['vlen']} | {r['new_kernel_instructions']:,} / {r['old_kernel_instructions']:,} | {r['new_load_instructions']:,} / {r['old_load_instructions']:,} | {r['new_store_instructions']:,} / {r['old_store_instructions']:,} | {lifetime} |")
    lines+=['','## Memory payload and per-kernel details','',
            'Bytes sum scalar access widths and actual active VL times4 for each unmasked e32 vector memory instruction. They are architectural payload bytes, not cache misses, memory transactions or AXI traffic. Counts include bias and stack accesses; they are not tensor-specific counts. Packing, reference comparison and output poisoning are outside the measured functions.','',
            '| Family | Layer | VLEN | LMUL | Load instructions scalar + vector | Store instructions scalar + vector | Load bytes | Store bytes | Kernel |',
            '|---|---|---:|---:|---:|---:|---:|---:|---|']
    for r in rows:
        lines.append(f"| {LABELS[r['variant']]} | {r['layer']} | {r['vlen']} | {r['lmul']} | {r['scalar_load_instructions']:,} + {r['vector_load_instructions']:,} | {r['scalar_store_instructions']:,} + {r['vector_store_instructions']:,} | {r['load_bytes']:,} | {r['store_bytes']:,} | `{r['kernel']}` |")
    lines+=['','Reproduce: `python3 input_stationary/spike_best.py` then `python3 input_stationary/spike_best_report.py`. Numerical/histogram/actual-VL checks and binary hashes are retained in ../memory/shortlist/*.json; original-Spike references in ../runs/*.json. The profiler was independently validated on48 pilot checks. The original accepted kernel sources and FPGA images are unchanged.','']
    (_ws.resource(OUT/'RESULTS.md')).write_text('\n'.join(lines))
    print('REPORTED',len(rows),'profiles;',len(pairs),'comparisons;',sum(p['exact_function_code_match'] for p in pairs),'exact code matches')

if __name__=='__main__':main()
