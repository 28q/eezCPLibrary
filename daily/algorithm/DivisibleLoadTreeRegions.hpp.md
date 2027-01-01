---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_20.cpp
    title: tests/sequence_transport/batch2_20.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_20.cpp
    title: tests/sequence_transport/official2_20.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DivisibleLoadTreeRegions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DivisibleLoadTreeRegions.hpp
  bundledCode: "#line 2 \"daily/algorithm/DivisibleLoadTreeRegions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DivisibleLoadTreeRegions.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/DivisibleLoadTreeRegions.hpp\"\
    \n#include <optional>\n\nnamespace eez::daily {\ninline std::optional<std::vector<int>>\
    \ divisible_load_tree_regions(const std::vector<int>& p,const std::vector<std::int64_t>&\
    \ load,std::uint32_t k){\n    using namespace transport_detail;Tree t(p);check(load.size()==p.size()\
    \ && k>0);\n    std::vector<std::int64_t> residue(t.n);std::vector<int> cuts;\n\
    \    for(int v=0;v<t.n;++v){auto rem=load[v]%static_cast<std::int64_t>(k);residue[v]=rem<0?rem+k:rem;}\n\
    \    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;if(v==t.root)continue;\n\
    \        if(residue[v]==0)cuts.push_back(v);\n        residue[p[v]]=(residue[p[v]]+residue[v])%k;\n\
    \    }\n    if(residue[t.root]!=0)return std::nullopt;\n    return cuts;\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DivisibleLoadTreeRegions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DivisibleLoadTreeRegions.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<int>> divisible_load_tree_regions(const\
    \ std::vector<int>& p,const std::vector<std::int64_t>& load,std::uint32_t k){\n\
    \    using namespace transport_detail;Tree t(p);check(load.size()==p.size() &&\
    \ k>0);\n    std::vector<std::int64_t> residue(t.n);std::vector<int> cuts;\n \
    \   for(int v=0;v<t.n;++v){auto rem=load[v]%static_cast<std::int64_t>(k);residue[v]=rem<0?rem+k:rem;}\n\
    \    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;if(v==t.root)continue;\n\
    \        if(residue[v]==0)cuts.push_back(v);\n        residue[p[v]]=(residue[p[v]]+residue[v])%k;\n\
    \    }\n    if(residue[t.root]!=0)return std::nullopt;\n    return cuts;\n}\n\
    } // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DivisibleLoadTreeRegions.hpp
  requiredBy:
  - tests/sequence_transport/official2_20.cpp
  - tests/sequence_transport/batch2_20.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DivisibleLoadTreeRegions.hpp
layout: document
title: "\u6210\u5206\u91CD\u307F\u7DCF\u548C\u304C\u6307\u5B9A\u5024\u306E\u500D\u6570\
  \u3068\u306A\u308B\u6728\u306E\u6700\u5927\u5206\u5272\u6570"
---

## 問題

整数荷重の付いた木の道路を取り除き、各連結区域の荷重和が指定の正整数で割り切れるようにする。得られる最大区域数と切断辺を求める。

## API

`divisible_load_tree_regions(parent,load,k)`。根の親は -1、荷重は符号付き 64 bit、$k$ は正の 32 bit 整数。戻り値は取り除く辺の子側の番号列（区域数はその長さ + 1）。全体和が割り切れない場合は `nullopt`。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

ある辺を切った下側が有効な区域から成るなら、元の子部分木の総和も必ず $k$ の倍数。逆にその条件を満たす全ての辺を切ってよい。切り離す荷重和は $0\bmod k$ なので、残る各区域の和も割り切れ、切れる辺を全て使った最大分割になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DivisibleLoadTreeRegions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto cuts=divisible_load_tree_regions({-1,0,1,1},{3,-1,1,3},3);
    assert(cuts && cuts->size()==2);
}
~~~
{% endraw %}
