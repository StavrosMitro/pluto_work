#!/usr/bin/env python3
"""run_v2.py for the vfredusum-cost twins (_nop, _dep): Spike is skipped for them because they write wrong dW by
design (timing only, NO_CHECK on the board as every non-simple reduction variant). Everything else is run_v2.py."""
import run_v2

_spike = run_v2.V2Sweep.spike


def spike(self, cell, row, tag):
    if row['variant'].endswith(('_nop', '_dep')):
        print('spike skipped (timing-only twin, wrong dW by design): %s %s' % (row['variant'], tag), flush=True)
        return {}
    return _spike(self, cell, row, tag)


run_v2.V2Sweep.spike = spike

if __name__ == '__main__':
    run_v2.main()
