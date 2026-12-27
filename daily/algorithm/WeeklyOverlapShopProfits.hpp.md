---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_15.cpp
    title: tests/multiset_expansion_15.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_15_samples.cpp
    title: tests/multiset_expansion_15_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WeeklyOverlapShopProfits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeeklyOverlapShopProfits.hpp
  bundledCode: "#line 2 \"daily/algorithm/WeeklyOverlapShopProfits.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WeeklyOverlapShopProfits.hpp.html\n\
    #include <bit>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct OverlapProfitShop{std::uint32_t\
    \ mask;std::vector<std::int32_t> profit;};\nstruct OverlapProfitResult{std::int64_t\
    \ profit;std::uint32_t mask;};\ninline OverlapProfitResult weekly_overlap_shop_profits(unsigned\
    \ w,std::span<const OverlapProfitShop> shops){\n    if(!w||w>20)throw std::invalid_argument(\"\
    slots 1..20\");\n    if(shops.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"shops\");\n    auto size=1u<<w;for(auto const&s:shops)if(s.mask>=size||s.profit.size()!=w+1)throw\
    \ std::invalid_argument(\"shop schedule or table\");\n    OverlapProfitResult\
    \ best{std::numeric_limits<std::int64_t>::min(),0};for(std::uint32_t m=1;m<size;++m){std::int64_t\
    \ sum=0;for(auto const&s:shops)sum+=s.profit[std::popcount(s.mask&m)];if(sum>best.profit)best={sum,m};}return\
    \ best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeeklyOverlapShopProfits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WeeklyOverlapShopProfits.hpp.html\n\
    #include <bit>\n#include <cstdint>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct OverlapProfitShop{std::uint32_t\
    \ mask;std::vector<std::int32_t> profit;};\nstruct OverlapProfitResult{std::int64_t\
    \ profit;std::uint32_t mask;};\ninline OverlapProfitResult weekly_overlap_shop_profits(unsigned\
    \ w,std::span<const OverlapProfitShop> shops){\n    if(!w||w>20)throw std::invalid_argument(\"\
    slots 1..20\");\n    if(shops.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"shops\");\n    auto size=1u<<w;for(auto const&s:shops)if(s.mask>=size||s.profit.size()!=w+1)throw\
    \ std::invalid_argument(\"shop schedule or table\");\n    OverlapProfitResult\
    \ best{std::numeric_limits<std::int64_t>::min(),0};for(std::uint32_t m=1;m<size;++m){std::int64_t\
    \ sum=0;for(auto const&s:shops)sum+=s.profit[std::popcount(s.mask&m)];if(sum>best.profit)best={sum,m};}return\
    \ best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/WeeklyOverlapShopProfits.hpp
  requiredBy:
  - tests/multiset_expansion_15_samples.cpp
  - tests/multiset_expansion_15.cpp
  timestamp: '2026-12-27 17:15:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WeeklyOverlapShopProfits.hpp
layout: document
title: "\u4ED6\u5E97\u3068\u306E\u55B6\u696D\u67A0\u306E\u91CD\u306A\u308A\u500B\u6570\
  \u3067\u5229\u76CA\u304C\u6C7A\u307E\u308B\u3068\u304D\u3001\u6700\u826F\u306E\u55B6\
  \u696D\u65E5\u7A0B\u3092\u6C42\u3081\u308B"
---

共通の $W$ 枠から一つ以上の営業枠を選ぶ。各他店には営業枠の集合と、重なりがちょうど $c$ 枠のときの符号付き利益表がある。 総利益を最大化する枠集合と利益を返す。

## API

`weekly_overlap_shop_profits(w,shops)`。各 `OverlapProfitShop{mask,profit}` は $W+1$ 個の符号付き32ビット利益。枠数1..20、店舗数32ビット以下。

~~~cpp
#include "daily/algorithm/WeeklyOverlapShopProfits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<OverlapProfitShop> s{ {3,{0,5,2}},{1,{2,-1,0}} }; auto z=weekly_overlap_shop_profits(2,s); assert(z.profit==7 && z.mask==2);
}
~~~

## 正当性と計算量

非空の各営業マスク $s$ について、店のマスク $m$ と重なる時間数は $\mathrm{popcount}(s\mathbin{\&}m)$。各店の対応する表を加え、すべてのマスクの最大を取ればよい。

店数 $N$ に対し時間 $O((N+1)2^W)$、入力以外の空間 $O(1)$。
