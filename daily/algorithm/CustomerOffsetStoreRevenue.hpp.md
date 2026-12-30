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
title: "\u52A0\u7B97\u30D1\u30E9\u30E1\u30FC\u30BF\u4ED8\u304D\u306E\u95BE\u5024\xD7\
  \u6761\u4EF6\u6210\u7ACB\u6570\u306E\u6700\u5927\u5316"
---

非負整数列 $B,C$ に対し、各 $C_j$ について $p\cdot|\{i:B_i+C_j\ge p\}|$ が最大となる非負整数 $p$ と、最大値・該当添字数を求める。

関連する一般版: [閾値×条件成立数の最大化](AdditiveReservationPricing.hpp.html)。

## API

`customer_offset_store_revenue(customers,items)`。第1列の長さは20万以下、各値は非負32ビット。第1列が空なら結果は全て0。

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

条件成立数が一定の区間では最大の $p$ を取ればよい。$B$ を降順に並べ、成立数を $s$ とすると候補値は $sC_j+sB_{s-1}$（0-indexed）。等値のブロックの末尾だけを候補にする。傾きが増加する整数直線の上包絡を構築し、各 $C_j$ について二分探索する。

列長 $N=|B|, M=|C|$ で時間 $O((N+M)\log(N+2))$、空間 $O(N+M)$。
