---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_05.cpp
    title: tests/multiset_expansion_05.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_05_samples.cpp
    title: tests/multiset_expansion_05_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MarketClearingPrice.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MarketClearingPrice.hpp
  bundledCode: "#line 2 \"daily/algorithm/MarketClearingPrice.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MarketClearingPrice.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::uint64_t smallest_clearing_price(std::span<const\
    \ std::uint32_t> asks,std::span<const std::uint32_t> bids){\n    if(bids.empty())return\
    \ 0;\n    std::vector<std::uint64_t> points;for(auto s:asks)points.push_back(s);for(auto\
    \ b:bids)points.push_back(std::uint64_t(b)+1);\n    std::sort(points.begin(),points.end());return\
    \ points[bids.size()-1];\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MarketClearingPrice.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MarketClearingPrice.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::uint64_t smallest_clearing_price(std::span<const\
    \ std::uint32_t> asks,std::span<const std::uint32_t> bids){\n    if(bids.empty())return\
    \ 0;\n    std::vector<std::uint64_t> points;for(auto s:asks)points.push_back(s);for(auto\
    \ b:bids)points.push_back(std::uint64_t(b)+1);\n    std::sort(points.begin(),points.end());return\
    \ points[bids.size()-1];\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MarketClearingPrice.hpp
  requiredBy:
  - tests/multiset_expansion_05_samples.cpp
  - tests/multiset_expansion_05.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MarketClearingPrice.hpp
layout: document
title: "\u4F9B\u7D66\u304C\u9700\u8981\u306B\u8FFD\u3044\u3064\u304F\u6700\u5C0F\u306E\
  \u6574\u6570\u4FA1\u683C\u3092\u6C42\u3081\u308B"
---

売り手は提示価格が希望売値以上なら 1 個売り、買い手は提示価格が希望買値以下なら 1 個買う。市場全体が同じ非負整数価格を提示する。 供給数が需要数以上となる最小価格を求める。

## API

`smallest_clearing_price(asks,bids)`。各しきい値は非負32ビット、結果は64ビット（買い手全員が撤退するために最大希望買値に 1 を足す場合がある）。

~~~cpp
#include "daily/algorithm/MarketClearingPrice.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{4,7},b{5,8}; assert(smallest_clearing_price(a,b)==6);
}
~~~

## 正当性と計算量

価格の上昇で供給は減らず需要は増えない。各売値 $s_i$ と各買値 $b_i+1$ は、供給−需要を 1 増やす事象である。価格 0 未満の差を $-M$ とみなすと $M$ 個目の事象価格で初めて差が非負となる。買い手 0 人の場合は初めから 0。

参加者数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。
