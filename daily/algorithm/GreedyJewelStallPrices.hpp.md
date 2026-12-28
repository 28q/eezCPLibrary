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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GreedyJewelStallPrices.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GreedyJewelStallPrices.hpp
  bundledCode: "#line 2 \"daily/algorithm/GreedyJewelStallPrices.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/GreedyJewelStallPrices.hpp.html\n\
    #include <cstdint>\n#include <optional>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::uint64_t>> greedy_jewel_stall_prices(std::uint64_t\
    \ n, std::uint64_t k) {\n    using V = std::vector<std::uint64_t>;\n    if (!k)\n\
    \        return V{};\n    if (k == n)\n        return V{1};\n    if (k > n / 2\
    \ + n % 2)\n        return std::nullopt;\n    if (k == 1)\n        return V{n};\n\
    \    return V{n - k + 1, 1};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GreedyJewelStallPrices.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GreedyJewelStallPrices.hpp.html\n\
    #include <cstdint>\n#include <optional>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<std::uint64_t>> greedy_jewel_stall_prices(std::uint64_t\
    \ n, std::uint64_t k) {\n    using V = std::vector<std::uint64_t>;\n    if (!k)\n\
    \        return V{};\n    if (k == n)\n        return V{1};\n    if (k > n / 2\
    \ + n % 2)\n        return std::nullopt;\n    if (k == 1)\n        return V{n};\n\
    \    return V{n - k + 1, 1};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GreedyJewelStallPrices.hpp
  requiredBy:
  - tests/multiset_expansion_31_samples.cpp
  - tests/multiset_expansion_31.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GreedyJewelStallPrices.hpp
layout: document
title: "\u5404\u5E97\u3067\u8CB7\u3048\u308B\u3060\u3051\u8CB7\u3046\u4EBA\u306E\u7DCF\
  \u8CFC\u5165\u6570\u3092\u3001\u4E8C\u5E97\u4EE5\u5185\u306E\u4FA1\u683C\u8A2D\u5B9A\
  \u3067\u6307\u5B9A\u3059\u308B"
---

予算 $N$ の客は、各店でその価格の品を買えるだけ買い、残金を持って次に進む。各店は正の整数価格で在庫無制限。 最終購入数を $K$ にする価格列を二店以内で返す。どんな店数でも不可能なら解なし。

## API

`greedy_jewel_stall_prices(n,k)`。非負64ビット、0個なら店を開かない。

~~~cpp
#include "daily/algorithm/GreedyJewelStallPrices.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=greedy_jewel_stall_prices(7,4);assert(p && (*p)[0]==4);
}
~~~

## 正当性と計算量

価格1を最初に使えば $N$ 個。最初に購入する店の価格 $p\ge2$ と商・余り $q,r$ なら、総数は高々 $q+r\le\lceil N/2\rceil$（$r-1\le q(p-2)$）。この範囲の正の $K<N$ は、価格 $N-K+1$ で一個買わせ、価格1で残り $K-1$ 個を買わせるとよい。

時間・空間 $O(1)$。
