---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_06.cpp
    title: tests/multiset_expansion_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointEqualSumBarter.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointEqualSumBarter.hpp
  bundledCode: "#line 2 \"daily/algorithm/DisjointEqualSumBarter.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointEqualSumBarter.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::optional<std::array<std::size_t,4>>\
    \ equal_sum_barter(std::span<const std::int32_t> values){\n    using A=std::array<std::size_t,4>;std::map<std::int32_t,std::vector<std::size_t>>\
    \ ids;std::optional<std::pair<std::size_t,std::size_t>> duplicate;\n    for(std::size_t\
    \ i=0;i<values.size();++i){auto& v=ids[values[i]];v.push_back(i);if(v.size()==4)return\
    \ A{v[0],v[1],v[2],v[3]};\n        if(v.size()==2){if(duplicate)return A{v[0],duplicate->first,v[1],duplicate->second};duplicate=std::pair{v[0],v[1]};}}\n\
    \    std::map<std::int64_t,std::pair<std::size_t,std::size_t>> seen;\n    if(duplicate){auto\
    \ [a,b]=*duplicate;seen.emplace(std::int64_t(values[a])+values[b],*duplicate);}\n\
    \    for(auto it=ids.begin();it!=ids.end();++it)for(auto jt=ids.begin();jt!=it;++jt){\n\
    \        auto i=it->second.front(),j=jt->second.front();auto [p,added]=seen.emplace(std::int64_t(values[i])+values[j],std::pair{i,j});\n\
    \        if(!added)return A{p->second.first,p->second.second,i,j};}\n    return\
    \ std::nullopt;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointEqualSumBarter.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointEqualSumBarter.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <map>\n#include <optional>\n#include <span>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\ninline std::optional<std::array<std::size_t,4>>\
    \ equal_sum_barter(std::span<const std::int32_t> values){\n    using A=std::array<std::size_t,4>;std::map<std::int32_t,std::vector<std::size_t>>\
    \ ids;std::optional<std::pair<std::size_t,std::size_t>> duplicate;\n    for(std::size_t\
    \ i=0;i<values.size();++i){auto& v=ids[values[i]];v.push_back(i);if(v.size()==4)return\
    \ A{v[0],v[1],v[2],v[3]};\n        if(v.size()==2){if(duplicate)return A{v[0],duplicate->first,v[1],duplicate->second};duplicate=std::pair{v[0],v[1]};}}\n\
    \    std::map<std::int64_t,std::pair<std::size_t,std::size_t>> seen;\n    if(duplicate){auto\
    \ [a,b]=*duplicate;seen.emplace(std::int64_t(values[a])+values[b],*duplicate);}\n\
    \    for(auto it=ids.begin();it!=ids.end();++it)for(auto jt=ids.begin();jt!=it;++jt){\n\
    \        auto i=it->second.front(),j=jt->second.front();auto [p,added]=seen.emplace(std::int64_t(values[i])+values[j],std::pair{i,j});\n\
    \        if(!added)return A{p->second.first,p->second.second,i,j};}\n    return\
    \ std::nullopt;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DisjointEqualSumBarter.hpp
  requiredBy:
  - tests/multiset_expansion_06.cpp
  timestamp: '2026-12-27 02:49:47+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DisjointEqualSumBarter.hpp
layout: document
title: "\u540C\u3058\u5408\u8A08\u4FA1\u5024\u306E\u4E8C\u54C1\u540C\u58EB\u3092\u6DFB\
  \u5B57\u306E\u91CD\u8907\u306A\u304F\u4EA4\u63DB\u3059\u308B"
---

整数価値の袋から、互いに共通する添字のない二品組を二つ選ぶ。組の合計価値が等しい場合だけ交換できる。 交換できる四つの異なる元添字の例を返すか、不可能と判定する。

## API

`equal_sum_barter(values)` は `optional<array<size_t,4>>`。先頭二品の価値和と末尾二品の価値和が等しい。符号付き32ビット値。値域が狭いほど多数の品に向く。

~~~cpp
#include "daily/algorithm/DisjointEqualSumBarter.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> a{1,2,3,4}; auto p=equal_sum_barter(a); assert(p && a[(*p)[0]]+a[(*p)[1]]==a[(*p)[2]]+a[(*p)[3]]);
}
~~~

## 正当性と計算量

同値が 4 個なら直ちに可能。同じ値の組が異なる二種類にあっても一方ずつ混ぜて可能。残りは「代表を一つずつ持つ相異なる値」と、あれば「重複した一種類の同値ペア」の候補だけ調べれば十分。各値の組は一度しか作らないため、異なる値組で同じ和を持つものは値を共有できない。和ごとの最初の組を記録し、二度目に出たらそれが証人となる。

異種数 $D$・値幅 $W$ に対し、調べる組数は異なる和の個数により $P=O(\min(D^2,W+1))$。時間 $O(N\log(D+2)+P\log(P+2))$、空間 $O(D+P)$。
