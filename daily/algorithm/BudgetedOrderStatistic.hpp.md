---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_03.cpp
    title: tests/sequence_operations_multiset_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedOrderStatistic.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetedOrderStatistic.hpp
  bundledCode: "#line 2 \"daily/algorithm/BudgetedOrderStatistic.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedOrderStatistic.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace maximum_incremented_rank_detail {\nusing U\
    \ = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_incremented_rank_detail\ninline std::optional<std::uint64_t>\n\
    maximum_incremented_rank(std::span<const std::uint32_t> p, std::size_t rank, std::uint32_t\
    \ budget) {\n    using namespace maximum_incremented_rank_detail;\n\n    check(p.size());\n\
    \    if (rank >= p.size())\n        return std::nullopt;\n    std::vector<std::uint32_t>\
    \ a(p.begin(), p.end());\n    std::sort(a.begin(), a.end());\n    U h = a[rank],\
    \ left = budget;\n    for (std::size_t j = rank + 1; j < a.size(); ++j) {\n  \
    \      U c = j - rank, g = a[j] - h;\n        if (g > left / c)\n            return\
    \ h + left / c;\n        left -= c * g;\n        h = a[j];\n    }\n    return\
    \ h + left / (a.size() - rank);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetedOrderStatistic.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedOrderStatistic.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace maximum_incremented_rank_detail {\nusing U\
    \ = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_incremented_rank_detail\ninline std::optional<std::uint64_t>\n\
    maximum_incremented_rank(std::span<const std::uint32_t> p, std::size_t rank, std::uint32_t\
    \ budget) {\n    using namespace maximum_incremented_rank_detail;\n\n    check(p.size());\n\
    \    if (rank >= p.size())\n        return std::nullopt;\n    std::vector<std::uint32_t>\
    \ a(p.begin(), p.end());\n    std::sort(a.begin(), a.end());\n    U h = a[rank],\
    \ left = budget;\n    for (std::size_t j = rank + 1; j < a.size(); ++j) {\n  \
    \      U c = j - rank, g = a[j] - h;\n        if (g > left / c)\n            return\
    \ h + left / c;\n        left -= c * g;\n        h = a[j];\n    }\n    return\
    \ h + left / (a.size() - rank);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BudgetedOrderStatistic.hpp
  requiredBy:
  - tests/sequence_operations_multiset_03.cpp
  timestamp: '2026-12-25 01:54:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BudgetedOrderStatistic.hpp
layout: document
title: "\u5358\u4F4D\u52A0\u7B97\u3067\u6307\u5B9A\u9806\u4F4D\u306E\u5024\u3092\u6700\
  \u5927\u5316\u3059\u308B"
---

任意の要素に合計 $B$ 以下の単位加算を適用する。順位は昇順・0 始まりで与える。 操作後の指定順位の最大値を求める。

## API

名前空間は `eez::daily`。`maximum_incremented_rank(values,rank,budget)`。順位が範囲外なら `nullopt`。予算は 32 bit、答えは 64 bit。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/BudgetedOrderStatistic.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_incremented_rank(A{1,2,3,4},2,5)==6);
}
~~~

## 正当性と計算量

目標値 $h$ に順位値を上げるには、少なくとも上位 $N-r$ 個を $h$ 以上にする必要がある。最も大きい元値を選ぶのが最安。従って整列後の $r$ 番以降で最も低い同値群を水位のように上げ、最後の予算を現在の群の人数で割ればよい。

要素数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
