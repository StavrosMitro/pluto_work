#!/bin/bash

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

# Builds the private Pluto with the v3 tile-size model into ./bin.
# Compiles ONE file (src/tile_size_selection_model.cpp + src/tss_v3.h) and links
# it with the stock objects/archives of ~/pluto, which is not modified.
set -e
HERE="$WORKSPACE/tools/pluto_tss"
B=/home/stavros/pluto
OUT=$WORKSPACE/artifacts/tss/bin
mkdir -p "$OUT"
ulimit -v 2097152
g++ -std=c++17 -g -O2 -DHAVE_CONFIG_H -DLIB_PLUTO -DSCOPLIB_INT_T_IS_LONGLONG -DCLOOG_INT_GMP \
  -I"$WORKSPACE/tools/pluto_tss/src" -I$B/lib -I$B -I$B/include -I$B/piplib/include -I$B/isl/include -I$B/pet/include \
  -c "$WORKSPACE/tools/pluto_tss/src/tile_size_selection_model.cpp" -o "$WORKSPACE/artifacts/tss/bin/model.o"
OBJS="$B/tool/pluto-ast_transform.o $B/tool/pluto-constraints_polylib.o $B/tool/pluto-main.o \
  $B/tool/pluto-osl_pluto.o $B/tool/pluto-pet_to_pluto.o $B/tool/pluto-pluto_codegen_if.o"
LIBS="$B/cloog-isl/.libs/libcloog-isl.a $B/polylib/.libs/libpolylib64.a $B/clan/.libs/libclan.a \
  $B/candl/.libs/libcandl.a $B/openscop/.libs/libosl.a $B/lib/.libs/libpluto.a $B/isl/.libs/libisl.a \
  $B/piplib/.libs/libpiplib_dp.a $B/pet/.libs/libpet.a"
# model.o comes first, so its find_tile_sizes replaces the one in libpluto.a.
g++ -g -o "$WORKSPACE/artifacts/tss/bin/pluto" "$WORKSPACE/artifacts/tss/bin/model.o" $OBJS -Wl,--start-group $LIBS -lgmp -lgomp \
  -L/usr/lib/llvm-14/lib -lclangFrontend -lclangSerialization -lclangParse -lclangSema -lclangEdit \
  -lclangAnalysis -lclangAST -lclangLex -lclangBasic -lclangDriver -lLLVM-14.0.0 -Wl,--end-group -lm
rm -f "$WORKSPACE/artifacts/tss/bin/model.o"
sed "s#^pluto=.*#pluto=$WORKSPACE/artifacts/tss/bin/pluto#" $B/polycc > "$WORKSPACE/artifacts/tss/bin/polycc"; chmod +x "$WORKSPACE/artifacts/tss/bin/polycc"
grep -q "^pluto=$WORKSPACE/artifacts/tss/bin/pluto" "$WORKSPACE/artifacts/tss/bin/polycc"
{ echo "built $(date -Iseconds)"; sha256sum "$WORKSPACE/tools/pluto_tss/src/"* "$WORKSPACE/artifacts/tss/bin/pluto" $B/lib/tile_size_selection_model.cpp $B/tool/pluto $OBJS $LIBS; } > "$WORKSPACE/artifacts/tss/bin/BUILD_INFO.txt"
echo "built $WORKSPACE/artifacts/tss/bin/pluto"
