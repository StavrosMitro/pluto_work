"""Kernel specifications for the independent cache-line check (check_lines.py).

Written by hand from the C sources (no Pluto, no ISL). A spec:
  arrays: name -> (declared dims, element bytes)
  stmts:  'S<n>' (Pluto's statement numbering, in source order) ->
          iters: original iterator names (as Pluto prints them)
          box:   iterator -> (lo, hi) with lo <= it < hi
          cons:  extra affine constraints 'expr >= 0' (optional)
          acc:   list of (array, [subscript expressions])
Reads and writes are both listed; each distinct access once is enough.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'tools/pluto_tss/tools'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]



def stmt(box, acc, cons=()):
    return dict(iters=list(box), box=dict(box), acc=list(acc), cons=list(cons))


FC_FWD = dict(
    arrays={'a': ([32, 4096], 4), 'b': ([4096, 512], 4), 'c': ([32, 512], 4)},
    stmts={'S1': stmt({'i': (0, 32), 'j': (0, 4096), 'p': (0, 512)},
                      [('c', ['i', 'p']), ('b', ['j', 'p']), ('a', ['i', 'j'])])})

FC_DW = dict(
    arrays={'input': ([32, 4096], 4), 'd_output': ([32, 512], 4),
            'd_weights': ([4096, 512], 4)},
    stmts={'S1': stmt({'k': (0, 4096), 'p': (0, 32), 'i': (0, 512)},
                      [('d_weights', ['k', 'i']), ('d_output', ['p', 'i']),
                       ('input', ['p', 'k'])])})

_KI = {'k': (0, 4096), 'i': (0, 512)}
FC_DWU = dict(
    arrays={'input': ([32, 4096], 4), 'd_output': ([32, 512], 4),
            'd_weights': ([4096, 512], 4), 'w': ([4096, 512], 4), 'v': ([4096, 512], 4)},
    stmts={
        'S1': stmt({'k': (0, 4096), 'p': (0, 32), 'i': (0, 512)},
                   [('d_weights', ['k', 'i']), ('d_output', ['p', 'i']), ('input', ['p', 'k'])]),
        'S2': stmt(_KI, [('v', ['k', 'i']), ('d_weights', ['k', 'i']), ('w', ['k', 'i'])]),
        'S3': stmt(_KI, [('v', ['k', 'i'])]),
        'S4': stmt(_KI, [('w', ['k', 'i']), ('v', ['k', 'i'])]),
    })


def dw_nchw(N, C, K, P):
    return dict(
        arrays={'I': ([N, C, P + 2, P + 2], 4), 'G': ([N, K, P, P], 4), 'O': ([K, C, 3, 3], 4)},
        stmts={'S1': stmt({'k': (0, K), 'c': (0, C), 'r': (0, 3), 's': (0, 3), 'n': (0, N),
                           'h': (0, P), 'w': (0, P)},
                          [('O', ['k', 'c', 'r', 's']), ('I', ['n', 'c', 'h+r', 'w+s']),
                           ('G', ['n', 'k', 'h', 'w'])])})


DW_FLAT12_N64 = dict(
    arrays={'I': ([64, 32, 34 * 34 + 2], 4), 'G': ([64, 32, 32 * 34], 4), 'O': ([32, 32, 3, 3], 4)},
    stmts={'S1': stmt({'k': (0, 32), 'c': (0, 32), 'r': (0, 3), 's': (0, 3), 'n': (0, 64),
                       't': (0, 32 * 34)},
                      [('O', ['k', 'c', 'r', 's']), ('I', ['n', 'c', 't+34*r+s']),
                       ('G', ['n', 'k', 't'])])})

DI_FLAT12 = dict(
    arrays={'I': ([32, 32, 34 * 34 + 2], 4), 'W': ([32, 32, 3, 3], 4), 'O': ([32, 32, 32 * 34], 4)},
    stmts={'S1': stmt({'n': (0, 32), 'c': (0, 32), 't': (0, 32 * 34), 'k': (0, 32),
                       'r': (0, 3), 's': (0, 3)},
                      [('O', ['n', 'c', 't']), ('I', ['n', 'k', 't+34*r+s']),
                       ('W', ['c', 'k', 'r', 's'])])})

DI_NCHW12 = dict(
    arrays={'I': ([32, 32, 34, 34], 4), 'W': ([32, 32, 3, 3], 4), 'O': ([32, 32, 32, 32], 4)},
    stmts={'S1': stmt({'n': (0, 32), 'c': (0, 32), 'h': (0, 32), 'w': (0, 32), 'k': (0, 32),
                       'r': (0, 3), 's': (0, 3)},
                      [('O', ['n', 'c', 'h', 'w']), ('I', ['n', 'k', 'h+r', 'w+s']),
                       ('W', ['c', 'k', 'r', 's'])])})

NHWC_S2 = dict(
    arrays={'I': ([1, 16, 16, 256], 4), 'W': ([3, 3, 256, 512], 4), 'O': ([1, 7, 7, 512], 4)},
    stmts={'S1': stmt({'k': (0, 512), 'oj': (0, 7), 'oi': (0, 7), 'r': (0, 3), 's': (0, 3),
                       'c': (0, 256)},
                      [('O', ['0', 'oj', 'oi', 'k']), ('W', ['r', 's', 'c', 'k']),
                       ('I', ['0', '2*oj+r', '2*oi+s', 'c'])])})

CASES = {
    'fc_fwd_pet': FC_FWD, 'fc_fwd_rar': FC_FWD, 'fc_fwd_parallel': FC_FWD,
    'fc_dw_pet': FC_DW, 'fc_dw_rar': FC_DW,
    'fc_dwu_maxfuse': FC_DWU, 'fc_dwu_smartfuse': FC_DWU,
    'dw_nchw12': dw_nchw(32, 32, 32, 32), 'dw_nchw12_id': dw_nchw(32, 32, 32, 32),
    'dw_nchw22': dw_nchw(32, 64, 64, 16),
    'dw_flat12_n64': DW_FLAT12_N64,
    'di_flat12': DI_FLAT12, 'di_flat12_id': DI_FLAT12,
    'di_nchw12_id': DI_NCHW12,
    'nhwc_s2': NHWC_S2,
}
