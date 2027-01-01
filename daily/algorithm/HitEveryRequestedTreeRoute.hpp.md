---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_15.cpp
    title: tests/sequence_transport/batch2_15.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_15.cpp
    title: tests/sequence_transport/official2_15.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/HitEveryRequestedTreeRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HitEveryRequestedTreeRoute.hpp
  bundledCode: "#line 2 \"daily/algorithm/HitEveryRequestedTreeRoute.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/HitEveryRequestedTreeRoute.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/HitEveryRequestedTreeRoute.hpp\"\
    \n#include <bit>\n#include <utility>\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ hit_every_requested_tree_route(const std::vector<int>& p,const std::vector<std::pair<int,int>>&\
    \ paths){\n    using namespace transport_detail;\n    Tree t(p);if(t.n>64 || paths.size()>24)throw\
    \ std::length_error(\"tree route counting bounds\");\n    std::vector<U> mask(t.n),req;int\
    \ bit=0;\n    for(int v:t.order)if(v!=t.root)mask[v]=mask[p[v]]|(U(1)<<bit++);\n\
    \    for(auto [u,v]:paths){check(0<=u && u<t.n && 0<=v && v<t.n);req.push_back(mask[u]^mask[v]);}\n\
    \    if(std::find(req.begin(),req.end(),U(0))!=req.end())return 0;\n    U ans=0;auto\
    \ rec=[&](auto&& self,std::size_t i,U used,bool neg)->void{\n        if(i==req.size()){U\
    \ ways=U(1)<<(t.n-1-std::popcount(used));if(neg)ans-=ways;else ans+=ways;return;}\n\
    \        self(self,i+1,used,neg);self(self,i+1,used|req[i],!neg);\n    };\n  \
    \  rec(rec,0,0,false);return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HitEveryRequestedTreeRoute.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/HitEveryRequestedTreeRoute.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <bit>\n#include <utility>\n\n\
    namespace eez::daily {\ninline std::uint64_t hit_every_requested_tree_route(const\
    \ std::vector<int>& p,const std::vector<std::pair<int,int>>& paths){\n    using\
    \ namespace transport_detail;\n    Tree t(p);if(t.n>64 || paths.size()>24)throw\
    \ std::length_error(\"tree route counting bounds\");\n    std::vector<U> mask(t.n),req;int\
    \ bit=0;\n    for(int v:t.order)if(v!=t.root)mask[v]=mask[p[v]]|(U(1)<<bit++);\n\
    \    for(auto [u,v]:paths){check(0<=u && u<t.n && 0<=v && v<t.n);req.push_back(mask[u]^mask[v]);}\n\
    \    if(std::find(req.begin(),req.end(),U(0))!=req.end())return 0;\n    U ans=0;auto\
    \ rec=[&](auto&& self,std::size_t i,U used,bool neg)->void{\n        if(i==req.size()){U\
    \ ways=U(1)<<(t.n-1-std::popcount(used));if(neg)ans-=ways;else ans+=ways;return;}\n\
    \        self(self,i+1,used,neg);self(self,i+1,used|req[i],!neg);\n    };\n  \
    \  rec(rec,0,0,false);return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/HitEveryRequestedTreeRoute.hpp
  requiredBy:
  - tests/sequence_transport/batch2_15.cpp
  - tests/sequence_transport/official2_15.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/HitEveryRequestedTreeRoute.hpp
layout: document
title: "\u5168\u6307\u5B9A\u6728\u30D1\u30B9\u3068\u4EA4\u5DEE\u3059\u308B\u8FBA\u90E8\
  \u5206\u96C6\u5408\u306E\u500B\u6570"
---

## 問題

木と指定された複数の頂点対に対し、各指定路に少なくとも 1 本の検査辺があるような辺部分集合の個数を求める。

## API

`hit_every_requested_tree_route(parent, pairs)`。$1\le N\le64$、最大 24 制約（大きい入力は `length_error`）。同じ駅間の長さ 0 の路は被覆できない。

## 計算量

時間 $O(N+Q+2^Q)$、補助空間 $O(N+Q)$。

## なぜ正しいか

根から各頂点への辺マスクを用意すれば、両端のマスクの XOR が二駅間の辺集合。違反させる路を選んだとき、その和集合以外の辺は自由なので冪乗通りになる。包除原理で全てを満たす数を得る。途中の符号付き総和は $2^{64}$ を法として保持しても、正答は $2^{63}$ 以下なので正確に復元できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/HitEveryRequestedTreeRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(hit_every_requested_tree_route({-1,0,1},{{0,2}})==3);
    assert(hit_every_requested_tree_route({-1},{{0,0}})==0);
}
~~~
{% endraw %}
