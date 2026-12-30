---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_06.cpp
    title: tests/sequence_operations_multiset_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WildcardTwoQuotas.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WildcardTwoQuotas.hpp
  bundledCode: "#line 2 \"daily/algorithm/WildcardTwoQuotas.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WildcardTwoQuotas.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace maximum_wildcard_quota_sum_detail {\nusing\
    \ U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_wildcard_quota_sum_detail\ninline std::optional<std::uint64_t>\
    \ maximum_wildcard_quota_sum(std::span<const std::uint32_t> red,\n           \
    \                                                    std::span<const std::uint32_t>\
    \ green,\n                                                               std::span<const\
    \ std::uint32_t> wild,\n                                                     \
    \          std::uint32_t r, std::uint32_t g) {\n    using namespace maximum_wildcard_quota_sum_detail;\n\
    \n    check(red.size());\n    check(green.size());\n    check(wild.size());\n\
    \    std::vector<std::uint32_t> v(wild.begin(), wild.end());\n    auto add = [&](auto\
    \ s, std::size_t count) {\n        std::vector<std::uint32_t> a(s.begin(), s.end());\n\
    \        std::sort(a.rbegin(), a.rend());\n        auto n = std::min(a.size(),\
    \ count);\n        v.insert(v.end(), a.begin(), a.begin() + n);\n    };\n    add(red,\
    \ r);\n    add(green, g);\n    U k = U(r) + g;\n    if (v.size() < k)\n      \
    \  return std::nullopt;\n    std::sort(v.rbegin(), v.rend());\n    U sum = 0;\n\
    \    for (U i = 0; i < k; ++i) {\n        if (v[i] > std::numeric_limits<U>::max()\
    \ - sum)\n            throw std::overflow_error(\"selected value sum overflow\"\
    );\n        sum += v[i];\n    }\n    return sum;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WildcardTwoQuotas.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WildcardTwoQuotas.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace maximum_wildcard_quota_sum_detail {\nusing\
    \ U = std::uint64_t;\ninline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace maximum_wildcard_quota_sum_detail\ninline std::optional<std::uint64_t>\
    \ maximum_wildcard_quota_sum(std::span<const std::uint32_t> red,\n           \
    \                                                    std::span<const std::uint32_t>\
    \ green,\n                                                               std::span<const\
    \ std::uint32_t> wild,\n                                                     \
    \          std::uint32_t r, std::uint32_t g) {\n    using namespace maximum_wildcard_quota_sum_detail;\n\
    \n    check(red.size());\n    check(green.size());\n    check(wild.size());\n\
    \    std::vector<std::uint32_t> v(wild.begin(), wild.end());\n    auto add = [&](auto\
    \ s, std::size_t count) {\n        std::vector<std::uint32_t> a(s.begin(), s.end());\n\
    \        std::sort(a.rbegin(), a.rend());\n        auto n = std::min(a.size(),\
    \ count);\n        v.insert(v.end(), a.begin(), a.begin() + n);\n    };\n    add(red,\
    \ r);\n    add(green, g);\n    U k = U(r) + g;\n    if (v.size() < k)\n      \
    \  return std::nullopt;\n    std::sort(v.rbegin(), v.rend());\n    U sum = 0;\n\
    \    for (U i = 0; i < k; ++i) {\n        if (v[i] > std::numeric_limits<U>::max()\
    \ - sum)\n            throw std::overflow_error(\"selected value sum overflow\"\
    );\n        sum += v[i];\n    }\n    return sum;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WildcardTwoQuotas.hpp
  requiredBy:
  - tests/sequence_operations_multiset_06.cpp
  timestamp: '2026-12-25 02:20:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WildcardTwoQuotas.hpp
layout: document
title: "\u4EFB\u610F\u30E9\u30D9\u30EB\u3068\u3057\u3066\u6271\u3048\u308B\u8981\u7D20\
  \u4ED8\u304D\u306E\u4E8C\u7A2E\u985E\u6307\u5B9A\u500B\u6570\u9078\u629E"
---

赤を $R$ 個、緑を $G$ 個きっちり選ぶ。無色の各品はどちらか一色として使える。 達成不能なら空、可能なら選ぶ価値の総和の最大値を返す。

## API

名前空間は `eez::daily`。`maximum_wildcard_quota_sum(red,green,wild,r,g)`。各価値は非負。無色の品は重複使用できない。最適値が 64 bit を超えれば `overflow_error`。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/WildcardTwoQuotas.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(maximum_wildcard_quota_sum(A{5},A{2},A{10},1,1)==15);
}
~~~

## 正当性と計算量

最適解で使う元々赤の品は高々 $R$ 個なので元の上位 $R$ 個だけ残してよい。緑も同様。その候補と無色全部から単純に上位 $R+G$ 個を取ると、元色のどちらも定員を超えず、無色を不足側に当てて必ず実現できる。

品数 $N$ に対し時間 $O(N\log N)$、追加空間 $O(N)$。
