---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_42.cpp
    title: tests/sequence_transport/batch2_42.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_42.cpp
    title: tests/sequence_transport/official2_42.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SwitchableSquareBranchSupply.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SwitchableSquareBranchSupply.hpp
  bundledCode: "#line 2 \"daily/algorithm/SwitchableSquareBranchSupply.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SwitchableSquareBranchSupply.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/SwitchableSquareBranchSupply.hpp\"\
    \n#include <cmath>\n\nnamespace eez::daily {\nstruct SwitchableSquareBranchSupply\
    \ {\n    static long double required(const std::vector<int>& p,const std::vector<int>&\
    \ percent,const std::vector<int>& square,\n                                const\
    \ std::vector<long double>& demand){\n        transport_detail::Tree t(p);using\
    \ transport_detail::check;check(percent.size()==p.size()&&square.size()==p.size()&&demand.size()==p.size());\n\
    \        auto need=demand;for(auto y:need)check(std::isfinite(y)&&y>=0);\n   \
    \     for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;int sum=0;\n\
    \            for(int u:t.child[v]){check(percent[u]>=1&&percent[u]<=100&&(square[u]==0||square[u]==1));sum+=percent[u];check(sum<=100);\n\
    \                long double x=need[u];if(square[u])x=std::min(x,std::sqrt(x));need[v]=std::max(need[v],x/(percent[u]/100.L));}\n\
    \            if(!t.child[v].empty())check(sum==100);\n            if(!std::isfinite(need[v]))throw\
    \ std::overflow_error(\"supply outside floating range\");\n        }\n       \
    \ return need[t.root];\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SwitchableSquareBranchSupply.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SwitchableSquareBranchSupply.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <cmath>\n\nnamespace eez::daily\
    \ {\nstruct SwitchableSquareBranchSupply {\n    static long double required(const\
    \ std::vector<int>& p,const std::vector<int>& percent,const std::vector<int>&\
    \ square,\n                                const std::vector<long double>& demand){\n\
    \        transport_detail::Tree t(p);using transport_detail::check;check(percent.size()==p.size()&&square.size()==p.size()&&demand.size()==p.size());\n\
    \        auto need=demand;for(auto y:need)check(std::isfinite(y)&&y>=0);\n   \
    \     for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;int sum=0;\n\
    \            for(int u:t.child[v]){check(percent[u]>=1&&percent[u]<=100&&(square[u]==0||square[u]==1));sum+=percent[u];check(sum<=100);\n\
    \                long double x=need[u];if(square[u])x=std::min(x,std::sqrt(x));need[v]=std::max(need[v],x/(percent[u]/100.L));}\n\
    \            if(!t.child[v].empty())check(sum==100);\n            if(!std::isfinite(need[v]))throw\
    \ std::overflow_error(\"supply outside floating range\");\n        }\n       \
    \ return need[t.root];\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SwitchableSquareBranchSupply.hpp
  requiredBy:
  - tests/sequence_transport/official2_42.cpp
  - tests/sequence_transport/batch2_42.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SwitchableSquareBranchSupply.hpp
layout: document
title: "\u8FBA\u6BD4\u7387\u3068\u4EFB\u610F\u4E8C\u4E57\u5909\u63DB\u306B\u3088\u308B\
  \u5168\u8449\u9700\u8981\u9054\u6210\u306E\u6700\u5C0F\u6839\u5024"
---

## 問題

根から枝ごとの比率で液量が分かれる。一部の枝では分流後の量を任意で二乗できる。全末端で必要量を得る根の最小注入量を求める。

## API

`required(parent, percent, square, demand)`。各枝は 1～100 の整数パーセント。同一親の配分合計は 100。需要は非負有限の長倍精度値で、内部点にも下限を指定可能。根の枝指定は無視する。表現範囲を超える結果は例外。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

子で必要な量を $y$ とする。二乗を使える枝で分流直後に必要なのは $\min(y,\sqrt y)$、通常枝は $y$。分流率で割った値を子ごとに求め、その最大値と自身の需要を取れば、どの子の需要も同時に満たす。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SwitchableSquareBranchSupply.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(SwitchableSquareBranchSupply::required({-1,0,0},{0,50,50},{0,0,1},{0,1,9})==6);
}
~~~
{% endraw %}
