---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_04.cpp
    title: tests/multiset_expansion_04.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_04_samples.cpp
    title: tests/multiset_expansion_04_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GuestHeightPairing.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GuestHeightPairing.hpp
  bundledCode: "#line 2 \"daily/algorithm/GuestHeightPairing.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/GuestHeightPairing.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<std::pair<std::uint64_t,std::size_t>>\
    \ best_guest_height_pair(std::span<const std::int32_t> heights,std::span<const\
    \ std::int32_t> guests){\n    const auto n=heights.size();if(n%2!=1)throw std::invalid_argument(\"\
    odd original group required\");\n    std::vector<std::int32_t> a(heights.begin(),heights.end());std::sort(a.begin(),a.end());\n\
    \    std::vector<std::uint64_t> l(n/2+1),r(n/2+1);\n    for(std::size_t i=0;i<n/2;++i)l[i+1]=l[i]+(std::int64_t(a[2*i+1])-a[2*i]);\n\
    \    for(std::size_t i=n/2;i>0;--i)r[i-1]=r[i]+(std::int64_t(a[2*i])-a[2*i-1]);\n\
    \    std::optional<std::pair<std::uint64_t,std::size_t>> best;\n    for(std::size_t\
    \ j=0;j<guests.size();++j){const auto p=std::size_t(std::lower_bound(a.begin(),a.end(),guests[j])-a.begin())/2;\n\
    \        auto d=std::int64_t(a[2*p])-guests[j];std::uint64_t cost=l[p]+r[p]+(d<0?-d:d);\n\
    \        if(!best || cost<best->first)best=std::pair{cost,j};}\n    return best;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GuestHeightPairing.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GuestHeightPairing.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::optional<std::pair<std::uint64_t,std::size_t>>\
    \ best_guest_height_pair(std::span<const std::int32_t> heights,std::span<const\
    \ std::int32_t> guests){\n    const auto n=heights.size();if(n%2!=1)throw std::invalid_argument(\"\
    odd original group required\");\n    std::vector<std::int32_t> a(heights.begin(),heights.end());std::sort(a.begin(),a.end());\n\
    \    std::vector<std::uint64_t> l(n/2+1),r(n/2+1);\n    for(std::size_t i=0;i<n/2;++i)l[i+1]=l[i]+(std::int64_t(a[2*i+1])-a[2*i]);\n\
    \    for(std::size_t i=n/2;i>0;--i)r[i-1]=r[i]+(std::int64_t(a[2*i])-a[2*i-1]);\n\
    \    std::optional<std::pair<std::uint64_t,std::size_t>> best;\n    for(std::size_t\
    \ j=0;j<guests.size();++j){const auto p=std::size_t(std::lower_bound(a.begin(),a.end(),guests[j])-a.begin())/2;\n\
    \        auto d=std::int64_t(a[2*p])-guests[j];std::uint64_t cost=l[p]+r[p]+(d<0?-d:d);\n\
    \        if(!best || cost<best->first)best=std::pair{cost,j};}\n    return best;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GuestHeightPairing.hpp
  requiredBy:
  - tests/multiset_expansion_04_samples.cpp
  - tests/multiset_expansion_04.cpp
  timestamp: '2026-12-27 02:22:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GuestHeightPairing.hpp
layout: document
title: "\u4E00\u8981\u7D20\u3092\u8FFD\u52A0\u3057\u3066\u5168\u8981\u7D20\u3092\u30DA\
  \u30A2\u306B\u3059\u308B\u7D76\u5BFE\u5DEE\u7DCF\u548C\u6700\u5C0F\u5316"
---

奇数人の身長とゲスト候補の身長が与えられる。候補から 1 人を選び、全員を 2 人組にする。 組内の身長差の合計が最小となる値とゲストの添字を求める。

## API

`best_guest_height_pair(heights,guests)` は `(合計差,ゲストの元添字)`。身長は符号付き32ビット、既参加者は奇数人、ゲストなしは `nullopt`。

~~~cpp
#include "daily/algorithm/GuestHeightPairing.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> a{1,5,10},g{7,2}; auto s=best_guest_height_pair(a,g); assert(s && s->first==6 && s->second==1);
}
~~~

## 正当性と計算量

整列後は隣同士を組にすればよい。各隣接切れ目をまたぐペア数の偶奇は左側人数の偶奇で決まり、隣同士のペアはすべての切れ目で最小数を同時達成する。ゲストを入れる位置を二分探索すると、その相方と左右の偶数長部分が決まる。左右のペア差和は前後からあらかじめ計算する。

人数 $N$・候補数 $M$ に対し時間 $O((N+M)\log(N+2))$、空間 $O(N)$。
