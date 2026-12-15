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
  code: "\"\"\"Quadratic Python-integer oracle, including torus lifts and 129-bit\
    \ distances.\"\"\"\nfrom itertools import combinations\nimport os\nfrom pathlib\
    \ import Path\nimport random\nimport shlex\nimport subprocess\nimport tempfile\n\
    \nDRIVER = r\"\"\"\n#include \"daily/geometry/ClosestPair2D.hpp\"\n#include <cstdint>\n\
    #include <iostream>\n#include <vector>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    std::size_t n;\n    std::uint64_t px, py;\n \
    \   while (std::cin >> n >> px >> py) {\n        std::vector<eez::daily::ClosestPoint2D>\
    \ p(n);\n        for (auto& a : p) std::cin >> a.x >> a.y;\n        const auto\
    \ r = eez::daily::closest_pair_2d(p, px, py);\n        if (!r) std::cout << \"\
    none\\n\";\n        else std::cout << r->first << ' ' << r->second << ' ' << r->squared_carry\
    \ << ' '\n                       << static_cast<std::uint64_t>(r->squared_low\
    \ >> 64) << ' '\n                       << static_cast<std::uint64_t>(r->squared_low)\
    \ << '\\n';\n    }\n}\n\"\"\"\n\n\ndef oracle(points, px, py):\n    def delta(a,\
    \ b, p):\n        d = abs(a - b)\n        if p:\n            d %= p\n        \
    \    d = min(d, p - d)\n        return d\n    return min(((delta(x, vx, px)**2\
    \ + delta(y, vy, py)**2, i, j)\n                for (i, (x, y)), (j, (vx, vy))\
    \ in combinations(enumerate(points), 2)), default=None)\n\n\ndef main():\n   \
    \ rng = random.Random(892254)\n    hi = (1 << 63) - 1\n    lo = -(1 << 63)\n \
    \   full = (1 << 64) - 1\n    cases = [\n        ([], 0, 0), ([(lo, hi)], 1, full),\n\
    \        ([(lo, lo), (hi, hi)], 0, 0),\n        ([(lo, lo), (0, hi)], full, 0),\n\
    \        ([(lo, lo), (hi, hi), (lo+1, hi-1)], full, full),\n        ([(0, 0),\
    \ (1, 1), (2, 2), (0, 0)], 1, 1),\n        ([(4, 4), (1, 0), (1, 0), (4, 4)],\
    \ 0, 0),\n        ([(0, 0), (0, 4), (0, 2)], 0, 4),\n        ([(0, 0), (2, 0),\
    \ (1, 0), (-1, 0)], 0, 0),\n    ]\n    periods = [0, 0, 0, 1, 2, 7, 13, 50, full,\
    \ full - 1, 1 << 63, (1 << 63) - 1]\n    for t in range(10000):\n        n = rng.randrange(2,\
    \ 28)\n        if t % 4 == 0:\n            points = [(rng.randint(-30, 30), rng.randint(-30,\
    \ 30)) for _ in range(n)]\n        elif t % 4 == 1:\n            points = [(rng.randint(lo,\
    \ hi), rng.randint(lo, hi)) for _ in range(n)]\n        elif t % 4 == 2:\n   \
    \         pool = [lo, lo+1, lo+13, -1, 0, 1, hi-13, hi-1, hi]\n            points\
    \ = [(rng.choice(pool), rng.choice(pool)) for _ in range(n)]\n        else:\n\
    \            points = [(rng.randint(-100, 100), 0) for _ in range(n)]\n      \
    \  if t % 5 == 0:\n            px, py = 0, 0\n        elif t % 5 == 1:\n     \
    \       px, py = rng.choice(periods), 0\n        else:\n            px, py = rng.choice(periods),\
    \ rng.choice(periods)\n        cases.append((points, px, py))\n    expected =\
    \ [oracle(p, px, py) for p, px, py in cases]\n    n, m = 500000, 140000\n    cases.extend((([(2*i,\
    \ 0) for i in range(n)], 0, 0),\n                  ([(2*i, 0) for i in range(m)],\
    \ 2*m-1, full)))\n    expected += [(4, 0, 1), (1, 0, m-1)]\n    lines = []\n \
    \   for p, px, py in cases:\n        lines.append(f\"{len(p)} {px} {py}\\n\")\n\
    \        lines.extend(f\"{x} {y}\\n\" for x, y in p)\n    with tempfile.TemporaryDirectory()\
    \ as tmp:\n        src = Path(tmp) / \"driver.cpp\"\n        exe = Path(tmp) /\
    \ \"driver\"\n        src.write_text(DRIVER)\n        repo = Path(__file__).resolve().parent.parent\n\
    \        flags = shlex.split(os.environ.get(\"CLOSEST_TEST_FLAGS\", \"-O2 -Wall\
    \ -Wextra -Werror -mno-avx -mno-avx2\"))\n        subprocess.run([os.environ.get(\"\
    CXX\", \"g++\"), \"-std=c++20\", *flags, \"-I\", str(repo), str(src),\n      \
    \                  \"-o\", str(exe)], check=True)\n        got = subprocess.run([str(exe)],\
    \ input=\"\".join(lines), capture_output=True, text=True, check=True)\n    actual\
    \ = got.stdout.splitlines()\n    assert len(actual) == len(expected)\n    for\
    \ i, (line, exp) in enumerate(zip(actual, expected)):\n        if exp is None:\n\
    \            assert line == \"none\"\n        else:\n            a, b, carry,\
    \ upper, lower = map(int, line.split())\n            assert ((carry << 128) |\
    \ (upper << 64) | lower, a, b) == exp, (i, cases[i], exp, line)\n    print(f\"\
    {len(expected)-2} quadratic oracle clouds, and {n}/{m} point planar/torus witnesses\"\
    )\n\n\nif __name__ == \"__main__\":\n    main()\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/closest_pair_2d.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/closest_pair_2d.py
layout: document
redirect_from:
- /library/tests/closest_pair_2d.py
- /library/tests/closest_pair_2d.py.html
title: tests/closest_pair_2d.py
---
