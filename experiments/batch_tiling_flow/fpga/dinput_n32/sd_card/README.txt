SUPERSEDED PACKAGE: contains Uk>1; retained, not scheduled.
Use fpga/dinput_n32_vector_blocks/sd_card/ instead.

Copy the conv/ directory into the root of the board SD card.
Keep all existing SD files. Files are new, fingerprinted batch-32 dInput binaries.
Verify in conv/dinput_n32/ using: md5sum -c md5sums.txt
Host runner: PYTHONDONTWRITEBYTECODE=1 python -u fpga/dinput_sweep.py --run
The runner verifies SD binary hashes and resumes matching completed doses.
