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
  code: "\"\"\"Independent explicit Farey sequences, rational bisection, and coprime\
    \ scans.\"\"\"\nfrom bisect import bisect_right\nfrom fractions import Fraction\n\
    import math\nimport os\nfrom pathlib import Path\nimport random\nimport shlex\n\
    import subprocess\nimport tempfile\n\n\ndef main():\n    rng = random.Random(89241)\n\
    \    limit = (1 << 64) - 1\n    payload, expected = [], []\n    ranks, selections,\
    \ rectangles = 0, 0, 0\n    for n in range(1, 111):\n        truth = sorted(Fraction(p,\
    \ q) for q in range(1, n + 1) for p in range(q + 1)\n                       if\
    \ math.gcd(p, q) == 1)\n        queries, answers = [\"S\", \"R 0 1\", f\"R {limit}\
    \ 1\"], [str(len(truth)), \"1\", str(len(truth))]\n        orders = range(len(truth))\
    \ if n <= 37 else [0, 1, len(truth)-1, len(truth)//2] + [\n            rng.randrange(len(truth))\
    \ for _ in range(50)\n        ]\n        for k in orders:\n            a = truth[k]\n\
    \            queries.extend([f\"K {k}\", f\"R {a.numerator} {a.denominator}\"\
    ])\n            answers.extend([f\"{a.numerator} {a.denominator}\", str(k+1)])\n\
    \            selections += 1\n            ranks += 1\n        for j in range(90):\n\
    \            if j % 2:\n                q = 1 + rng.randrange(limit)\n       \
    \         p = rng.randrange(min(limit, 2*q) + 1)\n            else:\n        \
    \        q = 1 + rng.randrange(n*3)\n                p = rng.randrange(2*q)\n\
    \            queries.append(f\"R {p} {q}\")\n            answers.append(str(bisect_right(truth,\
    \ Fraction(p, q))))\n            ranks += 1\n        for j in range(24):\n   \
    \         w, h = rng.randrange(n+1), rng.randrange(n*2+1)\n            if j %\
    \ 2:\n                w, h = h, w\n            count = sum(math.gcd(x,y) == 1\
    \ for x in range(1,w+1) for y in range(1,h+1))\n            queries.append(f\"\
    P {w} {h}\")\n            answers.append(str(count))\n            rectangles +=\
    \ 1\n        queries.extend([\"R 0 0\", f\"K {len(truth)}\", f\"P {n+1} {n+1}\"\
    ])\n        answers.extend([\"invalid\"]*3)\n        payload.append(f\"{n} {len(queries)}\"\
    )\n        payload.extend(queries)\n        expected.extend(answers)\n\n    n\
    \ = 1000000\n    # Calculate the size independently with a conventional totient\
    \ sieve.\n    phi = list(range(n+1))\n    for p in range(2,n+1):\n        if phi[p]\
    \ == p:\n            for j in range(p,n+1,p):\n                phi[j] -= phi[j]\
    \ // p\n    size = 1 + sum(phi)\n    payload.extend([f\"{n} 8\", \"S\", \"K 1\"\
    , \"K 2\", f\"K {size//2}\", f\"K {size-2}\",\n                    f\"P {limit}\
    \ 2\", f\"P {limit} 1\", \"P 0 999999999999\"])\n    expected.extend([str(size),\
    \ \"1 1000000\", \"1 999999\", \"1 2\", \"999999 1000000\",\n                \
    \     str(limit + (limit+1)//2), str(limit), \"0\"])\n\n    edge_checks = r\"\"\
    \"\n#include \"daily/math/FareyIndex.hpp\"\n#include <cassert>\n#include <limits>\n\
    #include <stdexcept>\nint main() {\n    using eez::daily::FareyIndex;\n    bool\
    \ bad = false;\n    try { (void)FareyIndex(0); } catch (const std::invalid_argument&)\
    \ { bad = true; }\n    assert(bad);\n    bad = false;\n    try { (void)FareyIndex(5,4);\
    \ } catch (const std::length_error&) { bad = true; }\n    assert(bad);\n    bad\
    \ = false;\n    try { (void)FareyIndex(std::numeric_limits<FareyIndex::U>::max());\
    \ }\n    catch (const std::length_error&) { bad = true; }\n    assert(bad);\n\
    }\n\"\"\"\n    repo = Path(__file__).resolve().parent.parent\n    with tempfile.TemporaryDirectory()\
    \ as temp:\n        exe = Path(temp) / \"runner\"\n        flags = shlex.split(os.environ.get(\"\
    FAREY_TEST_FLAGS\", \"-O2 -Wall -Wextra -Werror -mno-avx -mno-avx2\"))\n     \
    \   cxx = [os.environ.get(\"CXX\", \"g++\"), \"-std=c++20\", *flags]\n       \
    \ subprocess.run([*cxx, str(repo/\"verify/custom/farey_index.cpp\"), \"-o\", str(exe)],\
    \ check=True)\n        args = \"\\n\".join(payload) + \"\\n\"\n        actual\
    \ = subprocess.run([str(exe)], input=args, capture_output=True, text=True, check=True).stdout.splitlines()\n\
    \        assert actual == expected\n        edge = Path(temp) / \"edge.cpp\"\n\
    \        edge.write_text(edge_checks)\n        subprocess.run([*cxx, \"-I\", str(repo),\
    \ str(edge), \"-o\", str(exe)], check=True)\n        subprocess.run([str(exe)],\
    \ check=True)\n    print(f\"{ranks} rational ranks, {selections} selects, and\
    \ {rectangles} primitive rectangle oracles\")\n\n\nif __name__ == \"__main__\"\
    :\n    main()\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/farey_index.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/farey_index.py
layout: document
redirect_from:
- /library/tests/farey_index.py
- /library/tests/farey_index.py.html
title: tests/farey_index.py
---
