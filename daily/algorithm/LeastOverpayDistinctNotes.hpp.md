---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_27.cpp
    title: tests/multiset_expansion_27.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_27_samples.cpp
    title: tests/multiset_expansion_27_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LeastOverpayDistinctNotes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeastOverpayDistinctNotes.hpp
  bundledCode: "#line 2 \"daily/algorithm/LeastOverpayDistinctNotes.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LeastOverpayDistinctNotes.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct OverpayBundle\
    \ {\n    std::uint64_t amount;\n    std::uint32_t count;\n};\ninline std::optional<OverpayBundle>\
    \ least_overpay_distinct_notes(std::span<const std::uint32_t> notes,\n       \
    \                                                          std::uint32_t price)\
    \ {\n    using U = std::uint64_t;\n    if (notes.size() > 1000000)\n        throw\
    \ std::length_error(\"banknotes\");\n    std::optional<OverpayBundle> ans;\n \
    \   unsigned mx = 0;\n    U sum = 0;\n    for (auto x : notes) {\n        if (!x)\n\
    \            throw std::invalid_argument(\"zero note\");\n        if (x >= price)\
    \ {\n            if (!ans || x < ans->amount)\n                ans = OverpayBundle{x,\
    \ 1};\n        } else {\n            mx = std::max(mx, x);\n            sum +=\
    \ x;\n        }\n    }\n    if (!price)\n        return OverpayBundle{0, 0};\n\
    \    if (sum < price || (ans && ans->amount == price))\n        return ans;\n\
    \    U lim = std::min(sum, U(price) + mx - 1);\n    if (ans)\n        lim = std::min(lim,\
    \ ans->amount - 1);\n    if (lim > 2000000)\n        throw std::length_error(\"\
    payment DP\");\n    unsigned inf = static_cast<unsigned>(notes.size()) + 1;\n\
    \    std::vector<unsigned> d(lim + 1, inf);\n    d[0] = 0;\n    for (auto x :\
    \ notes)\n        if (x < price)\n            for (auto y = lim + 1; y-- > x;)\n\
    \                d[y] = std::min(d[y], d[y - x] + 1);\n    for (U y = price; y\
    \ <= lim; ++y)\n        if (d[y] != inf)\n            return OverpayBundle{y,\
    \ d[y]};\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeastOverpayDistinctNotes.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LeastOverpayDistinctNotes.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct OverpayBundle\
    \ {\n    std::uint64_t amount;\n    std::uint32_t count;\n};\ninline std::optional<OverpayBundle>\
    \ least_overpay_distinct_notes(std::span<const std::uint32_t> notes,\n       \
    \                                                          std::uint32_t price)\
    \ {\n    using U = std::uint64_t;\n    if (notes.size() > 1000000)\n        throw\
    \ std::length_error(\"banknotes\");\n    std::optional<OverpayBundle> ans;\n \
    \   unsigned mx = 0;\n    U sum = 0;\n    for (auto x : notes) {\n        if (!x)\n\
    \            throw std::invalid_argument(\"zero note\");\n        if (x >= price)\
    \ {\n            if (!ans || x < ans->amount)\n                ans = OverpayBundle{x,\
    \ 1};\n        } else {\n            mx = std::max(mx, x);\n            sum +=\
    \ x;\n        }\n    }\n    if (!price)\n        return OverpayBundle{0, 0};\n\
    \    if (sum < price || (ans && ans->amount == price))\n        return ans;\n\
    \    U lim = std::min(sum, U(price) + mx - 1);\n    if (ans)\n        lim = std::min(lim,\
    \ ans->amount - 1);\n    if (lim > 2000000)\n        throw std::length_error(\"\
    payment DP\");\n    unsigned inf = static_cast<unsigned>(notes.size()) + 1;\n\
    \    std::vector<unsigned> d(lim + 1, inf);\n    d[0] = 0;\n    for (auto x :\
    \ notes)\n        if (x < price)\n            for (auto y = lim + 1; y-- > x;)\n\
    \                d[y] = std::min(d[y], d[y - x] + 1);\n    for (U y = price; y\
    \ <= lim; ++y)\n        if (d[y] != inf)\n            return OverpayBundle{y,\
    \ d[y]};\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LeastOverpayDistinctNotes.hpp
  requiredBy:
  - tests/multiset_expansion_27.cpp
  - tests/multiset_expansion_27_samples.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LeastOverpayDistinctNotes.hpp
layout: document
title: "\u5404\u7D19\u5E63\u3092\u4E00\u5EA6\u3060\u3051\u4F7F\u3044\u3001\u4FA1\u683C\
  \u4EE5\u4E0A\u306E\u6700\u5C0F\u652F\u6255\u984D\u3068\u305D\u306E\u6700\u5C11\u679A\
  \u6570\u3092\u6C42\u3081\u308B"
---

正の額面の紙幣が一枚ずつ与えられる。お釣りは出ず、価格以上であれば購入できる。 支払額を最小化し、その額を実現する最少枚数を返す。不足なら解なし。

## API

`least_overpay_distinct_notes(notes,price)`。価格と額面は非負32ビット・正32ビット。DPが必要な支払額の上限200万、紙幣100万枚以下。

~~~cpp
#include "daily/algorithm/LeastOverpayDistinctNotes.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> v{500,1000,2000}; auto a=least_overpay_distinct_notes(v,1400); assert(a->amount==1500 && a->count==2);
}
~~~

## 正当性と計算量

価格以上の紙幣は単独で使う以外に最適となり得ない。それ未満の紙幣だけで払うなら、最適額から使用紙幣を一枚でも外すと価格未満となる。従って価格と最大片の和未満まで、金額を降順に走査する0/1 DPで枚数を最小化すればよい。

DP上限を $S$ として時間 $O(N(S+1))$、空間 $O(S)$。
