---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dp_toolkit.cpp
    title: tests/daily_dp_toolkit.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/dp/DigitDP.hpp\"\n#include <array>\n#include <cassert>\n\
    #include <cstddef>\n#include <vector>\n\nnamespace eez::daily {\n// Counts 0 <=\
    \ x <= bound. Padding zeros are not consumed; accept(state,false) decides for\
    \ 0.\ntemplate<class Count, class Next, class Accept>\nCount digit_dp(const std::vector<int>&\
    \ bound, int base, int states, int initial,\n               Next next, Accept\
    \ accept) {\n    assert(base >= 2 && states > 0 && 0 <= initial && initial < states);\n\
    \    using Cell = std::array<Count, 4>;\n    std::vector<Cell> dp(states), ndp(states);\n\
    \    dp[initial][2] += Count{1};\n    for (int lim : bound) {\n        assert(0\
    \ <= lim && lim < base);\n        ndp.assign(states, Cell{});\n        for (int\
    \ s = 0; s < states; ++s)\n            for (int tight = 0; tight <= 1; ++tight)\n\
    \                for (int begun = 0; begun <= 1; ++begun)\n                  \
    \  for (int d = 0; d <= (tight ? lim : base - 1); ++d) {\n                   \
    \     const bool b = begun || d;\n                        const int t = b ? next(s,\
    \ d) : s;\n                        assert(-1 <= t && t < states);\n          \
    \              if (t == -1) continue;\n                        ndp[t][2 * (tight\
    \ && d == lim) + b] += dp[s][2 * tight + begun];\n                    }\n    \
    \    dp.swap(ndp);\n    }\n    Count ans{};\n    for (int s = 0; s < states; ++s)\n\
    \        for (int b = 0; b <= 1; ++b)\n            if (accept(s, b)) {\n     \
    \           ans += dp[s][b];\n                ans += dp[s][2 + b];\n         \
    \   }\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n#include <array>\n#include <cassert>\n#include <cstddef>\n\
    #include <vector>\n\nnamespace eez::daily {\n// Counts 0 <= x <= bound. Padding\
    \ zeros are not consumed; accept(state,false) decides for 0.\ntemplate<class Count,\
    \ class Next, class Accept>\nCount digit_dp(const std::vector<int>& bound, int\
    \ base, int states, int initial,\n               Next next, Accept accept) {\n\
    \    assert(base >= 2 && states > 0 && 0 <= initial && initial < states);\n  \
    \  using Cell = std::array<Count, 4>;\n    std::vector<Cell> dp(states), ndp(states);\n\
    \    dp[initial][2] += Count{1};\n    for (int lim : bound) {\n        assert(0\
    \ <= lim && lim < base);\n        ndp.assign(states, Cell{});\n        for (int\
    \ s = 0; s < states; ++s)\n            for (int tight = 0; tight <= 1; ++tight)\n\
    \                for (int begun = 0; begun <= 1; ++begun)\n                  \
    \  for (int d = 0; d <= (tight ? lim : base - 1); ++d) {\n                   \
    \     const bool b = begun || d;\n                        const int t = b ? next(s,\
    \ d) : s;\n                        assert(-1 <= t && t < states);\n          \
    \              if (t == -1) continue;\n                        ndp[t][2 * (tight\
    \ && d == lim) + b] += dp[s][2 * tight + begun];\n                    }\n    \
    \    dp.swap(ndp);\n    }\n    Count ans{};\n    for (int s = 0; s < states; ++s)\n\
    \        for (int b = 0; b <= 1; ++b)\n            if (accept(s, b)) {\n     \
    \           ans += dp[s][b];\n                ans += dp[s][2 + b];\n         \
    \   }\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/DigitDP.hpp
  requiredBy:
  - tests/daily_dp_toolkit.cpp
  timestamp: '2026-12-19 00:24:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/DigitDP.hpp
layout: document
title: "\u6841\u5217\u6761\u4EF6\u3092\u6E80\u305F\u3059\u6574\u6570\u306E\u500B\u6570"
---

基数と整数の上限、および桁列を受理する有限状態機械が与えられる。0から上限までの範囲で、条件を満たす整数の個数を求める。

## API

- `digit_dp<Count>(bound, base, states, initial, next, accept)`：最上位から並べた上限の桁列と、基数 $B$、状態数 $S$、初期状態を渡す。
- `next(state, digit)` は次状態を返す。$-1$ はその遷移を禁止。パディングの先頭ゼロは `next` に渡さない。
- `accept(state, begun)` は受理判定。整数 $0$ では初期状態と `begun=false` を渡す。空の桁列で表した上限は $0$。

## 制約（適用条件）

- 桁は $[0,B)$、状態は $[0,S)$。コールバックは有効なすべての引数に対して定義する。
- `Count` は $0,1$ を表せて加算可能。厳密な個数が必要なら途中の個数も表せる型を指定する。
- 桁数 $L\geq1$、コールバックが $O(1)$ なら時間 $O(LSB)$、追加空間 $O(S)$。
