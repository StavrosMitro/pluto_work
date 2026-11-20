# Timeout policy

2026-11-14: user requested 8 seconds per whole executable attempt. Same PL between runs; after timeout, fresh PL and exactly one retry with the same 8-second limit. Persistent timeout is recorded and skipped. A process already polling at the policy change can finish its previous wait.
