---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/arborescence_weights.hpp
    title: "\u5168\u3066\u306E\u6839\u306B\u5BFE\u3059\u308B\u6709\u5411\u5168\u57DF\
      \u6728\u306E\u91CD\u307F\u548C"
  - icon: ':heavy_check_mark:'
    path: daily/math/maximal_minors.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u6700\u5927\u5C0F\u884C\u5217\u5F0F\u306E\u4E00\
      \u62EC\u8A08\u7B97"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/graph/arborescence_weights.hpp: line 2: #pragma once found in a non-first\
    \ line\n"
  code: "#include \"../daily/graph/arborescence_weights.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <random>\n\nusing namespace eez::daily;\n\n// Frequent\
    \ cancellations, including cases where the only convenient root vanishes.\nstruct\
    \ F {\n    int x;\n    F(int a) : x((a % 5 + 5) % 5) {}\n    F& operator+=(F b)\
    \ { return *this = x + b.x; }\n    F& operator-=(F b) { return *this = x - b.x;\
    \ }\n    F& operator*=(F b) { return *this = x * b.x; }\n    friend F operator-(F\
    \ a, F b) { return a -= b; }\n    friend F operator*(F a, F b) { return a *= b;\
    \ }\n    friend bool operator==(F, F) = default;\n    F inv() const { assert(x);\
    \ return x * x * x; }\n};\n\nusing Matrix = std::vector<std::vector<F>>;\nusing\
    \ Edges = std::vector<std::tuple<int, int, F>>;\n\n// Leibniz formula on each\
    \ deleted-column matrix, independent of elimination.\nvoid check_minors(const\
    \ Matrix& a) {\n    const int m = a.size();\n    const auto y = signed_maximal_minors(a);\n\
    \    assert(int(y.size()) == m + 1);\n    for (int skip = 0; skip <= m; ++skip)\
    \ {\n        std::vector<int> p;\n        for (int j = 0; j <= m; ++j) if (j !=\
    \ skip) p.push_back(j);\n        F det = 0;\n        do {\n            int parity\
    \ = (m + skip) % 2;\n            F term = 1;\n            for (int i = 0; i <\
    \ m; ++i) {\n                term *= a[i][p[i]];\n                for (int j =\
    \ 0; j < i; ++j) parity ^= p[j] > p[i];\n            }\n            det += parity\
    \ ? F(0) - term : term;\n        } while (std::next_permutation(p.begin(), p.end()));\n\
    \        assert(y[skip] == det);\n    }\n}\n\n// Choose one outgoing edge for\
    \ each non-root and trace every path.\nvoid check_graph(int n, const Edges& edges)\
    \ {\n    std::vector<F> expected(n, 0);\n    std::vector<int> next(n);\n    for\
    \ (int r = 0; r < n; ++r) {\n        auto visit = [&](auto&& self, int i, F product)\
    \ -> void {\n            if (i == n) {\n                for (int u = 0; u < n;\
    \ ++u) {\n                    int v = u;\n                    for (int k = 0;\
    \ k < n && v != r; ++k) v = next[v];\n                    if (v != r) return;\n\
    \                }\n                expected[r] += product;\n            } else\
    \ if (i == r) {\n                self(self, i + 1, product);\n            } else\
    \ {\n                for (auto [u, v, w] : edges) if (u == i) {\n            \
    \        next[u] = v;\n                    self(self, i + 1, product * w);\n \
    \               }\n            }\n        };\n        visit(visit, 0, 1);\n  \
    \  }\n    assert(arborescence_weights(n, edges) == expected);\n}\n\nint main()\
    \ {\n    check_minors({});\n    check_minors({{0, 0, 1}, {0, 1, 2}});\n    check_minors({{1,\
    \ 2, 3}, {2, 4, 6}});\n    check_graph(0, {});\n    check_graph(1, {{0, 0, 2}});\n\
    \    check_graph(2, {{0, 1, -2}, {0, 1, 6}, {1, 0, 2}, {1, 0, 3}, {0, 0, 1}});\n\
    \    check_graph(4, {{0, 1, 2}, {1, 0, 1}, {2, 3, 1}, {3, 2, 1}});\n    check_graph(3,\
    \ {{2, 1, 2}, {1, 0, 4}});\n    check_graph(2, {{0, 1, 2}, {0, 1, 3}, {1, 0, 4}});\n\
    \    std::mt19937 rng(314159);\n    for (int t = 0; t < 1500; ++t) {\n       \
    \ int m = rng() % 7;\n        Matrix a(m, std::vector<F>(m + 1, 0));\n       \
    \ for (auto& row : a) for (F& v : row) v = int(rng() % 5);\n        check_minors(a);\n\
    \        int n = 1 + rng() % 6;\n        Edges edges;\n        for (int e = rng()\
    \ % 16; e > 0; --e)\n            edges.emplace_back(rng() % n, rng() % n, int(rng()\
    \ % 5));\n        check_graph(n, edges);\n    }\n    auto rejects = [](auto f)\
    \ {\n        try { f(); } catch (const std::invalid_argument&) { return; }\n \
    \       assert(false);\n    };\n    rejects([] { signed_maximal_minors(Matrix{{1}});\
    \ });\n    rejects([] { arborescence_weights(-1, Edges{}); });\n    rejects([]\
    \ { arborescence_weights(0, Edges{{0, 0, 0}}); });\n    rejects([] { arborescence_weights(2,\
    \ Edges{{0, -1, 1}}); });\n}\n"
  dependsOn:
  - daily/graph/arborescence_weights.hpp
  - daily/math/maximal_minors.hpp
  isVerificationFile: false
  path: tests/arborescence.cpp
  requiredBy: []
  timestamp: '2026-12-15 22:12:18+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/arborescence.cpp
layout: document
redirect_from:
- /library/tests/arborescence.cpp
- /library/tests/arborescence.cpp.html
title: tests/arborescence.cpp
---
