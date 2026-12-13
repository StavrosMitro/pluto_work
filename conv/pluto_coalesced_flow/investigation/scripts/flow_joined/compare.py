from collections import defaultdict
from pathlib import Path
import csv
import json
from audit import WORK, dump
from sweep import LAYERS, ROOT

def load(file):
    rows = defaultdict(lambda: defaultdict(list))
    for row in csv.DictReader((WORK/file).open(),delimiter='\t'):
        rows[row['kernel']][row['variant']].append(row)
    return rows

def case(variant,rel):
    return WORK/'runs'/variant/rel

def checked(path):
    status = path/'validation_status'
    return status.exists() and status.read_text().strip()=='0'

def text(rows, field):
    return '/'.join(row[field] for row in rows)

def with_names(rows, field):
    if len(rows) <= 1:
        return text(rows,field)
    return ' '.join(f"{r.get('statement','MAC')}={r[field]}" for r in rows)

def choice(rel):
    if rel.parts[0]=='fc':
        return 'fc_flat_output'
    if rel.parts[0]=='operators' and rel.parts[3] in ('bn1_bn2','bn3_bn4'):
        return 'bn_flat_uses'
    return 'reduction_join'

conv = load('convolution_tiles.tsv')
other = load('fc_operators_tiles.tsv')
records = []
for rel in LAYERS:
    name = str(rel)
    variants = (conv if name in conv else other)[name]
    base = variants['baseline']
    flavor = choice(rel)
    trial = variants[flavor]
    assert checked(WORK/'checks'/'baseline'/rel)
    assert checked(case(flavor,rel))
    for variant in variants:
        if variant != 'baseline':
            assert checked(case(variant,rel)), (name,variant)
    best = None
    if name in conv:
        original = int(base[0]['reduction_tiles'])
        candidates = [rows[0] for variant,rows in variants.items()
                      if variant!='baseline' and rows[0]['fits_actual']=='True'
                      and int(rows[0]['reduction_tiles'])<original]
        if candidates:
            best=min(candidates,key=lambda row:(int(row['reduction_tiles']),int(row['max_tile_bytes'])))
    trial_folder = case(flavor,rel)
    records.append(dict(kernel=name, baseline_reduction_tiles=with_names(base,'reduction_tiles'),
                        min_passes_at_2MiB_same_output=with_names(base,'min_passes_at_2MiB_same_output') if 'min_passes_at_2MiB_same_output' in base[0] else '',
                        joined_reduction_tiles=with_names(trial,'reduction_tiles'),
                        joined_axes=','.join(n for n,extent in json.loads((trial_folder/'joined_axes.json').read_text())),
                        baseline_output_tile=text(base,'output_tile') if 'output_tile' in base[0] else '',
                        joined_output_tile=text(trial,'output_tile') if 'output_tile' in trial[0] else '',
                        baseline_output_tile_count=with_names(base,'output_tiles') if 'output_tiles' in base[0] else '',
                        joined_output_tile_count=with_names(trial,'output_tiles') if 'output_tiles' in trial[0] else '',
                        baseline_max_tile_bytes=with_names(base,'max_tile_bytes'),
                        joined_max_tile_bytes=with_names(trial,'max_tile_bytes'),
                        conv_best_fewer_tiles_fitting_2MiB=best['reduction_tiles'] if best else '',
                        conv_best_fitting_variant=best['variant'] if best else '',
                        bitwise_host_3_datasets='PASS baseline and all listed successful variants',
                        baseline_c=str(ROOT/rel/'tiled.c'), joined_source=str(trial_folder/'scalar.c'),
                        joined_c=str(trial_folder/'tiled.c'), pluto_log=str(trial_folder/'pluto.log')))
assert len(records)==74
dump('comparison.tsv',list(records[0]),records)
print('74 kernels have archived and joined host PASS')
