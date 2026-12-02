#!/usr/bin/env python3
"""Where are the wrong outputs of a Pluto forward on the board? (JTAG + numpy)

  python3 vggnet_fwd/dump_layer.py <net> [layer...]     e.g. nchw_L4_V2048 conv1_2
  python3 vggnet_fwd/dump_layer.py --offline <net> ...  reuse build/dumps/<net>/, no JTAG

Run it right after `board.py run` of that net, with the core in reset and the
FPGA still programmed: DDR then holds the run's state, and the LLC flush of
pluto_fwd_report() has written the forward's buffers back to it. Through the
PSU it reads, with the addresses of bin/vgg_<net>.elf:

  network: the layer's input (act_bn1/act_bn3), output (act_conv2/act_conv4),
           weights and bias, and the SGD velocities (all zero = no update yet);
  kernel:  its own I, W, bias and O (F for Flat), as left by the last image.

It recomputes both convolutions in float64 and prints the wrong elements:
count, per channel / row / column, and the first ones. Dumps go to
build/dumps/<net>/.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'networks/pluto_unroll_flow/minivggnet'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import json
from pathlib import Path
from workspace_paths import subprocess
import sys

import numpy as np

HERE = _ws.resource(_workspace_root / 'networks/minivggnet')
NM = _ws.resource(Path.home() / "ara/install/riscv-llvm/bin/llvm-nm")
XSDB = "/tools/Xilinx/Vivado_Lab/2021.1/bin/xsdb"
TOL = 1e-3  # as pluto_fwd.c
NET_BUFFERS = {"conv1_2": ("act_bn1", "act_conv2", "conv2_weights", "conv2_bias", "v_conv2_weights"),
               "conv2_2": ("act_bn3", "act_conv4", "conv4_weights", "conv4_bias", "v_conv4_weights")}
SHAPE = {"conv1_2": (32, 32, 32, 32), "conv2_2": (64, 64, 16, 16)}  # C K P Q
BATCH = 2


def symbols(elf):
    out = {}
    for line in subprocess.check_output([NM, "-S", str(elf)], text=True).splitlines():
        f = line.split()
        if len(f) == 4:
            out[f[3]] = (int(f[0], 16), int(f[1], 16))
    return out


OFFLINE = False


def dump(names, syms, out_dir):
    if OFFLINE:
        return {n: np.fromfile(out_dir / (n + ".bin"), dtype="<f4") for n in names}
    out_dir.mkdir(parents=True, exist_ok=True)
    lines = ["connect -url tcp:127.0.0.1:3121", "after 500", 'targets -set -filter {name =~ "PSU"}']
    for n in names:
        addr, size = syms[n]
        lines.append(f"mrd -force -bin -file {{{out_dir / (n + '.bin')}}} 0x{addr:X} {size // 4}")
    lines.append("disconnect")
    tcl = _ws.resource(out_dir / "dump.tcl")
    tcl.write_text("\n".join(lines) + "\n")
    subprocess.run([XSDB, "-no-ini", str(tcl)], check=True, timeout=600,
                   stdout=subprocess.DEVNULL, stderr=subprocess.STDOUT)
    return {n: np.fromfile(out_dir / (n + ".bin"), dtype="<f4") for n in names}


def conv(x, w, b):
    """x[C][P][Q], w[K][C][3][3], b[K] -> [K][P][Q], SAME 3x3 in float64."""
    c, p, q = x.shape
    xp = np.zeros((c, p + 2, q + 2))
    xp[:, 1:-1, 1:-1] = x
    out = np.broadcast_to(b[:, None, None], (len(b), p, q)).astype(np.float64).copy()
    for r in range(3):
        for s in range(3):
            out += np.einsum("kc,cpq->kpq", w[:, :, r, s], xp[:, r:r + p, s:s + q])
    return out


def report(what, got, ref, first=12):
    d = np.abs(got - ref)
    bad = np.argwhere(d > TOL)
    print(f"  {what}: max |d| {d.max():.6g}, wrong {len(bad)}/{d.size}")
    if len(bad):
        axes = ["image", "k", "y", "x"][-got.ndim:]
        for i, name in enumerate(axes):
            vals, counts = np.unique(bad[:, i], return_counts=True)
            print(f"    by {name}: " + " ".join(f"{v}:{c}" for v, c in zip(vals, counts)))
        for idx in bad[:first]:
            t = tuple(idx)
            print(f"    {dict(zip(axes, map(int, t)))} got {got[t]:+.6f} ref {ref[t]:+.6f}")
    return len(bad)


def main():
    global OFFLINE
    args = sys.argv[1:]
    if args and args[0] == "--offline":
        OFFLINE, args = True, args[1:]
    net = args[0]
    layers = args[1:] or list(NET_BUFFERS)
    layout = net.split("_")[0]
    sel = {e["net"]: e for e in json.loads((_ws.resource(_workspace_root / 'networks/pluto_unroll_flow/minivggnet/selection.json')).read_text())}[net]
    syms = symbols(_ws.resource(_ws.resource(_workspace_root / 'networks/pluto_unroll_flow/minivggnet/bin') / f"vgg_{net}.elf"))
    for layer in layers:
        c, k, p, q = SHAPE[layer]
        print(f"{net} {layer} {sel['layers'][layer]['kernel']}")
        nin, nout, nw, nb, nv = NET_BUFFERS[layer]
        kern = [f"{layer}_{n}" for n in ("I", "W", "bias", "F" if layout == "flat" else "O")]
        d = dump([nin, nout, nw, nb, nv] + kern, syms, _ws.resource(_ws.resource(_ws.resource(_workspace_root / 'networks/pluto_unroll_flow/minivggnet/build/dumps') / net) / layer))
        print(f"  SGD velocities nonzero: {int(np.count_nonzero(d[nv]))} (0 = weights not yet updated)")
        x = d[nin][:BATCH * c * p * q].reshape(BATCH, c, p, q).astype(np.float64)
        w = d[nw].reshape(c, 3, 3, k).transpose(3, 0, 1, 2).astype(np.float64)
        b = d[nb].astype(np.float64)
        ref = np.stack([conv(x[i], w, b) for i in range(BATCH)])
        got = d[nout][:BATCH * k * p * q].reshape(BATCH, k, p, q).astype(np.float64)
        report("network output vs float64 reference (both images)", got, ref)
        # The kernel's own arrays: inputs as packed by the glue, output before unpacking.
        I, W, kb = d[kern[0]], d[kern[1]], d[kern[2]].astype(np.float64)
        if layout == "flat":
            wp = q + 2
            xi = I.reshape(c, (p + 2) * wp + 2)[:, :(p + 2) * wp].reshape(c, p + 2, wp)[:, 1:-1, 1:-1]
            wk = W.reshape(k, c, 3, 3)
            ko = d[kern[3]].reshape(k, p, wp)[:, :, :q]
        elif layout == "nchw":
            xi = I.reshape(c, p + 2, q + 2)[:, 1:-1, 1:-1]
            wk = W.reshape(k, c, 3, 3)
            ko = d[kern[3]].reshape(k, p, q)
        else:
            xi = I.reshape(p + 2, q + 2, c)[1:-1, 1:-1, :].transpose(2, 0, 1)
            wk = W.reshape(3, 3, c, k).transpose(3, 2, 0, 1)
            ko = d[kern[3]].reshape(p, q, k).transpose(2, 0, 1)
        print(f"  kernel input == network input of image {BATCH - 1}: {np.array_equal(xi, x[BATCH - 1])}, "
              f"kernel weights == network weights: {np.array_equal(wk, w)}")
        report(f"kernel's own output vs float64 reference from its own I/W/bias (image {BATCH - 1})",
               ko.astype(np.float64), conv(xi.astype(np.float64), wk.astype(np.float64), kb))


if __name__ == "__main__":
    main()
