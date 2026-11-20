# Current Pluto toolchain

polycc invokes the current private pluto binary. The stock ~/pluto installation
is unchanged. cache_model.patch, cache_footprint.h and tile_size_selection_model.cpp
retain the current repair; ../build_pluto.py retains the build recipe.
No compiler rebuild was done during cleanup.

Batch-only generation uses explicit tile sizes through ../../batch_tiling.py.
Old compiler regression outputs and build intermediates were removed.
