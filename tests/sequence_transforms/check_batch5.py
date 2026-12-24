#!/usr/bin/env python3
"""Check four named sequence transformations, not a general operation language."""
import os
from pathlib import Path
import platform
import shlex
import subprocess
import sys
import tempfile

from check_batch2 import examples  # Handles C++ fences and rejects Liquid delimiters.

ROOT = Path(__file__).resolve().parents[2]
MODULES = {
    "StrictNeighborAbsorption": "daily_strict_neighbor_absorption",
    "HalvingMultisetTransform": "daily_halving_multiset_transform",
    "SuffixFrontRotationWalks": "daily_suffix_front_rotation_walks",
    "CircularFixedMaskWindowFlips": "daily_circular_fixed_mask_window_flips",
}


def main():
    flags = ["-std=c++20", "-O2", "-pedantic-errors", "-Wall", "-Wextra", "-Werror", "-I", str(ROOT)]
    if platform.machine().lower() in {"x86_64", "amd64", "i386", "i686"}:
        flags.extend(["-mno-avx", "-mno-avx2"])
    compiler = shlex.split(os.environ.get("CXX", "c++"))
    flags.extend(shlex.split(os.environ.get("CXXFLAGS", "")))
    with tempfile.TemporaryDirectory() as raw:
        temp = Path(raw)
        exe = temp / "test"
        def compile_and_run(source, run=True):
            subprocess.run([*compiler, *flags, str(source), "-o", str(exe)], check=True)
            if run:
                subprocess.run([str(exe)], check=True)

        example_count = 0
        for name, test in MODULES.items():
            print(f"Checking {name}", flush=True)
            compile_and_run(ROOT / "tests" / (test + ".cpp"))
            guide = (ROOT / "docs" / "algorithm" / (name + ".md")).read_text()
            if f"documentation_of: ../../daily/algorithm/{name}.hpp" not in guide.splitlines():
                raise ValueError(f"missing or incorrect documentation_of: {name}")
            blocks = examples(guide)
            if not blocks:
                raise ValueError(f"missing a standalone C++ example: {name}")
            for example in blocks:
                source = temp / f"{name}.cpp"
                source.write_text(example)
                compile_and_run(source)
                example_count += 1

        compile_and_run(ROOT / "verification/cf733c_strict_absorption.cpp", run=False)
        subprocess.run([sys.executable, str(ROOT / "verification/check_cf733c_strict_absorption.py"),
                        str(exe)], check=True)
        joint = temp / "all.cpp"
        joint.write_text("".join(f'#include "daily/algorithm/{name}.hpp"\n' for name in MODULES) + r"""
#include <cassert>
#include <string>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> p{1,2}, merged{3}, half{0,1}, flipped{2,1};
    assert(strict_neighbor_absorption_count(p,merged)==1);
    assert(halving_multiset_min_operations(p,half)==2);
    assert(circular_fixed_mask_window_count(p,flipped,3,2)==1);
    assert(SuffixFrontRotationWalks(std::string("ab"),std::string("ba")).ways_exactly(1)==1);
}
""")
        compile_and_run(joint)
        print(f"Passed {len(MODULES)} oracles, {example_count} guide examples, CF733C stdout, joint TU.")


if __name__ == "__main__":
    main()
