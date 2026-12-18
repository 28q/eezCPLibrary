---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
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
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/dp/DivideConquerDP.hpp\"\n#include <cstddef>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n// Returns the leftmost\
    \ minimum column of each row.\n// The leftmost minima must be nondecreasing in\
    \ row order.\ntemplate<class Value>\nstd::vector<int> monotone_row_minima(int\
    \ rows, int cols, Value value) {\n    if (rows < 0 || cols < 0 || (rows && !cols))\n\
    \        throw std::invalid_argument(\"monotone row minima dimensions\");\n  \
    \  std::vector<int> opt(rows);\n    const auto visit = [&](auto&& self, int top,\
    \ int bottom, int lo, int hi) -> void {\n        if (top == bottom) return;\n\
    \        const int mid = top + (bottom - top) / 2;\n        int best = lo;\n \
    \       auto cost = value(mid, lo);\n        for (int k = lo + 1; k < hi; ++k)\
    \ {\n            auto candidate = value(mid, k);\n            if (candidate <\
    \ cost) {\n                cost = candidate;\n                best = k;\n    \
    \        }\n        }\n        opt[mid] = best;\n        self(self, top, mid,\
    \ lo, best + 1);\n        self(self, mid + 1, bottom, best, hi);\n    };\n   \
    \ visit(visit, 0, rows, 0, cols);\n    return opt;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n#include <cstddef>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Returns the leftmost minimum column of each row.\n\
    // The leftmost minima must be nondecreasing in row order.\ntemplate<class Value>\n\
    std::vector<int> monotone_row_minima(int rows, int cols, Value value) {\n    if\
    \ (rows < 0 || cols < 0 || (rows && !cols))\n        throw std::invalid_argument(\"\
    monotone row minima dimensions\");\n    std::vector<int> opt(rows);\n    const\
    \ auto visit = [&](auto&& self, int top, int bottom, int lo, int hi) -> void {\n\
    \        if (top == bottom) return;\n        const int mid = top + (bottom - top)\
    \ / 2;\n        int best = lo;\n        auto cost = value(mid, lo);\n        for\
    \ (int k = lo + 1; k < hi; ++k) {\n            auto candidate = value(mid, k);\n\
    \            if (candidate < cost) {\n                cost = candidate;\n    \
    \            best = k;\n            }\n        }\n        opt[mid] = best;\n \
    \       self(self, top, mid, lo, best + 1);\n        self(self, mid + 1, bottom,\
    \ best, hi);\n    };\n    visit(visit, 0, rows, 0, cols);\n    return opt;\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/DivideConquerDP.hpp
  requiredBy:
  - daily/optimization/WeightedLineKMedian.hpp
  - tests/daily_cluster_and_ranked_assignment.cpp
  - tests/daily_dp_optimization.cpp
  timestamp: '2026-12-19 00:34:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/DivideConquerDP.hpp
layout: document
title: "\u5358\u8ABF\u306A\u6700\u5C0F\u4F4D\u7F6E\u3092\u6301\u3064\u5404\u884C\u306E\
  \u6700\u5C0F\u5024"
---

値を照会できる行列に対して、各行の最小値をとる最左の列を求める。

## API

- `monotone_row_minima(rows, cols, value)`：各行の最小値の最左の列を返す。`value(i,j)` はセルの値を返す。
- 層別DPでは、前の層と遷移費用から `value` を定義し、行ごとに返った列を遷移元に使う。

## 制約（適用条件）

- 行数 $R>0$ なら列数 $C>0$。列の添字は $[0,C)$。
- 最左の最小位置が行番号とともに非減少でなければならない。戻り値の正当性のため、先にこの条件を証明する。
- 値照会 $O(R+C\log(R+1))$ 回。結果の $O(R)$ を除く追加空間は $O(\log(R+1))$。
