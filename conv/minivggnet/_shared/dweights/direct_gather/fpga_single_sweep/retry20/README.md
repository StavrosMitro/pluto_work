# Rerun the 86 original TIMEOUT tasks with a 20-second limit

Exactly the same final binaries, inputs, measurement driver, runtime and bitstreams as the original 172-run sweep. Only the executable timeout changes from 8 to 20 seconds. No compilation or kernel changes. One new attempt for each of the original 86 TIMEOUT task IDs, without repeating the 86 PASS tasks. Original results remain untouched.

[Live status](board_runs/status.json) · [Results](board_runs/RESULTS.md) · [CSV](board_runs/measurements.csv)

READY pins the original READY/results hashes and filtered task list. original_timeouts.json retains the initial timeout evidence. Each terminal record reports the new 20-second limit. The transport retains the global board lock, full DDR verification and reprogramming after five consecutive timeouts.

queue.py first waits for the matched 60-second comparison to stop between tasks. It runs these 86 reruns, generates reports as results arrive, then resumes the existing matched comparison automatically. It is a plain Python process; no systemd. Queue status is in queue_status.json. The worker supports STOP/resume without rerunning completed task IDs.

All compressed binaries are now stored locally in `../binary_cache/`, verified by SHA256 before each staging operation. Measurements no longer need coroni network access. The prior READY snapshot is `READY_remote_transport.json`; binaries, measurement sources and timing limits are unchanged.
