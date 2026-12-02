#!/usr/bin/env bash
# Builds the end-to-end MiniVGGNet step (batch 32, one forward + one backward) for Spike (and FPGA later).
#   ./build.sh base                 vggnet RVV for every op (skeleton / reference of the plumbing)
#   ./build.sh nchw_L2_V1024 ...    nets/<net>/ (made by make_nets.py)
#   FLAVORS=spike|fpga|"spike fpga" (default spike); EXTRA_DEFS=-DE2E_STOP_FWD to stop after the forward.
# Flags, runtime, linker as networks/pluto_unroll_flow/minivggnet/build.sh (= dse/build_spike.sh, tools/fpga/build_fpga.sh).
# At most 2 compiles at once, 2 GB each. Everything lands in networks/minivggnet_e2e/build (not /tmp).
set -eu
WORKSPACE="$(dirname "$(readlink -f "$0")")"
while [ ! -f "$WORKSPACE/.workspace-root" ]; do WORKSPACE="$(dirname "$WORKSPACE")"; [ "$WORKSPACE" != / ] || exit 1; done
HERE="$WORKSPACE/networks/minivggnet_e2e"
ARA="${ARA:-$HOME/ara}"; A="$ARA/apps"
CC="$ARA/install/riscv-llvm/bin/clang"
SRC="$HERE/src"
FLAVORS="${FLAVORS:-spike}"
OUT="$HERE/build"; mkdir -p "$OUT/bin"

SYSROOT="$ARA/install/riscv-llvm/riscv64-unknown-elf"
FLAGS_fpga="-march=rv64imafc_zve64f -mabi=lp64 -mno-relax -fuse-ld=lld \
--sysroot=$SYSROOT -resource-dir=$ARA/install/riscv-llvm-fp16only-rt/resource-dir \
-L$SYSROOT/lib/rv64imac/lp64 \
-fno-vectorize -mllvm -scalable-vectorization=off -mllvm -riscv-v-vector-bits-min=0 \
-mno-implicit-float -mcmodel=medany -I$A/common -O3 -g -ffast-math -fno-common \
-fno-builtin-printf -Wall -Wextra -Wno-unused-command-line-argument \
-DFPGA=1 -ffunction-sections -fdata-sections -std=gnu99 -DSEW=32"
RUNTIME_fpga="$A/common/crt0.S.o.fpga16 $A/common/printf.c.o.fpga16 $A/common/string.c.o.fpga16 \
$A/common/serial.c.o.fpga16 $A/common/util.c.o.fpga16"
LDFLAGS_fpga="-static -nostartfiles $SYSROOT/lib/rv64imac/lp64/libm.a -Wl,--gc-sections -T$WORKSPACE/tools/fpga/link.fpga.ld"
RT="$A/riscv-tests/benchmarks/common"
FLAGS_spike="-march=rv64gcv_zfh_zvfh -mabi=lp64d -mno-relax -fuse-ld=lld \
--sysroot=$SYSROOT \
-fno-vectorize -mllvm -scalable-vectorization=off -mllvm -riscv-v-vector-bits-min=0 \
-mno-implicit-float -mcmodel=medany -I$A/common -O3 -g -ffast-math -fno-common \
-fno-builtin-printf -Wall -Wextra -Wno-unused-command-line-argument \
-DPREALLOCATE=1 -DSPIKE=1 -I$A/riscv-tests/env -I$RT \
-ffunction-sections -fdata-sections -std=gnu99 -DSEW=32"
RUNTIME_spike="$RT/crt.S.o.spike $RT/syscalls.c.o.spike $A/common/util.c.o.spike \
$A/common/printf.c.o.spike $A/common/serial.c.o.spike"
LDFLAGS_spike="-static -nostartfiles -lm -nostdlib -T$RT/test.ld -Wl,--gc-sections"

# Kernel flags of the FPGA flavor: those of the measured builds (conv/flat_compaction_exploration/build.py, tools/fpga, the operators and fc
# suites): -O3 -fno-fast-math -ffp-contract=off, no -ffast-math; per-family extras (-fno-unroll-loops, -fno-math-errno) come
# from the slot manifest. The network sources (main, timing) use FLAGS_fpga above (build_fpga.sh, -ffast-math).
KFLAGS_fpga="-march=rv64imafc_zve64f -mabi=lp64 -mno-relax --sysroot=$SYSROOT -resource-dir=$ARA/install/riscv-llvm-fp16only-rt/resource-dir \
-fno-vectorize -fno-slp-vectorize -mllvm -scalable-vectorization=off -mllvm -riscv-v-vector-bits-min=0 \
-mno-implicit-float -mcmodel=medany -O3 -g0 -fno-fast-math -ffp-contract=off -fno-common -fno-builtin-printf \
-ffunction-sections -fdata-sections -DFPGA=1 -std=gnu99 -Wno-unused-command-line-argument -I$A/common"
KFLAGS_spike="$FLAGS_spike"
OBJCOPY="$ARA/install/riscv-llvm/bin/llvm-objcopy"; OBJDUMP="$ARA/install/riscv-llvm/bin/llvm-objdump"; READELF="$ARA/install/riscv-llvm/bin/llvm-readelf"

NET_DEFS="-DALEXNET_MODE_TRAIN -DALEXNET_BATCHSIZE=32 -DALEXNET_STATIC_MAX_BATCH=32 \
-DALEXNET_EPOCHS=1 -DALEXNET_MAX_STEPS=1 -DSKIP_EVAL -DOUT_LAYER=100 \
-DC1_CHANNELS=32 -DC2_CHANNELS=64 -DFC1_LAYER=512 \
-DDROPOUT1=0.25f -DDROPOUT2=0.25f -DDROPOUT_FC=0.5f -DAUGMENT=0 -DE2E_TIMING ${EXTRA_DEFS:-}"
NET_INC="-I$SRC -I$SRC/kernel -I$SRC/lib -Wa,-I$SRC"
O0="-O0 -fno-vectorize -mllvm -scalable-vectorization=off"

compile_all() { # $1 flags, $2 obj dir; sources on stdin
  export CFLAGS_B="$1" OBJ_DIR="$2"; mkdir -p "$2"
  xargs -P 2 -I{} sh -c 'ulimit -v 2000000; "$CC" $CFLAGS_B -c "$1" -o "$OBJ_DIR/$(basename "$1").o"' _ {}
}
export CC
for net in "$@"; do
  for flavor in $FLAVORS; do
    eval "FLAGS=\$FLAGS_$flavor RUNTIME=\$RUNTIME_$flavor LDFLAGS=\$LDFLAGS_$flavor"
    obj="$OUT/obj/$flavor/$net"; rm -rf "$obj"; mkdir -p "$obj"
    if [ "$net" = base ]; then
      find "$SRC/kernel" -maxdepth 1 -name '*.c' ! -name train.c | compile_all "$FLAGS $NET_DEFS $NET_INC" "$obj"
      printf '%s\n' "$SRC/main.c" | compile_all "$FLAGS $NET_DEFS $NET_INC" "$obj"
      printf '%s\n' "$SRC/kernel/train.c" | compile_all "$FLAGS $NET_DEFS $NET_INC $O0" "$obj"
      printf '%s\n' "$SRC/data_cifar100.S" | compile_all "$FLAGS $NET_INC" "$obj"
      { echo "$obj/main.c.o"; ls "$obj"/*.o | grep -v '/main\.c\.o$'; } > "$obj/objects.rsp"
    else
      ver="${net%%_*}"
      E2E_DEFS="-DE2E_TIMING ${EXTRA_DEFS:-}"
      E2E_INC="-I$HERE/nets/$net -I$HERE/common -I$HERE/e2e -I$A/common"
      printf '%s\n' "$HERE/e2e/e2e_main_$ver.c" "$HERE/common/e2e_timing.c" | compile_all "$FLAGS $E2E_DEFS $E2E_INC" "$obj"
      printf '%s\n' "$HERE/e2e/e2e_data.S" | compile_all "$FLAGS -Wa,-I$SRC/kernel -Wa,-I$HERE/ref" "$obj"
      eval "KF=\$KFLAGS_$flavor"; FLAGS="$KF" CC="$CC" python3 "$HERE/build_slots.py" "$net" "$flavor" "$obj"
      { echo "$obj/e2e_main_$ver.c.o"; ls "$obj"/*.o | grep -v "e2e_main_$ver"; ls "$obj"/slots/*.o; } > "$obj/objects.rsp"
    fi
    suffix=$([ "$flavor" = fpga ] && echo elf || echo spike)
    # shellcheck disable=SC2086
    "$CC" $FLAGS -o "$OUT/bin/e2e_${net}_$flavor.$suffix" $RUNTIME @"$obj/objects.rsp" $LDFLAGS
    echo "built $OUT/bin/e2e_${net}_$flavor.$suffix"
    if [ "$flavor" = fpga ]; then
      out="$OUT/bin/e2e_${net}_fpga"
      "$OBJCOPY" -O binary --remove-section=.l2 "$out.elf" "$out.fpga.bin"
      n=$("$OBJDUMP" --mattr=+v,+d -d "$out.elf" |
          grep -cE '\s(fld|fsd|f[a-z]+\.d|fcvt\.[a-z]+\.d|fcvt\.d\.[a-z]+|fmv\.d\.x|fmv\.x\.d)\s' || true)
      [ "$n" = 0 ] || { echo "ERROR: $out.elf has $n double-precision instructions"; exit 1; }
      "$A/common/script/check_int64conv.sh" "$OBJDUMP" "$out.elf"
      end=$( { "$READELF" -S -W "$out.elf"; echo SYMBOLS; "$ARA/install/riscv-llvm/bin/llvm-nm" "$out.elf"; } |
            python3 -c '
import re, sys
sections, syms, part = [], {}, 0
for line in sys.stdin:
    if line.startswith("SYMBOLS"):
        part = 1
    elif part == 0:
        f = re.match(r"\s*\[\s*\d+\]\s+(\S+)\s+(\S+)\s+([0-9a-f]{16})\s+[0-9a-f]+\s+([0-9a-f]+)\s+\S+\s+(\S+)", line)
        if f and "A" in f.group(5):
            sections.append((f.group(1), f.group(2), int(f.group(3), 16), int(f.group(4), 16)))
    elif len(line.split()) == 3:
        a, _, n = line.split(); syms[n] = int(a, 16)
lo, hi = syms["__bss_start"], syms["timer"]
for name, kind, a, size in sections:
    if kind == "NOBITS" and size and not (lo <= a and a + size <= hi):
        sys.exit(f"ERROR: {name} outside the cleared range")
    if kind == "PROGBITS" and name != ".l2" and size and a + size > lo:
        sys.exit(f"ERROR: {name} has contents after __bss_start")
print(max(a + size for _, _, a, size in sections), lo - 0x40000000)')
      read -r end bin_size <<< "$end"
      gap=$((bin_size - $(stat -c %s "$out.fpga.bin")))
      # the .bin ends at the end of .rodata/.sdata; __bss_start follows after at most the 16-byte section alignment
      { [ "$gap" -ge 0 ] && [ "$gap" -lt 16 ]; } || { echo "ERROR: $out.fpga.bin ($gap bytes) does not end at __bss_start"; exit 1; }
      [ "$end" -lt $((0x4E000000)) ] || { echo "ERROR: $out.elf ends at $(printf 0x%X "$end"), past 0x4E000000"; exit 1; }
      echo "IMAGE $net: $(stat -c %s "$out.fpga.bin") bytes, image end $(printf 0x%X "$end") (limit 0x4E000000), md5 $(md5sum "$out.fpga.bin" | cut -d' ' -f1)" | tee -a "$OUT/bin/fpga_images.txt"
    fi
  done
done
