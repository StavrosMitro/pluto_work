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

# Builds the stride-2 NHWC test for Spike, one binary per group
# (kernels/<group>/), with the flags and runtime objects of the Ara apps
# Makefile (same as nchwc/build_spike.sh). fp32 only.
#
#   ./build_spike.sh   -> build/<group>.spike, build/<group>.kernels.dump
#
# Nothing under ~/ara is modified. One compile at a time, 2 GB.
set -eu

HERE="$WORKSPACE/conv/pluto_unroll_flow/resnet18/layer4_0_conv1/fwd/NHWC"
ARA="${ARA:-$HOME/ara}"
A="$ARA/apps"
RT="$A/riscv-tests/benchmarks/common"
export CC="$ARA/install/riscv-llvm/bin/clang"
OBJDUMP="$ARA/install/riscv-llvm/bin/llvm-objdump"
LAYER="-DLC=256 -DLK=512 -DLP=7 -DLQ=7"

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

group_flags() { # $1 = group (l4c1_tk128_pack) -> -DTK -DWPACK
  local g="$1" tk
  tk="${g#*_tk}"; tk="${tk%%_*}"
  case "$g" in *_rsck) echo "-DTK=$tk -DWPACK=0" ;; *) echo "-DTK=$tk -DWPACK=1" ;; esac
}

for kdir in "$WORKSPACE/conv/pluto_unroll_flow/resnet18/layer4_0_conv1/fwd/NHWC/kernels/"*/; do
  group="$(basename "$kdir")"
  obj="$(ws_path "$WORKSPACE/artifacts/conv/nhwc_s2/build/obj/$group")"
  out="$(ws_path "$WORKSPACE/artifacts/conv/nhwc_s2/build/$group")"
  rm -rf "${obj:?}"
  mkdir -p "$obj"
  export CFLAGS_G="$FLAGS -DSEW=32 $LAYER $(group_flags "$group") -I$HERE" OBJ_DIR="$obj"
  find "$WORKSPACE/conv/pluto_unroll_flow/resnet18/layer4_0_conv1/fwd/NHWC/main.c" "$kdir" -name '*.c' |
    xargs -P 1 -I{} sh -c 'ulimit -v 2097152; "$CC" $CFLAGS_G -c "$1" -o "$OBJ_DIR/$(basename "$1" .c).o"' _ {}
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
