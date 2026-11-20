# Automatic continuation after Flat Forward

The queued process acquires `single_sweep/worker.lock` after the existing Flat Forward worker exits. It checks that Flat Forward completed normally, then invokes `next_stages.py` for all remaining planned layouts/passes (conv1_1/conv2_1, four bitstreams). A Flat Forward infrastructure failure requires investigation before continuation.

Uses the prepared 18-case drivers and existing coroni builder with one selected ID per binary. Same compiler/runtime, full-layer timing contract retained. Fresh PL on first bitstream use or architecture change; reset/load only between normal runs. Timeout 8 s; timeout triggers fresh PL and one retry. Persisting timeout is recorded and skipped. Numeric failures and raw logs retained. Build/deployment failures stop the worker for investigation.

Status: `next_stages/status.json` once started. Queue log: `next_stages_worker.log`. Per-ID hashes, manifest, source identity, attempts and final result retained. Raw binary stays on coroni, removed locally after measurement to conserve disk. No previously accepted first-position measurements are rerun by this queue. Existing Flat Forward worker completes its own outstanding candidates first.
