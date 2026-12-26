---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_05.cpp
    title: tests/multiset_expansion_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GreedyCoinVariety.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GreedyCoinVariety.hpp
  bundledCode: "#line 2 \"daily/algorithm/GreedyCoinVariety.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/GreedyCoinVariety.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::pair<std::uint64_t,std::vector<std::uint32_t>>\
    \ greedy_coin_variety(std::span<const std::uint32_t> coins){\n    std::vector<std::uint32_t>\
    \ a(coins.begin(),coins.end()),keep;std::sort(a.begin(),a.end());\n    if(a.empty()\
    \ || a.front()!=1 || std::adjacent_find(a.begin(),a.end())!=a.end())throw std::invalid_argument(\"\
    distinct denominations including one required\");\n    std::uint64_t sum=0;for(std::size_t\
    \ i=0;i<a.size();++i)if(i+1==a.size() || sum+a[i]<a[i+1]){sum+=a[i];keep.push_back(a[i]);}\n\
    \    return {sum,std::move(keep)};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GreedyCoinVariety.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GreedyCoinVariety.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::pair<std::uint64_t,std::vector<std::uint32_t>>\
    \ greedy_coin_variety(std::span<const std::uint32_t> coins){\n    std::vector<std::uint32_t>\
    \ a(coins.begin(),coins.end()),keep;std::sort(a.begin(),a.end());\n    if(a.empty()\
    \ || a.front()!=1 || std::adjacent_find(a.begin(),a.end())!=a.end())throw std::invalid_argument(\"\
    distinct denominations including one required\");\n    std::uint64_t sum=0;for(std::size_t\
    \ i=0;i<a.size();++i)if(i+1==a.size() || sum+a[i]<a[i+1]){sum+=a[i];keep.push_back(a[i]);}\n\
    \    return {sum,std::move(keep)};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GreedyCoinVariety.hpp
  requiredBy:
  - tests/multiset_expansion_05.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GreedyCoinVariety.hpp
layout: document
title: "\u8CAA\u6B32\u306A\u6255\u3044\u51FA\u3057\u3067\u6700\u591A\u7A2E\u985E\u306E\
  \u984D\u9762\u3092\u5F97\u308B\u91D1\u984D\u3092\u9078\u3076"
---

額面 1 を含む正の相異なる硬貨が無制限にある。銀行は選んだ金額を大きな額面から貪欲に払い出す。 現れる異なる額面数が最大の払い出し金額と、得る額面の一覧を求める。

## API

`greedy_coin_variety(coins)` は `(金額,選んだ額面の昇順列)`。額面は32ビット、重複・額面 1 の欠落は不正。

~~~cpp
#include "daily/algorithm/GreedyCoinVariety.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> c{1,3,6,8,15}; auto p=greedy_coin_variety(c); assert(p.first==27 && p.second.size()==4);
}
~~~

## 正当性と計算量

ある貪欲払い出しで使用された硬貨を各 1 枚に減らしても、各額面を判定する直前の小額側の残りが増えないので使用種類は保てる。昇順の額面 $c_i$ を残す条件は、これまで選んだ小額分の和 $S$ に対し $S+c_i<c_{i+1}$（最大額面は常に可）。この条件を満たした時点で選べば、同数の小額硬貨をより後で選ぶ場合より小さな累積額で済む。実際、新しい額面を足した後に初めて同数に追いつく他案と比べ、各選択額面が大きくならない。よって貪欲が最大種類数。

時間 $O(N\log N)$、出力込み空間 $O(N)$。
