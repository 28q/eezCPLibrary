---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_33.cpp
    title: tests/multiset_expansion_33.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_33_samples.cpp
    title: tests/multiset_expansion_33_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SharedDiscountRetagProfit.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedDiscountRetagProfit.hpp
  bundledCode: "#line 2 \"daily/algorithm/SharedDiscountRetagProfit.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedDiscountRetagProfit.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::pair<std::int64_t, unsigned> shared_discount_retag_profit(std::span<const\
    \ std::uint32_t> p,\n                                                        \
    \              std::uint32_t fee) {\n    unsigned v = 0;\n    if (p.size() > 1000000)\n\
    \        throw std::length_error(\"price list\");\n    for (auto x : p) {\n  \
    \      if (!x || x > 1000000)\n            throw std::out_of_range(\"price\");\n\
    \        v = std::max(v, x);\n    }\n    std::vector<unsigned> cnt(v + 1), pref(v\
    \ + 1);\n    for (auto x : p)\n        ++cnt[x];\n    std::partial_sum(cnt.begin(),\
    \ cnt.end(), pref.begin());\n    std::int64_t best = std::numeric_limits<std::int64_t>::min();\n\
    \    unsigned divisor = 2;\n    for (unsigned d = 2; d <= std::max(v, 2u); ++d)\
    \ {\n        std::int64_t revenue = 0;\n        for (unsigned j = 1, l = 0; l\
    \ < v; l += d, ++j) {\n            auto f = pref[std::min(v, l + d)] - pref[l];\n\
    \            revenue += std::int64_t(j) * f;\n            if (f > cnt[j])\n  \
    \              revenue -= std::int64_t(f - cnt[j]) * fee;\n        }\n       \
    \ if (revenue > best) {\n            best = revenue;\n            divisor = d;\n\
    \        }\n    }\n    return {best, divisor};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedDiscountRetagProfit.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SharedDiscountRetagProfit.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::pair<std::int64_t, unsigned> shared_discount_retag_profit(std::span<const\
    \ std::uint32_t> p,\n                                                        \
    \              std::uint32_t fee) {\n    unsigned v = 0;\n    if (p.size() > 1000000)\n\
    \        throw std::length_error(\"price list\");\n    for (auto x : p) {\n  \
    \      if (!x || x > 1000000)\n            throw std::out_of_range(\"price\");\n\
    \        v = std::max(v, x);\n    }\n    std::vector<unsigned> cnt(v + 1), pref(v\
    \ + 1);\n    for (auto x : p)\n        ++cnt[x];\n    std::partial_sum(cnt.begin(),\
    \ cnt.end(), pref.begin());\n    std::int64_t best = std::numeric_limits<std::int64_t>::min();\n\
    \    unsigned divisor = 2;\n    for (unsigned d = 2; d <= std::max(v, 2u); ++d)\
    \ {\n        std::int64_t revenue = 0;\n        for (unsigned j = 1, l = 0; l\
    \ < v; l += d, ++j) {\n            auto f = pref[std::min(v, l + d)] - pref[l];\n\
    \            revenue += std::int64_t(j) * f;\n            if (f > cnt[j])\n  \
    \              revenue -= std::int64_t(f - cnt[j]) * fee;\n        }\n       \
    \ if (revenue > best) {\n            best = revenue;\n            divisor = d;\n\
    \        }\n    }\n    return {best, divisor};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SharedDiscountRetagProfit.hpp
  requiredBy:
  - tests/multiset_expansion_33_samples.cpp
  - tests/multiset_expansion_33.cpp
  timestamp: '2026-12-28 18:01:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SharedDiscountRetagProfit.hpp
layout: document
title: "\u5168\u5024\u306E\u5171\u901A\u9664\u6570\u306B\u3088\u308B\u5207\u308A\u4E0A\
  \u3052\u3068\u591A\u91CD\u96C6\u5408\u306E\u5DEE\u306E\u8CBB\u7528\u3092\u542B\u3080\
  \u6700\u5927\u7DCF\u548C"
---

全商品の価格を同じ整数 $d\ge2$ で割って切り上げる。旧値札を別商品にも使えるが、不足の値札には固定費用がかかる。 最大正味収入と、最も小さい最適除数を返す。

## API

`shared_discount_retag_profit(prices,fee)`。正価格・品数は100万以下。

~~~cpp
#include "daily/algorithm/SharedDiscountRetagProfit.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>p{1,2,4};assert(shared_discount_retag_profit(p,1).first==3);
}
~~~

## 正当性と計算量

割引後が $j$ の品数は旧価格が $((j-1)d,jd]$ に入る個数で、累積和から求まる。その個数から旧 $j$ 値札の在庫を引いた正部分だけを印刷する。最大価格以上の除数では全品1になり、残る候補は同じ。

品数 $N$、最大価格 $V$ に対して時間 $O(N+V\log(V+2))$、空間 $O(V)$。
