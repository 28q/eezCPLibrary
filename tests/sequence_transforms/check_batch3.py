#!/usr/bin/env python3
"""Build five independent fixed-operation helpers on the public header entrypoints."""
import os
from pathlib import Path
import platform
import re
import shlex
import subprocess
import sys
import tempfile

sys.dont_write_bytecode=True
from check_batch2 import examples  # common strict extraction; no Liquid rewriting of examples

ROOT=Path(__file__).resolve().parents[2]
MODULES={
    "algorithm/RowColumnSwapDistance":"daily_row_column_swap_distance",
    "algorithm/InversionOnlyAdjacentSwaps":"daily_inversion_only_adjacent_swaps",
    "algorithm/LeftNeighborCopyPlan":"daily_left_neighbor_copy_plan",
    "algorithm/DominoTilingFlips":"daily_domino_tiling_flips",
    "string/BinaryCrossSwapEqualization":"daily_binary_cross_swap_equalization",
}

def main():
    cxx=shlex.split(os.environ.get("CXX","g++"))
    flags=["-std=c++20","-pedantic-errors","-Wall","-Wextra","-Werror","-O2","-I",str(ROOT)]
    if platform.machine().lower() in {"x86_64","amd64","i386","i686"}:
        flags+=["-mno-avx","-mno-avx2"]
    flags+=shlex.split(os.environ.get("CXXFLAGS",""))
    with tempfile.TemporaryDirectory(prefix="eez-batch3-") as t:
        tmp=Path(t)
        def build(source,run=True):
            dest=tmp/source.stem
            print("compile:",source.name,flush=True)
            subprocess.run([*cxx,*flags,str(source),"-o",str(dest)],check=True)
            if run: subprocess.run([str(dest)],check=True)
            return dest
        codes=[]
        for key,test in MODULES.items():
            build(ROOT/"tests"/(test+".cpp"))
            source=ROOT/"docs"/(key+".md")
            text=source.read_text(encoding="utf8")
            if f"documentation_of: ../../daily/{key}.hpp" not in text: raise ValueError(str(source))
            snippets=examples(text)
            if len(snippets)!=1: raise ValueError(f"{source}: expected one complete C++ example")
            cpp=snippets[0]
            if not re.search(r'^#include "daily/'+re.escape(key)+r'\.hpp"',cpp,re.M): raise ValueError(str(source))
            name=key.split("/")[-1]
            path=tmp/(name+"-example.cpp");path.write_text(cpp,encoding="utf8");build(path)
            renamed,n=re.subn(r"\bint\s+main\s*\(\s*\)",f"void doc_{name}()",cpp,count=1)
            if n!=1: raise ValueError(f"{source}: expected main()")
            codes.append((name,renamed))
        # Keep headers at file scope, so collisions and declaration-order assumptions are visible.
        includes=''.join(f'#include "daily/{key}.hpp"\n' for key in reversed(MODULES))
        joint=tmp/"five-guides.cpp"
        joint.write_text(includes+'\n'.join(body for _,body in codes)+'\nint main(){'
                         +''.join(f'doc_{name}();' for name,_ in codes)+'}\n',encoding="utf8")
        build(joint)
        exe=build(ROOT/"verification/abc332d_row_column_swaps.cpp",run=False)
        subprocess.run([sys.executable,str(ROOT/"verification/check_abc332d_row_column_swaps.py"),str(exe)],check=True)
        print("5 independent test drivers, 5 exact guide examples and joint-TU replay passed",flush=True)

if __name__=="__main__":
    main()
