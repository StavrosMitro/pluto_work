#!/usr/bin/env bash
# Builds the classic NCHW test for Spike with the flags and runtime objects of the Ara
# apps Makefile, once per element type:
#
#   ./build_spike.sh                -> build/dse_fp32.spike
#   SEWS="32 16" ./build_spike.sh   -> also build/dse_fp16.spike
#
# Sources: main.c, the two tables (kernels_pluto.c, kernels.c) and every
# kernels_pluto/*.c and kernels/*.c.
# Nothing under ~/ara is modified. At most 2 compiles run at once, each
# limited to 2 GB (the machine has 7 GB). It needs the Spike runtime objects that
# `make bin/<any app>.spike` leaves in ~/ara/apps.
set -eu

HERE="$(cd "$(dirname "$0")" && pwd)"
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

for sew in ${SEWS:-32}; do   # fp16: SEWS="32 16"
    obj="$HERE/build/fp$sew"
    out="$HERE/build/dse_fp$sew"
    rm -rf "${obj:?}"
    mkdir -p "$obj"
    export CFLAGS_SEW="$FLAGS -DSEW=$sew" OBJ_DIR="$obj"
    # One object per source file, compiled in parallel.
    find "$HERE/main.c" "$HERE/kernels.c" "$HERE/kernels_pluto.c" \
         "$HERE/kernels" "$HERE/kernels_pluto" -name '*.c' |
        xargs -P 2 -I{} sh -c 'ulimit -v 2000000; "$CC" $CFLAGS_SEW -c "$1" -o "$OBJ_DIR/$(basename "$1" .c).o"' _ {}
    # The link line is long: pass the objects through a response file. The
    # runtime goes first: its startup code reaches _init and handle_trap with
    # a short jump, which the megabytes of kernels would otherwise push out
    # of range.
    # main.o right after the runtime too: it calls printf with a short jump.
    { ls "$obj"/main.o; ls "$obj"/*.o | grep -v '/main\.o$'; } > "$obj/objects.rsp"
    # shellcheck disable=SC2086
    "$CC" $FLAGS -o "$out.spike" $RUNTIME @"$obj/objects.rsp" $LDFLAGS
    # Disassembly of every kernel, for comparing their machine code.
    : > "$out.kernels.dump"
    for o in "$obj"/p_*.o "$obj"/g_*.o; do
        [ -e "$o" ] && "$OBJDUMP" --mattr=+v -d --no-show-raw-insn "$o" >> "$out.kernels.dump"
    done
    echo "built $out.spike from $(ls "$obj"/*.o | wc -l) objects"
done
