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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeOrderFulfillment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromeOrderFulfillment.hpp
  bundledCode: "#line 2 \"daily/algorithm/MonochromeOrderFulfillment.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeOrderFulfillment.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace monochrome_orders_possible_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace monochrome_orders_possible_detail\ninline bool monochrome_orders_possible(std::span<const\
    \ std::uint32_t> stock,\n                                       std::span<const\
    \ std::uint32_t> orders) {\n    using namespace monochrome_orders_possible_detail;\n\
    \n    check(stock.size());\n    check(orders.size());\n    std::vector<std::uint32_t>\
    \ q;\n    for (auto x : orders)\n        if (x)\n            q.push_back(x);\n\
    \    if (q.size() > 16)\n        throw std::length_error(\"at most 16 positive\
    \ orders\");\n    if (q.empty())\n        return true;\n    std::vector<std::uint32_t>\
    \ a(stock.begin(), stock.end());\n    std::sort(a.rbegin(), a.rend());\n    if\
    \ (a.size() > q.size())\n        a.resize(q.size());\n    unsigned full = (1u\
    \ << q.size()) - 1;\n    std::vector<U> need(full + 1);\n    for (unsigned m =\
    \ 0; m <= full; ++m)\n        for (unsigned j = 0; j < q.size(); ++j)\n      \
    \      if (m >> j & 1)\n                need[m] += q[j];\n    std::vector<unsigned\
    \ char> ok(full + 1);\n    ok[0] = 1;\n    for (U x : a) {\n        for (unsigned\
    \ m = full; m; --m) {\n            if (ok[m])\n                continue;\n   \
    \         for (unsigned t = m; t; t = (t - 1) & m)\n                if (need[t]\
    \ <= x && ok[m ^ t]) {\n                    ok[m] = 1;\n                    break;\n\
    \                }\n        }\n        if (ok[full])\n            return true;\n\
    \    }\n    return false;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromeOrderFulfillment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeOrderFulfillment.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace monochrome_orders_possible_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace monochrome_orders_possible_detail\ninline bool monochrome_orders_possible(std::span<const\
    \ std::uint32_t> stock,\n                                       std::span<const\
    \ std::uint32_t> orders) {\n    using namespace monochrome_orders_possible_detail;\n\
    \n    check(stock.size());\n    check(orders.size());\n    std::vector<std::uint32_t>\
    \ q;\n    for (auto x : orders)\n        if (x)\n            q.push_back(x);\n\
    \    if (q.size() > 16)\n        throw std::length_error(\"at most 16 positive\
    \ orders\");\n    if (q.empty())\n        return true;\n    std::vector<std::uint32_t>\
    \ a(stock.begin(), stock.end());\n    std::sort(a.rbegin(), a.rend());\n    if\
    \ (a.size() > q.size())\n        a.resize(q.size());\n    unsigned full = (1u\
    \ << q.size()) - 1;\n    std::vector<U> need(full + 1);\n    for (unsigned m =\
    \ 0; m <= full; ++m)\n        for (unsigned j = 0; j < q.size(); ++j)\n      \
    \      if (m >> j & 1)\n                need[m] += q[j];\n    std::vector<unsigned\
    \ char> ok(full + 1);\n    ok[0] = 1;\n    for (U x : a) {\n        for (unsigned\
    \ m = full; m; --m) {\n            if (ok[m])\n                continue;\n   \
    \         for (unsigned t = m; t; t = (t - 1) & m)\n                if (need[t]\
    \ <= x && ok[m ^ t]) {\n                    ok[m] = 1;\n                    break;\n\
    \                }\n        }\n        if (ok[full])\n            return true;\n\
    \    }\n    return false;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MonochromeOrderFulfillment.hpp
  requiredBy:
  - tests/sequence_operations_multiset_03.cpp
  timestamp: '2026-12-25 01:54:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MonochromeOrderFulfillment.hpp
layout: document
title: "\u540C\u8272\u306E\u307F\u306E\u5206\u5272\u4E0D\u53EF\u6CE8\u6587\u3092\u5728\
  \u5EAB\u304B\u3089\u6E80\u305F\u3059"
---

色別の在庫と顧客別の注文個数がある。各人への品は単一色に限るが、ある色を複数人へ配ってもよい。 全注文を満たせるか判定する。

## API

名前空間は `eez::daily`。`monochrome_orders_possible(stock,orders)`。正の注文が 16 件を超えると `length_error`。在庫は一部余ってよい。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/MonochromeOrderFulfillment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(!monochrome_orders_possible(A{4,4},A{3,3,2}));
}
~~~

## 正当性と計算量

顧客の部分集合 $S$ に必要な数量和を前計算する。一色の処理では、担当する顧客集合 $T$ の数量が在庫以下なら、以前充足した集合 $S$ と不交なら $S\cup T$ を充足できる。正の注文数を $m$ とすると使う色は高々 $m$。従って大きい側 $m$ 色のみ残してよい。

色数 $D$、正の注文数 $m$ として時間 $O(D\log D+m3^m)$、追加空間 $O(D+2^m)$。
