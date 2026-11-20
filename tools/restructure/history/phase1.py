#!/usr/bin/env python3
"""Plan, apply and verify a journaled workspace relocation. No deletion of payloads."""
import argparse
import ast
from collections import Counter
import hashlib
import json
import os
from pathlib import Path, PurePosixPath
import re
import shutil
import subprocess
import sys

BASELINE = 'c8e8a260c4d3babcde47f12583f728deb3f2da10'
CASE = re.compile(r'^(flat|nchw|nhwc)_(conv[12]_[12])_n(\d+)$')
TM_CASE = re.compile(r'^(conv[12]_[12])_(flat|nchw|nhwc)_(fwd|dinput|dweights)$')
LAYOUT = {'flat':'FLAT', 'nchw':'NCHW', 'nhwc':'NHWC'}
OP = {'fwd':'fwd', 'dinput':'dInput', 'dweights':'dWeights'}
ARTIFACT_DIRS = {'build','obj','bin','deploy','trace_bin','bitstreams','__pycache__'}
ARTIFACT_SUFFIXES = ('.o','.so','.a','.bin','.elf','.spike','.bit','.dump','.zip','.tar.gz','.pyc')
RESULT_DIRS = {'results','plots','logs','validation','checks','host_checks','diagnostics',
               'compiler_probes','prestrip_checks','regression_evidence','assembly_review'}
RESULT_SUFFIXES = ('.csv','.tsv','.log','.out','.pdf','.png','.svg')
FROZEN_DIRS = {'generation_sources','before','archive','archived','snapshots','original_sources','static_audit'}

def classify(path):
    p=PurePosixPath(path); parts=p.parts
    if any(x in ARTIFACT_DIRS for x in parts) or path.endswith(ARTIFACT_SUFFIXES):
        return 'artifacts'
    if any(x in RESULT_DIRS for x in parts) or path.endswith(RESULT_SUFFIXES):
        return 'results'
    return 'source'

def destination(old):
    p=PurePosixPath(old); a=p.parts
    if len(a)==1:
        if old=='.gitignore': return old
        if p.suffix=='.md': return 'docs/'+old
        return 'tools/misc/'+old
    if a[0]=='todo': return old
    if a[0]=='measurements': return 'results/'+old
    kind=classify(old)
    # Evidence/compiled outputs retain their entire historical suffix, never inferred layer names.
    if kind!='source': return kind+'/'+old
    if a[:2]==('tss','tilemind'):
        rest=a[2:]
        if rest[0]=='runs':
            if len(rest)>2 and rest[1]=='minivgg_conv1_1_conv2_1_n32':
                case=TM_CASE.fullmatch(rest[2])
                if case:
                    layer,layout,op=case.groups()
                    return '/'.join(('conv','minivggnet',layer,OP[op],LAYOUT[layout],
                                     'implementations','tilemind','n32_fp32',*rest[3:]))
            return '/'.join(('results','tilemind',*rest[1:]))
        if rest[0]=='minivgg':
            if len(rest)>1 and rest[1]=='reviews':
                return '/'.join(('results','tilemind','reviews',*rest[2:]))
            return '/'.join(('conv','minivggnet','_shared','tilemind_suite',*rest[1:]))
        return '/'.join(('tools','tilemind',*rest))
    if a[0]=='tss':
        if a[1].startswith('runs'): return '/'.join(('results','pluto_tss',*a[1:]))
        return '/'.join(('tools','pluto_tss',*a[1:]))
    if a[0]=='fc':
        if a[1]=='vggnet_src': return '/'.join(('networks','minivggnet','reference','fc',*a[2:]))
        for prefix,op in [('fwd_','fwd'),('dw_','dWeights'),('dwu_','dWeights_update')]:
            if a[1].startswith(prefix):
                return '/'.join(('fc','minivggnet','fc1',op,'implementations',*a[1:]))
        inputs={'pluto_fc_forward_input.c':'fwd', 'pluto_fc_dweights_input.c':'dWeights',
                'pluto_fc_dweights_update_input.c':'dWeights_update'}
        if a[1] in inputs:
            return '/'.join(('fc','minivggnet','fc1',inputs[a[1]],'reference',a[1]))
        return '/'.join(('fc','minivggnet','_shared',*a[1:]))
    if a[0]=='conv':
        area=a[1]
        if area=='nhwc_s2':
            return '/'.join(('conv','resnet18','layer4_0_conv1','fwd','NHWC',*a[2:]))
        if area=='vggnet_fwd': return '/'.join(('networks','minivggnet',*a[2:]))
        if area=='fused': return '/'.join(('networks','minivggnet','fusion',*a[2:]))
        if area=='fpga':
            if len(a)==3 and p.suffix in {'.py','.sh','.c','.h','.ld','.S','.md'}:
                return '/'.join(('tools','fpga',a[2]))
            return '/'.join(('experiments','fpga',*a[2:]))
        if area in {'backward_validation','backward_setup_review','slide_policy_changes','tiling_comparison_v2'}:
            if p.suffix=='.py' and not any(x in FROZEN_DIRS for x in a):
                return '/'.join(('tools','conv','audits',*a[1:]))
            return '/'.join(('results','conv',*a[1:]))
        if area in {'dinput','dweights'}:
            for i,part in enumerate(a[2:],2):
                case=CASE.fullmatch(part)
                if case:
                    layout,layer,batch=case.groups()
                    collection=a[2:i]
                    return '/'.join(('conv','minivggnet',layer,OP[area],LAYOUT[layout],
                                     'implementations',*collection,'n'+batch+'_fp32',*a[i+1:]))
            if area=='dinput' and len(a)>2 and a[2]=='toolchain':
                return '/'.join(('toolchains','dinput',*a[3:]))
            return '/'.join(('conv','minivggnet','_shared',*a[1:]))
        if area in {'nchw','nchwc','dse'}:
            layout={'nchw':'NCHW','nchwc':'NCHWc','dse':'FLAT'}[area]
            # Only unambiguous kernel collections are split; build/proof samples remain intact.
            if area=='nchwc' and len(a)>3 and a[2]=='kernels':
                match=re.fullmatch(r'(conv[12]_[12])_B(\d+)',a[3])
                if match:
                    layer,block=match.groups()
                    return '/'.join(('conv','minivggnet',layer,'fwd',layout,'implementations',
                                     'register_blocked','B'+block,*a[4:]))
            return '/'.join(('conv','minivggnet','_shared','fwd',layout,*a[2:]))
        if area=='input_stationary':
            if len(a)==3 and a[2] in {'ir.py','budget.py','process.py'}:
                return '/'.join(('lib','conv',a[2]))
            if len(a)==3 and p.suffix in {'.py','.c','.h','.S'}:
                return '/'.join(('conv','minivggnet','_shared','input_stationary',a[2]))
            return '/'.join(('experiments','input_stationary',*a[2:]))
        if len(a)==2:
            if p.suffix=='.md': return 'docs/'+old
            if p.suffix in {'.py','.sh'}: return 'tools/conv/'+a[1]
            if p.suffix in {'.c','.h'}: return 'conv/minivggnet/_shared/reference/'+a[1]
            return 'results/'+old
        return '/'.join(('experiments','conv',*a[1:]))
    raise ValueError('Unclassified path: '+old)

def read_rows(manifest):
    return [json.loads(s) for s in manifest.open()]

def write_plan(root, state, baseline):
    current=subprocess.check_output(['git','rev-parse','HEAD'],cwd=root,text=True).strip()
    if current!=BASELINE: raise RuntimeError('Baseline commit changed')
    if subprocess.check_output(['git','status','--porcelain','--untracked-files=all'],cwd=root):
        raise RuntimeError('Working tree has changes; do not overwrite')
    rows=read_rows(baseline)
    seen={}; changed=Counter(); counts=Counter()
    for row in rows:
        row['new_path']=destination(row['path'])
        dest=row['new_path']
        if dest in seen: raise RuntimeError('Collision: '+repr((row['path'],seen[dest],dest)))
        seen[dest]=row['path']
        st=(root/row['path']).stat()
        if (st.st_size,st.st_mtime_ns)!=(row['size'],row['mtime_ns']):
            raise RuntimeError('Changed since backup: '+row['path'])
        counts[dest.split('/')[0]]+=1
        changed[row['category']]+=int(dest!=row['path'])
    # Detect file-vs-directory destination collisions too.
    paths=set(seen)
    for path in paths:
        if any(str(parent) in paths for parent in PurePosixPath(path).parents if str(parent)!='.'):
            raise RuntimeError('Destination file/dir collision: '+path)
    state.mkdir(parents=True,exist_ok=True)
    with (state/'moves.jsonl').open('w') as f:
        for row in rows:f.write(json.dumps(row,ensure_ascii=False)+'\n')
    dirs=[]
    for base,ds,fs in os.walk(root):
        if Path(base)==root: ds[:]=[d for d in ds if d not in {'.git','.agents','.aws','.codex'}]
        dirs.extend(str((Path(base)/d).relative_to(root)) for d in ds)
    (state/'original-directories.json').write_text(json.dumps(sorted(dirs)))
    report=dict(baseline=BASELINE,files=len(rows),changed=dict(changed),destinations=dict(counts),collisions=0)
    (state/'plan-summary.json').write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report,indent=2))

def source_patch(text,old,new):
    """Keep old lexical anchors for the compatibility view; never patch frozen sources."""
    if not old.endswith(('.py','.sh')) or old==new:return text
    if any(x in FROZEN_DIRS for x in PurePosixPath(old).parts):return text
    if PurePosixPath(old).name.startswith('before_'):return text
    if new.startswith('artifacts/'):return text
    if new.startswith('results/') and '__file__' not in text and '$0' not in text:return text
    if '/implementations/' in new:return text
    if old.endswith('.sh'):
        # Use the old lexical directory, even when invoked from the new canonical path.
        if '$0' not in text and 'BASH_SOURCE' not in text:return text
        prefix=('\n# Workspace relocation: retain the original script directory for relative inputs.\n'
                '_layout_root="$(dirname "$(readlink -f "$0")")"\n'
                'while [ ! -d "$_layout_root/.git" ] && [ ! -f "$_layout_root/.workspace-root" ]; do\n'
                '  [ "$_layout_root" != / ] || exit 1\n'
                '  _layout_root="$(dirname "$_layout_root")"\n'
                'done\n'
                f'_LAYOUT_FILE="$_layout_root/{old}"\n\n')
        lines=text.splitlines(True);end=1 if lines and lines[0].startswith('#!') else 0
        body=''.join(lines[end:]).replace('${BASH_SOURCE[0]}','${_LAYOUT_FILE}').replace('$0','${_LAYOUT_FILE}')
        return ''.join(lines[:end])+prefix+body
    tree=ast.parse(text)
    end=0
    for i,node in enumerate(tree.body):
        if i==0 and isinstance(node,ast.Expr) and isinstance(node.value,ast.Constant) and isinstance(node.value.value,str):
            end=node.end_lineno;continue
        if isinstance(node,ast.ImportFrom) and node.module=='__future__':
            end=node.end_lineno;continue
        break
    lines=text.splitlines(True)
    if not end:
        while end<len(lines) and (lines[end].startswith('#') or not lines[end].strip()):end+=1
    # Local script imports must see their old peers, which may now live in several canonical directories.
    prefix=("\n# Workspace relocation: preserve historical relative paths through compatibility aliases.\n"
            "from pathlib import Path as _LayoutPath\nimport sys as _layout_sys\n"
            "_layout_root = next(p for p in _LayoutPath(__file__).resolve().parents\n"
            "                    if (p / '.git').is_dir() or (p / '.workspace-root').is_file())\n"
            f"_LAYOUT_FILE = str(_layout_root / {old!r})\n"
            "_layout_sys.path.insert(0, str(_LayoutPath(_LAYOUT_FILE).parent))\n\n")
    # Preserve __file__ byte reads, while disabling realpath resolution only for location discovery.
    body=text.replace('__file__','_LAYOUT_FILE')
    body=re.sub(r'Path\(_LAYOUT_FILE\)\.resolve\(\)', 'Path(_LAYOUT_FILE)', body)
    body=body.replace('os.path.realpath(_LAYOUT_FILE)','_LAYOUT_FILE')
    bodylines=body.splitlines(True)
    updated=''.join(bodylines[:end])+prefix+''.join(bodylines[end:])
    ast.parse(updated)
    return updated

def compatibility_tree(root,rows,original_dirs):
    """Compress uniform subtrees into directory links, preserving normal writes there."""
    candidates={}
    for row in rows:
        old=PurePosixPath(row['path']);new=row['new_path']
        for directory in old.parents:
            if str(directory)=='.':continue
            suffix=str(old.relative_to(directory))
            candidate=new[:-len(suffix)-1] if new.endswith('/'+suffix) else None
            key=str(directory)
            if key not in candidates:candidates[key]=candidate
            elif candidates[key]!=candidate:candidates[key]=None
    compressed={}
    def covered(name):return any(str(parent) in compressed for parent in PurePosixPath(name).parents)
    compat=root/'.compat';compat.mkdir(exist_ok=True)
    for name in sorted(original_dirs,key=lambda s:(s.count('/'),s)):
        if covered(name):continue
        target=compat/name;target.parent.mkdir(parents=True,exist_ok=True)
        if candidates.get(name):
            target.symlink_to(os.path.relpath(root/candidates[name],target.parent),target_is_directory=True)
            compressed[name]=candidates[name]
        else:target.mkdir(exist_ok=True)
    for row in rows:
        if covered(row['path']):continue
        link=compat/row['path'];dest=root/row['new_path'];link.parent.mkdir(parents=True,exist_ok=True)
        link.symlink_to(os.path.relpath(dest,link.parent))
    return compressed

def apply(root,state):
    if not (state/'backup-verified.json').is_file():raise RuntimeError('Missing verified backup receipt')
    receipt=json.loads((state/'backup-verified.json').read_text())
    if receipt.get('checked')!=232379 or receipt.get('errors')!=[]:
        raise RuntimeError('Backup verification did not cover the full baseline')
    if (state/'journal.jsonl').exists():raise RuntimeError('Journal exists: inspect/resume explicitly')
    rows=read_rows(state/'moves.jsonl')
    original_dirs=json.loads((state/'original-directories.json').read_text())
    for row in rows:
        src=root/row['path'];dest=root/row['new_path']
        if src!=dest and os.path.lexists(dest):raise RuntimeError('Destination exists: '+str(dest))
        if not src.is_file():raise RuntimeError('Source missing: '+str(src))
    # Each individual rename is on the same filesystem; tracked payloads move first.
    with (state/'journal.jsonl').open('w',buffering=1) as journal:
        for category in ['tracked','untracked','ignored']:
            for row in rows:
                if row['category']!=category or row['new_path']==row['path']:continue
                src=root/row['path'];dst=root/row['new_path'];dst.parent.mkdir(parents=True,exist_ok=True)
                stat=src.stat()
                # Intent is written before mutation, allowing recovery after an interruption.
                journal.write(json.dumps(dict(action='intent',old=row['path'],new=row['new_path'],inode=stat.st_ino))+'\n')
                src.rename(dst)
                if dst.stat().st_ino!=stat.st_ino:raise RuntimeError('Rename did not preserve inode')
                journal.write(json.dumps(dict(action='moved',old=row['path'],new=row['new_path'],inode=stat.st_ino))+'\n')
            journal.flush();os.fsync(journal.fileno())
            print('Moved category:',category,flush=True)
    # Remove empty old directories only; there are no payload deletions.
    for name in sorted(original_dirs,key=lambda s:s.count('/'),reverse=True):
        try:(root/name).rmdir()
        except OSError:pass
    compressed=compatibility_tree(root,rows,original_dirs)
    compat=root/'.compat'
    (state/'compatibility-directories.json').write_text(json.dumps(compressed,indent=2)+'\n')
    # Expose old names only where they do not collide with canonical namespaces.
    old_tops={row['path'].split('/')[0] for row in rows}
    aliases=[]
    for name in sorted(old_tops):
        target=root/name
        if not target.exists():
            target.symlink_to(os.path.relpath(compat/name,target.parent),target_is_directory=(compat/name).is_dir())
            aliases.append(str(target.relative_to(root)))
        elif target.is_dir() and name in {'conv','fc'}:
            for child in (compat/name).iterdir():
                alias=target/child.name
                if not os.path.lexists(alias):
                    alias.symlink_to(os.path.relpath(child,alias.parent),target_is_directory=child.is_dir())
                    aliases.append(str(alias.relative_to(root)))
    (state/'aliases.json').write_text(json.dumps(aliases,indent=2)+'\n')
    patches=[]
    for row in rows:
        p=root/row['new_path']
        if not row['path'].endswith(('.py','.sh')):continue
        try:raw=p.read_text();changed=source_patch(raw,row['path'],row['new_path'])
        except (UnicodeError,SyntaxError):continue
        if changed!=raw:
            saved=state/'patched-originals'/row['path'];saved.parent.mkdir(parents=True,exist_ok=True)
            shutil.copy2(p,saved)
            p.write_text(changed)
            patches.append(dict(old=row['path'],new=row['new_path'],before_sha256=row['sha256'],
                                after_sha256=hashlib.sha256(p.read_bytes()).hexdigest()))
    (state/'patched-scripts.json').write_text(json.dumps(patches,indent=2)+'\n')
    print('Patched script import/location anchors:',len(patches),flush=True)
    (state/'applied.json').write_text(json.dumps(dict(files=len(rows),patches=len(patches)),indent=2)+'\n')

def rollback(root,state):
    """Restore original payload paths, preserving any newly created payloads for review."""
    patches=json.loads((state/'patched-scripts.json').read_text())
    for row in patches:
        p=root/row['new']
        if hashlib.sha256(p.read_bytes()).hexdigest()!=row['after_sha256']:
            raise RuntimeError('Script changed after migration; preserve/review before rollback: '+row['new'])
    aliases=json.loads((state/'aliases.json').read_text()) if (state/'aliases.json').exists() else []
    for name in aliases:
        p=root/name
        if p.is_symlink():p.unlink()
        elif p.exists():raise RuntimeError('Alias was replaced; inspect manually: '+name)
    records=[json.loads(s) for s in (state/'journal.jsonl').open()]
    pairs={r['old']:r['new'] for r in records if r['action'] in {'intent','moved'}}
    patched=state/'patched-originals'
    for old,new in reversed(list(pairs.items())):
        src=root/new;dst=root/old
        if not src.exists() and dst.exists():continue
        if os.path.lexists(dst):raise RuntimeError('Original destination occupied: '+old)
        if not src.is_file():raise RuntimeError('Canonical payload missing: '+new)
        dst.parent.mkdir(parents=True,exist_ok=True);src.rename(dst)
        saved=patched/old
        if saved.is_file():shutil.copy2(saved,dst)
    # Includes intentional edits at unmoved paths, notably the root .gitignore.
    for row in patches:
        saved=patched/row['old']
        if saved.is_file():shutil.copy2(saved,root/row['old'])
    for name in json.loads((state/'original-directories.json').read_text()):(root/name).mkdir(parents=True,exist_ok=True)
    # Leave .compat, canonical empty directories and audit files for inspection; never delete unknown data.
    (state/'rolled-back.json').write_text(json.dumps(dict(restored=len(pairs)),indent=2)+'\n')
    print('Restored original payload paths:',len(pairs))

def verify(root,state):
    from concurrent.futures import ThreadPoolExecutor
    rows=read_rows(state/'moves.jsonl')
    patches={x['new']:x for x in json.loads((state/'patched-scripts.json').read_text())}
    def check(row):
        p=root/row['new_path']
        try:
            expected=patches.get(row['new_path'],{}).get('after_sha256',row['sha256'])
            digest=hashlib.sha256()
            with p.open('rb') as f:
                for b in iter(lambda:f.read(1048576),b''):digest.update(b)
            if digest.hexdigest()!=expected:return row['new_path']+': hash mismatch'
            if not (root/row['path']).is_file():return row['path']+': missing old alias'
            if not os.path.samefile(root/row['path'],p):return row['path']+': wrong old alias'
        except Exception as e:return row['new_path']+': '+str(e)
    with ThreadPoolExecutor(max_workers=4) as pool:errors=[e for e in pool.map(check,rows) if e]
    report=dict(files=len(rows),patches=len(patches),errors=errors)
    (state/'verification.json').write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report,indent=2));return bool(errors)

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('action',choices=['plan','apply','verify','rollback'])
    ap.add_argument('--root',type=Path,required=True)
    ap.add_argument('--state',type=Path,required=True)
    ap.add_argument('--baseline',type=Path)
    args=ap.parse_args()
    if args.action=='plan':write_plan(args.root,args.state,args.baseline)
    elif args.action=='apply':apply(args.root,args.state)
    elif args.action=='rollback':rollback(args.root,args.state)
    else:sys.exit(verify(args.root,args.state))

if __name__=='__main__':main()
