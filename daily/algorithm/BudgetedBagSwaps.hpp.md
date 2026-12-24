---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_04.cpp
    title: tests/sequence_operations_multiset_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedBagSwaps.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetedBagSwaps.hpp
  bundledCode: "#line 2 \"daily/algorithm/BudgetedBagSwaps.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedBagSwaps.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace maximum_sum_after_cross_swaps_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_sum_after_cross_swaps_detail\ninline std::uint64_t maximum_sum_after_cross_swaps(std::span<const\
    \ std::uint32_t> p,\n                                                   std::span<const\
    \ std::uint32_t> q,\n                                                   std::uint32_t\
    \ k) {\n    using namespace maximum_sum_after_cross_swaps_detail;\n\n    check(p.size());\n\
    \    check(q.size());\n    std::vector<std::uint32_t> a(p.begin(), p.end()), b(q.begin(),\
    \ q.end());\n    std::sort(a.begin(), a.end());\n    std::sort(b.rbegin(), b.rend());\n\
    \    U ans = 0;\n    for (auto x : a)\n        ans += x;\n    for (std::size_t\
    \ i = 0; i < std::min(a.size(), b.size()) && i < k && a[i] < b[i]; ++i)\n    \
    \    ans += b[i] - a[i];\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetedBagSwaps.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedBagSwaps.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace maximum_sum_after_cross_swaps_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_sum_after_cross_swaps_detail\ninline std::uint64_t maximum_sum_after_cross_swaps(std::span<const\
    \ std::uint32_t> p,\n                                                   std::span<const\
    \ std::uint32_t> q,\n                                                   std::uint32_t\
    \ k) {\n    using namespace maximum_sum_after_cross_swaps_detail;\n\n    check(p.size());\n\
    \    check(q.size());\n    std::vector<std::uint32_t> a(p.begin(), p.end()), b(q.begin(),\
    \ q.end());\n    std::sort(a.begin(), a.end());\n    std::sort(b.rbegin(), b.rend());\n\
    \    U ans = 0;\n    for (auto x : a)\n        ans += x;\n    for (std::size_t\
    \ i = 0; i < std::min(a.size(), b.size()) && i < k && a[i] < b[i]; ++i)\n    \
    \    ans += b[i] - a[i];\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BudgetedBagSwaps.hpp
  requiredBy:
  - tests/sequence_operations_multiset_04.cpp
  timestamp: '2026-12-25 02:12:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BudgetedBagSwaps.hpp
layout: document
title: "2 \u888B\u3092\u6700\u5927 K \u56DE\u4EA4\u63DB\u3057\u3066\u7247\u65B9\u306E\
  \u7DCF\u548C\u3092\u6700\u5927\u306B\u3059\u308B"
---

2 袋 $P,Q$ の間で各手 1 個ずつ交換できる。高々 $K$ 手を許す。 交換後の $P$ の総和の最大値を返す。

## API

名前空間は `eez::daily`。`maximum_sum_after_cross_swaps(p,q,k)`。袋のサイズは異なってもよく、交換は省略可能。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/BudgetedBagSwaps.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_sum_after_cross_swaps(A{1,8},A{2,7,9},1)==17);
}
~~~

## 正当性と計算量

最終的に外へ出る品と入る品の個数は一致し、各々高々 $K$。送り出す品は最小側、入れる品は最大側から選ぶのが最適。各 1 個を対にした差が正の間だけ交換すれば、使うべき個数も同時に決まる。

両袋の要素数の和 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
