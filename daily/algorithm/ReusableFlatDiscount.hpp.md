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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ReusableFlatDiscount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReusableFlatDiscount.hpp
  bundledCode: "#line 2 \"daily/algorithm/ReusableFlatDiscount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ReusableFlatDiscount.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_flat_coupon_total_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_flat_coupon_total_detail\ninline std::uint64_t minimum_flat_coupon_total(std::span<const\
    \ std::uint32_t> a, std::uint32_t x,\n                                       \
    \        std::uint64_t k) {\n    using namespace minimum_flat_coupon_total_detail;\n\
    \n    check(a.size());\n    U sum = 0, full = 0;\n    std::vector<std::uint32_t>\
    \ rem;\n    for (U p : a) {\n        sum += p;\n        if (x) {\n           \
    \ full += p / x;\n            rem.push_back(p % x);\n        }\n    }\n    if\
    \ (!x)\n        return sum;\n    U use = std::min(k, full);\n    sum -= use *\
    \ x;\n    k -= use;\n    if (!k)\n        return sum;\n    std::sort(rem.rbegin(),\
    \ rem.rend());\n    for (U v : rem) {\n        if (!k--)\n            break;\n\
    \        sum -= v;\n    }\n    return sum;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReusableFlatDiscount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ReusableFlatDiscount.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_flat_coupon_total_detail {\nusing U = std::uint64_t;\n\
    inline void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_flat_coupon_total_detail\ninline std::uint64_t minimum_flat_coupon_total(std::span<const\
    \ std::uint32_t> a, std::uint32_t x,\n                                       \
    \        std::uint64_t k) {\n    using namespace minimum_flat_coupon_total_detail;\n\
    \n    check(a.size());\n    U sum = 0, full = 0;\n    std::vector<std::uint32_t>\
    \ rem;\n    for (U p : a) {\n        sum += p;\n        if (x) {\n           \
    \ full += p / x;\n            rem.push_back(p % x);\n        }\n    }\n    if\
    \ (!x)\n        return sum;\n    U use = std::min(k, full);\n    sum -= use *\
    \ x;\n    k -= use;\n    if (!k)\n        return sum;\n    std::sort(rem.rbegin(),\
    \ rem.rend());\n    for (U v : rem) {\n        if (!k--)\n            break;\n\
    \        sum -= v;\n    }\n    return sum;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ReusableFlatDiscount.hpp
  requiredBy:
  - tests/sequence_operations_multiset_06.cpp
  timestamp: '2026-12-25 02:20:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ReusableFlatDiscount.hpp
layout: document
title: "\u4E00\u5F8B\u5024\u5F15\u304D\u5238\u3092\u540C\u3058\u5546\u54C1\u306B\u3082\
  \u9069\u7528\u3057\u3066\u652F\u6255\u3044\u3092\u4E0B\u3052\u308B"
---

各クーポンは 1 商品の価格を $X$ 減らすが、価格は 0 未満にならない。合計 $K$ 枚を同じ商品にも使える。 最少総支払額を求める。

## API

名前空間は `eez::daily`。`minimum_flat_coupon_total(prices,amount,limit)`。$X=0$ なら合計は変化しない。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/ReusableFlatDiscount.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_flat_coupon_total(A{8,5,2},3,4)==4);
}
~~~

## 正当性と計算量

商品 $p$ のクーポン利得は $X$ が $\lfloor p/X\rfloor$ 個、その後に $p\bmod X$ が 1 個。まずすべての商品から満額 $X$ の機会を使う。それを使い切ってなお枚数があれば、残額を大きい順に消す。

商品数 $N$ として時間 $O(N\log N)$、追加空間 $O(N)$。
