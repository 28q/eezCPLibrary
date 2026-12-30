---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_31.cpp
    title: tests/multiset_expansion_31.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_31_samples.cpp
    title: tests/multiset_expansion_31_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ReviewLimitedStorePrice.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReviewLimitedStorePrice.hpp
  bundledCode: "#line 2 \"daily/algorithm/ReviewLimitedStorePrice.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ReviewLimitedStorePrice.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct ReviewPricePlan {\n    std::uint64_t revenue;\n    std::uint32_t price;\n\
    \    std::size_t customers, bad;\n};\ninline ReviewPricePlan\nreview_limited_store_price(std::span<const\
    \ std::pair<std::uint32_t, std::uint32_t>> buyers,\n                         \
    \  std::size_t limit) {\n    if (buyers.size() > 1000000)\n        throw std::length_error(\"\
    customer count\");\n    std::vector<std::uint32_t> a, b;\n    for (auto [l, r]\
    \ : buyers) {\n        if (l > r)\n            throw std::invalid_argument(\"\
    threshold order\");\n        a.push_back(l);\n        b.push_back(r);\n    }\n\
    \    std::sort(a.begin(), a.end());\n    std::sort(b.begin(), b.end());\n    ReviewPricePlan\
    \ z{0, 0, b.size(), 0};\n    auto test = [&](auto p) {\n        auto n = static_cast<std::size_t>(b.end()\
    \ - std::lower_bound(b.begin(), b.end(), p)),\n             good = static_cast<std::size_t>(a.end()\
    \ - std::lower_bound(a.begin(), a.end(), p));\n        auto rev = std::uint64_t(p)\
    \ * n;\n        if (n - good <= limit && (rev > z.revenue || (rev == z.revenue\
    \ && p < z.price)))\n            z = {rev, p, n, n - good};\n    };\n    for (auto\
    \ p : a)\n        test(p);\n    for (auto p : b)\n        test(p);\n    return\
    \ z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReviewLimitedStorePrice.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ReviewLimitedStorePrice.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct ReviewPricePlan {\n    std::uint64_t revenue;\n    std::uint32_t price;\n\
    \    std::size_t customers, bad;\n};\ninline ReviewPricePlan\nreview_limited_store_price(std::span<const\
    \ std::pair<std::uint32_t, std::uint32_t>> buyers,\n                         \
    \  std::size_t limit) {\n    if (buyers.size() > 1000000)\n        throw std::length_error(\"\
    customer count\");\n    std::vector<std::uint32_t> a, b;\n    for (auto [l, r]\
    \ : buyers) {\n        if (l > r)\n            throw std::invalid_argument(\"\
    threshold order\");\n        a.push_back(l);\n        b.push_back(r);\n    }\n\
    \    std::sort(a.begin(), a.end());\n    std::sort(b.begin(), b.end());\n    ReviewPricePlan\
    \ z{0, 0, b.size(), 0};\n    auto test = [&](auto p) {\n        auto n = static_cast<std::size_t>(b.end()\
    \ - std::lower_bound(b.begin(), b.end(), p)),\n             good = static_cast<std::size_t>(a.end()\
    \ - std::lower_bound(a.begin(), a.end(), p));\n        auto rev = std::uint64_t(p)\
    \ * n;\n        if (n - good <= limit && (rev > z.revenue || (rev == z.revenue\
    \ && p < z.price)))\n            z = {rev, p, n, n - good};\n    };\n    for (auto\
    \ p : a)\n        test(p);\n    for (auto p : b)\n        test(p);\n    return\
    \ z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ReviewLimitedStorePrice.hpp
  requiredBy:
  - tests/multiset_expansion_31_samples.cpp
  - tests/multiset_expansion_31.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ReviewLimitedStorePrice.hpp
layout: document
title: "\u95BE\u5024\u5225\u306E\u8CFC\u5165\u6570\u3068\u8CA0\u8A55\u4FA1\u6570\u306E\
  \u5236\u7D04\u4E0B\u3067\u306E\u4FA1\u683C\xD7\u500B\u6570\u6700\u5927\u5316"
---

各客には好意的に買う上限 $a$ と購入自体の上限 $b$ がある。価格が $a$ より大きく $b$ 以下なら、買うが悪い評価を一件残す。 悪い評価の上限を守る最大売上と価格、購入人数、悪い評価数を返す。

## API

`review_limited_store_price(buyers,limit)`。評価・購入の上限は非負32ビット、$a\le b$、人数100万以下。同収益は低い候補価格を優先。

~~~cpp
#include "daily/algorithm/ReviewLimitedStorePrice.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {2,7},{5,6} };auto z=review_limited_store_price(a,1);assert(z.price==5 && z.revenue==10);
}
~~~

## 正当性と計算量

二つの上限値のどちらも跨がなければ各客の挙動は変わらないため、上限値そのものと0だけを試せばよい。購入人数と好意的な人数はそれぞれ $b\ge p$、$a\ge p$ の人数で、その差が悪い評価数。

時間 $O(N\log N)$、空間 $O(N)$。
