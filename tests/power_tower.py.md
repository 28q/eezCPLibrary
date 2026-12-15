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
  code: "\"\"\"Small exact towers use Python big integers; the final power stays modular.\"\
    \"\"\nfrom itertools import product\nimport os\nfrom pathlib import Path\nimport\
    \ random\nimport shlex\nimport subprocess\nimport tempfile\n\nDRIVER = r\"\"\"\
    \n#include \"daily/math/PowerTower.hpp\"\n#include <cassert>\n#include <cstdint>\n\
    #include <iostream>\n#include <limits>\n#include <map>\n#include <stdexcept>\n\
    #include <vector>\n\nusing namespace eez::daily;\nusing U = std::uint64_t;\n\n\
    int main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    constexpr U high = std::numeric_limits<U>::max();\n    const PowerTowerModulus\
    \ wide(high), pow2(U(1) << 63);\n    assert(tetration_mod(0, high, wide) == 0\
    \ && tetration_mod(0, high - 1, wide) == 1);\n    assert(tetration_mod(high -\
    \ 1, high, wide) == 1);\n    assert(tetration_mod(high, high, wide) == 0 && tetration_mod(2,\
    \ high, pow2) == 0);\n    assert(tetration_capped(0, high, 1) == 0 && tetration_capped(2,\
    \ high, high) == high);\n    assert(tetration_mod(high, 0, wide) == 1 && tetration_mod(high,\
    \ high, PowerTowerModulus(1)) == 0);\n    std::vector<U> long_zero(1000000);\n\
    \    const PowerTowerIndex zeros(long_zero);\n    assert(zeros.mod(0, long_zero.size(),\
    \ wide) == 1 && zeros.mod(1, long_zero.size(), wide) == 0);\n    assert(zeros.capped(1,\
    \ long_zero.size(), 5) == 0 && zeros.capped(2, long_zero.size(), 1) == 1);\n \
    \   assert(zeros.capped(0, 0, 0) == 0 && zeros.capped(0, 0, 1) == 1);\n    long_zero.back()\
    \ = 7;\n    const PowerTowerIndex positive_suffix(long_zero);\n    assert(positive_suffix.mod(0,\
    \ long_zero.size(), wide) == 0);\n    assert(positive_suffix.mod(1, long_zero.size(),\
    \ wide) == 1);\n    bool bad = false;\n    try { (void)PowerTowerModulus(0); }\
    \ catch (const std::invalid_argument&) { bad = true; }\n    assert(bad);\n   \
    \ bad = false;\n    try { (void)zeros.capped(7, 2, 0); } catch (const std::out_of_range&)\
    \ { bad = true; }\n    assert(bad);\n    std::map<U, PowerTowerModulus> plans;\n\
    \    std::size_t n, q;\n    while (std::cin >> n >> q) {\n        std::vector<U>\
    \ a(n);\n        for (U& b : a) std::cin >> b;\n        const PowerTowerIndex\
    \ index(a);\n        for (std::size_t i = 0; i < q; ++i) {\n            std::size_t\
    \ l, r;\n            U m, cap;\n            std::cin >> l >> r >> m >> cap;\n\
    \            const auto& plan = plans.try_emplace(m, m).first->second;\n     \
    \       std::cout << index.mod(l, r, plan) << ' ' << index.capped(l, r, cap) <<\
    \ '\\n';\n        }\n    }\n}\n\"\"\"\n\n\ndef expected(xs, mod, cap):\n    if\
    \ not xs:\n        return 1 % mod, min(cap, 1)\n    e = 1\n    for b in xs[:0:-1]:\n\
    \        if b >= 2 and b.bit_length() * e > 8192:\n            return None\n \
    \       e = b ** e\n    b = xs[0]\n    if b <= 1 or e < 64:\n        exact = b\
    \ ** e\n    else:\n        exact = cap  # b>=2 and e>=64 suffice for any uint64\
    \ cap.\n    return pow(b, e, mod), min(cap, exact)\n\n\ndef main():\n    rng =\
    \ random.Random(298437)\n    hi = (1 << 64) - 1\n    wide = [hi, hi - 1, (1 <<\
    \ 63), (1 << 63) - 1, 18446744073709551557]\n    mods = list(range(1, 150)) +\
    \ [256, 243, 1728, 1_000_000_000, 998244353] + wide\n    configs = [list(p) for\
    \ k in range(5) for p in product(range(4), repeat=k)]\n    configs += [rng.choices([0,\
    \ 0, 1, 1, 2, 3, 4, 5, hi], k=rng.randrange(1, 12))\n                for _ in\
    \ range(300)]\n    for m in (8, 32, 81, 256, 729, 1 << 63):\n        phi = m //\
    \ 2 if m % 2 == 0 else m // 3 * 2\n        configs.extend([[a, phi + delta] for\
    \ a in (0, 1, 2, 3, hi) for delta in (-1, 0, 1)])\n    configs += [[3, 3, 3, 3],\
    \ [2, 2, 2, 2, 2], [hi, hi], [hi, 0, 0, 0]]\n    payload, answers = [], []\n \
    \   for row in configs:\n        queries = []\n        for l in range(len(row)\
    \ + 1):\n            for r in range(l, len(row) + 1):\n                for m in\
    \ [rng.choice(mods), rng.choice(mods), rng.choice(wide), rng.choice(mods)]:\n\
    \                    cap = rng.choice([0, 1, 2, 3, 32, 63, 64, 65, (1 << 63),\
    \ hi, rng.getrandbits(64)])\n                    ans = expected(row[l:r], m, cap)\n\
    \                    if ans is not None:\n                        queries.append(f\"\
    {l} {r} {m} {cap}\\n\")\n                        answers.append(ans)\n       \
    \ payload.append(f\"{len(row)} {len(queries)}\\n\")\n        payload.append(\"\
    \ \".join(map(str, row)) + \"\\n\")\n        payload.extend(queries)\n    with\
    \ tempfile.TemporaryDirectory() as tmp:\n        src = Path(tmp) / \"driver.cpp\"\
    \n        exe = Path(tmp) / \"driver\"\n        src.write_text(DRIVER)\n     \
    \   repo = Path(__file__).resolve().parent.parent\n        flags = shlex.split(os.environ.get(\"\
    POWER_TOWER_TEST_FLAGS\", \"-O2 -Wall -Wextra -Werror -mno-avx -mno-avx2\"))\n\
    \        subprocess.run([os.environ.get(\"CXX\", \"g++\"), \"-std=c++20\", *flags,\
    \ \"-I\", str(repo), str(src),\n                        \"-o\", str(exe)], check=True)\n\
    \        got = subprocess.run([str(exe)], input=\"\".join(payload), capture_output=True,\
    \ text=True, check=True)\n    assert [tuple(map(int, line.split())) for line in\
    \ got.stdout.splitlines()] == answers\n    print(f\"{len(answers)} exact big-integer\
    \ range checks\")\n\n\nif __name__ == \"__main__\":\n    main()\n"
  dependsOn: []
  isVerificationFile: false
  path: tests/power_tower.py
  requiredBy: []
  timestamp: '1970-01-01 00:00:00+00:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/power_tower.py
layout: document
redirect_from:
- /library/tests/power_tower.py
- /library/tests/power_tower.py.html
title: tests/power_tower.py
---
