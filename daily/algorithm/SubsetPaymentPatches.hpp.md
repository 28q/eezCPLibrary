---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_operations_multiset_02.cpp
    title: tests/sequence_operations_multiset_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SubsetPaymentPatches.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubsetPaymentPatches.hpp
  bundledCode: "#line 2 \"daily/algorithm/SubsetPaymentPatches.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SubsetPaymentPatches.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_payment_patches_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_payment_patches_detail\n\ninline std::vector<std::uint64_t>\
    \ minimum_payment_patches(std::span<const std::uint32_t> p,\n                \
    \                                          std::uint64_t target) {\n    using\
    \ namespace minimum_payment_patches_detail;\n    check(p.size());\n    std::vector<std::uint32_t>\
    \ a(p.begin(), p.end());\n    std::sort(a.begin(), a.end());\n    U reach = 0;\n\
    \    std::size_t j = 0;\n    std::vector<U> add;\n    while (reach < target) {\n\
    \        U x = reach + 1;\n        if (j < a.size() && a[j] <= x)\n          \
    \  x = a[j++];\n        else\n            add.push_back(x);\n        reach +=\
    \ std::min(x, target - reach);\n    }\n    return add;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubsetPaymentPatches.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SubsetPaymentPatches.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace minimum_payment_patches_detail {\nusing U = std::uint64_t;\ninline\
    \ void check(std::size_t n) {\n    if (n > std::numeric_limits<std::uint32_t>::max())\n\
    \        throw std::length_error(\"label or item count exceeds UINT32_MAX\");\n\
    }\n} // namespace minimum_payment_patches_detail\n\ninline std::vector<std::uint64_t>\
    \ minimum_payment_patches(std::span<const std::uint32_t> p,\n                \
    \                                          std::uint64_t target) {\n    using\
    \ namespace minimum_payment_patches_detail;\n    check(p.size());\n    std::vector<std::uint32_t>\
    \ a(p.begin(), p.end());\n    std::sort(a.begin(), a.end());\n    U reach = 0;\n\
    \    std::size_t j = 0;\n    std::vector<U> add;\n    while (reach < target) {\n\
    \        U x = reach + 1;\n        if (j < a.size() && a[j] <= x)\n          \
    \  x = a[j++];\n        else\n            add.push_back(x);\n        reach +=\
    \ std::min(x, target - reach);\n    }\n    return add;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SubsetPaymentPatches.hpp
  requiredBy:
  - tests/sequence_operations_multiset_02.cpp
  timestamp: '2026-12-25 01:52:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SubsetPaymentPatches.hpp
layout: document
title: "\u90E8\u5206\u96C6\u5408\u3067\u5168\u984D\u3092\u652F\u6255\u3048\u308B\u3088\
  \u3046\u786C\u8CA8\u3092\u8FFD\u52A0\u3059\u308B"
---

各額面を一度だけ使える手持ち硬貨と上限 $T$ に対し、正整数額面の硬貨を何枚か自由に追加できる。 全額 $1,\ldots,T$ に対応する最少枚数の追加硬貨そのものを返す。

## API

名前空間は `eez::daily`。`minimum_payment_patches(coins,T)` は追加する額面列（64 bit）。0 額面は無視する。$T=0$ は空列。 入力配列の各要素は `uint32_t`、長さは $2^{32}-1$ 以下（超過時は `length_error`）。

~~~cpp
#include "daily/algorithm/SubsetPaymentPatches.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    using A = std::vector<std::uint32_t>;
    assert(minimum_payment_patches(A{1,3},6)==std::vector<std::uint64_t>{2});
}
~~~

## 正当性と計算量

現状で $0$ から $s$ まで作れるとき、$s+1$ 以下の次の硬貨 $x$ があれば $s+x$ までつながる。なければ $s+1$ を作るため新硬貨が必須で、その額面を $s+1$ にするのが次の被覆終点を最大にする。これを順に選べば、同じ追加枚数のどの解にも被覆で劣らない。

硬貨数 $N$ に対し時間 $O(N\log N+\log T)$、追加空間 $O(N+\log T)$。 対数の引数は計算量表記では最低 2 とする。
