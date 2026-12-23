---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: py
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/python.py\"\
    , line 96, in bundle\n    raise NotImplementedError\nNotImplementedError\n"
  code: "#!/usr/bin/env python3\n\"\"\"Build five independent fixed-operation helpers\
    \ on the public header entrypoints.\"\"\"\nimport os\nfrom pathlib import Path\n\
    import platform\nimport re\nimport shlex\nimport subprocess\nimport sys\nimport\
    \ tempfile\n\nsys.dont_write_bytecode=True\nfrom check_batch2 import examples\
    \  # common strict extraction; no Liquid rewriting of examples\n\nROOT=Path(__file__).resolve().parents[2]\n\
    MODULES={\n    \"algorithm/RowColumnSwapDistance\":\"daily_row_column_swap_distance\"\
    ,\n    \"algorithm/InversionOnlyAdjacentSwaps\":\"daily_inversion_only_adjacent_swaps\"\
    ,\n    \"algorithm/LeftNeighborCopyPlan\":\"daily_left_neighbor_copy_plan\",\n\
    \    \"algorithm/DominoTilingFlips\":\"daily_domino_tiling_flips\",\n    \"string/BinaryCrossSwapEqualization\"\
    :\"daily_binary_cross_swap_equalization\",\n}\n\ndef main():\n    cxx=shlex.split(os.environ.get(\"\
    CXX\",\"g++\"))\n    flags=[\"-std=c++20\",\"-pedantic-errors\",\"-Wall\",\"-Wextra\"\
    ,\"-Werror\",\"-O2\",\"-I\",str(ROOT)]\n    if platform.machine().lower() in {\"\
    x86_64\",\"amd64\",\"i386\",\"i686\"}:\n        flags+=[\"-mno-avx\",\"-mno-avx2\"\
    ]\n    flags+=shlex.split(os.environ.get(\"CXXFLAGS\",\"\"))\n    with tempfile.TemporaryDirectory(prefix=\"\
    eez-batch3-\") as t:\n        tmp=Path(t)\n        def build(source,run=True):\n\
    \            dest=tmp/source.stem\n            print(\"compile:\",source.name,flush=True)\n\
    \            subprocess.run([*cxx,*flags,str(source),\"-o\",str(dest)],check=True)\n\
    \            if run: subprocess.run([str(dest)],check=True)\n            return\
    \ dest\n        codes=[]\n        for key,test in MODULES.items():\n         \
    \   build(ROOT/\"tests\"/(test+\".cpp\"))\n            source=ROOT/\"docs\"/(key+\"\
    .md\")\n            text=source.read_text(encoding=\"utf8\")\n            if f\"\
    documentation_of: ../../daily/{key}.hpp\" not in text: raise ValueError(str(source))\n\
    \            snippets=examples(text)\n            if len(snippets)!=1: raise ValueError(f\"\
    {source}: expected one complete C++ example\")\n            cpp=snippets[0]\n\
    \            if not re.search(r'^#include \"daily/'+re.escape(key)+r'\\.hpp\"\
    ',cpp,re.M): raise ValueError(str(source))\n            name=key.split(\"/\")[-1]\n\
    \            path=tmp/(name+\"-example.cpp\");path.write_text(cpp,encoding=\"\
    utf8\");build(path)\n            renamed,n=re.subn(r\"\\bint\\s+main\\s*\\(\\\
    s*\\)\",f\"void doc_{name}()\",cpp,count=1)\n            if n!=1: raise ValueError(f\"\
    {source}: expected main()\")\n            codes.append((name,renamed))\n     \
    \   # Keep headers at file scope, so collisions and declaration-order assumptions\
    \ are visible.\n        includes=''.join(f'#include \"daily/{key}.hpp\"\\n' for\
    \ key in reversed(MODULES))\n        joint=tmp/\"five-guides.cpp\"\n        joint.write_text(includes+'\\\
    n'.join(body for _,body in codes)+'\\nint main(){'\n                         +''.join(f'doc_{name}();'\
    \ for name,_ in codes)+'}\\n',encoding=\"utf8\")\n        build(joint)\n     \
    \   exe=build(ROOT/\"verification/abc332d_row_column_swaps.cpp\",run=False)\n\
    \        subprocess.run([sys.executable,str(ROOT/\"verification/check_abc332d_row_column_swaps.py\"\
    ),str(exe)],check=True)\n        print(\"5 independent test drivers, 5 exact guide\
    \ examples and joint-TU replay passed\",flush=True)\n\nif __name__==\"__main__\"\
    :\n    main()\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/sequence_transforms/check_batch3.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/sequence_transforms/check_batch3.py
layout: document
redirect_from:
- /library/tests/sequence_transforms/check_batch3.py
- /library/tests/sequence_transforms/check_batch3.py.html
title: tests/sequence_transforms/check_batch3.py
---
