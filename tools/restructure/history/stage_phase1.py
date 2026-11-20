#!/usr/bin/env python3
"""Stage the recorded relocation, preserving the baseline's exact tracked selection."""
import argparse
import json
from pathlib import Path
import subprocess

BASELINE = 'c8e8a260c4d3babcde47f12583f728deb3f2da10'


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, required=True)
    parser.add_argument('--state', type=Path, required=True)
    args = parser.parse_args()
    root, state = args.root, args.state

    def git(*command, **kwargs):
        return subprocess.run(['git', *command], cwd=root, check=True, **kwargs)

    def paths(name):
        return {v for v in (state / name).read_bytes().split(b'\0') if v}

    head = git('rev-parse', 'HEAD', capture_output=True).stdout.decode().strip()
    if head != BASELINE:
        raise RuntimeError('HEAD changed; review before staging the migration')
    old = paths('original-tracked.nul')
    expected = paths('tracked-destinations.nul') | paths('new-documents.nul')
    current = set(git('ls-files', '-z', capture_output=True).stdout.split(b'\0')) - {b''}
    if current == expected:
        for name in ['tracked-destinations.nul', 'new-documents.nul']:
            git('--literal-pathspecs', 'add', '-f', '--pathspec-from-file=' + str(state / name),
                '--pathspec-file-nul')
        print('Refreshed the staged contents of the recorded migration.')
        return
    if current != old:
        raise RuntimeError('Index selection changed; preserve and review it before staging')
    git('diff', '--cached', '--quiet')
    for path in expected:
        target = root / path.decode()
        if not target.is_file() and not target.is_symlink():
            raise RuntimeError('Missing destination: ' + str(target))
    try:
        git('update-index', '--force-remove', '-z', '--stdin',
            input=(state / 'original-tracked.nul').read_bytes())
        for name in ['tracked-destinations.nul', 'new-documents.nul']:
            git('--literal-pathspecs', 'add', '-f', '--pathspec-from-file=' + str(state / name),
                '--pathspec-file-nul')
        actual = set(git('ls-files', '-z', capture_output=True).stdout.split(b'\0')) - {b''}
        if actual != expected:
            raise RuntimeError('Unexpected tracked selection after staging')
    except Exception:
        # The index was checked pristine above. Restore only that index on failure.
        # No command here resets, restores or deletes working-tree payloads.
        git('read-tree', BASELINE)
        raise
    report = dict(baseline=BASELINE, original_tracked=len(old),
                  tracked_after=len(actual), new_review_files=len(paths('new-documents.nul')),
                  commit_created=False)
    (state / 'staging.json').write_text(json.dumps(report, indent=2) + '\n')
    print(json.dumps(report, indent=2))


if __name__ == '__main__':
    main()
