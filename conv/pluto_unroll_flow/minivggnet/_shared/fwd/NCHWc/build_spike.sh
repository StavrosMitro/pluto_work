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

# Builds the NCHWc test for Spike, one binary per (layer, B), with the flags
# and runtime objects of the Ara apps Makefile:
#
#   ./build_spike.sh       -> build/<layer>_B<b>_fp32.spike for every kernels/<layer>_B<b>/
#   SEWS="32 16" ./build_spike.sh   also fp16 (conv1_2 only is exact in fp16)
#
# Nothing under ~/ara is modified. At most 2 compiles run at once, each limited
# to 2 GB (the machine has 7 GB). It needs the Spike runtime objects that
# `make bin/<any app>.spike` leaves in ~/ara/apps.
set -eu

HERE="$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHWc"
ARA="${ARA:-$HOME/ara}"
A="$ARA/apps"
RT="$A/riscv-tests/benchmarks/common"
export CC="$ARA/install/riscv-llvm/bin/clang"
OBJDUMP="$ARA/install/riscv-llvm/bin/llvm-objdump"

FLAGS="-march=rv64gcv_zfh_zvfh -mabi=lp64d -mno-relax -fuse-ld=lld \
--sysroot=$ARA/install/riscv-llvm/riscv64-unknown-elf \
-fno-vectorize -mllvm -scalable-vectorization=off -mllvm -riscv-v-vector-bits-min=0 \
-mno-implicit-float -mcmodel=medany -I$A/common -O3 -g -ffast-math -fno-common \
-fno-builtin-printf -Wall -Wextra -Wno-unused-command-line-argument \
-DPREALLOCATE=1 -DSPIKE=1 -I$A/riscv-tests/env -I$RT \
-ffunction-sections -fdata-sections -std=gnu99"
RUNTIME="$RT/crt.S.o.spike $RT/syscalls.c.o.spike $A/common/util.c.o.spike \
$A/common/printf.c.o.spike $A/common/serial.c.o.spike"
LDFLAGS="-static -nostartfiles -lm -nostdlib -T$RT/test.ld -Wl,--gc-sections"

shape() { # $1 = layer -> the -D flags of its shape and reference checksum
  case "$1" in
    conv1_2) echo "-DLC=32 -DLK=32 -DLP=32 -DLQ=32 -DREF_CHECKSUM=-6895" ;;
    conv2_2) echo "-DLC=64 -DLK=64 -DLP=16 -DLQ=16 -DREF_CHECKSUM=-1477" ;;
    *) echo "unknown layer $1" >&2; exit 1 ;;
  esac
}

for sew in ${SEWS:-32}; do
  for kdir in "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/"conv*/fwd/NCHWc/history/register_blocked/B*/; do
    group="$(ws_group "$kdir")"          # conv1_2_B16
    layer="${group%_B*}"
    blk="${group##*_B}"
    obj="$(ws_path "$WORKSPACE/artifacts/conv/nchwc/build/obj/${group}_fp$sew")"
    out="$(ws_path "$WORKSPACE/artifacts/conv/nchwc/build/${group}_fp$sew")"
    rm -rf "${obj:?}"
    mkdir -p "$obj"
    export CFLAGS_SEW="$FLAGS -DSEW=$sew $(shape "$layer") -DBLK=$blk" OBJ_DIR="$obj"
    find "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHWc/main.c" "$kdir" -name '*.c' |
      xargs -P 2 -I{} sh -c 'ulimit -v 2000000; "$CC" $CFLAGS_SEW -c "$1" -o "$OBJ_DIR/$(basename "$1" .c).o"' _ {}
    # The runtime and main.o first: they reach each other with short jumps.
    { ls "$obj"/main.o; ls "$obj"/*.o | grep -v '/main\.o$'; } > "$obj/objects.rsp"
    # shellcheck disable=SC2086
    "$CC" $FLAGS -o "$out.spike" $RUNTIME @"$obj/objects.rsp" $LDFLAGS
    : > "$out.kernels.dump"
    for o in "$obj"/p_*.o; do
      "$OBJDUMP" --mattr=+v -d --no-show-raw-insn "$o" >> "$out.kernels.dump"
    done
    echo "built $out.spike from $(ls "$obj"/*.o | wc -l) objects"
  done
done
