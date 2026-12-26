---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_09.cpp
    title: tests/sequence_transforms/range2_09.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FrontThreePairErasure.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FrontThreePairErasure.hpp
  bundledCode: "#line 2 \"daily/algorithm/FrontThreePairErasure.hpp\"\n          \
    \   // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FrontThreePairErasure.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FrontThreePairErasure.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::int64_t\
    \ front_three_pair_erasure(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ static_cast<int>(a.size());\n  if (!n) {\n    return 0;\n  }\n  int base = 1\
    \ + (n - 1) / 2 * 2;\n  std::vector<std::int64_t> dp(n), next(n);\n  for (int\
    \ j = 0; j < base; ++j) {\n    dp[j] = base < n ? std::max(a[j], a[base]) : a[j];\n\
    \  }\n  for (int i = base - 2; i >= 1; i -= 2) {\n    for (int j = 0; j < i; ++j)\
    \ {\n      next[j] = std::min({dp[j] + std::max(a[i], a[i + 1]), dp[i] + std::max(a[j],\
    \ a[i + 1]),\n                          dp[i + 1] + std::max(a[j], a[i])});\n\
    \    }\n    dp.swap(next);\n  }\n  return dp[0];\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FrontThreePairErasure.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FrontThreePairErasure.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\ninline std::int64_t\
    \ front_three_pair_erasure(const std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ static_cast<int>(a.size());\n  if (!n) {\n    return 0;\n  }\n  int base = 1\
    \ + (n - 1) / 2 * 2;\n  std::vector<std::int64_t> dp(n), next(n);\n  for (int\
    \ j = 0; j < base; ++j) {\n    dp[j] = base < n ? std::max(a[j], a[base]) : a[j];\n\
    \  }\n  for (int i = base - 2; i >= 1; i -= 2) {\n    for (int j = 0; j < i; ++j)\
    \ {\n      next[j] = std::min({dp[j] + std::max(a[i], a[i + 1]), dp[i] + std::max(a[j],\
    \ a[i + 1]),\n                          dp[i + 1] + std::max(a[j], a[i])});\n\
    \    }\n    dp.swap(next);\n  }\n  return dp[0];\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FrontThreePairErasure.hpp
  requiredBy:
  - tests/sequence_transforms/range2_09.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FrontThreePairErasure.hpp
layout: document
title: "\u5148\u982D\u4E09\u70B9\u306E\u3046\u3061\u4E8C\u70B9\u305A\u3064\u6D88\u3057\
  \u652F\u6255\u3046\u6700\u5927\u5024\u306E\u5408\u8A08\u3092\u6700\u5C0F\u5316"
---

先頭三個のうち好きな二個を消し、その大きいほうの値を支払う。残りが二個以下なら残り全部を最大値一回分で消す。列を空にする最小総費用を求める。

## API

`eez::daily::front_three_pair_erasure(a)`

最少費用。空列の費用は 0。 負の値も扱い、最後まで全て消す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N^2)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/FrontThreePairErasure.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(front_three_pair_erasure({6,2,8,4})==12);
}
~~~

## 成立する理由

各回の先頭三個は前回の生き残り一個と、まだ手を付けていない次の二個である。次に残す一個を三通り比較すればよい。次の新規位置は二ずつ進むため、後方から生き残りの添字別に値を更新し、過去の段は捨てられる。

**関連問題：** [LC3469](https://leetcode.com/problems/find-minimum-cost-to-remove-array-elements/)
