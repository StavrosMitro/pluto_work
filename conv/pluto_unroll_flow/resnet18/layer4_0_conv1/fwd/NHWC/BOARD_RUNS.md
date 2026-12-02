# First short board checks — user executed

Prepared images are for FP32, ResNet-18 layer4.0.conv1, NHWC, stride 2, N=1, dataset 0. All require the existing no-D Ara bitstreams and stack 0x5ff00000. The reference is compiled into the binary.

1. Extract `build/nhwc_s2_sd.tar.gz` at the SD root. Files land in `/conv/nhwc_s2/`. Verify `md5sum -c md5sums.txt` in that directory and its `smoke/` subdirectory.
2. Start with one smoke binary, which contains only m1/ld/4x7. It computes the entire layer and checks all 25,088 output values. Use a fresh PL programming before each first comparison. Compare TK512 baseline, TK128 packed/RSCK, then TK64 and TK32 pairs.
3. Standard host programming, for example:

```sh
bash fpga/run_board.sh program L2_V1024
```

Then the standard board-side helpers from the dInput/dWeights setup:

```sh
sh /mnt/sd/conv/k4_app_prep_aligned.sh /mnt/sd/conv/nhwc_s2/smoke/nhwc_s2_l4c1_tk128_pack_smoke.fpga.bin
sh /mnt/sd/k4_app_poll.sh 10
echo 1 > /sys/class/gpio/gpio412/value
/mnt/sd/conv/condump
```

Preparation must report `LOAD_EXIT=0`, reset held at 1. The aligned helper pads only a temporary copy if required by the ARM loader. The 10-second limit starts with reset release in the poll helper; preparation/loading precede it. After polling, the core is parked in reset before the console is read. Expected result: one kernel PASS, zero FAIL, reference ok, sentinel zero. Keep the output for every attempt; collect diagnostics if the limit expires.

The kernel-cycle interval excludes harness initialization, input padding and weight packing. The ten-second deadline includes those steps and the full output comparison.

Full images in the parent directory contain all 16 register-block/LMUL/mode cases. Their runtime skips LMULs without a VL gain. Use these only after the short checks pass; the full group is multiple kernels and can exceed a ten-second whole-program limit.

The prepared package includes both layouts, three fitting k tiles and the untiled baseline. No stride-2 FPGA measurement has been performed by the agent. Spike cycle-CSR numbers are not Ara cycle measurements and do not model the LLC benefit.
