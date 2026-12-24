---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/YardRanks.hpp
    title: daily/algorithm/detail/YardRanks.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch02.cpp
    title: tests/sequence_transport/batch02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelFifoYard.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelFifoYard.hpp
  bundledCode: "#line 2 \"daily/algorithm/ParallelFifoYard.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelFifoYard.hpp.html\n\
    #line 2 \"daily/algorithm/detail/YardRanks.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/YardRanks.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/detail/YardRanks.hpp\"\
    \n#include <map>\n#include <optional>\nnamespace eez::daily::transport_detail\
    \ {\ninline std::optional<std::vector<int>> ranks(std::span<const int> p,std::span<const\
    \ int> q){\n    if(p.size()!=q.size())return std::nullopt;\n    int n=size(q.size());std::map<int,int>\
    \ pos;\n    for(int i=0;i<n;++i) check(pos.emplace(q[i],i).second);\n    std::vector<int>\
    \ a(n);std::vector<char> seen(n);\n    for(int i=0;i<n;++i){auto it=pos.find(p[i]);if(it==pos.end())return\
    \ std::nullopt;\n        a[i]=it->second;check(!seen[a[i]]);seen[a[i]]=1;}\n \
    \   return a;\n}\n}\n#line 4 \"daily/algorithm/ParallelFifoYard.hpp\"\nnamespace\
    \ eez::daily {\nstruct FifoYardPlan {int lanes=0;std::vector<int> lane;};\ninline\
    \ std::optional<FifoYardPlan> parallel_fifo_yard(std::span<const int> arrival,\n\
    \        std::span<const int> departure){\n    auto r=transport_detail::ranks(arrival,departure);if(!r)return\
    \ std::nullopt;\n    FifoYardPlan ans;std::map<int,int> tails;\n    for(int x:*r){auto\
    \ it=tails.lower_bound(x);int id;\n        if(it==tails.begin())id=ans.lanes++;\n\
    \        else {--it;id=it->second;tails.erase(it);}\n        tails.emplace(x,id);ans.lane.push_back(id);\n\
    \    }\n    return ans;\n}\n}\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelFifoYard.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelFifoYard.hpp.html\n\
    #include \"detail/YardRanks.hpp\"\nnamespace eez::daily {\nstruct FifoYardPlan\
    \ {int lanes=0;std::vector<int> lane;};\ninline std::optional<FifoYardPlan> parallel_fifo_yard(std::span<const\
    \ int> arrival,\n        std::span<const int> departure){\n    auto r=transport_detail::ranks(arrival,departure);if(!r)return\
    \ std::nullopt;\n    FifoYardPlan ans;std::map<int,int> tails;\n    for(int x:*r){auto\
    \ it=tails.lower_bound(x);int id;\n        if(it==tails.begin())id=ans.lanes++;\n\
    \        else {--it;id=it->second;tails.erase(it);}\n        tails.emplace(x,id);ans.lane.push_back(id);\n\
    \    }\n    return ans;\n}\n}\n"
  dependsOn:
  - daily/algorithm/detail/YardRanks.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ParallelFifoYard.hpp
  requiredBy:
  - tests/sequence_transport/batch02.cpp
  timestamp: '2026-12-25 01:52:02+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ParallelFifoYard.hpp
layout: document
title: "\u4E26\u5217\u306EFIFO\u5F15\u8FBC\u7DDA\u3067\u51FA\u5EAB\u9806\u3092\u7D44\
  \u3080"
---

## 問題

相異なる番号の車両が列 $P$ の順に到着する。各車両をいずれかのFIFO線路に入れ、列 $Q$ の順に出庫できる最小線路数を求める。

## API

`parallel_fifo_yard(p,q)` は最小線路数と到着順の線路番号を返す。

lane[i] は P[i] を入れる0始まり線路番号。全車両を先に入れてから、希望の番号を該当線の先頭から出すことができる。

車両番号は各列内で相異なること。長さまたは番号集合の不一致は `nullopt`。

## 計算量

$N$ は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

車両を出庫順位に変換すると、同じ線に入る順位は増加する。末尾順位が現在値より小さい線のうち最大の線を延長し、なければ増設する。これは増加部分列被覆の貪欲で、長さが線数に等しい減少部分列が下界を与える。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ParallelFifoYard.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{7,1,2}, q{2,7,1};
    auto s=parallel_fifo_yard(p,q); assert(s && s->lanes==2);
}
~~~
{% endraw %}
