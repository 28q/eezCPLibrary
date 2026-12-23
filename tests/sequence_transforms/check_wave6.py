#!/usr/bin/env python3
"""Verify wave VI's fixed operations, exact public guide examples and joint use."""
import os
from pathlib import Path
import platform
import shlex
import subprocess
import sys
import tempfile

sys.dont_write_bytecode = True
from check_batch2 import examples

ROOT = Path(__file__).resolve().parents[2]
MODULES = {
    "algorithm/RowColumnTogglePlan": "daily_row_column_toggle_plan",
    "algorithm/LengthCappedRangeIncrement": "daily_length_capped_range_increment",
    "string/BinaryAdjacentSwapFlip": "daily_binary_adjacent_swap_flip",
}
QUALITY = ["string/PalindromeAdjacentSwaps", "algorithm/AdjacentTripleRotation",
           "algorithm/SingleRailwayStack", "algorithm/SingleElementRelocation"]
JOINT = r'''
#include "daily/algorithm/RowColumnTogglePlan.hpp"
#include "daily/algorithm/LengthCappedRangeIncrement.hpp"
#include "daily/algorithm/FixedStrideSwapPlan.hpp"
#include "daily/string/PalindromeAdjacentSwaps.hpp"
#include "daily/string/BinaryAdjacentSwapFlip.hpp"
#include <cassert>
#include <cstddef>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p{0,0,0},q{1,1,1};
    assert(length_capped_range_increment_count(p,q,2)->decimal()=="2");
    assert(right_capped_range_increment_count(p,q,std::vector<std::size_t>{1,3,3})->lo==2);
    using F=RowColumnTogglePlan;
    F::Board a{"000", "011"}, b{"111", "011"};
    auto row=F::solve(a,b);
    assert(row && row->moves==1 && row->apply_to(a)==b);
    assert(binary_adjacent_swap_flip_plan("10010","01000",2,5)->cost==7);
    auto palindrome=palindrome_adjacent_swaps("aabb");
    assert(palindrome && FixedStrideSwapPlan::build(std::vector<std::size_t>{0,1,2,3},palindrome->source_indices,1)->count()==palindrome->swaps);
}
'''


def main():
    cc = shlex.split(os.environ.get("CXX", "g++"))
    flags = ["-std=c++20", "-O2", "-Wall", "-Wextra", "-Werror", "-pedantic-errors",
             "-D_GLIBCXX_ASSERTIONS", "-I", str(ROOT)]
    if platform.machine().lower() in ("amd64", "x86_64", "i386", "i686"):
        flags += ["-mno-avx", "-mno-avx2"]
    with tempfile.TemporaryDirectory(prefix="eez-wave6-") as tmp:
        d = Path(tmp)
        def check(src, run=True):
            exe = d / "check"
            subprocess.run(cc + flags + [str(src), "-o", str(exe)], check=True)
            if run:
                subprocess.run([str(exe)], check=True)

        for test in list(MODULES.values()) + ["daily_palindrome_swap_composition", "daily_sequence_judge_samples"]:
            print("Checking", test, flush=True)
            check(ROOT / "tests" / (test + ".cpp"))
        cnt = 0
        for name in list(MODULES) + QUALITY:
            guide = (ROOT / "docs" / (name + ".md")).read_text(encoding="utf-8")
            assert "documentation_of: ../../daily/" + name + ".hpp" in guide, name
            blocks = examples(guide)
            assert blocks, name
            for code in blocks:
                src = d / "guide.cpp"
                src.write_text(code, encoding="utf-8")
                check(src)
                cnt += 1
        src = d / "joint.cpp"
        src.write_text(JOINT, encoding="utf-8")
        check(src)
        check(ROOT / "benchmarks/binary_adjacent_swap_flip.cpp", run=False)
    print(f"Passed: {len(MODULES)} new header oracles, composition/judge adapters, "
          f"{cnt} actual guide examples, joint TU, optional benchmark build.")


if __name__=="__main__":
    main()
