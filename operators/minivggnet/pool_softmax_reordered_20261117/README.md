# Pooling και Softmax: reordering → vector axis → cache tiling → simple RVV

**Καθαρισμός 2026-11-17:** Οι παλιές Softmax πηγές αφαιρέθηκαν. Η ενεργή scalar βάση είναι στο [../softmax/](../softmax/README.md). Τα αριθμητικά σύνολα παρακάτω αφορούν την ιστορική συλλογή.

Full MiniVGGNet, batch32, NCHW/NHWC· Softmax NC32×100.

**11/11 actual Spike VLEN512 PASS**, 3 datasets. 22 ABI compilations/machine audits PASS. Οι 36 BN εκδοχές παραμένουν αμετάβλητες.

[Αναλυτική αναφορά](../../../docs/POOL_SOFTMAX_REORDER_BEFORE_TILING_20261117.md) · [Άξονες πριν το tiling](../../../results/operators/pool_softmax_reorder_20261117/AXES.json) · [Σύνοψη](../../../results/operators/pool_softmax_reorder_20261117/SUMMARY.json)

| Case | Αρχικό | Μετά το reordering, πριν cache tiling | Tiled | Simple RVV |
|---|---|---|---|---|
| pool1_NCHW_forward | [C](pool1/NCHW/forward/original.c) | [C](pool1/NCHW/forward/reordered.c) | [C](pool1/NCHW/forward/tiled.c) | [assembly C](pool1/NCHW/forward/simple.c) |
| pool1_NCHW_backward | [C](pool1/NCHW/backward/original.c) | [C](pool1/NCHW/backward/reordered.c) | [C](pool1/NCHW/backward/tiled.c) | [assembly C](pool1/NCHW/backward/simple.c) |
| pool1_NHWC_forward | [C](pool1/NHWC/forward/original.c) | [C](pool1/NHWC/forward/reordered.c) | [C](pool1/NHWC/forward/tiled.c) | [assembly C](pool1/NHWC/forward/simple.c) |
| pool1_NHWC_backward | [C](pool1/NHWC/backward/original.c) | [C](pool1/NHWC/backward/reordered.c) | [C](pool1/NHWC/backward/tiled.c) | [assembly C](pool1/NHWC/backward/simple.c) |
| pool2_NCHW_forward | [C](pool2/NCHW/forward/original.c) | [C](pool2/NCHW/forward/reordered.c) | [C](pool2/NCHW/forward/tiled.c) | [assembly C](pool2/NCHW/forward/simple.c) |
| pool2_NCHW_backward | [C](pool2/NCHW/backward/original.c) | [C](pool2/NCHW/backward/reordered.c) | [C](pool2/NCHW/backward/tiled.c) | [assembly C](pool2/NCHW/backward/simple.c) |
| pool2_NHWC_forward | [C](pool2/NHWC/forward/original.c) | [C](pool2/NHWC/forward/reordered.c) | [C](pool2/NHWC/forward/tiled.c) | [assembly C](pool2/NHWC/forward/simple.c) |
| pool2_NHWC_backward | [C](pool2/NHWC/backward/original.c) | [C](pool2/NHWC/backward/reordered.c) | [C](pool2/NHWC/backward/tiled.c) | [assembly C](pool2/NHWC/backward/simple.c) |

## Φάσεις και πραγματικά επιλεγμένα tiles

| Case/phase | Axis | Προέλευση | Band | Tiles | Probe | Tiled phase |
|---|---|---|---|---|---|---|
| pool1_NCHW_forward/pool | x | Pluto pragma | n,c,y,x | 8,32,16,16 | [C](pool1/NCHW/forward/phases/pool/probe_v2/scheduled.c) | [C](pool1/NCHW/forward/phases/pool/tiling/pluto/out.c) |
| pool1_NCHW_backward/pool | x | Pluto pragma | n,c,y,x | 16,8,16,16 | [C](pool1/NCHW/backward/phases/pool/probe_v2/scheduled.c) | [C](pool1/NCHW/backward/phases/pool/tiling/pluto/out.c) |
| pool1_NHWC_forward/pool | c | Pluto pragma | n,y,x,c | 16,16,16,16 | [C](pool1/NHWC/forward/phases/pool/probe_v2/scheduled.c) | [C](pool1/NHWC/forward/phases/pool/tiling/pluto/out.c) |
| pool1_NHWC_backward/pool | c | Pluto pragma | n,y,x,c | 32,16,2,32 | [C](pool1/NHWC/backward/phases/pool/probe_v2/scheduled.c) | [C](pool1/NHWC/backward/phases/pool/tiling/pluto/out.c) |
| pool2_NCHW_forward/pool | x | Pluto pragma | n,c,y,x | 16,64,8,8 | [C](pool2/NCHW/forward/phases/pool/probe_v2/scheduled.c) | [C](pool2/NCHW/forward/phases/pool/tiling/pluto/out.c) |
| pool2_NCHW_backward/pool | x | Pluto pragma | n,c,y,x | 32,64,2,8 | [C](pool2/NCHW/backward/phases/pool/probe_v2/scheduled.c) | [C](pool2/NCHW/backward/phases/pool/tiling/pluto/out.c) |
| pool2_NHWC_forward/pool | c | Pluto pragma | n,y,x,c | 32,4,8,64 | [C](pool2/NHWC/forward/phases/pool/probe_v2/scheduled.c) | [C](pool2/NHWC/forward/phases/pool/tiling/pluto/out.c) |
| pool2_NHWC_backward/pool | c | Pluto pragma | n,y,x,c | 32,8,4,32 | [C](pool2/NHWC/backward/phases/pool/probe_v2/scheduled.c) | [C](pool2/NHWC/backward/phases/pool/tiling/pluto/out.c) |
