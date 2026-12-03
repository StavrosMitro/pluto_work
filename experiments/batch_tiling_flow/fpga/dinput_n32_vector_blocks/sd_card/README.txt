SUPERSEDED PACKAGE: retained with its historical results.
Current package: fpga/dinput_n32_single/sd_card/ (one linked kernel per binary, 10 seconds).

ACTIVE dInput batch-32 vector-blocking suite: Uk=1 only.
Copy conv/ into the SD root, keeping all existing files.
Files belong in /conv/dinput_n32_vblocks/. Verify there: md5sum -c md5sums.txt
Normal runs load preselected dose binaries directly from SD; no JTAG selection patch.
Old Uk>1 sources and binaries are retained on the host and are not scheduled.
Resume after SD copy: PYTHONDONTWRITEBYTECODE=1 python -u fpga/dinput_sweep.py --run
