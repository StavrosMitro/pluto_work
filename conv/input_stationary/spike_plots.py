#!/usr/bin/env python3
"""English figures of instruction cost; no Ara-cycle interpretation."""
import csv,json,os
from pathlib import Path
os.environ.setdefault('MPLCONFIGDIR','/tmp/conv-spike-matplotlib')
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
import numpy as np
HERE=Path(__file__).resolve().parent/'spike'
status=json.loads((HERE/'status.json').read_text())
assert status['complete'],'Finish the sweep before publishing the figures'
rows=list(csv.DictReader((HERE/'comparisons.csv').open()))
out=HERE/'plots';out.mkdir(exist_ok=True)
paths=['nchw','nchwc_output','nchwc_input']
labels=['NCHW\nq SIMD','NCHWc\noutput-channel SIMD','NCHWc\ninput-channel SIMD']
scopes=[('all_new','Best new','#2878B5'),('input_reuse_proven','Proven input reuse','#E07B39'),('os_converged','OS-converged','#42A56A')]
for old,label in [('os_nchwc_rb','register blocking'),('os_nchwc_scheduled','Pluto scheduled')]:
    fig,axes=plt.subplots(2,2,figsize=(13,8),sharey=True)
    for ax,(layer,vlen) in zip(axes.flat,[(l,v) for l in ['conv1_2','conv2_2'] for v in [256,4096]]):
        for i,(scope,text,color) in enumerate(scopes):
            values=[]
            for variant in paths:
                baseline='os_nchw' if variant=='nchw' else old
                match=[r for r in rows if r['variant']==variant and r['layer']==layer and int(r['vlen'])==vlen and r['scope']==scope and r['baseline']==baseline]
                assert len(match)==1,(variant,layer,vlen,scope,baseline)
                values.append(1/float(match[0]['old_over_new_instruction_ratio']))
            bars=ax.bar(np.arange(3)+(i-1)*.24,values,width=.23,label=text,color=color)
            ax.bar_label(bars,fmt='%.2f',fontsize=8,padding=2)
        ax.axhline(1,color='#333333',lw=1,ls='--')
        ax.set_xticks(range(3),labels,fontsize=9);ax.set_title(f'{layer} | VLEN {vlen}')
        ax.set_yscale('log');ax.grid(axis='y',which='major',alpha=.2);ax.set_axisbelow(True)
        ax.set_ylabel('Retired instructions / previous OS')
    handles,legend=axes[0,0].get_legend_handles_labels()
    fig.legend(handles,legend,ncol=3,loc='upper center',bbox_to_anchor=(.5,.95))
    fig.suptitle('Spike instruction cost relative to previous output-stationary kernels',fontsize=14,y=.99)
    fig.text(.5,.015,f'NCHWc baseline: {label}, double buffering. Lower is fewer instructions; dashed line = previous OS.\nOne dataset; no-VL-gain LMULs excluded. Spike does not model Ara lanes, pipelines or memory latency.',ha='center',fontsize=9)
    fig.tight_layout(rect=(0,.065,1,.9))
    for ext in ('png','pdf','svg'):fig.savefig(out/f'instruction_cost_vs_{old}.{ext}',dpi=180)
    plt.close(fig)
print('WROTE',out)
