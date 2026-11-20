#!/usr/bin/env python3
"""Check native payload locations and the absence of compatibility directories."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
import os
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
STATE = ROOT / '.restructure/20261112_native'
PREVIOUS = ROOT / '.restructure/20261111_c8e8a26'


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--full-hash', action='store_true')
    args = parser.parse_args()
    rows = [json.loads(line) for line in (PREVIOUS / 'moves.jsonl').open()]
    edits = {row['new']: row['after_sha256'] for row in json.loads((PREVIOUS / 'patched-scripts.json').read_text())}
    edits.update({row['path']: row['sha256'] for row in json.loads((STATE / 'changes.json').read_text())})
    errors = []
    old_aliases = json.loads((PREVIOUS / 'aliases.json').read_text())
    for name in old_aliases + ['.compat']:
        if os.path.lexists(ROOT / name):
            errors.append('Old namespace still exists: ' + name)
    links = []
    for base, directories, files in os.walk(ROOT, followlinks=False):
        if Path(base) == ROOT:
            directories[:] = [d for d in directories if d not in {'.git','.agents','.aws','.codex','.restructure'}]
        for name in directories + files:
            p = Path(base) / name
            if p.is_symlink():
                links.append(str(p.relative_to(ROOT)))

    def check(row):
        path = ROOT / row['new_path']
        if not path.is_file():
            return 'Missing payload: ' + row['new_path']
        if args.full_hash:
            digest = hashlib.sha256()
            with path.open('rb') as stream:
                for block in iter(lambda: stream.read(1024 * 1024), b''):
                    digest.update(block)
            if digest.hexdigest() != edits.get(row['new_path'], row['sha256']):
                return 'Unexpected content: ' + row['new_path']
        return None

    with ThreadPoolExecutor(max_workers=4) as pool:
        errors.extend(error for error in pool.map(check, rows) if error)
    report = dict(files_checked=len(rows), full_hash=args.full_hash,
                  symbolic_links=links, errors=errors)
    (STATE / ('full-verification.json' if args.full_hash else 'layout-verification.json')).write_text(
        json.dumps(report, indent=2) + '\n')
    print(json.dumps(report, indent=2))
    raise SystemExit(bool(errors or links))


if __name__ == '__main__':
    main()
