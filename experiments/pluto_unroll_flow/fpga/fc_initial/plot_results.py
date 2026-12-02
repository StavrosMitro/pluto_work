#!/usr/bin/env python3
"""Reproducible FC plots from measured FPGA cycles; no board access."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'experiments/pluto_unroll_flow/fpga/fc_initial'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import csv, hashlib, json, re; from workspace_paths import os
from pathlib import Path
import numpy as np
os.environ.setdefault('MPLCONFIGDIR','/tmp/fc_matplotlib')
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.backends.backend_pdf import PdfPages

HERE=_ws.resource(_workspace_root / 'experiments/fpga/fc_initial')
OUT=_ws.resource(_workspace_root / 'experiments/fpga/fc_initial/plots')
TAGS=['L2_V1024','L4_V2048']
LABELS={'L2_V1024':'2 lanes / VLEN 1024','L4_V2048':'4 lanes / VLEN 2048'}
GROUPS=['fwd_auto_pet','dw_auto_pet','dw_auto_rar']
NAMES={'fwd_auto_pet':'Forward PET','dw_auto_pet':'dW PET','dw_auto_rar':'dW RAR'}
COLORS={1:'#0072B2',2:'#009E73',4:'#D55E00',8:'#CC79A7'}
plt.rcParams.update({'font.size':11,'axes.titlesize':13,'axes.labelsize':11,
    'figure.titlesize':19,'axes.spines.top':False,'axes.spines.right':False,
    'axes.grid':True,'grid.alpha':.20,'savefig.dpi':180,'pdf.fonttype':42})

def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def csvout(name,rows):
    with (_ws.resource(OUT/name)).open('w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0]));w.writeheader();w.writerows(rows)
def best(rows):return min(rows,key=lambda r:(r['cycles'],r['U'],r['LMUL']))
def select(group,tag,lmul=None):
    return [r for r in ROWS if r['run']==group and r['bitstream']==tag and (lmul is None or r['LMUL']==lmul)]
def page(title,subtitle):
    fig=plt.figure(figsize=(13.33,7.5),layout=None)
    fig.suptitle(title,x=.055,y=.96,ha='left',fontweight='bold')
    fig.text(.055,.895,subtitle,fontsize=11,color='#444444')
    fig.text(.055,.025,'MiniVGGNet FC1 | FP32 | batch 32 | 4096 inputs → 512 outputs | measured FPGA cycles',fontsize=9,color='#555555')
    return fig
def emit(fig,name):
    fig.text(.955,.025,str(len(PAGES)+1),ha='right',fontsize=9,color='#555555')
    PDF.savefig(fig);fig.savefig(_ws.resource(OUT/(name+'.png')));fig.savefig(_ws.resource(OUT/(name+'.svg')))
    PAGES.append(name);plt.close(fig)
def labelbars(ax,bars,labels):
    for bar,label in zip(bars,labels):
        ax.annotate(label,(bar.get_x()+bar.get_width()/2,bar.get_height()),
            xytext=(0,5),textcoords='offset points',ha='center',va='bottom',fontsize=10)
def table(ax,columns,data,widths=None):
    ax.axis('off')
    tab=ax.table(cellText=data,colLabels=columns,loc='center',cellLoc='center',colWidths=widths)
    tab.auto_set_font_size(False);tab.set_fontsize(11);tab.scale(1,2.0)
    for (r,c),cell in tab.get_celld().items():
        cell.set_edgecolor('#dddddd')
        if r==0:cell.set_facecolor('#e9eff5');cell.set_text_props(weight='bold')
        elif r%2:cell.set_facecolor('#f7f9fb')
    return tab

def load():
    rows=list(csv.DictReader((_ws.resource(_workspace_root / 'results/conv/fpga/fc_initial/measurements.csv')).open()))
    planned=list(csv.DictReader((_ws.resource(_workspace_root / 'results/conv/fpga/fc_initial/run_list.csv')).open()))
    key=lambda r:(r['bitstream'],r['run'],r['variant'])
    assert len(rows)==len(planned)==238 and len({key(r) for r in rows})==238
    assert {key(r) for r in rows}=={key(r) for r in planned}
    inputs={_ws.resource(_workspace_root / 'results/conv/fpga/fc_initial/measurements.csv'),_ws.resource(_workspace_root / 'results/conv/fpga/fc_initial/run_list.csv'),_ws.resource(_workspace_root / 'experiments/fpga/fc_initial/status.json'),_ws.resource(_workspace_root / 'experiments/fpga/fc_initial/images.json')}
    for tag in TAGS:
        for group in GROUPS:
            subset=[r for r in rows if r['bitstream']==tag and r['run']==group]
            if not subset:continue
            path=_ws.resource(HERE/f'{tag}_{group}_0/result.txt');text=path.read_text();inputs.add(path)
            assert f'VLEN={tag.split("_V")[1]} ' in text
            assert re.search(r'^sentinel 0x0+$',text,re.M)
            raw={(name,status):int(cycles) for name,status,cycles in re.findall(r'^(u\d+_m\d+_db) (PASS|FAIL) (\d+)$',text,re.M)}
            assert len(raw)==len(subset)
            assert all(raw[r['variant'],r['result']]==int(r['cycles']) for r in subset)
    for row in rows:
        assert row['result']=='PASS'
        row['cycles']=int(row['cycles']);row['U'],row['LMUL']=map(int,re.fullmatch(r'u(\d+)_m(\d+)_db',row['variant']).groups())
        row['registers']=(row['U']+2)*row['LMUL'];assert row['registers']<=32
    return rows,inputs

def winner_page(group):
    fig=page(NAMES[group]+': winning register block and scaling',
        'Independent best kernel on each architecture; both lanes and VLEN double at fixed 64 vector bytes per lane.')
    ax=fig.add_axes([.09,.35,.39,.46]);wins=[best(select(group,t)) for t in TAGS]
    bars=ax.bar([0,1],[w['cycles']/1e6 for w in wins],color=['#0072B2','#009E73'],width=.55)
    labelbars(ax,bars,[f'{w["cycles"]/1e6:.3f} M\nU={w["U"]}, m{w["LMUL"]}' for w in wins])
    ax.set_xticks([0,1],[LABELS[t] for t in TAGS]);ax.set_ylabel('Cycles (millions) — lower is better');ax.set_ylim(0,max(w['cycles']/1e6 for w in wins)*1.3)
    speed=wins[0]['cycles']/wins[1]['cycles']
    fig.text(.56,.72,f'{speed:.3f}× speedup',fontsize=25,weight='bold',color='#0072B2')
    fig.text(.56,.64,f'{_ws.resource(speed/2)*100:.1f}% of ideal 2× scaling',fontsize=15)
    fig.text(.56,.55,'Winner on both architectures:\n'+f'U={wins[0]["U"]}, LMUL={wins[0]["LMUL"]}' if all(w['variant']==wins[0]['variant'] for w in wins) else 'Winners differ between architectures.',fontsize=14)
    fig.text(.09,.17,'Scaling compares complete kernel cycle counts for the same workload.\nIt combines lane count, vector length and memory-system effects; it is not a lanes-only experiment.',fontsize=11)
    emit(fig,group+'_winners_scaling')

def unroll_page(group,tags=TAGS):
    fig=page(NAMES[group]+': which unroll wins?',
        'Double buffering only; each star marks the best U for that LMUL. All generated U values were measured.')
    for i,tag in enumerate(tags):
        ax=fig.add_axes([.085+i*.49,.30,.40 if len(tags)==2 else .55,.51])
        for m in (1,2,4,8):
            s=sorted(select(group,tag,m),key=lambda r:r['U'])
            if not s:continue
            b=best(s)
            ax.plot([r['U'] for r in s],[r['cycles']/1e6 for r in s],'-o',ms=3.8,lw=1.6,color=COLORS[m],label=f'm{m}: best U={b["U"]}')
            ax.scatter(b['U'],b['cycles']/1e6,marker='*',s=150,color=COLORS[m],edgecolor='black',linewidth=.5,zorder=5)
        ax.set_title(LABELS[tag]);ax.set_xlabel('Register-block unroll U');ax.set_ylabel('Cycles (millions) — lower is better')
        ax.set_xticks([1,4,8,12,16,20,24,28,30]);ax.legend(fontsize=9,loc='best')
    fig.text(.085,.14,'Register budget: (U + 2) × LMUL ≤ 32. Larger U reuses a shared operand across more registers,\nbut the best cycle count can occur before the maximum register budget is reached.',fontsize=11)
    if len(tags)==1:
        fig.text(.70,.65,'L4 / VLEN 2048: N/A',fontsize=15,weight='bold')
        fig.text(.70,.48,'The dW RAR SIMD tile has\n32 FP32 elements.\nVLMAX(m1) = 64 on L4/V2048.\nExcluded by the 100% VL rule.',fontsize=11,linespacing=1.5)
    emit(fig,group+'_unroll')

def lmul_page(group):
    fig=page(NAMES[group]+': best unroll for each LMUL',
        'Each bar is the minimum measured cycle count over U for one LMUL; labels show the selected U.')
    for i,tag in enumerate(TAGS):
        ax=fig.add_axes([.085+i*.49,.32,.40,.48])
        winners=[best(select(group,tag,m)) for m in (1,2,4,8)]
        bars=ax.bar(range(4),[w['cycles']/1e6 for w in winners],color=[COLORS[m] for m in (1,2,4,8)])
        labelbars(ax,bars,[f'U={w["U"]}\n{w["cycles"]/1e6:.3f} M' for w in winners])
        ax.set_xticks(range(4),['m1','m2','m4','m8']);ax.set_title(LABELS[tag]);ax.set_ylabel('Cycles (millions)');ax.set_ylim(0,max(w['cycles']/1e6 for w in winners)*1.3)
    fig.text(.085,.16,'LMUL changes both VLMAX and the number of independent accumulator groups that fit.\nThe winning combination balances vector length and register blocking.',fontsize=11)
    emit(fig,group+'_best_per_lmul')

def dw_comparison():
    fig=page('dWeights: PET versus RAR',
        'Compare the best measured kernel of each version. PET and RAR perform the same dWeights operation.')
    ax=fig.add_axes([.09,.34,.43,.46]);tag=TAGS[0]
    wins=[best(select(g,tag)) for g in ('dw_auto_pet','dw_auto_rar')]
    bars=ax.bar([0,1],[w['cycles']/1e6 for w in wins],color=['#009E73','#D55E00'],width=.55)
    labelbars(ax,bars,[f'{w["cycles"]/1e6:.3f} M\nU={w["U"]}, m{w["LMUL"]}' for w in wins])
    ax.set_xticks([0,1],['dW PET','dW RAR']);ax.set_title(LABELS[tag]);ax.set_ylabel('Cycles (millions)');ax.set_ylim(0,max(w['cycles']/1e6 for w in wins)*1.3)
    ratio=wins[1]['cycles']/wins[0]['cycles']
    fig.text(.58,.70,f'PET is {ratio:.3f}× faster',fontsize=20,weight='bold',color='#009E73')
    fig.text(.58,.49,'PET: SIMD extent 512 elements.\nRAR: SIMD tile 32 elements.\nDifferent schedules and memory reuse.\nThe measured ratio includes all these effects.',fontsize=12,linespacing=1.5)
    fig.text(.09,.16,'L4/V2048 has PET measurements only: RAR cannot satisfy the 100% VL utilization rule.\nNo missing RAR cycle count or cross-architecture RAR speedup is inferred.',fontsize=11)
    emit(fig,'dweights_version_comparison')

def scaling_page():
    fig=page('Matched-kernel scaling: forward and dWeights PET',
        'For each identical (U, LMUL): speedup = cycles on L2/V1024 ÷ cycles on L4/V2048. Higher is better.')
    for i,group in enumerate(('fwd_auto_pet','dw_auto_pet')):
        ax=fig.add_axes([.085+i*.49,.30,.40,.51])
        for m in (1,2,4,8):
            a=sorted(select(group,TAGS[0],m),key=lambda r:r['U']);b={r['U']:r for r in select(group,TAGS[1],m)}
            ax.plot([r['U'] for r in a],[r['cycles']/b[r['U']]['cycles'] for r in a],'-o',color=COLORS[m],ms=3.8,label=f'm{m}')
        ax.axhline(2,color='#333333',ls='--',lw=1,label='Ideal 2×')
        ax.set_title(NAMES[group]);ax.set_xlabel('Register-block unroll U');ax.set_ylabel('Speedup (×)');ax.legend(fontsize=9)
        ax.set_xticks([1,4,8,12,16,20,24,28,30])
    fig.text(.085,.14,'Both architectures have 64 vector bytes per lane. VLEN doubles together with lane count.\nEach point is a single measured execution; small deviations from 2× do not establish statistical significance.',fontsize=11)
    emit(fig,'matched_kernel_scaling')

def main():
    global ROWS,PDF,PAGES
    OUT.mkdir(exist_ok=True);ROWS,inputs=load();PAGES=[]
    winners=[dict(run=g,bitstream=t,**{k:best(select(g,t))[k] for k in ('variant','U','LMUL','registers','cycles')}) for g in GROUPS for t in TAGS if select(g,t)]
    per_lmul=[dict(run=g,bitstream=t,**{k:best(select(g,t,m))[k] for k in ('variant','U','LMUL','registers','cycles')}) for g in GROUPS for t in TAGS for m in (1,2,4,8) if select(g,t,m)]
    scaling=[]
    for g in ('fwd_auto_pet','dw_auto_pet'):
        b={r['variant']:r for r in select(g,TAGS[1])}
        for r in select(g,TAGS[0]):
            scaling.append(dict(run=g,variant=r['variant'],U=r['U'],LMUL=r['LMUL'],L2_V1024_cycles=r['cycles'],L4_V2048_cycles=b[r['variant']]['cycles'],speedup=r['cycles']/b[r['variant']]['cycles']))
    csvout('winners.csv',winners);csvout('best_per_lmul.csv',per_lmul);csvout('matched_scaling.csv',scaling)
    with PdfPages(_ws.resource(OUT/'FC_FPGA_results.pdf'),metadata={'Title':'FC1 FPGA: unroll, LMUL, version comparison and scaling','Author':'FPGA convolution/FC study'}) as PDF:
        fig=page('FC1 FPGA results: measured winners',
            '238/238 PASS • 0 numerical FAIL • 0 timeout • five group/architecture executions')
        ax=fig.add_axes([.055,.39,.89,.42])
        table(ax,['Operation / version','Architecture','Best U','LMUL','Cycles (M)'],
            [[NAMES[r['run']],LABELS[r['bitstream']],r['U'],f'm{r["LMUL"]}',f'{r["cycles"]/1e6:.3f}'] for r in winners], [.23,.29,.12,.12,.18])
        fig.text(.065,.25,'Measurement scope: kernel only, including bias initialization in forward. Input initialization,\nreference generation, output poisoning and elementwise validation are outside the interval.',fontsize=11)
        fig.text(.065,.14,'Forward PET and RAR have identical generated code; only PET was measured.\ndW RAR was measured only on L2/V1024. All plots use actual FPGA cycles, not Spike instruction counts.',fontsize=11)
        emit(fig,'overview')
        winner_page('fwd_auto_pet');unroll_page('fwd_auto_pet');lmul_page('fwd_auto_pet')
        dw_comparison();winner_page('dw_auto_pet');unroll_page('dw_auto_pet');lmul_page('dw_auto_pet')
        unroll_page('dw_auto_rar',[TAGS[0]]);scaling_page()
    report=dict(pages=PAGES,pdf='FC_FPGA_results.pdf',measurements=len(ROWS),
        source_sha256={str(_ws.relative(p, HERE)):digest(p) for p in sorted(inputs)},
        plot_script_sha256=digest(_ws.resource(Path(__file__))),winners=winners,
        scaling_note='Two measured architectures; fixed 64 vector bytes per lane; lane count and VLEN double together.',
        repetitions=1,error_bars=False,missing='dW RAR on L4/V2048 excluded by full VL rule; forward RAR duplicate excluded.')
    (_ws.resource(OUT/'manifest.json')).write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(dict(pdf=str(_ws.resource(OUT/'FC_FPGA_results.pdf')),pages=len(PAGES),winners=winners),indent=2))
if __name__=='__main__':main()
