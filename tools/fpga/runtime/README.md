# FPGA runtime (Cheshire/Ara, bare metal)

Ό,τι χρειάζεται για να γίνει link ένα FPGA binary: `crt0.S.o.fpga16` (εκκίνηση), `printf`, `serial`,
`string`, `util` (`*.c.o.fpga16`), `libm.a`, `include/` και το linker script `link.fpga.ld`.

Τα `*.o.fpga16` είναι ίδια (sha256) με το `~/ara/apps/common/` της 2026-12-02. Ήταν στο
`conv/tilemind_prepared_20261113/runtime/`. Τα `sha256.json` και `BUILD_INPUTS.json` καταγράφουν
τα hashes. Το `link.fpga.ld` είναι ίδιο με το `tools/fpga/link.fpga.ld`.
