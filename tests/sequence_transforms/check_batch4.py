#!/usr/bin/env python3
"""Compile the fixed-operation group, each real guide example and a joint C++20 TU."""
import os
from pathlib import Path
import platform
import re
import shlex
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
# Four new public headers; UnitRangeAdditionTransform is an extension, not a new header.
MODULES = {
    "algorithm/StockedRangeChminPlan": ["daily_stocked_range_chmin_plan"],
    "algorithm/EqualRunErasure": ["daily_equal_run_erasure"],
    "string/WeightedBinaryPairFlips": ["daily_weighted_binary_pair_flips"],
    "string/ParallelBinaryTraffic": ["daily_parallel_binary_traffic"],
    "algorithm/UnitRangeAdditionTransform": ["daily_unit_range_addition_transform", "daily_fixed_step_range_addition"],
}


def cpp_examples(source):
    opened = None
    for line in source.splitlines():
        if opened is None:
            m = re.fullmatch(r" {0,3}(`{3,}|~{3,})([^\r\n]*)", line)
            if m:
                opened, lang, part = m[1], m[2].strip().lower(), []
        elif re.fullmatch(r" {0,3}" + re.escape(opened[0]) + "{" + str(len(opened)) + r",}[ \t]*", line):
            if lang in ("cpp", "c++", "cxx"):
                code = "\n".join(part) + "\n"
                if "{{" in code or "{%" in code:
                    raise ValueError("A C++ example contains a Liquid delimiter")
                yield code
            opened = None
        else:
            part.append(line)
    if opened is not None:
        raise ValueError("Unclosed Markdown code block")


def joint():
    return ''.join(f'#include "daily/{stem}.hpp"\n' for stem in MODULES) + r'''
#include <cassert>
#include <string>
#include <vector>
int main() {
    using namespace eez::daily;
    const std::vector<int> a{3,3,3}, b{2,1,2}, tools{2,1};
    auto stocked=stocked_range_chmin_plan(a,b,tools);
    assert(stocked.minimum_operations()==2 && stocked.steps[0].tool_id==0);
    assert(stocked_range_chmax_plan(b,a,std::vector<int>{3}).minimum_operations()==1);
    auto erase=equal_run_erasure_plan(std::string("babb"),std::string("bb"));
    assert(erase && erase->minimum==2);
    auto pair=weighted_binary_pair_flip_plan("1100","0011",2,1);
    assert(pair && pair->cost==2);
    auto traffic=ParallelBinaryTraffic::solve("1100","0011");
    assert(traffic && traffic->rounds()==3 && traffic->unit_swaps()==4);
    assert(traffic->can_finish_in(4) && !traffic->can_finish_in(5));
    auto lit=fixed_step_range_addition_count(a,b,-1,FixedStepRangeAdditionMode::literal_only);
    assert(lit && lit->decimal()=="2");
    assert(unit_range_addition_count(a,b)->decimal()=="2");
}
'''


def main():
    cxx = shlex.split(os.environ.get("CXX", "g++"))
    flags = ["-std=c++20", "-O2", "-Wall", "-Wextra", "-Werror", "-pedantic-errors", "-D_GLIBCXX_ASSERTIONS", "-I", str(ROOT)]
    if platform.machine().lower() in ("amd64", "x86_64", "i386", "i686"):
        flags += ["-mno-avx", "-mno-avx2"]
    count = examples = 0
    with tempfile.TemporaryDirectory(prefix="eez-fixed-operations-iv-") as tmp:
        out = Path(tmp)
        def check(src):
            exe = out / "test"
            subprocess.run(cxx + flags + [str(src), "-o", str(exe)], check=True)
            subprocess.run([str(exe)], check=True)
        for stem, tests in MODULES.items():
            for test in tests:
                print(f"Testing {test}", flush=True)
                check(ROOT / "tests" / (test + ".cpp"))
                count += 1
            guide = (ROOT / "docs" / (stem + ".md")).read_text(encoding="utf-8")
            if f"documentation_of: ../../daily/{stem}.hpp" not in guide:
                raise ValueError("Invalid documentation_of in " + stem)
            blocks = list(cpp_examples(guide))
            if not blocks:
                raise ValueError("Missing C++ example in " + stem)
            for code in blocks:
                src = out / "guide.cpp"
                src.write_text(code, encoding="utf-8")
                check(src)
                examples += 1
        src = out / "joint.cpp"
        src.write_text(joint(), encoding="utf-8")
        check(src)
    print(f"Passed {count} oracle programs, {examples} actual guide examples and one joint TU.")


if __name__ == "__main__":
    main()
