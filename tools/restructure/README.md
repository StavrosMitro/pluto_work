# Workspace audit

Run `python3 tools/restructure/audit.py` to check the recorded payload locations,
native directory layout and removal of compatibility links.
Use `--full-hash` for a full content check.

The audit state is retained under `.restructure/20261112_native/`.
The scripts in `history/` describe the earlier migration and are not current
workspace entry points.

[Workspace guide](../../docs/RESTRUCTURE.md)
