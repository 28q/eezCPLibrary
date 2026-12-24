---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_07.cpp
    title: tests/sequence_operations_multiset_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RangeWidthPeeling.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RangeWidthPeeling.hpp
  bundledCode: "#line 2 \"daily/algorithm/RangeWidthPeeling.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RangeWidthPeeling.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_peeling_width_sum_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_peeling_width_sum_detail\ninline std::uint64_t minimum_peeling_width_sum(std::span<const\
    \ std::uint32_t> p,\n                                               std::size_t\
    \ n_limit = 6000) {\n    using namespace minimum_peeling_width_sum_detail;\n\n\
    \    check(p.size());\n    if (p.size() > n_limit)\n        throw std::length_error(\"\
    interval DP limit\");\n    if (p.empty())\n        return 0;\n    std::vector<std::uint32_t>\
    \ a(p.begin(), p.end());\n    std::sort(a.begin(), a.end());\n    std::vector<U>\
    \ dp(a.size());\n    for (std::size_t d = 1; d < a.size(); ++d)\n        for (std::size_t\
    \ l = 0; l + d < a.size(); ++l)\n            dp[l] = std::min(dp[l], dp[l + 1])\
    \ + U(a[l + d]) - a[l];\n    return dp[0];\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RangeWidthPeeling.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RangeWidthPeeling.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_peeling_width_sum_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_peeling_width_sum_detail\ninline std::uint64_t minimum_peeling_width_sum(std::span<const\
    \ std::uint32_t> p,\n                                               std::size_t\
    \ n_limit = 6000) {\n    using namespace minimum_peeling_width_sum_detail;\n\n\
    \    check(p.size());\n    if (p.size() > n_limit)\n        throw std::length_error(\"\
    interval DP limit\");\n    if (p.empty())\n        return 0;\n    std::vector<std::uint32_t>\
    \ a(p.begin(), p.end());\n    std::sort(a.begin(), a.end());\n    std::vector<U>\
    \ dp(a.size());\n    for (std::size_t d = 1; d < a.size(); ++d)\n        for (std::size_t\
    \ l = 0; l + d < a.size(); ++l)\n            dp[l] = std::min(dp[l], dp[l + 1])\
    \ + U(a[l + d]) - a[l];\n    return dp[0];\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RangeWidthPeeling.hpp
  requiredBy:
  - tests/sequence_operations_multiset_07.cpp
  timestamp: '2026-12-25 02:20:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RangeWidthPeeling.hpp
layout: document
title: "\u53D6\u308A\u9664\u304F\u3054\u3068\u306B\u6B8B\u308B\u5024\u57DF\u5E45\u3092\
  \u8DB3\u3057\u3066\u6700\u5C0F\u5316\u3059\u308B"
---

値の多重集合から 1 個ずつ取り除く。各手の費用はその手の直前の最大値と最小値の差。 空にする総費用の最小値を求める。

## API

名前空間は `eez::daily`。`minimum_peeling_width_sum(values,n_limit=6000)`。上限超は `length_error`、空・1 個は 0。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/RangeWidthPeeling.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_peeling_width_sum(A{1,3,10})==11);
}
~~~

## 正当性と計算量

逆に品を一つずつ加え、各接頭集合の幅を足すと考える。次に外側の値を加える前に、その値までの間に未採用の値があればそれを先に移しても、元々の順序に追いつくまでのどの幅も大きくならない。従って整列上の区間を 1 個ずつ広げる最適順がある。区間 DP は両端の一方を最後に足した場合の小さい方に現在幅を足す。1 次元の表に詰められる。

品数 $N$ として時間 $O(N^2)$、追加空間 $O(N)$。
