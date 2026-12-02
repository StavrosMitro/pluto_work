"""Canonical workspace resources, including references in retained experiment manifests.

Paths returned by this module are ordinary pathlib.Path objects. No directory
aliases, virtual filesystems or filesystem monkey patches are installed.
"""
from functools import lru_cache
import fnmatch
import gzip
import json
import os as _os
from pathlib import Path, PurePosixPath
import subprocess as _subprocess
import glob as _glob
from types import SimpleNamespace

ROOT = Path(__file__).resolve().parents[1]


@lru_cache(maxsize=1)
def _catalog():
    with gzip.open(ROOT / 'lib/workspace_resources.json.gz', 'rt') as stream:
        return json.load(stream)


def _prefix(value, table):
    if value in table:
        return table[value]
    parts = value.split('/')
    for end in range(len(parts), 0, -1):
        key = '/'.join(parts[:end])
        if key in table:
            return '/'.join([table[key], *parts[end:]])
    return value


def resource(value):
    """Resolve a resource in a split collection or an archived path reference."""
    if not isinstance(value, (str, _os.PathLike)):
        return value
    original = Path(value)
    absolute = Path(_os.path.abspath(original))
    try:
        relative = absolute.relative_to(ROOT).as_posix()
    except ValueError:
        # Retained runs were also generated on coroni under a different checkout
        # prefix. Resolve missing archived references by their workspace suffix.
        if not absolute.exists():
            parts = absolute.parts
            for index, part in enumerate(parts[:-1]):
                if part not in {'conv','fc','tss'}:
                    continue
                candidate = ROOT.joinpath(*parts[index:])
                resolved = resource(candidate)
                if resolved.exists():
                    return resolved
        return original
    catalog = _catalog()
    shared = 'conv/minivggnet/_shared/'
    if relative.startswith(shared):
        remainder = relative[len(shared):]
        if remainder.startswith(('conv/minivggnet/', 'conv/resnet18/', 'tools/', 'results/', 'artifacts/', 'lib/', 'toolchains/', 'experiments/', 'networks/')):
            relative = remainder
    # The historical keys are data identifiers, not directories kept on disk.
    if relative.startswith(('tss/',)) or relative.split('/')[0] in catalog['old_root_files'] or (
        relative.startswith(('conv/', 'fc/')) and not relative.startswith(('conv/minivggnet/', 'conv/resnet18/', 'fc/minivggnet/',
                                                                           # 2026-12-02: current per-flow layout (not historical names)
                                                                           'conv/tilemind_flow/', 'conv/pluto_unroll_flow/',
                                                                           'conv/patched_pluto_flow/', 'fc/tilemind_flow/'))
    ):
        relative = _prefix(relative, catalog['historical'])
    seen = set()
    for _ in range(20):
        if relative in seen:
            raise ValueError('Cyclic workspace resource: ' + str(value))
        seen.add(relative)
        updated = _prefix(relative, catalog['resources'])
        if updated == relative:
            break
        relative = updated
    else:
        raise ValueError('Workspace resource did not converge: ' + str(value))
    return ROOT / relative


def relative(path, base, *parts):
    """Write canonical references even when a collection spans several roots."""
    path, base = resource(path), resource(Path(base, *parts))
    try:
        return path.relative_to(base)
    except ValueError:
        try:
            return path.relative_to(ROOT)
        except ValueError:
            return Path(_os.path.relpath(path, base))


def join(*parts):
    return str(resource(_os.path.join(*map(_os.fspath, parts))))


def _matches(name, pattern):
    a, b = PurePosixPath(name).parts, PurePosixPath(pattern).parts
    if '**' not in b and len(a) != len(b):
        return False
    return PurePosixPath(name).match(pattern) or (pattern.startswith('**/') and PurePosixPath(name).match(pattern[3:]))


def glob_paths(directory, pattern='*', recursive=False):
    """Enumerate native paths across the physical roots of a collection."""
    directory = Path(directory)
    physical = resource(directory)
    found = {}
    if physical.is_dir():
        iterator = physical.rglob(pattern) if recursive else physical.glob(pattern)
        for item in iterator:
            resolved = resource(item)
            if resolved.exists():
                found[str(resolved)] = resolved
    try:
        requested = Path(_os.path.abspath(directory)).relative_to(ROOT).as_posix().rstrip('/') + '/'
    except ValueError:
        return iter(found.values())
    for key, target in _catalog()['resources'].items():
        if not key.startswith(requested):
            continue
        suffix = key[len(requested):]
        if _matches(suffix, ('**/' if recursive else '') + pattern):
            p = resource(ROOT / target)
            if p.exists():
                found[str(p)] = p
        # A directory alias may contain files that have no individual index row.
        if '/' not in suffix:
            target_path = resource(ROOT / target)
            if target_path.is_dir() and '/' in pattern:
                first, _, rest = pattern.partition('/')
                if fnmatch.fnmatchcase(suffix, first):
                    iterator = target_path.rglob(rest) if first == '**' or recursive else target_path.glob(rest)
                    for item in iterator:
                        found[str(item)] = item
    return iter(found.values())


def iterdir(directory):
    return glob_paths(directory)


def _listdir(directory='.'):
    physical = resource(directory)
    names = set(_os.listdir(physical)) if physical.is_dir() else set()
    try:
        prefix = Path(_os.path.abspath(directory)).relative_to(ROOT).as_posix().rstrip('/') + '/'
    except ValueError:
        return sorted(names)
    for key in _catalog()['resources']:
        if key.startswith(prefix):
            tail = key[len(prefix):]
            if '/' not in tail:
                names.add(tail)
    return sorted(names)


class _Proxy:
    def __init__(self, module, overrides):
        self._module, self._overrides = module, overrides

    def __getattr__(self, name):
        return self._overrides[name] if name in self._overrides else getattr(self._module, name)


def _arg(value):
    if isinstance(value, _os.PathLike):
        return str(resource(value))
    if not isinstance(value, str):
        return value
    for flag in ('-I', '-L', '-T'):
        if value.startswith(flag) and value[len(flag):].startswith(str(ROOT)):
            return flag + str(resource(value[len(flag):]))
    if value.startswith(str(ROOT) + '/'):
        return str(resource(value))
    return value


def _invoke(function, args, kwargs):
    if args and isinstance(args[0], (list, tuple)):
        command = [_arg(a) for a in args[0]]
        # Compiler destinations can live outside the source collection.
        for index, value in enumerate(command[:-1]):
            if value in ('-o', '-MF'):
                target = Path(command[index + 1])
                if target.is_absolute() and (target == ROOT or ROOT in target.parents):
                    target.parent.mkdir(parents=True, exist_ok=True)
        args = (command, *args[1:])
    if kwargs.get('cwd') is not None:
        kwargs['cwd'] = resource(kwargs['cwd'])
    return function(*args, **kwargs)


def _wrap(function):
    def wrapped(*args, **kwargs):
        return _invoke(function, args, kwargs)
    return wrapped


_path_overrides = {'join': join}
for _name in ('exists', 'isfile', 'isdir', 'lexists', 'getsize', 'getmtime'):
    _function = getattr(_os.path, _name)
    _path_overrides[_name] = lambda value, function=_function: function(resource(value))
os = _Proxy(_os, {'path': _Proxy(_os.path, _path_overrides), 'listdir': _listdir})
subprocess = _Proxy(_subprocess, {name: _wrap(getattr(_subprocess, name)) for name in
                                ('run', 'Popen', 'check_call', 'check_output', 'call')})
def _glob_expression(pattern, **kwargs):
    p = Path(pattern)
    parts = p.parts
    index = next((i for i, part in enumerate(parts) if any(c in part for c in '*?[')), len(parts)-1)
    base = Path(*parts[:index])
    return [str(p) for p in glob_paths(base, str(Path(*parts[index:])), kwargs.get('recursive', False))]


glob = _Proxy(_glob, {'glob': _glob_expression})


def main():
    import argparse
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('command', choices=('path', 'glob', 'group'))
    parser.add_argument('value')
    args = parser.parse_args()
    if args.command == 'path':
        print(resource(args.value))
    elif args.command == 'glob':
        p = Path(args.value)
        for value in glob_paths(p.parent, p.name):
            print(value)
    else:
        p = Path(args.value)
        layer = next(part for part in p.parts if part.startswith('conv') and part[4:5].isdigit())
        print(layer + '_' + p.name.rstrip('/'))


if __name__ == '__main__':
    main()
