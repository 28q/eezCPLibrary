---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_10.cpp
    title: tests/multiset_expansion_10.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_10_samples.cpp
    title: tests/multiset_expansion_10_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RisingDailyStorePrices.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RisingDailyStorePrices.hpp
  bundledCode: "#line 2 \"daily/algorithm/RisingDailyStorePrices.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RisingDailyStorePrices.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::uint64_t rising_daily_purchase_count(std::span<const\
    \ std::uint32_t> prices,std::uint32_t budget){\n    using U=std::uint64_t;if(prices.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"stores\");\n    std::vector<std::uint32_t>a(prices.begin(),prices.end());std::sort(a.begin(),a.end());U\
    \ sum=0,out=0;for(std::size_t i=0;i<a.size();++i){sum+=a[i];if(sum>budget)break;out+=1+(budget-sum)/(i+1);}return\
    \ out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RisingDailyStorePrices.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RisingDailyStorePrices.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <map>\n#include <numeric>\n#include <optional>\n#include\
    \ <set>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::uint64_t rising_daily_purchase_count(std::span<const\
    \ std::uint32_t> prices,std::uint32_t budget){\n    using U=std::uint64_t;if(prices.size()>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"stores\");\n    std::vector<std::uint32_t>a(prices.begin(),prices.end());std::sort(a.begin(),a.end());U\
    \ sum=0,out=0;for(std::size_t i=0;i<a.size();++i){sum+=a[i];if(sum>budget)break;out+=1+(budget-sum)/(i+1);}return\
    \ out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RisingDailyStorePrices.hpp
  requiredBy:
  - tests/multiset_expansion_10_samples.cpp
  - tests/multiset_expansion_10.cpp
  timestamp: '2026-12-27 03:17:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RisingDailyStorePrices.hpp
layout: document
title: "\u6BCE\u65E5\u5024\u4E0A\u304C\u308A\u3059\u308B\u5E97\u3067\u5168\u671F\u9593\
  \u306E\u8CFC\u5165\u500B\u6570\u3092\u6700\u5927\u306B\u3059\u308B"
---

各店には毎日一品ずつ在庫が入る。初日の価格は店ごとに異なり、全店で一日ごとに1上がる。予算は日ごとに同じ額へ戻り、繰越不可。 購入できる全期間の最大個数を返す。

## API

`rising_daily_purchase_count(prices,budget)`。初日価格・予算は非負32ビット、件数は32ビット以内。

~~~cpp
#include "daily/algorithm/RisingDailyStorePrices.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{2,1}; assert(rising_daily_purchase_count(a,4)==5);
}
~~~

## 正当性と計算量

その日に $k$ 個以上買えることと、初日が安い順の $k$ 品を買えることは同値。初日価格の累積和を $s_k$ とすると、そのような日数は $s_k\le B$ のとき $1+\lfloor(B-s_k)/k\rfloor$、他は0。各日の最大個数を $k$ ごとの日数に分解して足す。

時間 $O(N\log N)$、空間 $O(N)$。
