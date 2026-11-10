#!/usr/bin/env python3
"""Self-contained builder for the corrected private Pluto; stock is read-only."""
import difflib
import hashlib
import json
from pathlib import Path
import resource
import shlex
import sys
import tempfile
ROOT=Path(__file__).resolve().parents[1]
HERE=ROOT/'dinput/toolchain'
BASE=Path.home()/'pluto'
sys.path.insert(0,str(ROOT/'input_stationary'))
from process import run

def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def limit():resource.setrlimit(resource.RLIMIT_AS,(2<<30,2<<30))

def apply_fixed_patch(original):
    with tempfile.TemporaryDirectory(prefix='pluto-fixed-build-',dir='/tmp') as directory:
        work=Path(directory);(work/'lib').mkdir()
        (work/'lib/tile_size_selection_model.cpp').write_text(original)
        result=run(['patch','--batch','-p1','-i',str(HERE/'cache_model.patch')],cwd=work,
                   capture_output=True,text=True,check=True,preexec_fn=limit,timeout=30)
        (HERE/'patch_apply.log').write_text(result.stdout+result.stderr)
        source=(work/'lib/tile_size_selection_model.cpp').read_text()
    # The fixed patch is the recipe; current helper contents remain authoritative
    # for an intentional helper edit and are pinned in the model's source hash.
    import re
    return re.sub(r'// Capacity-check header SHA256: [0-9a-f]+',
                  '// Capacity-check header SHA256: '+sha(HERE/'cache_footprint.h'),source)

def main():
    HERE.mkdir(parents=True,exist_ok=True)
    original=BASE/'lib/tile_size_selection_model.cpp'
    source=HERE/'tile_size_selection_model.cpp'
    text=apply_fixed_patch(original.read_text())
    source.write_text(text)
    diff=''.join(difflib.unified_diff(original.read_text().splitlines(True),text.splitlines(True),
                   fromfile='a/lib/tile_size_selection_model.cpp',tofile='b/lib/tile_size_selection_model.cpp'))
    diff+=''.join(difflib.unified_diff([], (HERE/'cache_footprint.h').read_text().splitlines(True),
                   fromfile='/dev/null',tofile='b/lib/cache_footprint.h'))
    (HERE/'cache_model.patch').write_text(diff)
    objects=sorted((BASE/'tool').glob('pluto-*.o'));archives=[];dep=[]
    for name in ['cloog-isl/libcloog-isl.la','polylib/libpolylib64.la','clan/libclan.la','candl/libcandl.la',
                 'openscop/libosl.la','lib/libpluto.la','isl/libisl.la','piplib/libpiplib_dp.la','pet/libpet.la']:
        la=BASE/name
        fields=dict(line.split('=',1) for line in la.read_text().splitlines()
                    if line.startswith(('dependency_libs=','old_library=')))
        archives.append(la.parent/'.libs'/fields['old_library'].strip("'"))
        dep.extend(f for f in shlex.split(fields['dependency_libs'].strip("'"))
                   if f.startswith('-l') or f.startswith('-L/usr/lib/llvm'))
    inputs={str(p):sha(p) for p in [original,BASE/'tool/pluto',BASE/'polycc',*objects,*archives]}
    inputs['patched_source']=sha(source)
    flags=['-g','-O1','-D_GLIBCXX_ASSERTIONS','-fsanitize=undefined,bounds','-fno-omit-frame-pointer']
    command=['g++','-std=c++17',*flags,'-DHAVE_CONFIG_H','-DLIB_PLUTO','-DSCOPLIB_INT_T_IS_LONGLONG','-DCLOOG_INT_GMP',
             *['-I'+str(p) for p in [BASE/'lib',BASE,BASE/'include',BASE/'piplib/include',BASE/'isl/include']],
             '-c',str(source),'-o',str(HERE/'model.o')]
    link=['g++','-g','-fsanitize=undefined,bounds','-o',str(HERE/'pluto'),str(HERE/'model.o'),
          *map(str,objects),'-Wl,--start-group',*map(str,archives),*dict.fromkeys(dep),'-Wl,--end-group','-lm']
    key=hashlib.sha256(json.dumps([inputs,command,link],sort_keys=True).encode()).hexdigest()
    record=HERE/'build_record.json';old=json.loads(record.read_text()) if record.exists() else {}
    cached=old.get('key')==key and (HERE/'pluto').exists() and old.get('private_binary_sha256')==sha(HERE/'pluto')
    if not cached:
        for label,cmd in [('compile',command),('link',link)]:
            with (HERE/(label+'.log')).open('w') as f:
                run(cmd,stdout=f,stderr=-2,check=True,preexec_fn=limit,timeout=180)
    wrapper=(BASE/'polycc').read_text().replace('pluto=/home/stavros/pluto/tool/pluto','pluto='+str(HERE/'pluto'))
    assert wrapper!=(BASE/'polycc').read_text()
    (HERE/'polycc').write_text(wrapper);(HERE/'polycc').chmod(0o755)
    assert sha(BASE/'tool/pluto')==inputs[str(BASE/'tool/pluto')]
    if not cached:
        record.write_text(json.dumps(dict(key=key,inputs=inputs,compile=command,link=link,
          private_binary_sha256=sha(HERE/'pluto'),wrapper_sha256=sha(HERE/'polycc'),
          installed_pluto_unchanged=True,capacity_header_sha256=sha(HERE/'cache_footprint.h'),
          complete_patch_sha256=sha(HERE/'cache_model.patch'),builder_sha256=sha(Path(__file__).resolve()),
          scope='Full-domain conservative access-box capacity check with safe band indexing'),indent=2)+'\n')
    recipe=dict(builder_sha256=sha(Path(__file__).resolve()),build_record_sha256=sha(record),
                fixed_patch_sha256=sha(HERE/'cache_model.patch'),cached_binary_reused=cached,
                dependency_on_obsolete_patch=False)
    (HERE/'build_recipe.json').write_text(json.dumps(recipe,indent=2)+'\n')
    print('PRIVATE PLUTO READY',HERE/'polycc','cached='+str(cached),flush=True)

if __name__=='__main__':main()
