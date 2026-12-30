---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_38.cpp
    title: tests/sequence_transport/batch2_38.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_38.cpp
    title: tests/sequence_transport/official2_38.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OriginOnlyOutfitColorVisits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OriginOnlyOutfitColorVisits.hpp
  bundledCode: "#line 2 \"daily/algorithm/OriginOnlyOutfitColorVisits.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OriginOnlyOutfitColorVisits.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::transport_detail\
    \ {\nusing U = std::uint64_t;\ninline U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a)\
    \ throw std::overflow_error(\"transport total\");\n    return a+b;\n}\ninline\
    \ int size(std::size_t n) {\n    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"transport size\");\n    return static_cast<int>(n);\n\
    }\ninline void check(bool ok) { if (!ok) throw std::invalid_argument(\"invalid\
    \ transport input\"); }\ninline void bits(std::span<const int> a) { for(int x:a)\
    \ check(x==0 || x==1); }\nstruct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>>\
    \ child;\n    std::vector<int> order,depth;\n    explicit Tree(std::span<const\
    \ int> p):n(size(p.size())),child(n),depth(n) {\n        for(int v=0;v<n;++v)\
    \ {\n            if(p[v]==-1) {check(root==-1);root=v;}\n            else {check(0<=p[v]\
    \ && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n        }\n        check(root>=0);\
    \ order.push_back(root);\n        for(std::size_t i=0;i<order.size();++i) for(int\
    \ u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1; order.push_back(u);\n\
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/OriginOnlyOutfitColorVisits.hpp\"\
    \n#include <map>\n#include <array>\n\nnamespace eez::daily {\nstruct OriginOnlyOutfitColorVisits\
    \ {\n    struct Stop{std::uint32_t position;int color;};\n    static std::uint64_t\
    \ minimum(const std::vector<Stop>& stops,int k) {\n        using namespace transport_detail;check(k>=0&&k<=size(stops.size()));std::map<int,std::vector<std::uint32_t>>group;\n\
    \        for(auto [x,c]:stops)group[c].push_back(x);\n        constexpr U inf=std::numeric_limits<U>::max();std::vector<std::array<U,2>>dp(std::size_t(k)+1,{inf,inf});dp[0][0]=0;\n\
    \        for(auto& [color,row]:group){(void)color;std::sort(row.begin(),row.end());auto\
    \ next=dp;\n            for(int i=0;i<k;++i)for(int j=1;j<=std::min(k-i,size(row.size()));++j){U\
    \ x=row[j-1];\n                for(int used=0;used<2;++used)if(dp[i][used]!=inf)next[i+j][used]=std::min(next[i+j][used],dp[i][used]+2*x);\n\
    \                if(dp[i][0]!=inf)next[i+j][1]=std::min(next[i+j][1],dp[i][0]+x);}\n\
    \            dp.swap(next);}\n        return std::min(dp[k][0],dp[k][1]);\n  \
    \  }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OriginOnlyOutfitColorVisits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OriginOnlyOutfitColorVisits.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <map>\n#include <array>\n\nnamespace\
    \ eez::daily {\nstruct OriginOnlyOutfitColorVisits {\n    struct Stop{std::uint32_t\
    \ position;int color;};\n    static std::uint64_t minimum(const std::vector<Stop>&\
    \ stops,int k) {\n        using namespace transport_detail;check(k>=0&&k<=size(stops.size()));std::map<int,std::vector<std::uint32_t>>group;\n\
    \        for(auto [x,c]:stops)group[c].push_back(x);\n        constexpr U inf=std::numeric_limits<U>::max();std::vector<std::array<U,2>>dp(std::size_t(k)+1,{inf,inf});dp[0][0]=0;\n\
    \        for(auto& [color,row]:group){(void)color;std::sort(row.begin(),row.end());auto\
    \ next=dp;\n            for(int i=0;i<k;++i)for(int j=1;j<=std::min(k-i,size(row.size()));++j){U\
    \ x=row[j-1];\n                for(int used=0;used<2;++used)if(dp[i][used]!=inf)next[i+j][used]=std::min(next[i+j][used],dp[i][used]+2*x);\n\
    \                if(dp[i][0]!=inf)next[i+j][1]=std::min(next[i+j][1],dp[i][0]+x);}\n\
    \            dp.swap(next);}\n        return std::min(dp[k][0],dp[k][1]);\n  \
    \  }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/OriginOnlyOutfitColorVisits.hpp
  requiredBy:
  - tests/sequence_transport/batch2_38.cpp
  - tests/sequence_transport/official2_38.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OriginOnlyOutfitColorVisits.hpp
layout: document
title: "\u539F\u70B9\u3067\u306E\u307F\u30E9\u30D9\u30EB\u3092\u5909\u66F4\u3067\u304D\
  \u308B\u4E00\u6B21\u5143 K \u70B9\u8A2A\u554F\u6700\u77ED\u8DDD\u96E2"
---

## 問題

非負の位置と必要装備の色が各訪問先に指定される。装備交換は原点だけで可能。原点発・帰還不要で、指定個数の訪問先を完了する最短移動距離を求める。

## API

`OriginOnlyOutfitColorVisits::minimum(stops,k)` に `Stop{position,color}` を渡す。位置と $K$ は非負で $K\le N$、同位置の異なるデータは別訪問先。一度の訪問中に同色の複数地点を回収できる。

## 計算量

時間 $O(N\log N+NK)$、空間 $O(N+K)$。

## なぜ正しいか

同じ色で $j$ 個回る最短行程は原点からその色の $j$ 番目の位置まで進めばよい。一色を何度も出発する利点はない。色ごとに個数を分配する DP で、すべて往復する状態と、最後の一色を片道にした状態を区別する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OriginOnlyOutfitColorVisits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using P=OriginOnlyOutfitColorVisits;
    std::vector<P::Stop> v{{1,1},{3,1},{2,2}};
    assert(P::minimum(v,3)==7);
}
~~~
{% endraw %}
