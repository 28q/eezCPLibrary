---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dp_optimization.cpp
    title: tests/daily_dp_optimization.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/dp/KnuthOptimization.hpp\"\n#include <algorithm>\n\
    #include <cstddef>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T> struct KnuthResult {\n    std::vector<std::vector<T>>\
    \ dp;\n    std::vector<std::vector<int>> split;\n};\n\n// dp[l][r] = cost(l,r)\
    \ + min_{l<k<r}(dp[l][k]+dp[k][r]); intervals [l,r).\n// Optimal split (leftmost\
    \ tie) must satisfy the Knuth monotonicity property.\ntemplate<class T, class\
    \ Cost>\nKnuthResult<T> knuth_optimization(int n, Cost cost) {\n    if (n < 0)\
    \ throw std::invalid_argument(\"knuth size\");\n    const auto d = static_cast<std::size_t>(n)\
    \ + 1;\n    KnuthResult<T> result{std::vector(d, std::vector<T>(d)),\n       \
    \                    std::vector(d, std::vector<int>(d, -1))};\n    auto& [dp,\
    \ opt] = result;\n    for (std::size_t l = 0; l + 1 < d; ++l) opt[l][l + 1] =\
    \ static_cast<int>(l + 1);\n    for (std::size_t len = 2; len < d; ++len)\n  \
    \      for (std::size_t l = 0; l + len < d; ++l) {\n            const std::size_t\
    \ r = l + len;\n            int lo = std::max(static_cast<int>(l) + 1, opt[l][r\
    \ - 1]);\n            const int hi = std::min(static_cast<int>(r) - 1, opt[l +\
    \ 1][r]);\n            if (lo > hi) throw std::invalid_argument(\"empty Knuth\
    \ split range\");\n            opt[l][r] = lo;\n            T best = dp[l][lo]\
    \ + dp[lo][r];\n            for (int k = lo + 1; k <= hi; ++k) {\n           \
    \     T v = dp[l][k] + dp[k][r];\n                if (v < best) {\n          \
    \          best = v;\n                    opt[l][r] = k;\n                }\n\
    \            }\n            dp[l][r] = best + cost(static_cast<int>(l), static_cast<int>(r));\n\
    \        }\n    return result;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n#include <algorithm>\n#include <cstddef>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T> struct KnuthResult\
    \ {\n    std::vector<std::vector<T>> dp;\n    std::vector<std::vector<int>> split;\n\
    };\n\n// dp[l][r] = cost(l,r) + min_{l<k<r}(dp[l][k]+dp[k][r]); intervals [l,r).\n\
    // Optimal split (leftmost tie) must satisfy the Knuth monotonicity property.\n\
    template<class T, class Cost>\nKnuthResult<T> knuth_optimization(int n, Cost cost)\
    \ {\n    if (n < 0) throw std::invalid_argument(\"knuth size\");\n    const auto\
    \ d = static_cast<std::size_t>(n) + 1;\n    KnuthResult<T> result{std::vector(d,\
    \ std::vector<T>(d)),\n                           std::vector(d, std::vector<int>(d,\
    \ -1))};\n    auto& [dp, opt] = result;\n    for (std::size_t l = 0; l + 1 < d;\
    \ ++l) opt[l][l + 1] = static_cast<int>(l + 1);\n    for (std::size_t len = 2;\
    \ len < d; ++len)\n        for (std::size_t l = 0; l + len < d; ++l) {\n     \
    \       const std::size_t r = l + len;\n            int lo = std::max(static_cast<int>(l)\
    \ + 1, opt[l][r - 1]);\n            const int hi = std::min(static_cast<int>(r)\
    \ - 1, opt[l + 1][r]);\n            if (lo > hi) throw std::invalid_argument(\"\
    empty Knuth split range\");\n            opt[l][r] = lo;\n            T best =\
    \ dp[l][lo] + dp[lo][r];\n            for (int k = lo + 1; k <= hi; ++k) {\n \
    \               T v = dp[l][k] + dp[k][r];\n                if (v < best) {\n\
    \                    best = v;\n                    opt[l][r] = k;\n         \
    \       }\n            }\n            dp[l][r] = best + cost(static_cast<int>(l),\
    \ static_cast<int>(r));\n        }\n    return result;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/KnuthOptimization.hpp
  requiredBy:
  - tests/daily_dp_optimization.cpp
  timestamp: '2026-12-19 00:34:00+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/KnuthOptimization.hpp
layout: document
title: "Knuth\u6700\u9069\u5316\u306B\u3088\u308B\u533A\u9593\u5206\u5272DP"
---

順序付きの要素列と区間ごとの結合費用に対して、全区間の最小費用と最適な分割点を求める。

## API

- `knuth_optimization<T>(n,cost)`：半開区間 $[l,r)$ の結合費用を返す `cost(l,r)` を指定する。
- 長さ $0,1$ の費用は $0$。それ以外は
  $dp[l][r]=cost(l,r)+\min_{l<k<r}(dp[l][k]+dp[k][r])$。
- 結果の `dp[l][r]` が最小費用、`split[l][r]` が最左の最適分割点。短い区間の `split` は復元に使わない。

## 制約（適用条件）

- 最左の最適分割点が $opt(l,r-1)\leq opt(l,r)\leq opt(l+1,r)$ を満たす。
- 例えば非負列の区間和を結合費用とする場合、この条件を満たす。
- $N\geq1$、費用評価と演算が定数時間なら時間・空間ともに $O(N^2)$。
