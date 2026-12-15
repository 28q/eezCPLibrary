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
  code: "\"\"\"Independent integer oracle by enumerating support sets and rational\
    \ circles.\"\"\"\nimport os\nfrom pathlib import Path\nimport random\nimport shlex\n\
    import subprocess\nimport tempfile\n\nDRIVER = r\"\"\"\n#include \"daily/geometry/MinimumEnclosingCircle.hpp\"\
    \n#include <cassert>\n#include <cstdint>\n#include <iostream>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\nusing namespace eez::daily;\n\nstatic\
    \ void print(__int128_t n) {\n    if (n < 0) { std::cout << '-'; n = -n; }\n \
    \   char digits[40]; int k = 0;\n    do { digits[k++] = '0' + n % 10; n /= 10;\
    \ } while (n);\n    while (k) std::cout << digits[--k];\n    std::cout << ' ';\n\
    }\n\nint main() {\n    using M = MinimumEnclosingCircle;\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    const std::vector<CirclePoint> empty;\n    const\
    \ M none(empty);\n    assert(none.support().empty() && !none.center() && !none.approximate_radius());\n\
    \    assert(none.locate({0, 0}) == M::Location::outside);\n    auto line = empty;\n\
    \    for (int i = 0; i < 100000; ++i) line.push_back({i, i});\n    const M large(line);\n\
    \    assert(large.support().size() == 2 && large.locate(line[1]) == M::Location::inside);\n\
    \    assert(large.locate(line.front()) == M::Location::boundary);\n    assert(large.locate(line.back())\
    \ == M::Location::boundary);\n    const auto extremes = std::numeric_limits<std::int64_t>::min();\n\
    \    bool bad = false;\n    try { (void)none.locate({extremes, 0}); } catch (const\
    \ std::out_of_range&) { bad = true; }\n    assert(bad);\n    bad = false;\n  \
    \  line[0] = {0, extremes};\n    try { (void)M(line); } catch (const std::out_of_range&)\
    \ { bad = true; }\n    assert(bad);\n    int n, q;\n    std::uint64_t seed;\n\
    \    while (std::cin >> n >> q >> seed) {\n        std::vector<CirclePoint> p(n);\n\
    \        for (auto& point : p) std::cin >> point.x >> point.y;\n        const\
    \ M circle(p, seed);\n        for (auto i : circle.support()) assert(i < p.size()\
    \ && circle.locate(p[i]) == M::Location::boundary);\n        const auto c = *circle.center();\n\
    \        print(c.x_numerator); print(c.y_numerator); print(c.denominator);\n \
    \       std::cout.precision(20);\n        std::cout << *circle.approximate_radius()\
    \ << ' ';\n        for (int j = 0; j < q; ++j) {\n            CirclePoint point;\n\
    \            std::cin >> point.x >> point.y;\n            const auto loc = circle.locate(point);\n\
    \            std::cout << (loc == M::Location::boundary ? 'b' : loc == M::Location::inside\
    \ ? 'i' : 'o');\n        }\n        std::cout << '\\n';\n    }\n}\n\"\"\"\n\n\n\
    def norm(p):\n    return p[0] ** 2 + p[1] ** 2\n\n\ndef distance2(p, x, y, d):\n\
    \    return (p[0] * d - x) ** 2 + (p[1] * d - y) ** 2\n\n\ndef naive(points):\n\
    \    best = None\n\n    def consider(x, y, d, p):\n        nonlocal best\n   \
    \     if not d:\n            return\n        if d < 0:\n            x, y, d =\
    \ -x, -y, -d\n        r2 = distance2(p, x, y, d)\n        if best is not None\
    \ and r2 * best[2] ** 2 >= best[3] * d ** 2:\n            return\n        if all(distance2(q,\
    \ x, y, d) <= r2 for q in points):\n            best = (x, y, d, r2)\n\n    for\
    \ i, a in enumerate(points):\n        ax, ay = a\n        consider(ax, ay, 1,\
    \ a)\n        for j, b in enumerate(points[:i]):\n            bx, by = b\n   \
    \         consider(ax + bx, ay + by, 2, a)\n            for c in points[:j]:\n\
    \                cx, cy = c\n                d = 2 * (ax * (by - cy) + bx * (cy\
    \ - ay) + cx * (ay - by))\n                x = norm(a) * (by - cy) + norm(b) *\
    \ (cy - ay) + norm(c) * (ay - by)\n                y = norm(a) * (cx - bx) + norm(b)\
    \ * (ax - cx) + norm(c) * (bx - ax)\n                consider(x, y, d, a)\n  \
    \  assert best is not None\n    return best\n\n\ndef main():\n    import math\n\
    \n    repo = Path(__file__).resolve().parent.parent\n    rng = random.Random(750154)\n\
    \    h = 1 << 30\n    extreme = [(-h, -h), (-h, h), (h, -h), (h, h), (h-2, h),\
    \ (-h, -h+1),\n               (0, 0), (h, 0), (-h, 0), (-h+1, h-1), (h-1, -h)]\n\
    \    cocircular = [(5, 0), (0, 5), (-5, 0), (0, -5), (3, 4), (-3, 4), (-4, 3),\n\
    \                  (4, -3), (0, 0), (4, 0)]\n    clouds = [[(h, -h)], extreme]\
    \ + [cocircular] * 100\n    for t in range(5000):\n        p = []\n        for\
    \ _ in range(rng.randint(1, 11)):\n            x, y = rng.randint(-15, 15), rng.randint(-15,\
    \ 15)\n            if t % 5 == 0:\n                p.append((x, 3*x))\n      \
    \      elif t % 5 == 1:\n                p.append(rng.choice(extreme))\n     \
    \       elif t % 5 == 2:\n                p.append((x % 3, y % 3))\n         \
    \   else:\n                p.append((x, y))\n        clouds.append(p)\n\n    inputs,\
    \ expected = [], []\n    for p in clouds:\n        q = p + [(0, 0), (-12, 15),\
    \ (25, 28), (-h, h)]\n        inputs.append(f\"{len(p)} {len(q)} {rng.getrandbits(64)}\\\
    n\")\n        inputs.extend(f\"{x} {y}\\n\" for x, y in p + q)\n        x, y,\
    \ d, r2 = naive(p)\n        values = [distance2(point, x, y, d) for point in q]\n\
    \        labels = \"\".join(\"i\" if e < r2 else \"o\" if e > r2 else \"b\" for\
    \ e in values)\n        expected.append((x, y, d, math.sqrt(r2) / d, labels))\n\
    \    with tempfile.TemporaryDirectory() as tmp:\n        src = Path(tmp) / \"\
    driver.cpp\"\n        exe = Path(tmp) / \"driver\"\n        src.write_text(DRIVER)\n\
    \        flags = shlex.split(os.environ.get(\"MEC_TEST_FLAGS\", \"-O2 -Wall -Wextra\
    \ -Werror -mno-avx -mno-avx2\"))\n        subprocess.run([os.environ.get(\"CXX\"\
    , \"g++\"), \"-std=c++20\", *flags, \"-I\", str(repo), str(src),\n           \
    \             \"-o\", str(exe)], check=True)\n        got = subprocess.run([str(exe)],\
    \ input=\"\".join(inputs), capture_output=True, text=True, check=True)\n    lines\
    \ = got.stdout.splitlines()\n    assert len(lines) == len(expected)\n    for line,\
    \ (x, y, d, radius, labels) in zip(lines, expected):\n        cx, cy, cd, cr,\
    \ cl = line.split()\n        assert int(cd) > 0 and int(cx) * d == x * int(cd)\
    \ and int(cy) * d == y * int(cd)\n        assert math.isclose(float(cr), radius,\
    \ rel_tol=1e-12, abs_tol=1e-12)\n        assert labels == cl, (labels, cl)\n\n\
    \nif __name__ == \"__main__\":\n    main()\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/minimum_enclosing_circle.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/minimum_enclosing_circle.py
layout: document
redirect_from:
- /library/tests/minimum_enclosing_circle.py
- /library/tests/minimum_enclosing_circle.py.html
title: tests/minimum_enclosing_circle.py
---
