#!/usr/bin/env python3
"""Publish the matched-schedule and weight-reuse diagnostic evidence."""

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

import csv, json; from workspace_paths import os
from pathlib import Path
os.environ.setdefault('MPLCONFIGDIR','/tmp/conv-spike-matplotlib')
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
import numpy as np
ROOT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared')
OUT=_ws.resource(_workspace_root / 'experiments/input_stationary/spike/matched_controls')
source=json.loads((_ws.resource(OUT/'manifest.json')).read_text())['kernels']
numeric=json.loads((_ws.resource(OUT/'summary.json')).read_text())
data=json.loads((_ws.resource(OUT/'codegen_comparison.json')).read_text())['comparisons']
rows=[]
for r in data:
    a,b=r['before'],r['after']
    rows.append(dict(variant=r['variant'],vlen=r['vlen'],change=r['change'],before_instructions=a['kernel_instructions'],after_instructions=b['kernel_instructions'],before_load_instructions=a['load_instructions'],after_load_instructions=b['load_instructions'],before_load_bytes=a['load_bytes'],after_load_bytes=b['load_bytes'],before_store_instructions=a['store_instructions'],after_store_instructions=b['store_instructions'],before_store_bytes=a['store_bytes'],after_store_bytes=b['store_bytes'],instruction_reduction_percent=100*(1-r['kernel_instruction_ratio']),load_byte_reduction_percent=100*(1-r['load_byte_ratio'])))
with (_ws.resource(OUT/'codegen_comparison.csv')).open('w',newline='') as f:
    w=csv.DictWriter(f,list(rows[0]));w.writeheader();w.writerows(rows)
lines=['# Matched scheduling and code-generation controls','',
       'These controls are additional diagnostics. They do not replace the accepted8,138-source corpus or its measured baseline. They cover conv1_2, LMUL1 and B16 for NCHWc, one integer dataset, VLEN256/4096. The full primary sweep includes both layers.','',
       '## Does an input-stationary source become unrolled output stationary?','',
       'Yes, with appropriate scheduling/tiling. Keeping the same output tile while expanding reduction tiles to cover the complete reduction produces full output retention with actual unroll P=4 in all three tested vector paths. NCHW and output-channel SIMD NCHWc then have an unrolled OS accumulator lifetime. Input-channel SIMD NCHWc also retains its scalar outputs, but its product/reduction arithmetic remains different from the previous output-channel SIMD/FMA kernels.','',
       '| Source path | Profile | Pluto ufactor | Actual P unroll | Generated retention |',
       '|---|---|---:|---:|---|']
for r in source:lines.append(f"| {r['variant']} | {r['profile']} | {r['ufactor']} | {r.get('actual_unroll_p',1)} | {r['stationarity']} |")
lines+=['',f"All {numeric['checks']} original matched-control kernel/VLEN checks passed the independent exact integer reference. The spatial controls converge; full reduction tiles alone did not make the channel-u2 controls converge in this lowering. The original corpus's168 complete-OS cases remain allufactor1; the new controls demonstrate the effect of changing reduction tiles.",'',
        'This is a dataflow/lifetime equivalence statement, not a claim of identical machine code. Previous unrolled OS kernels also reuse inputs across their unrolled output-channel block, so local input reuse and output retention can coexist.','',
        '## Equal dataflow can still expose code-generation differences','',
        'The generic lowering reissues weight operands for each MAC in an unrolled spatial block. The isolated postpasses below keep the arithmetic and reduction order while explicitly reusing W:','',
        '- NCHW: capture a repeated scalar W value once per straight-line MAC block.',
        '- NCHWc output SIMD: share equal vector weights across the already reserved weight registers.',
        '- NCHWc input SIMD: for the homogeneous-weight spatial block, retain W in v0 and use the already reserved v1 for products. This requires no additional vector group.',
        '',
        '| Path | VLEN | Body instructions before → after | Load bytes before → after | Store bytes before → after |',
        '|---|---:|---:|---:|---:|']
for r in rows:
    if r['change']=='readonly_inputs':continue
    lines.append(f"| {r['variant']} | {r['vlen']} | {r['before_instructions']:,} → {r['after_instructions']:,} | {r['before_load_bytes']:,} → {r['after_load_bytes']:,} | {r['before_store_bytes']:,} → {r['after_store_bytes']:,} |")
lines+=['','All transformed controls passed the same exact reference and were profiled with the validated Spike histogram and actual-VL counters. Counts include compiler-generated scalar/stack memory instructions. Vector byte counts are architectural active-element payload, not cache-line or AXI traffic. No FPGA speedup follows from these numbers.','',
        'A separate read-only input-memory-operand control produced no instruction or byte change in this compiler setup; it is retained as negative evidence rather than presented as a fix.','',
        'Lowering metrics in the postpass metadata are inherited baseline budgets/statements. The postpass source and actual dynamic profiles are authoritative for its loads/prefetch behavior. These controls are not promoted to FPGA images or the primary top-six shortlist. A production weight-reuse change needs validation across the changed source pool.','']
(_ws.resource(OUT/'RESULTS.md')).write_text('\n'.join(lines))
cases=[('nchw','shared_scalar_weights','NCHW\nscalar W reuse'),('nchwc_output','shared_weights','NCHWc output SIMD\nvector W reuse'),('nchwc_input','shared_dot_weights','NCHWc input SIMD\nretained W + product register')]
fig,axes=plt.subplots(1,2,figsize=(13,5.4))
for ax,metric,title in [(axes[0],'kernel_instruction_ratio','Kernel body instructions'),(axes[1],'load_byte_ratio','Architectural load payload')]:
    for j,(vl,color) in enumerate([(256,'#2878B5'),(4096,'#E07B39')]):
        values=[next(r for r in data if r['variant']==v and r['change']==change and r['vlen']==vl)[metric] for v,change,_ in cases]
        bars=ax.bar(np.arange(3)+(j-.5)*.34,values,.32,color=color,label=f'VLEN {vl}')
        ax.bar_label(bars,fmt='%.3f',fontsize=9,padding=3)
    ax.axhline(1,color='#333333',ls='--',lw=1);ax.set_ylim(0,1.13)
    ax.set_xticks(range(3),[c[2] for c in cases],fontsize=9);ax.set_title(title)
    ax.set_ylabel('After / before (lower is fewer)');ax.grid(axis='y',alpha=.2);ax.set_axisbelow(True)
axes[0].legend(loc='lower left')
fig.suptitle('Isolated weight-reuse controls: conv1_2, LMUL 1, spatial unroll P = 4',fontsize=13)
fig.text(.5,.015,'Exact integer-reference checks pass. Full output retention; original corpus unchanged. Payload includes compiler memory accesses.\nThese instruction and byte ratios are not FPGA cycle estimates.',ha='center',fontsize=9)
fig.tight_layout(rect=(0,.08,1,.93))
plot=_ws.resource(_workspace_root / 'experiments/input_stationary/spike/plots');plot.mkdir(exist_ok=True)
for ext in ('png','pdf','svg'):fig.savefig(_ws.resource(plot/f'weight_reuse_controls.{ext}'),dpi=180)
plt.close(fig)
print('WROTE matched controls report and figure')
