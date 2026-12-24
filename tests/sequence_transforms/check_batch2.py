#!/usr/bin/env python3
"""Compile the second group of independent sequence/grid operation headers."""
import os
from pathlib import Path
import platform
import re
import shlex
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
MODULES = {
    "IntervalExtremumOverwrite": "daily_interval_extremum_overwrite",
    "RectangleCornerFlips": "daily_rectangle_corner_flips",
    "StablePartitionRounds": "stable_partition_rounds",
    "TwoRoundSwapPlan": "daily_two_round_swap_plan",
    "AdjacentTripleRotation": "daily_adjacent_triple_rotation",
    "SingleRailwayStack": "single_railway_stack",
    "PancakePrefixRearrangement": "daily_pancake_prefix_rearrangement",
    "ValueGapSwapIndex": "daily_value_gap_swap_index",
    "ParallelSwapRounds": "parallel_swap_rounds",
    "LeafRoutedEdgeSwaps": "daily_leaf_routed_edge_swaps",
}


def examples(source):
    """Only fenced C++; closing fence must match the opener's kind and length."""
    current = None
    found = []
    for line in source.splitlines():
        if current is None:
            match = re.fullmatch(r" {0,3}(`{3,}|~{3,})([^\r\n]*)", line)
            if match:
                current = match[1]
                keep = match[2].strip().lower() in {"cpp", "c++", "cxx"}
                block = []
        elif re.fullmatch(r" {0,3}" + re.escape(current[0]) + "{"
                          + str(len(current)) + r",}[ \t]*", line):
            if keep:
                code = "\n".join(block) + "\n"
                if "{{" in code or "{%" in code:
                    raise ValueError("C++ example contains a Liquid delimiter; rewrite the initializer")
                found.append(code)
            current = None
        elif keep:
            block.append(line)
    if current is not None:
        raise ValueError("unclosed Markdown fence")
    return found


def joint_source():
    inc = "".join(f'#include "daily/algorithm/{h}.hpp"\n' for h in MODULES)
    return inc + r'''
#include <cassert>
#include <string>
#include <vector>
int main() {
    using namespace eez::daily;
    const std::vector<int> p{0,1,2}, q{1,2,0};
    const std::vector<std::pair<int,int>> a{std::pair{0,1}}, b{std::pair{1,2}};
    assert(interval_set_to_max_plan(p,p)->empty());
    const std::vector<std::string> grid{"00", "00"};
    assert(rectangle_corner_flip_plan(grid,grid)->moves.empty());
    assert(StablePartitionRounds::from_sequences(p,q)->min_rounds()==1);
    assert(two_round_swap_plan(p,q,a,b)->count()==2);
    assert(adjacent_triple_rotation_reachable(p,q));
    assert(SingleRailwayStack::solve(p,q).min_peak==2);
    assert(pancake_prefix_rearrangement(p,q).has_value());
    assert(ValueGapSwapIndex(p,1).reachable(q));
    assert(ParallelSwapRounds::solve(p,q)->rounds.size()==2);
    const std::vector<std::pair<int,int>> edges{std::pair{0,1},std::pair{1,2}};
    auto leaf=LeafRoutedEdgeSwaps::build(p,q,edges);
    assert(leaf && leaf->count()<=leaf->component_bound());
}
'''


def main():
    # Both fence dialects occur in this batch; non-C++ blocks must be ignored.
    assert examples("~~~text\nnot code\n~~~\n```cpp\nx\n```\n~~~c++\ny\n~~~") == ["x\n","y\n"]
    for bad in ("{{", "{%"):
        try:
            examples("~~~cpp\n" + bad + "\n~~~")
        except ValueError:
            pass
        else:
            raise AssertionError("unsafe Liquid example accepted")

    cxx = shlex.split(os.environ.get("CXX", "g++"))
    flags = ["-std=c++20", "-O2", "-Wall", "-Wextra", "-Werror", "-pedantic-errors", "-I", str(ROOT)]
    if platform.machine().lower() in {"x86_64","amd64","i386","i686"}:
        flags += ["-mno-avx","-mno-avx2"]
    with tempfile.TemporaryDirectory() as tmp:
        d = Path(tmp)
        exe = d / "run"
        def build(source, run=True):
            subprocess.run(cxx + flags + [str(source), "-o", str(exe)], check=True)
            if run:
                subprocess.run([str(exe)], check=True)

        cnt = 0
        for header, test in MODULES.items():
            print(f"Testing {header}", flush=True)
            build(ROOT / "tests" / (test + ".cpp"))
            guide = (ROOT / "docs" / "algorithm" / (header + ".md")).read_text()
            if f"documentation_of: ../../daily/algorithm/{header}.hpp" not in guide:
                raise ValueError(f"{header}: missing or incorrect documentation_of")
            blocks = examples(guide)
            if not blocks:
                raise ValueError(f"{header}: no standalone C++ example")
            for code in blocks:
                source = d / (header + "-example.cpp")
                source.write_text(code)
                build(source)
                cnt += 1
        print("Checking original contest-format adapters: ARC136 B, UVa 514 and CSES 1162", flush=True)
        build(ROOT / "tests/daily_sequence_judge_samples.cpp")
        print("Checking ABC233 F official samples + independent cap/replay cases", flush=True)
        build(ROOT / "verification/abc233f_leaf_routing.cpp", run=False)
        subprocess.run([sys.executable, str(ROOT / "verification/check_abc233f_leaf_routing.py"),
                        str(exe)], check=True)

        joint = d / "joint.cpp"
        joint.write_text(joint_source())
        build(joint)
        # Timing is not a portable pass/fail threshold; keep the benchmark buildable.
        build(ROOT / "benchmarks/pancake_prefix_rearrangement.cpp", run=False)
        print(f"Passed: {len(MODULES)} oracle programs, {cnt} guide examples, "
              "4 judge adapters, joint TU; compiled the optional reproducible benchmark.")


if __name__ == "__main__":
    main()
