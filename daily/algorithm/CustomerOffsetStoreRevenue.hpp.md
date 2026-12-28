---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_29.cpp
    title: tests/multiset_expansion_29.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_29_samples.cpp
    title: tests/multiset_expansion_29_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CustomerOffsetStoreRevenue.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CustomerOffsetStoreRevenue.hpp
  bundledCode: "#line 2 \"daily/algorithm/CustomerOffsetStoreRevenue.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CustomerOffsetStoreRevenue.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <functional>\n#include <iterator>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\nstruct CustomerOffsetRevenue {\n    std::uint64_t revenue,\
    \ price;\n    unsigned buyers;\n};\ninline std::vector<CustomerOffsetRevenue>\n\
    customer_offset_store_revenue(std::span<const std::uint32_t> customers,\n    \
    \                          std::span<const std::uint32_t> items) {\n    using\
    \ S = std::int64_t;\n    if (customers.size() > 200000)\n        throw std::length_error(\"\
    buyers\");\n    std::vector<std::uint32_t> b(customers.begin(), customers.end());\n\
    \    std::sort(b.begin(), b.end(), std::greater<>());\n    struct Line {\n   \
    \     S start, base;\n        unsigned n;\n    };\n    std::vector<Line> lines;\n\
    \    for (unsigned j = 1; j <= b.size(); ++j) {\n        if (j < b.size() && b[j]\
    \ == b[j - 1])\n            continue;\n        S c = S(j) * b[j - 1], at = 0;\n\
    \        while (!lines.empty()) {\n            const auto &last = lines.back();\n\
    \            S num = last.base - c, den = j - last.n;\n            at = num /\
    \ den + (num % den > 0);\n            if (at > last.start)\n                break;\n\
    \            lines.pop_back();\n        }\n        lines.push_back({lines.empty()\
    \ ? std::numeric_limits<S>::min() : at, c, j});\n    }\n    std::vector<CustomerOffsetRevenue>\
    \ z;\n    for (auto x : items) {\n        if (lines.empty()) {\n            z.push_back({0,\
    \ 0, 0});\n            continue;\n        }\n        auto it = std::prev(std::upper_bound(lines.begin(),\
    \ lines.end(), S(x),\n                                             [](S k, const\
    \ Line &l) { return k < l.start; }));\n        auto price = std::uint64_t(x) +\
    \ b[it->n - 1];\n        z.push_back({price * it->n, price, it->n});\n    }\n\
    \    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CustomerOffsetStoreRevenue.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CustomerOffsetStoreRevenue.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <functional>\n#include <iterator>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\nstruct CustomerOffsetRevenue {\n    std::uint64_t revenue,\
    \ price;\n    unsigned buyers;\n};\ninline std::vector<CustomerOffsetRevenue>\n\
    customer_offset_store_revenue(std::span<const std::uint32_t> customers,\n    \
    \                          std::span<const std::uint32_t> items) {\n    using\
    \ S = std::int64_t;\n    if (customers.size() > 200000)\n        throw std::length_error(\"\
    buyers\");\n    std::vector<std::uint32_t> b(customers.begin(), customers.end());\n\
    \    std::sort(b.begin(), b.end(), std::greater<>());\n    struct Line {\n   \
    \     S start, base;\n        unsigned n;\n    };\n    std::vector<Line> lines;\n\
    \    for (unsigned j = 1; j <= b.size(); ++j) {\n        if (j < b.size() && b[j]\
    \ == b[j - 1])\n            continue;\n        S c = S(j) * b[j - 1], at = 0;\n\
    \        while (!lines.empty()) {\n            const auto &last = lines.back();\n\
    \            S num = last.base - c, den = j - last.n;\n            at = num /\
    \ den + (num % den > 0);\n            if (at > last.start)\n                break;\n\
    \            lines.pop_back();\n        }\n        lines.push_back({lines.empty()\
    \ ? std::numeric_limits<S>::min() : at, c, j});\n    }\n    std::vector<CustomerOffsetRevenue>\
    \ z;\n    for (auto x : items) {\n        if (lines.empty()) {\n            z.push_back({0,\
    \ 0, 0});\n            continue;\n        }\n        auto it = std::prev(std::upper_bound(lines.begin(),\
    \ lines.end(), S(x),\n                                             [](S k, const\
    \ Line &l) { return k < l.start; }));\n        auto price = std::uint64_t(x) +\
    \ b[it->n - 1];\n        z.push_back({price * it->n, price, it->n});\n    }\n\
    \    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CustomerOffsetStoreRevenue.hpp
  requiredBy:
  - tests/multiset_expansion_29_samples.cpp
  - tests/multiset_expansion_29.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CustomerOffsetStoreRevenue.hpp
layout: document
title: "\u5BA2\u5074\u3068\u5546\u54C1\u5074\u306E\u8A55\u4FA1\u3092\u8DB3\u3057\u305F\
  \u652F\u6255\u4E0A\u9650\u304B\u3089\u3001\u5546\u54C1\u5225\u306E\u6700\u9069\u58F2\
  \u4FA1\u3068\u58F2\u4E0A\u3092\u6C42\u3081\u308B"
---

客ごとの基礎評価 $B_i$ と商品ごとの評価 $C_j$ があり、売価が $B_i+C_j$ 以下なら客はその商品を一個買う。 各商品に独立な価格を付けるときの最大売上と、そのときの価格・購入人数を返す。

カタログでは同じ問題を重複計上せず、[商品価値を一律加えた購入上限から売上最大価格を選ぶ](AdditiveReservationPricing.hpp.html) に統合している。このヘッダ・APIとサンプルは引き続き利用できる。

## API

`customer_offset_store_revenue(customers,items)`。客20万人以下、評価は非負32ビット。客0人の結果は全て0。

~~~cpp
#include "daily/algorithm/CustomerOffsetStoreRevenue.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{2,5},b{2};auto z=customer_offset_store_revenue(a,b);assert(z[0].revenue==8 && z[0].price==4);
}
~~~

## 正当性と計算量

価格を変えて人数が変わらない間は最大価格を取ればよい。客の評価を降順にし、買う人数 $s$ の候補売上は $sC_j+sB_s$。基礎評価が等しい組の最後だけを使うと人数も正確。傾きが増加する整数直線の上包絡を、初めて優越する整数位置とともに構築して二分探索する。

客数 $N$、商品数 $M$ で時間 $O((N+M)\log(N+2))$、空間 $O(N+M)$。
