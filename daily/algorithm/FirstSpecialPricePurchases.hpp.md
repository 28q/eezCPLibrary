---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_07.cpp
    title: tests/multiset_expansion_07.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_07_samples.cpp
    title: tests/multiset_expansion_07_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FirstSpecialPricePurchases.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstSpecialPricePurchases.hpp
  bundledCode: "#line 2 \"daily/algorithm/FirstSpecialPricePurchases.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FirstSpecialPricePurchases.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::size_t> special_first_purchases(std::span<const\
    \ std::pair<std::uint32_t,std::uint32_t>> costs,std::uint64_t budget){\n    using\
    \ U=std::uint64_t;const auto n=costs.size();if(n>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"purchase count\");\n    std::vector<std::size_t> ids(n),rank(n);std::iota(ids.begin(),ids.end(),std::size_t{0});std::sort(ids.begin(),ids.end(),[&](auto\
    \ i,auto j){return costs[i].second<costs[j].second;});\n    std::vector<U> sum(n+1);for(std::size_t\
    \ i=0;i<n;++i){sum[i+1]=sum[i]+costs[ids[i]].second;rank[ids[i]]=i;}\n    std::size_t\
    \ best=0,first=0;for(std::size_t i=0;i<n;++i)if(costs[i].first<=budget){\n   \
    \     U left=budget-costs[i].first;std::size_t lo=0,hi=n-1;\n        while(lo<hi){auto\
    \ k=lo+(hi-lo+1)/2;auto spend=rank[i]<k?sum[k+1]-costs[i].second:sum[k];if(spend<=left)lo=k;else\
    \ hi=k-1;}\n        if(1+lo>best){best=1+lo;first=i;}}\n    std::vector<std::size_t>\
    \ order;if(best)order.push_back(first);for(auto i:ids)if(order.size()<best &&\
    \ i!=first)order.push_back(i);return order;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstSpecialPricePurchases.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FirstSpecialPricePurchases.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::vector<std::size_t> special_first_purchases(std::span<const\
    \ std::pair<std::uint32_t,std::uint32_t>> costs,std::uint64_t budget){\n    using\
    \ U=std::uint64_t;const auto n=costs.size();if(n>std::numeric_limits<std::uint32_t>::max())throw\
    \ std::length_error(\"purchase count\");\n    std::vector<std::size_t> ids(n),rank(n);std::iota(ids.begin(),ids.end(),std::size_t{0});std::sort(ids.begin(),ids.end(),[&](auto\
    \ i,auto j){return costs[i].second<costs[j].second;});\n    std::vector<U> sum(n+1);for(std::size_t\
    \ i=0;i<n;++i){sum[i+1]=sum[i]+costs[ids[i]].second;rank[ids[i]]=i;}\n    std::size_t\
    \ best=0,first=0;for(std::size_t i=0;i<n;++i)if(costs[i].first<=budget){\n   \
    \     U left=budget-costs[i].first;std::size_t lo=0,hi=n-1;\n        while(lo<hi){auto\
    \ k=lo+(hi-lo+1)/2;auto spend=rank[i]<k?sum[k+1]-costs[i].second:sum[k];if(spend<=left)lo=k;else\
    \ hi=k-1;}\n        if(1+lo>best){best=1+lo;first=i;}}\n    std::vector<std::size_t>\
    \ order;if(best)order.push_back(first);for(auto i:ids)if(order.size()<best &&\
    \ i!=first)order.push_back(i);return order;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FirstSpecialPricePurchases.hpp
  requiredBy:
  - tests/multiset_expansion_07_samples.cpp
  - tests/multiset_expansion_07.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FirstSpecialPricePurchases.hpp
layout: document
title: "\u5404\u8981\u7D20\u306E\u521D\u56DE\u9078\u629E\u8CBB\u7528\u3068\u901A\u5E38\
  \u8CBB\u7528\u304C\u7570\u306A\u308B\u4E88\u7B97\u5185\u6700\u5927\u9078\u629E\u6570"
---

商品ごとに「最初に買う価格」と「二品目以降の通常価格」がある。各商品は 1 回までで、何か買うなら必ず一品を最初の価格で買う。 予算内の最大購入数と最初に選ぶ商品を含む購入順を求める。

## API

`special_first_purchases(costs,budget)` は元添字の購入順。各価格は非負32ビット、総商品数は32ビット以内。購入不可なら空。CF1791G2 は位置による初回・通常料金を前計算して渡す。

~~~cpp
#include "daily/algorithm/FirstSpecialPricePurchases.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {8,1},{2,9},{5,2} };
    auto p=special_first_purchases(a,5); assert(p.size()==3 && p.front()==1);
}
~~~

## 正当性と計算量

最初の商品 $i$ を決めた後は、残りを通常価格の安い順に買えばよい。通常価格で整列した累積和を用い、自分が上位 $k$ に入る場合だけ $k+1$ 個の和から自身を引く。残余予算で買える個数を二分探索し、全ての初回候補を比較する。

時間 $O(N\log N)$、空間 $O(N)$。
