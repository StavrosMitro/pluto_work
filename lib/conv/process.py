"""Two shared heavy-process slots and whole-process-group timeout cleanup."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

from contextlib import contextmanager
import fcntl, signal, time; from workspace_paths import os, subprocess

@contextmanager
def slot():
    files=[open('/tmp/conv-is-heavy-'+str(i)+'.lock','a') for i in range(2)]
    held=None
    try:
        while held is None:
            for f in files:
                try:fcntl.flock(f,fcntl.LOCK_EX|fcntl.LOCK_NB);held=f;break
                except BlockingIOError:pass
            if held is None:time.sleep(.05)
        yield
    finally:
        if held is not None:fcntl.flock(held,fcntl.LOCK_UN)
        for f in files:f.close()

def run(command,**kwargs):
    timeout=kwargs.pop('timeout',None);check=kwargs.pop('check',False)
    capture=kwargs.pop('capture_output',False)
    if capture:kwargs.update(stdout=subprocess.PIPE,stderr=subprocess.PIPE)
    with slot():
        p=subprocess.Popen(command,start_new_session=True,**kwargs)
        try:out,err=p.communicate(timeout=timeout)
        except BaseException:
            try:os.killpg(p.pid,signal.SIGKILL)
            except ProcessLookupError:pass
            p.communicate()
            raise
        result=subprocess.CompletedProcess(command,p.returncode,out,err)
        if check:result.check_returncode()
        return result
