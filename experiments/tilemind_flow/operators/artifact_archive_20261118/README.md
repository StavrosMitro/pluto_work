# Verified operator build-artifact archive

Remote host: `coroni`

Remote directory:
`/home/smitropoulos/pluto_work_runs/local_artifact_archive_20261118_bn_pool/`

5,147 generated artifact paths were copied with relative paths and hard links
preserved. Remote SHA-256 verification passed for every path before deleting
the local copies. See [manifest](MANIFEST.json), [remote receipt](REMOTE_VERIFIED.json)
and [cleanup result](CLEANUP_RESULT.json).

The selection covers generated ELF executables, object/shared/static libraries,
binary fixtures and build/transfer bundles under experiments/operators and
operators/minivggnet. Sources, scripts, Markdown, JSON, measurements, assembly
listings and logs remain local. Declared inputs of existing READY queues and
small runtime/compiler-support objects were preserved. The current 35-run and
57-run BN queues' local inputs were SHA-256 checked after cleanup.

Restore just the archived paths from the workspace root:

```sh
rsync -azH --files-from=experiments/operators/artifact_archive_20261118/files.txt \
  coroni:/home/smitropoulos/pluto_work_runs/local_artifact_archive_20261118_bn_pool/ \
  /home/stavros/pluto_work/
```

Historical validation reports remain evidence of the executed exact objects;
their local executable/object/fixture paths may now require restoration from
this archive. The original remote FPGA images also remain in their existing
content-addressed build directories.
