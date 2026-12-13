#!/usr/bin/env python3
"""Targeted tests of the schedule and lowering checks of minivggnet/<layer>/generate_unrolls.py.

    python3 investigation/scripts/test_generate_unrolls.py            # every layer, one process per layer
    python3 investigation/scripts/test_generate_unrolls.py --layer conv1_2
    python3 investigation/scripts/test_generate_unrolls.py --legacy   # pluto_flow emitters with their old arguments

Each mutation works on a temporary copy of the cell inputs (schedule.json, pluto.log, tiled.c, scalar.c) and must
raise ScheduleError naming the layer, the cell, the statement and the coordinate, before anything is written.
--legacy reruns the pluto_flow generators (fwd/generate_unrolls.py, generate_scheduled_unrolls.py) of every layer in
a temporary copy and compares every generated file with the files in conv/pluto_flow.
"""

import argparse
import copy
import filecmp
import importlib.util
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

FLOW = Path(__file__).resolve().parents[2]
LAYERS = ("conv2_2", "conv2_1", "conv1_2", "conv1_1")
INPUTS = ("schedule.json", "pluto.log", "tiled.c", "scalar.c")


def load(layer):
    spec = importlib.util.spec_from_file_location("generate_unrolls", FLOW / "minivggnet" / layer / "generate_unrolls.py")
    module = importlib.util.module_from_spec(spec)
    sys.modules["generate_unrolls"] = module
    spec.loader.exec_module(module)
    return module


class Tester:
    def __init__(self, layer):
        self.layer = layer
        self.g = load(layer)
        self.cells = {cell.path: cell for cell in self.g.CELLS}
        self.passed = 0
        self.work = Path(tempfile.mkdtemp(prefix=f"coalesced-tests-{layer}-"))

    def copy(self, path):
        target = self.work / f"case{self.passed}" / path
        target.mkdir(parents=True)
        for name in INPUTS:
            source = FLOW / "minivggnet" / self.layer / path / name
            if source.exists():
                shutil.copyfile(source, target / name)
        return target

    def phases(self, path):
        return json.loads((FLOW / "minivggnet" / self.layer / path / "schedule.json").read_text())

    def expect(self, name, function, *, statement=None, words=()):
        try:
            function()
        except self.g.ScheduleError as error:
            text = str(error)
            problems = []
            if not text.startswith(f"{self.layer} "):
                problems.append("layer missing")
            if statement is not None and statement not in error.statement:
                problems.append(f"statement {error.statement!r} is not {statement!r}")
            if error.coordinate in ("", None):
                problems.append("no coordinate")
            problems += [f"missing {w!r}" for w in words if w not in text]
            if problems:
                raise AssertionError(f"{name}: {text} ({'; '.join(problems)})")
            self.passed += 1
            print(f"  ok  {name}: {text}")
            return
        raise AssertionError(f"{name}: no ScheduleError")

    def mutate_file(self, path, change):
        directory = self.copy(path)
        phases = json.loads((directory / "schedule.json").read_text())
        change(phases)
        (directory / "schedule.json").write_text(json.dumps(phases, indent=2) + "\n")
        return directory

    def assert_nothing_written(self, directory):
        written = [name for name in ("simple.c", "rvv", "measurements.csv") if (directory / name).exists()]
        if written:
            raise AssertionError(f"{directory}: written before the check failed: {written}")

    def run_plan(self, path, directory):
        def go():
            try:
                self.g.plan_cell(self.cells[path], directory)
            finally:
                self.assert_nothing_written(directory)
        return go

    # -- tests ---------------------------------------------------------------------------------------------

    def test_positive(self):
        for cell in self.g.CELLS:
            self.g.plan_cell(cell)
        print(f"  ok  all {len(self.g.CELLS)} active cells pass the checks")
        self.passed += 1

    @staticmethod
    def tile_index(band, start=0):
        return next(i for i, term in enumerate(band) if "/" in term and i >= start)

    def test_reference(self, path):
        mac = "S1" if self.cells[path].horizontal else "S2"
        band = self.phases(path)["After tiling"][mac]
        first = self.tile_index(band)
        second = self.tile_index(band, first + 1)

        def empty(phases):
            phases["After tiling"] = {}

        def width(phases):
            term = phases["After tiling"][mac][first]
            axis, _, size = term.rpartition("/")
            phases["After tiling"][mac][first] = f"{axis}/{int(size) // 2}"

        def reorder(phases):
            b = phases["After tiling"][mac]
            b[first], b[second] = b[second], b[first]

        def split(phases):
            b = phases["After tiling"][mac]
            b.insert(first + 1, b[first].rpartition("/")[0] + "/2")

        for name, change, statement, words in (
                ("empty After tiling", empty, "After tiling", ("empty",)),
                ("changed tile width", width, f"After tiling {mac}", ("tile width",)),
                ("reordered active tile loops", reorder, f"After tiling {mac}", ("reordered",)),
                ("incompatible split", split, f"After tiling {mac}", ("incompatible split",))):
            directory = self.mutate_file(path, change)
            self.expect(f"{path}: {name}", self.run_plan(path, directory), statement=statement, words=words)

        directory = self.copy(path)
        log = directory / "pluto.log"
        if log.exists():
            log.write_text(log.read_text().replace(band[first], band[first] + "0", 1))
            self.expect(f"{path}: schedule.json vs pluto.log", self.run_plan(path, directory), words=("pluto.log",))
        directory = self.copy(path)
        (directory / "tiled.c").write_text((directory / "tiled.c").read_text() + "/* edited */\n")
        self.expect(f"{path}: edited tiled.c", self.run_plan(path, directory), statement="tiled.c")

    def structural(self, path, change, name, statement, words=()):
        """read_tiles / check_forward_flat on a mutated schedule, without the frozen reference."""
        cell = self.cells[path]
        directory = FLOW / "minivggnet" / self.layer / path
        phases = copy.deepcopy(self.phases(path))
        change(phases["After tiling"])
        if path == "fwd/FLAT":
            check = lambda: self.g.check_forward_flat(cell, directory, phases)
        else:
            check = lambda: self.g.read_tiles(cell, directory, phases)
        self.expect(f"{path}: {name} (lowering)", check, statement=statement, words=words)

    def replace(self, statement, old, new):
        def change(tiled):
            band = tiled[statement]
            band[band.index(old)] = new
        return change

    def test_structural(self):
        if "fwd/NHWC" in self.cells:
            self.structural("fwd/NHWC", self.replace("S2", "k/512", "k/16"), "split vector axis k", "S2",
                            ("vectorized output axis",))
            self.structural("fwd/NHWC", self.replace("S2", "q/2048", "q/8"), "split reduction q", "S2",
                            ("splits",))
            self.structural("fwd/NHWC", lambda t: t["S2"].__setitem__(slice(1, 4), [t["S2"][2], t["S2"][1], t["S2"][3]]),
                            "reordered output tiles", "S2", ("rectangular",))
        if "fwd/NCHW" in self.cells:
            self.structural("fwd/NCHW", self.replace("S2", "p/32", "p/48"), "p tile across batches", "S2",
                            ("batch",))
        if "dInput/NHWC" in self.cells:
            k = self.g.K
            self.structural("dInput/NHWC", self.replace("S2", f"({k - 1}q+k)/1024", f"({k - 1}q+k)/100"),
                            "split dInput reduction", "S2", ("splits",))
        if "dInput/FLAT" in self.cells:
            self.structural("dInput/FLAT", self.replace("S1", "t/512", "t/256"), "init and MAC t tiles differ",
                            "S1" if self.g.PAD * self.g.H > 256 else "S2", ("vectorized output axis",))
        cell = "dWeights_pluto_order/NCHW"
        band = self.phases(cell)["After tiling"]["S2"]
        tap = next(t for t in band if t.startswith(("x/", "s/")))
        self.structural(cell, self.replace("S2", tap, tap[0] + "/2"), "split tap group", "S2", ("tap",))
        self.structural("dWeights_pluto_order/NHWC", self.replace("S2", "k/512", "k/16"), "split vector axis k",
                        "S2", ("vectorized output axis",))
        self.structural("fwd_fused_conv_relu/NHWC", self.replace("S3", "w/512", "w/8"), "epilogue band differs",
                        "S3", ("share one tile band",))
        self.structural("dWeights_reduction_NCHW", lambda t: t.__setitem__("S1", [x for x in t["S1"] if x != "p/32"]),
                        "missing p tile", "S1")
        # fwd/FLAT: the legacy path, where the old generator only compared tiled.c
        self.structural("fwd/FLAT", self.replace("S2", "k/16", "k/8"), "MAC k width", "S2", ("tile width of k",))
        self.structural("fwd/FLAT", self.replace("S1", "k/8", "k/4"), "bias k width", "S1", ("bias pass",))
        self.structural("fwd/FLAT", self.replace("S2", "t/512", "t/256"), "t width", "S2", ("t",))
        self.structural("fwd/FLAT", lambda t: t["S2"].__setitem__(slice(4, 6), [t["S2"][5], t["S2"][4]]),
                        "reduction band reordered", "S2", ("2c+r",))
        self.structural("fwd/FLAT", self.replace("S2", "(6c+2r+s)/32", "(6c+2r+s)/16"), "reduction width", "S2")
        self.structural("fwd/FLAT", lambda t: t["S1"].__setitem__(0, "1"), "bias fused with MAC", "S1",
                        ("separately",))

    def test_lowering(self):
        for path, cell in self.cells.items():
            if path == "fwd/FLAT":
                continue
            tiles = self.g.read_tiles(cell, FLOW / "minivggnet" / self.layer / path, self.phases(path))
            facts = self.g.check_lowering(cell, tiles)
            if self.layer == "conv1_2" and path == "dInput/FLAT":
                if facts != ["t tiles [0, 512), [512, 1024), [1024, 1088)"]:
                    raise AssertionError(f"conv1_2 dInput/FLAT t tiles: {facts}")
                print("  ok  conv1_2 dInput/FLAT: t tiles of 512, 512 and 64")
                self.passed += 1
            if path in self.g.P_BOXES:
                print(f"  ok  {path}: {facts[-1]}")
                self.passed += 1
                saved = self.g.p_tile_boxes

                def dropped(cell):
                    m, phases = saved(cell)
                    return m, [(phase, boxes[1:]) for phase, boxes in phases]

                def shifted(cell):          # every box one c later: its last outputs belong to the next tile
                    m, phases = saved(cell)
                    return m, [(phase, [tuple((a, o + (a == "c"), e) for a, o, e in box) for box in boxes])
                               for phase, boxes in phases]

                for name, patch, words in (("a missing box", dropped, ("cover",)),
                                           ("outputs of another tile", shifted, ("other tiles",))):
                    self.g.p_tile_boxes = patch
                    try:
                        self.expect(f"{path}: {name}", lambda: self.g.check_lowering(cell, tiles), words=words)
                    finally:
                        self.g.p_tile_boxes = saved

    def run(self):
        print(f"{self.layer}:")
        self.test_positive()
        for path in self.cells:
            self.test_reference(path)
        self.test_structural()
        self.test_lowering()
        shutil.rmtree(self.work)
        print(f"{self.layer}: {self.passed} checks passed")
        return self.passed


def legacy():
    """Rerun the pluto_flow generators with their old arguments in a copy; every file must be unchanged."""
    total = 0
    for layer in LAYERS:
        source = FLOW.parent / "pluto_flow/minivggnet" / layer
        with tempfile.TemporaryDirectory(prefix=f"pluto-flow-{layer}-") as work:
            target = Path(work) / layer
            shutil.copytree(source, target, symlinks=True,
                            ignore=shutil.ignore_patterns("__pycache__", "*.o", "*.elf", "*.log"))
            for command in (["fwd/generate_unrolls.py"], ["generate_scheduled_unrolls.py"]):
                subprocess.run([sys.executable, *command], cwd=target, check=True, stdout=subprocess.DEVNULL)
            changed, compared = [], 0
            for path in sorted(target.rglob("*")):
                if path.is_file() and path.suffix in (".c", ".csv") and "__pycache__" not in path.parts:
                    relative = path.relative_to(target)
                    original = source / relative
                    compared += 1
                    if not original.exists() or not filecmp.cmp(path, original, shallow=False):
                        changed.append(str(relative))
            print(f"{layer}: pluto_flow generators with old arguments: {compared} files, {len(changed)} differ"
                  + (f": {changed[:5]}" if changed else ""))
            if changed:
                raise SystemExit(1)
            total += compared
    print(f"legacy emitters: {total} files unchanged")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--layer", choices=LAYERS)
    parser.add_argument("--legacy", action="store_true")
    options = parser.parse_args()
    if options.legacy:
        legacy()
    elif options.layer:
        Tester(options.layer).run()
    else:
        for layer in LAYERS:
            subprocess.run([sys.executable, __file__, "--layer", layer], check=True)


if __name__ == "__main__":
    main()
