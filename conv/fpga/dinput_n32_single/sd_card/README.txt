ACTIVE dInput batch-32 suite: Uk=1, exactly one linked kernel per binary.
Copy conv/ into the SD root, keeping all existing files.
Files belong in /conv/dinput_n32_single/. Verify there: md5sum -c md5sums.txt
Every run has a 10-second program-execution deadline, starting at reset release.
Programming/loading precede this deadline; initialization/checking/exit are inside it.
No grouped runs, first-run timeout extension or timeout splitting.
Old Uk>1 sources and binaries are retained on the host and are not scheduled.
Resume after SD copy: PYTHONDONTWRITEBYTECODE=1 python -u fpga/dinput_sweep.py --run
