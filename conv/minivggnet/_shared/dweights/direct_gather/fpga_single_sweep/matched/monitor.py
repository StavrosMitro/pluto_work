#!/usr/bin/env python3
"""Keep the read-only report current while the independent board worker runs."""
import json,subprocess,sys,time
from pathlib import Path
HERE=Path(__file__).resolve().parent
last=None
while True:
 p=HERE/'board_runs/status.json'
 state=json.loads(p.read_text()) if p.exists() else {}
 signature=(state.get('phase'),state.get('completed'))
 if signature!=last:
  subprocess.run([sys.executable,'-B',str(HERE/'summarize.py')],check=True)
  last=signature
 if state.get('phase') in ('finished','error','stopped'):break
 time.sleep(20)
