#!/usr/bin/env bash

# Locate the canonical workspace and resolve split source/build resources.
WORKSPACE="$(dirname "$(readlink -f "$0")")"
while [ ! -f "$WORKSPACE/.workspace-root" ] && [ ! -d "$WORKSPACE/.git" ]; do
  [ "$WORKSPACE" != / ] || exit 1
  WORKSPACE="$(dirname "$WORKSPACE")"
done
ws_path() { python3 "$WORKSPACE/lib/workspace_paths.py" path "$1"; }
ws_group() { python3 "$WORKSPACE/lib/workspace_paths.py" group "$1"; }
export WORKSPACE
export -f ws_path ws_group 2>/dev/null || true

# Builds the MiniVGGNet networks of vggnet_fwd (nets/<layout>_<tag>, made by
# make_nets.py) for the FPGA and for Spike:
#
#   ./build.sh                 -> bin/vgg_<net>.{elf,fpga.bin} and bin/vgg_<net>.spike, every net
#   ./build.sh flat_L4_V2048   -> only the named net(s)
#   FLAVORS=fpga ./build.sh    -> one flavor only (fpga, spike)
#
# The FPGA flavor uses exactly the compiler, flags, no-D runtime and linker
# script of fpga/build_fpga.sh, which built the isolated kernel measurements.
# The Spike flavor uses the flags of dse/build_spike.sh. The kernel sources
# are compiled with those flags alone (-DSEW=32, as in the isolated builds);
# the network sources and the glue get the vggnet defines below. train.c is
# -O0, as in the apps Makefile's vggnet Spike build (its inline asm declares no
# clobbers; at -O3 the SGD update crashed); main.c is -O3.
#
# After each FPGA link: no double-precision instruction, no int64<->float
# conversion (check_int64conv.sh), image below the 0x4E000000 staging window,
# .bss entirely in the range main() clears, kernel copies byte-identical to
# the measured sources.
# Nothing under ~/ara is modified. At most 2 compiles at once, 2 GB each.
set -eu

HERE="$WORKSPACE/networks/pluto_unroll_flow/minivggnet"
CONV="$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared"
ARA="${ARA:-$HOME/ara}"
A="$ARA/apps"
export CC="$ARA/install/riscv-llvm/bin/clang"
OBJCOPY="$ARA/install/riscv-llvm/bin/llvm-objcopy"
OBJDUMP="$ARA/install/riscv-llvm/bin/llvm-objdump"
READELF="$ARA/install/riscv-llvm/bin/llvm-readelf"
SRC="$WORKSPACE/networks/pluto_unroll_flow/minivggnet/src"
FLAVORS="${FLAVORS:-fpga spike}"

# fpga/build_fpga.sh, unchanged.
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

# dse/build_spike.sh, unchanged.
RT="$A/riscv-tests/benchmarks/common"
FLAGS_spike="-march=rv64gcv_zfh_zvfh -mabi=lp64d -mno-relax -fuse-ld=lld \
--sysroot=$ARA/install/riscv-llvm/riscv64-unknown-elf \
-fno-vectorize -mllvm -scalable-vectorization=off -mllvm -riscv-v-vector-bits-min=0 \
-mno-implicit-float -mcmodel=medany -I$A/common -O3 -g -ffast-math -fno-common \
-fno-builtin-printf -Wall -Wextra -Wno-unused-command-line-argument \
-DPREALLOCATE=1 -DSPIKE=1 -I$A/riscv-tests/env -I$RT \
-ffunction-sections -fdata-sections -std=gnu99 -DSEW=32"
RUNTIME_spike="$RT/crt.S.o.spike $RT/syscalls.c.o.spike $A/common/util.c.o.spike \
$A/common/printf.c.o.spike $A/common/serial.c.o.spike"
LDFLAGS_spike="-static -nostartfiles -lm -nostdlib -T$RT/test.ld -Wl,--gc-sections"

# The vggnet build: full variant, training, batch 2, one step, no eval passes.
# The whole step (forward, backward, SGD) is compiled; the forward cycles are
# printed right after the step's forward (kernel/train.c).
NET_DEFS="-DALEXNET_MODE_TRAIN -DALEXNET_BATCHSIZE=2 -DALEXNET_STATIC_MAX_BATCH=2 \
-DALEXNET_EPOCHS=1 -DALEXNET_MAX_STEPS=1 -DSKIP_EVAL -DOUT_LAYER=100 \
-DC1_CHANNELS=32 -DC2_CHANNELS=64 -DFC1_LAYER=512 \
-DDROPOUT1=0.25f -DDROPOUT2=0.25f -DDROPOUT_FC=0.5f -DAUGMENT=1"
NET_INC="-I$SRC -I$WORKSPACE/networks/pluto_unroll_flow/minivggnet/src/kernel -I$WORKSPACE/networks/pluto_unroll_flow/minivggnet/src/lib -Wa,-I$SRC"
O0="-O0 -fno-vectorize -mllvm -scalable-vectorization=off"

if [ "$#" -gt 0 ]; then NETS="$*"; else NETS="$(cd "$WORKSPACE/networks/pluto_unroll_flow/minivggnet/nets" && ls)"; fi
for net in $NETS; do
  [ -d "$(ws_path "$WORKSPACE/networks/pluto_unroll_flow/minivggnet/nets/$net")" ] || { echo "unknown net: $net (run make_nets.py)" >&2; exit 2; }
done
mkdir -p "$WORKSPACE/artifacts/conv/vggnet_fwd/bin" "$WORKSPACE/artifacts/conv/vggnet_fwd/build"

# $1 = flags, $2 = object directory, then "source" lines on stdin; at most 2 at once.
compile_all() {
  export CFLAGS_B="$1" OBJ_DIR="$2"
  mkdir -p "$2"
  xargs -P 2 -I{} sh -c 'ulimit -v 2000000; "$CC" $CFLAGS_B -c "$1" -o "$OBJ_DIR/$(basename "$1").o"' _ {}
}

for flavor in $FLAVORS; do
  eval "FLAGS=\$FLAGS_$flavor RUNTIME=\$RUNTIME_$flavor LDFLAGS=\$LDFLAGS_$flavor"
  # The network sources are the same for every net: compiled once per flavor.
  sobj="$(ws_path "$WORKSPACE/artifacts/conv/vggnet_fwd/build/$flavor/src")"
  rm -rf "${sobj:?}"
  find "$WORKSPACE/networks/pluto_unroll_flow/minivggnet/src/kernel" -maxdepth 1 -name '*.c' ! -name train.c | compile_all "$FLAGS $NET_DEFS $NET_INC" "$sobj"
  # main.c at -O3 like the rest: its He init of the 2.2M weights (logf from the
  # soft-float libm) took ~12 min at -O0 on the board, before the forward.
  printf '%s\n' "$WORKSPACE/networks/pluto_unroll_flow/minivggnet/src/main.c" | compile_all "$FLAGS $NET_DEFS $NET_INC" "$sobj"
  printf '%s\n' "$WORKSPACE/networks/pluto_unroll_flow/minivggnet/src/kernel/train.c" | compile_all "$FLAGS $NET_DEFS $NET_INC $O0" "$sobj"
  printf '%s\n' "$WORKSPACE/networks/pluto_unroll_flow/minivggnet/src/data_cifar100.S" | compile_all "$FLAGS $NET_INC" "$sobj"
  for net in $NETS; do
    nobj="$(ws_path "$WORKSPACE/artifacts/conv/vggnet_fwd/build/$flavor/$net")"
    rm -rf "${nobj:?}"
    for ldir in "$(ws_path "$WORKSPACE/networks/pluto_unroll_flow/minivggnet/nets/$net")"/fwd/*/; do
      layer="$(basename "$ldir")"
      # One object directory per layer: both layers may use the same kernel name.
      find "$ldir/kernels" -name '*.c' | compile_all "$FLAGS" "$nobj/$layer"
      ( ulimit -v 2000000; "$CC" $FLAGS $NET_DEFS -I"$WORKSPACE/networks/pluto_unroll_flow/minivggnet/src/kernel" -I"$WORKSPACE/networks/pluto_unroll_flow/minivggnet/glue" \
          -c "$ldir/glue.c" -o "$nobj/$layer/glue.c.o" )
    done
    # Runtime first, then main.o, as in fpga/build_fpga.sh.
    { echo "$sobj/main.c.o"; ls "$sobj"/*.o | grep -v '/main\.c\.o$'; ls "$nobj"/*/*.o; } > "$nobj/objects.rsp"
    if [ "$flavor" = fpga ]; then
      out="$(ws_path "$WORKSPACE/artifacts/conv/vggnet_fwd/bin/vgg_$net")"
      # shellcheck disable=SC2086
      "$CC" $FLAGS -o "$out.elf" $RUNTIME @"$nobj/objects.rsp" $LDFLAGS
      # Without .l2 the .bin stops at .rodata/.sdata, before the ~128 MB of
      # .bss that main() clears itself (#ifdef FPGA); the ELF layout is unchanged.
      "$OBJCOPY" -O binary --remove-section=.l2 "$out.elf" "$out.fpga.bin"
      n=$("$OBJDUMP" --mattr=+v,+d -d "$out.elf" |
          grep -cE '\s(fld|fsd|f[a-z]+\.d|fcvt\.[a-z]+\.d|fcvt\.d\.[a-z]+|fmv\.d\.x|fmv\.x\.d)\s' || true)
      [ "$n" = 0 ] || { echo "ERROR: $out.elf has $n double-precision instructions"; exit 1; }
      "$A/common/script/check_int64conv.sh" "$OBJDUMP" "$out.elf"
      # End of the highest allocated section (.bss included): must stay below
      # the deploy staging window and the console mailbox at 0x50000000.
      # Also: every NOBITS section lies in [__bss_start, timer), the range
      # main() clears, and the .bin ends exactly at __bss_start.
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
      [ "$(stat -c %s "$out.fpga.bin")" = "$bin_size" ] || { echo "ERROR: $out.fpga.bin does not end at __bss_start"; exit 1; }
      [ "$end" -lt $((0x4E000000)) ] || { echo "ERROR: $out.elf ends at $(printf 0x%X "$end"), past 0x4E000000"; exit 1; }
      echo "built bin/vgg_$net.fpga.bin ($(stat -c %s "$out.fpga.bin") bytes, image end $(printf 0x%X "$end"))"
    else
      # shellcheck disable=SC2086
      "$CC" $FLAGS -o "$(ws_path "$WORKSPACE/artifacts/conv/vggnet_fwd/bin/vgg_$net.spike")" $RUNTIME @"$nobj/objects.rsp" $LDFLAGS
      echo "built bin/vgg_$net.spike"
    fi
  done
done

python3 - "$HERE" <<'CHECK_SOURCES'
import hashlib, json, pathlib, sys
here = pathlib.Path(sys.argv[1]); conv = here.parent
for e in json.loads((here / "selection.json").read_text()):
    for layer, l in e["layers"].items():
        for path in (conv / l["source"], here / l["copy"]):
            assert hashlib.sha256(path.read_bytes()).hexdigest() == l["source_sha256"], path
print("kernel copies byte-identical to the measured sources")
CHECK_SOURCES
if [ -n "$(ls "$WORKSPACE/artifacts/conv/vggnet_fwd/bin/"*.fpga.bin 2>/dev/null)" ]; then
  ( cd "$WORKSPACE/artifacts/conv/vggnet_fwd/bin" && md5sum ./*.fpga.bin > md5sums.txt )
fi
