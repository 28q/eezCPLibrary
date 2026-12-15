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
  code: "\"\"\"Exact independent vertex-enumeration checks for optimum and certificates.\"\
    \"\"\nfrom fractions import Fraction\nfrom itertools import combinations\nimport\
    \ os\nfrom pathlib import Path\nimport random\nimport shlex\nimport subprocess\n\
    import tempfile\n\n\ndef brute(box, constraints, objective):\n    xl, xr, yl,\
    \ yr = box\n    cx, cy = objective\n    h = [(1, 0, xr), (-1, 0, -xl), (0, 1,\
    \ yr), (0, -1, -yl)] + constraints\n    best = None\n    for (a, b, c), (d, e,\
    \ f) in combinations(h, 2):\n        den = a*e - b*d\n        if not den:\n  \
    \          continue\n        x, y = c*e - b*f, a*f - c*d\n        if den < 0:\n\
    \            x, y, den = -x, -y, -den\n        if any(p*x + q*y > z*den for p,\
    \ q, z in h):\n            continue\n        u, v = Fraction(x, den), Fraction(y,\
    \ den)\n        cand = (cx*u + cy*v, -u, -v)\n        if best is None or cand\
    \ > best:\n            best = cand\n    return None if best is None else (-best[1],\
    \ -best[2])\n\n\ndef parse(line, constraints):\n    p = line.split()\n    if p[0]\
    \ == \"yes\":\n        x, y, d, k, *ids = map(int, p[1:])\n        assert d >\
    \ 0 and k <= 2\n        value = Fraction(x, d), Fraction(y, d)\n    else:\n  \
    \      assert p[0] == \"no\"\n        k, *ids = map(int, p[1:])\n        assert\
    \ k <= 3\n        value = None\n    assert k == len(set(ids)) and all(0 <= i <\
    \ len(constraints) for i in ids)\n    return value, [constraints[i] for i in ids]\n\
    \n\ndef main():\n    rng = random.Random(471372)\n    h = 1 << 30\n    test =\
    \ [\n        ((0, 2, 0, 2), [(1, 1, 1)], (1, 1)),\n        ((0, 1, 0, 1), [(0,\
    \ 0, -1)], (0, 1)),\n        ((0, 1, 0, 1), [(1, 0, 0), (-1, 0, -1)], (1, 1)),\n\
    \        ((0, 1, 0, 1), [(1, 0, 0), (0, 1, 0), (-1, -1, -1)], (0, 0)),\n     \
    \   ((-h, h, -h, h), [(h, h-1, h), (h-1, -h, 0), (-h, 1-h, 0)], (h, h-1)),\n \
    \       ((-h, h, -h, h), [], (0, 0)),\n    ]\n    for i in range(10000):\n   \
    \     xl, xr = sorted(rng.choices(range(-15, 16), k=2))\n        yl, yr = sorted(rng.choices(range(-15,\
    \ 16), k=2))\n        if i % 5 == 0:\n            xr = xl\n        if i % 9 ==\
    \ 0:\n            yr = yl\n        s = (h // 20) if i % 7 == 0 else 1\n      \
    \  p = (rng.randint(xl, xr), rng.randint(yl, yr))\n        constraints = []\n\
    \        for _ in range(rng.randrange(11)):\n            a, b = rng.randint(-12,\
    \ 12), rng.randint(-12, 12)\n            if i % 3 == 0:\n                rhs =\
    \ a*p[0] + b*p[1] + rng.randrange(8)\n                if s > 1:\n            \
    \        rhs = max(-20, min(20, rhs))\n            else:\n                rhs\
    \ = rng.randint(-20, 20)\n            constraints.append((s*a, s*b, s*rhs))\n\
    \        objective = (s*rng.randint(-8, 8), s*rng.randint(-8, 8))\n        box\
    \ = tuple(s*x for x in (xl, xr, yl, yr)) if i % 49 == 0 else (xl, xr, yl, yr)\n\
    \        test.append((box, constraints, objective))\n\n    big = [(-1, -1, 0),\
    \ (1, 1, 0)] + [(1, 0, x) for x in range(1, 200001)]\n    big_box, big_objective\
    \ = (-h, h, -h, h), (1, 0)\n    invalid = [((1, 0, 0, 1), [], (1, 0)), ((0, h+1,\
    \ 0, 1), [], (1, 0)),\n               ((0, 1, 0, 1), [(0, 0, -h-1)], (0, 0)),\
    \ ((0, 1, 0, 1), [], (-h-1, 0))]\n    inputs = [str(len(test) + len(invalid) +\
    \ 1)]\n    for box, cs, obj in test + [(big_box, big, big_objective)] + invalid:\n\
    \        inputs.append(\" \".join(map(str, [len(cs), *box, *obj, rng.getrandbits(64)])))\n\
    \        inputs.extend(\" \".join(map(str, c)) for c in cs)\n    with tempfile.TemporaryDirectory()\
    \ as tmp:\n        exe = Path(tmp) / \"driver\"\n        repo = Path(__file__).resolve().parent.parent\n\
    \        flags = shlex.split(os.environ.get(\"LP2_TEST_FLAGS\", \"-O2 -Wall -Wextra\
    \ -Werror -mno-avx -mno-avx2\"))\n        subprocess.run([os.environ.get(\"CXX\"\
    , \"g++\"), \"-std=c++20\", *flags,\n                        str(repo / \"verify/custom/bounded_linear_program_2.cpp\"\
    ), \"-o\", str(exe)], check=True)\n        out = subprocess.run([str(exe)], input=\"\
    \\n\".join(inputs) + \"\\n\", check=True,\n                             capture_output=True,\
    \ text=True).stdout.splitlines()\n    assert len(out) == len(test) + len(invalid)\
    \ + 1\n    infeasible = 0\n    for line, (box, cs, obj) in zip(out, test):\n \
    \       got, certificate = parse(line, cs)\n        expected = brute(box, cs,\
    \ obj)\n        assert got == expected, (box, cs, obj, got, expected)\n      \
    \  assert brute(box, certificate, obj) == expected\n        infeasible += got\
    \ is None\n    got, certificate = parse(out[len(test)], big)\n    assert got ==\
    \ (1, -1) and brute(big_box, certificate, big_objective) == got\n    assert out[-len(invalid):]\
    \ == [\"invalid\"] * len(invalid)\n    print(f\"{len(test)} independent optima\
    \ and certificates, including {infeasible} infeasible\")\n\n\nif __name__ == \"\
    __main__\":\n    main()\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/bounded_linear_program_2.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/bounded_linear_program_2.py
layout: document
redirect_from:
- /library/tests/bounded_linear_program_2.py
- /library/tests/bounded_linear_program_2.py.html
title: tests/bounded_linear_program_2.py
---
