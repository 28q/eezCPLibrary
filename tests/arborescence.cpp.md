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
  bundledCode: "#line 2 \"daily/graph/arborescence_weights.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/arborescence_weights.hpp.html\n\
    #include <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\
    #line 2 \"daily/math/maximal_minors.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/maximal_minors.hpp.html\n\
    #include <cstddef>\n#include <numeric>\n#line 8 \"daily/math/maximal_minors.hpp\"\
    \n\nnamespace eez::daily {\n// m x (m+1) over a field: entry j = (-1)^(m+j) det(A\
    \ without column j).\ntemplate<class F>\nstd::vector<F> signed_maximal_minors(std::vector<std::vector<F>>\
    \ a) {\n    using std::size_t;\n    const size_t m = a.size();\n    for (const\
    \ auto& row : a)\n        if (row.size() != m + 1) throw std::invalid_argument(\"\
    expected m x (m+1)\");\n    std::vector<size_t> col(m + 1);\n    std::iota(col.begin(),\
    \ col.end(), size_t{0});\n    std::vector<F> y(m + 1, F(0));\n    F det(1);\n\
    \    for (size_t i = 0; i < m; ++i) {\n        size_t p = i;\n        while (p\
    \ <= m && a[i][p] == F(0)) ++p;\n        if (p > m) return y; // dependent rows:\
    \ all maximal minors vanish\n        if (p != i) {\n            for (auto& row\
    \ : a) std::swap(row[i], row[p]);\n            std::swap(col[i], col[p]);\n  \
    \          det = F(0) - det;\n        }\n        det *= a[i][i];\n        const\
    \ F inv = a[i][i].inv();\n        for (size_t j = i + 1; j <= m; ++j) a[i][j]\
    \ *= inv;\n        for (size_t k = i + 1; k < m; ++k)\n            if (!(a[k][i]\
    \ == F(0)))\n                for (size_t j = i + 1; j <= m; ++j) a[k][j] -= a[k][i]\
    \ * a[i][j];\n    }\n    // Ay = 0; the minor at the one free column fixes the\
    \ scale.\n    y[col[m]] = det;\n    for (size_t i = m; i-- > 0;)\n        for\
    \ (size_t j = i + 1; j <= m; ++j) y[col[i]] -= a[i][j] * y[col[j]];\n    return\
    \ y;\n}\n} // namespace eez::daily\n#line 8 \"daily/graph/arborescence_weights.hpp\"\
    \n\nnamespace eez::daily {\n// Sum of products of edge weights over spanning trees\
    \ directed toward each root.\ntemplate<class F>\nstd::vector<F> arborescence_weights(int\
    \ n, const std::vector<std::tuple<int, int, F>>& edges) {\n    if (n < 0) throw\
    \ std::invalid_argument(\"negative vertex count\");\n    // Transposed out-Laplacian\
    \ without its last row.\n    std::vector<std::vector<F>> a(n ? n - 1 : 0, std::vector<F>(n,\
    \ F(0)));\n    for (const auto& [u, v, w] : edges) {\n        if (u < 0 || u >=\
    \ n || v < 0 || v >= n) throw std::invalid_argument(\"invalid endpoint\");\n \
    \       if (u == v) continue;\n        if (u < n - 1) a[u][u] += w;\n        if\
    \ (v < n - 1) a[v][u] -= w;\n    }\n    if (!n) return {};\n    return signed_maximal_minors(std::move(a));\n\
    }\n} // namespace eez::daily\n#line 2 \"tests/arborescence.cpp\"\n#include <algorithm>\n\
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
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/arborescence.cpp
layout: document
redirect_from:
- /library/tests/arborescence.cpp
- /library/tests/arborescence.cpp.html
title: tests/arborescence.cpp
---
