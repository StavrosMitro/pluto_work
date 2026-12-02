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

# Builds and runs the test of the simplest RVV fc1 kernels on Spike, with the
# flags and runtime objects of the Ara apps Makefile (as conv/nhwc_s2).
#
#   ./build_spike.sh [VLEN...]   (default 256 1024 4096)
#   -> build/fc_simple.spike, build/fc_simple.kernels.dump, build/logs/v<VLEN>.log
#
# Nothing under ~/ara is modified. One compile at a time, 2 GB.
set -eu

HERE="$WORKSPACE/fc/tilemind_flow/minivggnet/_shared/simple"
FC="$WORKSPACE/fc/tilemind_flow/minivggnet/_shared"
ARA="${ARA:-$HOME/ara}"
A="$ARA/apps"
RT="$A/riscv-tests/benchmarks/common"
CC="$ARA/install/riscv-llvm/bin/clang"
OBJDUMP="$ARA/install/riscv-llvm/bin/llvm-objdump"
SPIKE="${SPIKE:-$ARA/install/riscv-isa-sim/bin/spike}"

FLAGS="-march=rv64gcv_zfh_zvfh -mabi=lp64d -mno-relax -fuse-ld=lld \
--sysroot=$ARA/install/riscv-llvm/riscv64-unknown-elf \
-fno-vectorize -mllvm -scalable-vectorization=off -mllvm -riscv-v-vector-bits-min=0 \
-mno-implicit-float -mcmodel=medany -I$A/common -O3 -g -ffast-math -fno-common \
-fno-builtin-printf -Wall -Wextra -Wno-unused-command-line-argument \
-DPREALLOCATE=1 -DSPIKE=1 -I$A/riscv-tests/env -I$RT -I$HERE \
-ffunction-sections -fdata-sections -std=gnu99"
RUNTIME="$RT/crt.S.o.spike $RT/syscalls.c.o.spike $A/common/util.c.o.spike \
$A/common/printf.c.o.spike $A/common/serial.c.o.spike"
LDFLAGS="-static -nostartfiles -lm -nostdlib -T$RT/test.ld -Wl,--gc-sections"

obj="$WORKSPACE/artifacts/fc/simple/build/obj"
rm -rf "$obj"; mkdir -p "$obj" "$WORKSPACE/artifacts/fc/simple/build/logs"
for src in "$WORKSPACE/fc/tilemind_flow/minivggnet/_shared/simple/main.c" "$WORKSPACE/fc/tilemind_flow/minivggnet/fc1/fwd/implementations/fwd_auto_pet/rvv_simple.c" "$WORKSPACE/fc/tilemind_flow/minivggnet/fc1/fwd/implementations/fwd_auto_rar/rvv_simple.c" \
           "$WORKSPACE/fc/tilemind_flow/minivggnet/fc1/dWeights/implementations/dw_auto_pet/rvv_simple.c" "$WORKSPACE/fc/tilemind_flow/minivggnet/fc1/dWeights/implementations/dw_auto_rar/rvv_simple.c"; do
  name="$(basename "$(dirname "$src")")"; [ "$(basename "$src")" = main.c ] && name=main
  # shellcheck disable=SC2086
  ( ulimit -v 2097152; "$CC" $FLAGS -c "$src" -o "$obj/$name.o" )
done
# shellcheck disable=SC2086
"$CC" $FLAGS -o "$WORKSPACE/artifacts/fc/simple/build/fc_simple.spike" $RUNTIME "$obj/main.o" "$obj"/f*.o "$obj"/d*.o $LDFLAGS
"$OBJDUMP" --mattr=+v -d --no-show-raw-insn "$obj"/f*.o "$obj"/d*.o > "$WORKSPACE/artifacts/fc/simple/build/fc_simple.kernels.dump"
echo "built build/fc_simple.spike"

for vlen in ${*:-256 1024 4096}; do
  ( ulimit -v 2097152; timeout 1800 "$SPIKE" --isa=rv64gcv_zfh --varch=vlen:$vlen,elen:64 \
      "$WORKSPACE/artifacts/fc/simple/build/fc_simple.spike" > "$(ws_path "$WORKSPACE/artifacts/fc/simple/build/logs/v$vlen.log")" 2>&1; echo "VLEN $vlen exit $?" )
  grep -E "PASS|FAIL|mismatch" "$(ws_path "$WORKSPACE/artifacts/fc/simple/build/logs/v$vlen.log")"
done
