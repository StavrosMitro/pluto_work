"""Shared execution-only exclusions; kernel sources and binaries are retained."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'tools/fpga'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import json
from pathlib import Path


def excluded_lmuls(directory):
    path = _ws.resource(_ws.resource(Path(directory)) / 'execution_policy.json')
    values = json.loads(path.read_text()).get('excluded_lmuls', []) if path.exists() else []
    assert isinstance(values, list) and all(type(v) is int and v in (1, 2, 4, 8) for v in values)
    return set(values)


def allowed_lmul_tags(directory):
    path = _ws.resource(_ws.resource(Path(directory)) / 'execution_policy.json')
    values = json.loads(path.read_text()).get('allowed_lmul_tags', {}) if path.exists() else {}
    assert isinstance(values, dict)
    for lmul, tags in values.items():
        assert lmul in ('1', '2', '4', '8')
        assert isinstance(tags, list) and all(tag in (
            'L4_V512', 'L2_V256', 'L2_V1024', 'L4_V2048', 'L2_V4096', 'L4_V8192'
        ) for tag in tags)
    return values


def execution_enabled(directory, lmul, tag):
    return lmul not in excluded_lmuls(directory) or tag in allowed_lmul_tags(directory).get(str(lmul), [])
