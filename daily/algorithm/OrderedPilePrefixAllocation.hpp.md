---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_06.cpp
    title: tests/sequence_transforms/range2_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedPilePrefixAllocation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedPilePrefixAllocation.hpp
  bundledCode: "#line 2 \"daily/algorithm/OrderedPilePrefixAllocation.hpp\"\n    \
    \         // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedPilePrefixAllocation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedPilePrefixAllocation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::int64_t>\nordered_pile_prefix_allocation(const\
    \ std::vector<std::vector<int>> &a, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0) {\n    throw std::invalid_argument(\"negative quota\");\n  }\n  if (k > std::numeric_limits<int>::max()\
    \ / 2) {\n    throw std::length_error(\"quota too large\");\n  }\n  std::size_t\
    \ have = 0;\n  for (auto &row : a) {\n    have += std::min<std::size_t>(k - have,\
    \ row.size());\n  }\n  if (have < static_cast<std::size_t>(k)) {\n    return std::nullopt;\n\
    \  }\n  constexpr auto neg = std::numeric_limits<std::int64_t>::min();\n  std::vector<std::int64_t>\
    \ d(k + 1, neg);\n  d[0] = 0;\n  for (auto &row : a) {\n    auto nx = d;\n   \
    \ std::int64_t prefix = 0;\n    int limit = static_cast<int>(std::min<std::size_t>(k,\
    \ row.size()));\n    for (int t = 1; t <= limit; ++t) {\n      prefix += row[t\
    \ - 1];\n      for (int j = 0; j + t <= k; ++j) {\n        if (d[j] != neg) {\n\
    \          nx[j + t] = std::max(nx[j + t], d[j] + prefix);\n        }\n      }\n\
    \    }\n    d.swap(nx);\n  }\n  return d[k];\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedPilePrefixAllocation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedPilePrefixAllocation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::int64_t>\nordered_pile_prefix_allocation(const\
    \ std::vector<std::vector<int>> &a, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0) {\n    throw std::invalid_argument(\"negative quota\");\n  }\n  if (k > std::numeric_limits<int>::max()\
    \ / 2) {\n    throw std::length_error(\"quota too large\");\n  }\n  std::size_t\
    \ have = 0;\n  for (auto &row : a) {\n    have += std::min<std::size_t>(k - have,\
    \ row.size());\n  }\n  if (have < static_cast<std::size_t>(k)) {\n    return std::nullopt;\n\
    \  }\n  constexpr auto neg = std::numeric_limits<std::int64_t>::min();\n  std::vector<std::int64_t>\
    \ d(k + 1, neg);\n  d[0] = 0;\n  for (auto &row : a) {\n    auto nx = d;\n   \
    \ std::int64_t prefix = 0;\n    int limit = static_cast<int>(std::min<std::size_t>(k,\
    \ row.size()));\n    for (int t = 1; t <= limit; ++t) {\n      prefix += row[t\
    \ - 1];\n      for (int j = 0; j + t <= k; ++j) {\n        if (d[j] != neg) {\n\
    \          nx[j + t] = std::max(nx[j + t], d[j] + prefix);\n        }\n      }\n\
    \    }\n    d.swap(nx);\n  }\n  return d[k];\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedPilePrefixAllocation.hpp
  requiredBy:
  - tests/sequence_transforms/range2_06.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedPilePrefixAllocation.hpp
layout: document
title: "\u8907\u6570\u306E\u5C71\u304B\u3089\u5148\u982D\u5074\u3060\u3051\u3092\u5408\
  \u8A08\u3061\u3087\u3046\u3069 K \u500B\u53D6\u3063\u3066\u5F97\u70B9\u3092\u6700\
  \u5927\u5316\u3059\u308B"
---

各山に上から順に整数の価値が並ぶ。山の先頭から一個ずつ、全体でちょうど $K$ 個を取るときの最大得点を求める。

## API

`eez::daily::ordered_pile_prefix_allocation(piles, k)`

最大得点、または総個数不足なら `nullopt`。選択順違いは区別しない。 負の価値を許す。負の個数は `invalid_argument`。山数および要求個数の上限はどちらも INT_MAX/2。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 山数 $N$、各山で考慮する長さ $D_i=\min(K,|P_i|)$ として時間 $O((N+\sum_i D_i)(K+1))$、領域 $O(K+1)$。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedPilePrefixAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto s=ordered_pile_prefix_allocation({ {1,100,3},{7,8,9} },2); assert(s && *s==101);
}
~~~

## 成立する理由

各山から取り得る内容はその接頭辞に限る。既に処理した山から取った総数ごとに最良得点を持ち、新しい山の接頭辞長を全列挙して合成する。未到達状態を別扱いするので負得点でも個数不足を混同しない。

**関連問題：** [LC2218](https://leetcode.com/problems/maximum-value-of-k-coins-from-piles/)
