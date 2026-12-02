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

# Builds the convolution tests for the FPGA (Cheshire + CVA6 + Ara on the
# ZCU102), fp32, as flat binaries linked at 0x40000000 (run_in_Fpga.md):
#
#   ./build_fpga.sh     -> bin/<name>.fpga.bin (+ .elf), bin/md5sums.txt
#   ./build_fpga.sh flat_conv1_2  -> rebuild only the named target(s)
#   Default flat/NCHW builds use frozen 200-kernel selections. Explicit full
#   target names remain available; full source tables are never overwritten.
#
#   flat_conv1_2        stream layout, conv1_2 (dse/: 397 Pluto + 71 script kernels)
#   nchw_conv1_2        classic NCHW, conv1_2 (nchw/: 695 Pluto + 223 script kernels)
#   nchwc_<layer>_B<b>  NCHWc, one binary per (layer, B) (nchwc/kernels/<layer>_B<b>/)
#
# The hardware (cva6_patched, the 2026-10 bitstreams): CVA6 has scalar F but
# NO D (CVA6ConfigRVD = 0); the FPUS bitstreams have an FP32-only vector FPU
# (FPUSupportSingle). So the code is built without D: -march=rv64imafc_zve64f
# (scalar F, vector up to e64 integer / e32 float; nothing for fp16), ABI lp64,
# with the no-D runtime, compiler-rt and libm that ~/ara/apps keeps for its
# .fpga16 flavour (common/*.o.fpga16, riscv-llvm-fp16only-rt, lib/rv64imac/lp64).
# The plain .fpga flavour (lp64d) would trap on the fsd/fld that save the FP
# registers in main. printf goes to the DDR console at 0x50002000, main's
# return value to the sentinel 0x5FFFF010; linker script fpga/link.fpga.ld.
# Nothing under ~/ara is modified. One binary runs on every bitstream: the
# linker script does not depend on the lanes.
# At most 2 compiles at once, 2 GB each (the machine has 7 GB).
set -eu

HERE="$WORKSPACE/tools/fpga"
CONV="$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared"
ARA="${ARA:-$HOME/ara}"
A="$ARA/apps"
export CC="$ARA/install/riscv-llvm/bin/clang"
OBJCOPY="$ARA/install/riscv-llvm/bin/llvm-objcopy"
SEW="${SEW:-32}"
REQUESTED=("$@")
AVAILABLE="flat_conv1_2 flat_conv1_2_200 nchw_conv1_2 nchw_conv1_2_200 flat_conv2_2_100 nchw_conv2_2_100 nchwc_diag"
for kdir in "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/"conv*/fwd/NCHWc/history/register_blocked/B*/; do
  AVAILABLE="$AVAILABLE nchwc_$(ws_group "$kdir")"
done
if [ "${1:-}" = --list-targets ]; then
  printf '%s\n' $AVAILABLE
  exit 0
fi
if [ "${1:-}" = --check-paths ]; then
  for layout in FLAT NCHW NCHWc; do
    test -f "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/$layout/main.c"
  done
  python3 "$HERE/select_measurements.py" --check
  printf 'Canonical FPGA source paths and frozen selections: PASS\n'
  exit 0
fi
for requested in "${REQUESTED[@]}"; do
  case " $AVAILABLE " in
    *" $requested "*) ;;
    *) echo "unknown target: $requested (available: $AVAILABLE)" >&2; exit 2 ;;
  esac
done

SYSROOT="$ARA/install/riscv-llvm/riscv64-unknown-elf"
FLAGS="-march=rv64imafc_zve64f -mabi=lp64 -mno-relax -fuse-ld=lld \
--sysroot=$SYSROOT -resource-dir=$ARA/install/riscv-llvm-fp16only-rt/resource-dir \
-L$SYSROOT/lib/rv64imac/lp64 \
-fno-vectorize -mllvm -scalable-vectorization=off -mllvm -riscv-v-vector-bits-min=0 \
-mno-implicit-float -mcmodel=medany -I$A/common -O3 -g -ffast-math -fno-common \
-fno-builtin-printf -Wall -Wextra -Wno-unused-command-line-argument \
-DFPGA=1 -ffunction-sections -fdata-sections -std=gnu99 -DSEW=$SEW"
RUNTIME="$A/common/crt0.S.o.fpga16 $A/common/printf.c.o.fpga16 $A/common/string.c.o.fpga16 \
$A/common/serial.c.o.fpga16 $A/common/util.c.o.fpga16"
# fpga/link.fpga.ld: ~/ara/apps/common/link.fpga.ld with the stack moved 1 MB
# below the sentinel (see the comment in it).
LDFLAGS="-static -nostartfiles $SYSROOT/lib/rv64imac/lp64/libm.a -Wl,--gc-sections -T$WORKSPACE/tools/fpga/link.fpga.ld"

mkdir -p "$WORKSPACE/experiments/fpga/bin" "$WORKSPACE/experiments/fpga/obj"

build() { # $1 = name, $2 = extra -D flags, $3.. = source files and folders
  local name="$1" defs="$2"; shift 2
  if [ "${#REQUESTED[@]}" -eq 0 ]; then
    case "$name" in flat_conv1_2|nchw_conv1_2) return 0 ;; esac
  fi
  if [ "${#REQUESTED[@]}" -gt 0 ]; then
    local selected=0 requested
    for requested in "${REQUESTED[@]}"; do
      [ "$requested" != "$name" ] || selected=1
    done
    [ "$selected" = 1 ] || return 0
  fi
  local obj="$(ws_path "$WORKSPACE/experiments/fpga/obj/$name")"
  rm -rf "${obj:?}"; mkdir -p "$obj"
  export CFLAGS_B="$FLAGS $defs" OBJ_DIR="$obj"
  find "$@" -maxdepth 1 -name '*.c' |
    xargs -P 2 -I{} sh -c 'ulimit -v 2000000; "$CC" $CFLAGS_B -c "$1" -o "$OBJ_DIR/$(basename "$1" .c).o"' _ {}
  # The runtime and main.o first: they reach each other with short jumps.
  [ -e "$obj/main.o" ] || mv "$obj"/*.o "$obj/main.o"
  { ls "$obj"/main.o; ls "$obj"/*.o | grep -v '/main\.o$' || true; } > "$obj/objects.rsp"
  # shellcheck disable=SC2086
  "$CC" $FLAGS -o "$(ws_path "$WORKSPACE/experiments/fpga/bin/$name.elf")" $RUNTIME @"$obj/objects.rsp" $LDFLAGS
  "$OBJCOPY" -O binary "$(ws_path "$WORKSPACE/experiments/fpga/bin/$name.elf")" "$(ws_path "$WORKSPACE/experiments/fpga/bin/$name.fpga.bin")"
  echo "built bin/$name.fpga.bin ($(stat -c %s "$(ws_path "$WORKSPACE/experiments/fpga/bin/$name.fpga.bin")") bytes, $(ls "$obj"/*.o | wc -l) objects)"
}

D="$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/FLAT"
build flat_conv1_2 "" "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/FLAT/main.c" "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/FLAT/kernels.c" "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/FLAT/kernels_pluto.c" "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/FLAT/kernels" "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/FLAT/kernels_pluto"
N="$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHW"
build nchw_conv1_2 "" "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHW/main.c" "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHW/kernels.c" "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHW/kernels_pluto.c" "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHW/kernels" "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHW/kernels_pluto"
if [ "${#REQUESTED[@]}" -eq 0 ] || [[ " ${REQUESTED[*]} " == *"_200 "* ]]; then
  python3 "$WORKSPACE/tools/fpga/select_measurements.py" --check
  for family in flat nchw; do
    case "$family" in flat) source_dir="$D" ;; nchw) source_dir="$N" ;; esac
    selection_dir="$(ws_path "$WORKSPACE/experiments/fpga/selections/${family}_200")"
    selected_sources=()
    while IFS= read -r selected_source; do
      selected_sources+=("$(ws_path "$WORKSPACE/conv/minivggnet/_shared/$selected_source")")
    done < "$selection_dir/sources.txt"
    build "${family}_conv1_2_200" "-I$source_dir" "$source_dir/main.c" \
      "$selection_dir/kernels.c" "$selection_dir/kernels_pluto.c" "${selected_sources[@]}"
  done
fi
for family in flat nchw; do
  layer_dir="$(ws_path "$WORKSPACE/experiments/pluto_unroll_flow/fpga/layers/conv2_2/$family")"
  if [ -f "$layer_dir/manifest.json" ]; then
    if [ "${#REQUESTED[@]}" -eq 0 ] || [[ " ${REQUESTED[*]} " == *" ${family}_conv2_2_100 "* ]]; then
      python3 - "$WORKSPACE/experiments/pluto_unroll_flow/fpga/layers/conv2_2" "$family" <<'VALIDATE_HOST'
import hashlib,json,pathlib,sys
root=pathlib.Path(sys.argv[1]);family=sys.argv[2]
manifest=root/family/'manifest.json'
checks=json.loads((root/'host_validation.json').read_text())['checks']
assert {r['vlen'] for r in checks if r['family']==family and r['passed']==100 and r['datasets']==2 and r['manifest_sha256']==hashlib.sha256(manifest.read_bytes()).hexdigest()} == {128,8192}
VALIDATE_HOST
    fi
    build "${family}_conv2_2_100" "-I$layer_dir" "$layer_dir/main.c" \
      "$layer_dir/kernels.c" "$layer_dir/kernels_pluto.c" "$layer_dir/kernels"
  fi
done
C="$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHWc"
for kdir in "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/"conv*/fwd/NCHWc/history/register_blocked/B*/; do
  group="$(ws_group "$kdir")"; layer="${group%_B*}"; blk="${group##*_B}"
  case "$layer" in
    conv1_2) shape="-DLC=32 -DLK=32 -DLP=32 -DLQ=32 -DREF_CHECKSUM=-6895" ;;
    conv2_2) shape="-DLC=64 -DLK=64 -DLP=16 -DLQ=16 -DREF_CHECKSUM=-1477" ;;
  esac
  build "nchwc_$group" "$shape -DBLK=$blk" "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHWc/main.c" "$kdir"
done
# NCHWc diagnosis (nchwc/diag/diag.c): single vector operations, every LMUL and vl.
build nchwc_diag "" "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHWc/diag/diag.c"
# No double-precision instruction may be in a binary (the hardware has no D).
for e in "$WORKSPACE/experiments/fpga/bin/"*.elf; do
  n=$("$ARA/install/riscv-llvm/bin/llvm-objdump" --mattr=+v,+d -d "$e" |
      grep -cE '\s(fld|fsd|f[a-z]+\.d|fcvt\.[a-z]+\.d|fcvt\.d\.[a-z]+|fmv\.d\.x|fmv\.x\.d)\s' || true)
  [ "$n" = 0 ] || { echo "ERROR: $e has $n double-precision instructions"; exit 1; }
done
echo "no double-precision instruction in any binary"
( cd "$WORKSPACE/experiments/fpga/bin" && md5sum ./*.fpga.bin > md5sums.txt )
cat "$WORKSPACE/artifacts/conv/fpga/bin/md5sums.txt"
