---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/math/maximal_minors.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u6700\u5927\u5C0F\u884C\u5217\u5F0F\u306E\u4E00\
      \u62EC\u8A08\u7B97"
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: daily/graph/DirectedEulerCircuitCount.hpp
    title: "\u6709\u5411\u30B0\u30E9\u30D5\u306E\u30AA\u30A4\u30E9\u30FC\u9589\u8DEF\
      \u6570 (DirectedEulerCircuitCount)"
  - icon: ':warning:'
    path: tests/arborescence.cpp
    title: tests/arborescence.cpp
  - icon: ':warning:'
    path: tests/daily_capacity_and_euler.cpp
    title: tests/daily_capacity_and_euler.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/count-directed-euler-circuits.test.cpp
    title: verify/verify-yosupo-graph/count-directed-euler-circuits.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-matrix-det-maximal-minors.test.cpp
    title: verify/verify-yosupo-math/yosupo-matrix-det-maximal-minors.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/arborescence_weights.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/arborescence_weights.hpp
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
    }\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/arborescence_weights.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/arborescence_weights.hpp.html\n\
    #include <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\
    #include \"../math/maximal_minors.hpp\"\n\nnamespace eez::daily {\n// Sum of products\
    \ of edge weights over spanning trees directed toward each root.\ntemplate<class\
    \ F>\nstd::vector<F> arborescence_weights(int n, const std::vector<std::tuple<int,\
    \ int, F>>& edges) {\n    if (n < 0) throw std::invalid_argument(\"negative vertex\
    \ count\");\n    // Transposed out-Laplacian without its last row.\n    std::vector<std::vector<F>>\
    \ a(n ? n - 1 : 0, std::vector<F>(n, F(0)));\n    for (const auto& [u, v, w] :\
    \ edges) {\n        if (u < 0 || u >= n || v < 0 || v >= n) throw std::invalid_argument(\"\
    invalid endpoint\");\n        if (u == v) continue;\n        if (u < n - 1) a[u][u]\
    \ += w;\n        if (v < n - 1) a[v][u] -= w;\n    }\n    if (!n) return {};\n\
    \    return signed_maximal_minors(std::move(a));\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/maximal_minors.hpp
  isVerificationFile: false
  path: daily/graph/arborescence_weights.hpp
  requiredBy:
  - tests/arborescence.cpp
  - tests/daily_capacity_and_euler.cpp
  - daily/graph/DirectedEulerCircuitCount.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/count-directed-euler-circuits.test.cpp
  - verify/verify-yosupo-math/yosupo-matrix-det-maximal-minors.test.cpp
documentation_of: daily/graph/arborescence_weights.hpp
layout: document
title: "\u5168\u3066\u306E\u6839\u306B\u5BFE\u3059\u308B\u6709\u5411\u5168\u57DF\u6728\
  \u306E\u91CD\u307F\u548C"
---

各頂点を根としたときの、**根に向かう**有向全域木の重み和を一括で求める。
根以外の各頂点から辺を 1 本ずつ選び、どこから出発しても根に着くようにする。
木の重みは選んだ辺の重みの積。全ての辺の重みを 1 にすれば本数を数えられる。

## API

```cpp
#include "daily/graph/arborescence_weights.hpp"
using eez::daily::arborescence_weights;
```

- `arborescence_weights(n, edges)` は長さ `n` の `std::vector<F>` を返す。
  要素 `r` が根 `r` に対する答え。根から外へ向かう木は全辺を反転して渡す。
- `n` は `int`。辺列は `std::vector<std::tuple<int, int, F>>`。
  `(u, v, w)` は重み `w` の辺 `u → v`。自己ループは無視し、多重辺は別々に数える。
- 空グラフでは `{}`、1 頂点では空積により `{1}`。
  `n < 0` または端点が `[0, n)` の外なら `std::invalid_argument` を投げる。
- `F` は素数を法とする modint など、零判定が正確な体を使う。
  `F(0)`, `F(1)`, `==`, `-`, `*`, `+=`, `-=`, `*=`, 非零元の `.inv()` が必要。
  重みの相殺があるため、答え 0 は必ずしも木が存在しないことを意味しない。

### 使用例

```cpp
#include "daily/graph/arborescence_weights.hpp"
#include "daily/convolution/ntt998.hpp"

int main() {
    using F = eez::daily::ntt998::mint;
    std::vector<std::tuple<int, int, F>> edges{
        {0, 1, 2}, {0, 1, 3}, {1, 0, 7}
    };
    auto t = eez::daily::arborescence_weights(2, edges);
    // 根 0 には 1 → 0 のみ。根 1 には 0 → 1 の 2 通り。
    return t[0] == F(7) && t[1] == F(5) ? 0 : 1;
}
```

### 原理と計算量

各辺 $u \to v$ の重みを $L_{uu}$ に足し、$L_{uv}$ から引いて
出次数ラプラシアン $L$ を作る。有向行列木定理より、
根 $r$ の答えは $L$ の第 $r$ 行・第 $r$ 列を除いた行列式である。

$L^\top$ の列和は 0 なので、同じ列の余因子は全て等しい。
したがって $L^\top$ の最終行を除き、
`signed_maximal_minors` を 1 回呼ぶだけで全ての主余因子が得られる。
特定の根の答えで割らないため、その値が 0 でもよい。

辺数を $E$ として、体の演算は $O(n^3+E)$ 回、逆元は高々 $n-1$ 回
（$n \ge 1$）。入力を除く空間は $O(n^2)$。疎グラフでも密行列を作る。
