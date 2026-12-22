---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: daily/graph/DirectedEulerCircuitCount.hpp
    title: "\u6709\u5411\u30B0\u30E9\u30D5\u306E\u30AA\u30A4\u30E9\u30FC\u9589\u8DEF\
      \u6570 (DirectedEulerCircuitCount)"
  - icon: ':heavy_check_mark:'
    path: daily/graph/arborescence_weights.hpp
    title: "\u5168\u3066\u306E\u6839\u306B\u5BFE\u3059\u308B\u6709\u5411\u5168\u57DF\
      \u6728\u306E\u91CD\u307F\u548C"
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
    - https://28q.github.io/eezCPLibrary/daily/math/maximal_minors.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/maximal_minors.hpp
  bundledCode: "#line 2 \"daily/math/maximal_minors.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/maximal_minors.hpp.html\n\
    #include <cstddef>\n#include <numeric>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n// m x (m+1) over a field: entry\
    \ j = (-1)^(m+j) det(A without column j).\ntemplate<class F>\nstd::vector<F> signed_maximal_minors(std::vector<std::vector<F>>\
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
    \ y;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/maximal_minors.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/maximal_minors.hpp.html\n#include\
    \ <cstddef>\n#include <numeric>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n// m x (m+1) over a field: entry j = (-1)^(m+j)\
    \ det(A without column j).\ntemplate<class F>\nstd::vector<F> signed_maximal_minors(std::vector<std::vector<F>>\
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
    \ y;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/maximal_minors.hpp
  requiredBy:
  - tests/arborescence.cpp
  - tests/daily_capacity_and_euler.cpp
  - daily/graph/arborescence_weights.hpp
  - daily/graph/DirectedEulerCircuitCount.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/count-directed-euler-circuits.test.cpp
  - verify/verify-yosupo-math/yosupo-matrix-det-maximal-minors.test.cpp
documentation_of: daily/math/maximal_minors.hpp
layout: document
title: "\u7B26\u53F7\u4ED8\u304D\u6700\u5927\u5C0F\u884C\u5217\u5F0F\u306E\u4E00\u62EC\
  \u8A08\u7B97"
---

$m$ 行 $m+1$ 列の行列 $A$ に最後の行 $b$ を追加したとき、
行列式を $b$ の一次式として表す係数を求める。
同じ $A$ に対して最後の行だけが変わる場合、以降は内積だけでよい。

## API

```cpp
#include "daily/math/maximal_minors.hpp"
using eez::daily::signed_maximal_minors;
```

- `signed_maximal_minors(a)` は `std::vector<std::vector<F>>` を値で受け取り、
  長さ $m+1$ の `std::vector<F>` を返す。
- 列は 0 始まり。第 $j$ 列を除いた行列を $A_{-j}$ とすると、
  戻り値は $y_j = (-1)^{m+j} \det A_{-j}$。特に末尾は符号反転なし。
- $m=0$ なら `{1}`、行が一次従属なら全成分が 0。
  列数が不正な行があれば `std::invalid_argument` を投げる。
- `F` は素数を法とする modint など、零判定が正確な体を使う。
  `F(0)`, `F(1)`, `==`, `-`, `*`, `-=`, `*=`, 非零元の `.inv()` が必要。

### 使用例

```cpp
#include "daily/math/maximal_minors.hpp"
#include "daily/convolution/ntt998.hpp"

int main() {
    using F = eez::daily::ntt998::mint;
    std::vector<std::vector<F>> a{ {1, 2, 3}, {0, 1, 4}};
    auto y = eez::daily::signed_maximal_minors(a); // (5, -4, 1)
    // 最後に (2, 1, 3) を追加した行列の行列式
    F det = 2 * y[0] + y[1] + 3 * y[2];
    return det == F(9) ? 0 : 1;
}
```

### 原理と計算量

最後の行で余因子展開すると、行列式は $b \cdot y$ になる。
$b$ が $A$ のいずれかの行なら行列式は 0 なので $Ay=0$。

列交換を許して掃き出し、各行でピボットを選ぶ。
途中で選べなくなれば階数は $m$ 未満であり、全ての $m$ 次小行列式が消える。
最後まで選べれば、残った自由列に対応する成分は、
ピボットの積に列交換の符号を掛けた値になる。
この成分を固定すると他の成分は後退代入で一意に定まる。

体の演算は $O(m^3)$ 回、うち逆元は高々 $m$ 回。
行列を含む空間は $O(m^2)$。
入力行列を残す必要がなければ `std::move(a)` でコピーを省ける。
