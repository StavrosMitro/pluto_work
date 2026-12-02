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

# Builds the stride-2 NHWC tests for the FPGA, one binary per group
# (kernels/<group>/), with the flags, runtime and linker script of
# fpga/build_fpga.sh (no D extension: rv64imafc_zve64f, lp64, the .fpga16
# runtime objects; printf to the DDR console, return value to the sentinel).
# On the board NUM_DATA = 1: dataset 0, reference from ref_data0.h.
#
#   ./build_fpga.sh            -> build/fpga/nhwc_s2_<group>.fpga.bin (+ .elf), build/fpga/md5sums.txt
#   ./build_fpga.sh <group>... only those groups
#
# Nothing under ~/ara or fpga/ is modified. One compile at a time, 2 GB.
set -eu

HERE="$WORKSPACE/conv/pluto_unroll_flow/resnet18/layer4_0_conv1/fwd/NHWC"
FPGA="$WORKSPACE/tools/fpga"
ARA="${ARA:-$HOME/ara}"
A="$ARA/apps"
export CC="$ARA/install/riscv-llvm/bin/clang"
OBJCOPY="$ARA/install/riscv-llvm/bin/llvm-objcopy"
LAYER="-DLC=256 -DLK=512 -DLP=7 -DLQ=7"

SYSROOT="$ARA/install/riscv-llvm/riscv64-unknown-elf"
FLAGS="-march=rv64imafc_zve64f -mabi=lp64 -mno-relax -fuse-ld=lld \
--sysroot=$SYSROOT -resource-dir=$ARA/install/riscv-llvm-fp16only-rt/resource-dir \
-L$SYSROOT/lib/rv64imac/lp64 \
-fno-vectorize -mllvm -scalable-vectorization=off -mllvm -riscv-v-vector-bits-min=0 \
-mno-implicit-float -mcmodel=medany -I$A/common -O3 -g -ffast-math -fno-common \
-fno-builtin-printf -Wall -Wextra -Wno-unused-command-line-argument \
-DFPGA=1 -ffunction-sections -fdata-sections -std=gnu99 -DSEW=32"
RUNTIME="$A/common/crt0.S.o.fpga16 $A/common/printf.c.o.fpga16 $A/common/string.c.o.fpga16 \
$A/common/serial.c.o.fpga16 $A/common/util.c.o.fpga16"
LDFLAGS="-static -nostartfiles $SYSROOT/lib/rv64imac/lp64/libm.a -Wl,--gc-sections -T$WORKSPACE/tools/fpga/link.fpga.ld"

group_flags() { # $1 = group (l4c1_tk128_pack) -> -DTK -DWPACK
  local g="$1" tk
  tk="${g#*_tk}"; tk="${tk%%_*}"
  case "$g" in *_rsck) echo "-DTK=$tk -DWPACK=0" ;; *) echo "-DTK=$tk -DWPACK=1" ;; esac
}

groups=("$@")
if [ "${#groups[@]}" -eq 0 ]; then
  for kdir in "$WORKSPACE/conv/pluto_unroll_flow/resnet18/layer4_0_conv1/fwd/NHWC/kernels/"*/; do groups+=("$(basename "$kdir")"); done
fi
mkdir -p "$WORKSPACE/artifacts/conv/nhwc_s2/build/fpga/smoke"
for group in "${groups[@]}"; do
  kdir="$(ws_path "$WORKSPACE/conv/pluto_unroll_flow/resnet18/layer4_0_conv1/fwd/NHWC/kernels/$group")"
  [ -d "$kdir" ] || { echo "unknown group $group" >&2; exit 2; }
  name="nhwc_s2_$group"
  obj="$(ws_path "$WORKSPACE/artifacts/conv/nhwc_s2/build/obj_fpga/$group")"
  rm -rf "${obj:?}"
  mkdir -p "$obj"
  export CFLAGS_G="$FLAGS $LAYER $(group_flags "$group") -I$HERE" OBJ_DIR="$obj"
  find "$WORKSPACE/conv/pluto_unroll_flow/resnet18/layer4_0_conv1/fwd/NHWC/main.c" "$kdir" -name '*.c' |
    xargs -P 1 -I{} sh -c 'ulimit -v 2097152; "$CC" $CFLAGS_G -c "$1" -o "$OBJ_DIR/$(basename "$1" .c).o"' _ {}
  # The runtime and main.o first: they reach each other with short jumps.
  { ls "$obj"/main.o; ls "$obj"/*.o | grep -v '/main\.o$'; } > "$obj/objects.rsp"
  # shellcheck disable=SC2086
  "$CC" $FLAGS -o "$(ws_path "$WORKSPACE/artifacts/conv/nhwc_s2/build/fpga/$name.elf")" $RUNTIME @"$obj/objects.rsp" $LDFLAGS
  "$OBJCOPY" -O binary "$(ws_path "$WORKSPACE/artifacts/conv/nhwc_s2/build/fpga/$name.elf")" "$(ws_path "$WORKSPACE/artifacts/conv/nhwc_s2/build/fpga/$name.fpga.bin")"
  echo "built build/fpga/$name.fpga.bin ($(stat -c %s "$(ws_path "$WORKSPACE/artifacts/conv/nhwc_s2/build/fpga/$name.fpga.bin")") bytes, $(ls "$obj"/*.o | wc -l) objects)"
  # A short first board run: reuse main and the first m1 kernel object, but
  # link a one-entry table. The full group images above retain all 16 cases.
  smoke_kernel=$(python3 - "$kdir/table.c" "$obj/smoke_table.c" <<'PY'
import pathlib,re,sys
text=pathlib.Path(sys.argv[1]).read_text()
fn=re.search(r'^void (\w+)\(void\);',text,re.M)[1]
entry=next(line for line in text.splitlines() if re.search(r'\{"[^"]+", '+fn+r',',line))
pathlib.Path(sys.argv[2]).write_text('#include "dse.h"\nvoid '+fn+'(void);\nconst dse_kernel_t dse_kernels[] = {\n'+entry+'\n};\nconst int dse_num_kernels = 1;\n')
print(fn.removeprefix('dse_'))
PY
)
  # shellcheck disable=SC2086
  ( ulimit -v 2097152; "$CC" $CFLAGS_G -c "$obj/smoke_table.c" -o "$obj/smoke_table.o" )
  # shellcheck disable=SC2086
  "$CC" $FLAGS -o "$(ws_path "$WORKSPACE/artifacts/conv/nhwc_s2/build/fpga/smoke/${name}_smoke.elf")" $RUNTIME "$obj/main.o" "$obj/$smoke_kernel.o" "$obj/smoke_table.o" $LDFLAGS
  "$OBJCOPY" -O binary "$(ws_path "$WORKSPACE/artifacts/conv/nhwc_s2/build/fpga/smoke/${name}_smoke.elf")" "$(ws_path "$WORKSPACE/artifacts/conv/nhwc_s2/build/fpga/smoke/${name}_smoke.fpga.bin")"
  echo "built build/fpga/smoke/${name}_smoke.fpga.bin (one m1 ld kernel)"
done
( cd "$WORKSPACE/artifacts/conv/nhwc_s2/build/fpga" && md5sum ./*.fpga.bin > md5sums.txt )
( cd "$WORKSPACE/artifacts/conv/nhwc_s2/build/fpga/smoke" && md5sum ./*.fpga.bin > md5sums.txt )
