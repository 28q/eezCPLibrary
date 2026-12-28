---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_30.cpp
    title: tests/multiset_expansion_30.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_30_samples.cpp
    title: tests/multiset_expansion_30_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AtLeastPackagePriceTable.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AtLeastPackagePriceTable.hpp
  bundledCode: "#line 2 \"daily/algorithm/AtLeastPackagePriceTable.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AtLeastPackagePriceTable.hpp.html\n\
    #include <cstdint>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::optional<std::uint64_t>>\n\
    at_least_package_price_table(std::span<const std::pair<std::uint32_t, std::uint32_t>>\
    \ offers,\n                             unsigned limit) {\n    if (limit > 1000000)\n\
    \        throw std::length_error(\"demand table\");\n    for (auto [n, p] : offers)\
    \ {\n        (void)p;\n        if (!n)\n            throw std::invalid_argument(\"\
    empty package\");\n    }\n    std::vector<std::optional<std::uint64_t>> d(limit\
    \ + 1);\n    d[0] = 0;\n    for (unsigned i = 1; i <= limit; ++i)\n        for\
    \ (auto [n, p] : offers) {\n            auto j = i > n ? i - n : 0u;\n       \
    \     if (d[j]) {\n                auto price = *d[j] + p;\n                if\
    \ (!d[i] || price < *d[i])\n                    d[i] = price;\n            }\n\
    \        }\n    return d;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AtLeastPackagePriceTable.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AtLeastPackagePriceTable.hpp.html\n\
    #include <cstdint>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::optional<std::uint64_t>>\n\
    at_least_package_price_table(std::span<const std::pair<std::uint32_t, std::uint32_t>>\
    \ offers,\n                             unsigned limit) {\n    if (limit > 1000000)\n\
    \        throw std::length_error(\"demand table\");\n    for (auto [n, p] : offers)\
    \ {\n        (void)p;\n        if (!n)\n            throw std::invalid_argument(\"\
    empty package\");\n    }\n    std::vector<std::optional<std::uint64_t>> d(limit\
    \ + 1);\n    d[0] = 0;\n    for (unsigned i = 1; i <= limit; ++i)\n        for\
    \ (auto [n, p] : offers) {\n            auto j = i > n ? i - n : 0u;\n       \
    \     if (d[j]) {\n                auto price = *d[j] + p;\n                if\
    \ (!d[i] || price < *d[i])\n                    d[i] = price;\n            }\n\
    \        }\n    return d;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AtLeastPackagePriceTable.hpp
  requiredBy:
  - tests/multiset_expansion_30_samples.cpp
  - tests/multiset_expansion_30.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AtLeastPackagePriceTable.hpp
layout: document
title: "\u4F59\u5206\u306A\u8CFC\u5165\u3092\u8A31\u3057\u3066\u5404\u5FC5\u8981\u500B\
  \u6570\u4EE5\u4E0A\u3092\u5165\u624B\u3059\u308B\u6700\u5B89\u4FA1\u683C\u8868\u3092\
  \u4F5C\u308B"
---

各パックの個数と価格があり、どれも無制限に買える。購入量が需要を超えてもよく、余った品は捨てられる。 0から指定最大需要までの各最小費用を返す。パックがない場合の正需要は解なし。

## API

`at_least_package_price_table(offers,limit)`。パック個数は正32ビット、価格は非負32ビット、limitは100万以下。一品売りも一個のパックに含める。

~~~cpp
#include "daily/algorithm/AtLeastPackagePriceTable.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>>a{ {1,22},{2,22},{4,40} };auto z=at_least_package_price_table(a,3);assert(z[3]==40);
}
~~~

## 正当性と計算量

残り需要 $r$ で一パック $a$ を選ぶと残りは $\max(0,r-a)$。全てのパックが正個数なので正需要から必ず小さな状態に移り、需要昇順の最小費用DPが全ての購入列を含む。厳密な個数制約の支払いとは異なる。

需要上限 $Q$、パック数 $N$ に対し時間 $O(Q(N+1))$、空間 $O(Q)$。
