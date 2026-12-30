---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/SquareCostSequencePartition.hpp
    title: "\u5404\u533A\u9593\u548C\u306E\u4E8C\u4E57\u548C\u3092\u6700\u5C0F\u5316\
      \u3059\u308B\u56FA\u5B9A\u500B\u6570\u306E\u5206\u5272"
  - icon: ':warning:'
    path: daily/optimization/WeightedLineKMedian.hpp
    title: "\u76F4\u7DDA\u4E0A\u306E\u91CD\u307F\u4ED8\u304DK\u30E1\u30C7\u30A3\u30A2\
      \u30F3"
  - icon: ':warning:'
    path: tests/daily_cluster_and_ranked_assignment.cpp
    title: tests/daily_cluster_and_ranked_assignment.cpp
  - icon: ':warning:'
    path: tests/daily_dp_optimization.cpp
    title: tests/daily_dp_optimization.cpp
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_30.cpp
    title: tests/sequence_transforms/range2_30.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/DivideConquerDP.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/DivideConquerDP.hpp
  bundledCode: "#line 2 \"daily/dp/DivideConquerDP.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/DivideConquerDP.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Returns the leftmost minimum column of each row.\n// The leftmost minima\
    \ must be nondecreasing in row order.\ntemplate<class Value>\nstd::vector<int>\
    \ monotone_row_minima(int rows, int cols, Value value) {\n    if (rows < 0 ||\
    \ cols < 0 || (rows && !cols))\n        throw std::invalid_argument(\"monotone\
    \ row minima dimensions\");\n    std::vector<int> opt(rows);\n    const auto visit\
    \ = [&](auto&& self, int top, int bottom, int lo, int hi) -> void {\n        if\
    \ (top == bottom) return;\n        const int mid = top + (bottom - top) / 2;\n\
    \        int best = lo;\n        auto cost = value(mid, lo);\n        for (int\
    \ k = lo + 1; k < hi; ++k) {\n            auto candidate = value(mid, k);\n  \
    \          if (candidate < cost) {\n                cost = candidate;\n      \
    \          best = k;\n            }\n        }\n        opt[mid] = best;\n   \
    \     self(self, top, mid, lo, best + 1);\n        self(self, mid + 1, bottom,\
    \ best, hi);\n    };\n    visit(visit, 0, rows, 0, cols);\n    return opt;\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/DivideConquerDP.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/DivideConquerDP.hpp.html\n#include\
    \ <cstddef>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\
    \n// Returns the leftmost minimum column of each row.\n// The leftmost minima\
    \ must be nondecreasing in row order.\ntemplate<class Value>\nstd::vector<int>\
    \ monotone_row_minima(int rows, int cols, Value value) {\n    if (rows < 0 ||\
    \ cols < 0 || (rows && !cols))\n        throw std::invalid_argument(\"monotone\
    \ row minima dimensions\");\n    std::vector<int> opt(rows);\n    const auto visit\
    \ = [&](auto&& self, int top, int bottom, int lo, int hi) -> void {\n        if\
    \ (top == bottom) return;\n        const int mid = top + (bottom - top) / 2;\n\
    \        int best = lo;\n        auto cost = value(mid, lo);\n        for (int\
    \ k = lo + 1; k < hi; ++k) {\n            auto candidate = value(mid, k);\n  \
    \          if (candidate < cost) {\n                cost = candidate;\n      \
    \          best = k;\n            }\n        }\n        opt[mid] = best;\n   \
    \     self(self, top, mid, lo, best + 1);\n        self(self, mid + 1, bottom,\
    \ best, hi);\n    };\n    visit(visit, 0, rows, 0, cols);\n    return opt;\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/DivideConquerDP.hpp
  requiredBy:
  - daily/algorithm/SquareCostSequencePartition.hpp
  - daily/optimization/WeightedLineKMedian.hpp
  - tests/sequence_transforms/range2_30.cpp
  - tests/daily_cluster_and_ranked_assignment.cpp
  - tests/daily_dp_optimization.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/DivideConquerDP.hpp
layout: document
title: "\u5206\u5272\u7D71\u6CBB DP \u6700\u9069\u5316\uFF08\u6700\u5DE6\u6700\u5C0F\
  \u4F4D\u7F6E\u304C\u5358\u8ABF\u306A\u884C\u5217\uFF09"
---

値を照会でき、各行の最左の最小位置が非減少な行列に対して、行ごとの最小値を取る最左列の添字を求める。

## API

- `eez::daily::monotone_row_minima(rows,cols,value)`：0始まりの行・列を取る `value(i,j)` を渡す。戻り値は行順の `vector<int>` で、格納されるのは最左の列の添字。セルの最小値自体は返さない。値型は `<` で比較できればよい。
- 層別DPでは、前の層と遷移費用から `value` を定義し、行ごとに返った列を遷移元に使う。

## 制約（適用条件）

- 行数・列数は非負。$R>0$ かつ $C=0$、または負の次元は `invalid_argument`。$R=0$ では空の結果を返し、値を照会しない。
- 最左の最小位置が行番号とともに非減少でなければならない。最小位置の候補で同値の場合も最左を選んだ位置にこの条件が必要。単調性は実装で検査しない。照会の順序は行番号順ではないため、安定した値を返すコールバックを使う。
- $R\ge2$ に対して値照会 $O(R+C\log R)$ 回。結果の $O(R)$ を除く追加空間は $O(\log R)$。$R=1$ では列数に対して線形回の値照会、追加空間は定数。

## 使用例

~~~cpp
#include "daily/dp/DivideConquerDP.hpp"
#include <cassert>
int main() {
    const auto argmin = eez::daily::monotone_row_minima(4, 6, [](int i, int j) {
        const auto d = j - i;
        return d*d;
    });
    assert((argmin == std::vector<int>{0, 1, 2, 3}));
}
~~~
