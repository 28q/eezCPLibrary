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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IncomparableTreeCrewPairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncomparableTreeCrewPairs.hpp
  bundledCode: "#line 2 \"daily/algorithm/IncomparableTreeCrewPairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IncomparableTreeCrewPairs.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/IncomparableTreeCrewPairs.hpp\"\
    \n\nnamespace eez::daily {\ninline int incomparable_tree_crew_pairs(const std::vector<int>&\
    \ p){\n    using namespace transport_detail;\n    Tree t(p);std::vector<int> sz(t.n,1),pairs(t.n);\n\
    \    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it,h=-1;\n \
    \       for(int u:t.child[v]){sz[v]+=sz[u];if(h<0 || sz[u]>sz[h])h=u;}\n     \
    \   if(h>=0){int s=sz[v]-1;pairs[v]=std::min(s/2,s-sz[h]+pairs[h]);}\n    }\n\
    \    return pairs[t.root];\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncomparableTreeCrewPairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IncomparableTreeCrewPairs.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\ninline int incomparable_tree_crew_pairs(const\
    \ std::vector<int>& p){\n    using namespace transport_detail;\n    Tree t(p);std::vector<int>\
    \ sz(t.n,1),pairs(t.n);\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it,h=-1;\n        for(int u:t.child[v]){sz[v]+=sz[u];if(h<0 || sz[u]>sz[h])h=u;}\n\
    \        if(h>=0){int s=sz[v]-1;pairs[v]=std::min(s/2,s-sz[h]+pairs[h]);}\n  \
    \  }\n    return pairs[t.root];\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/IncomparableTreeCrewPairs.hpp
  requiredBy:
  - tests/sequence_transport/official2_15.cpp
  - tests/sequence_transport/batch2_15.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IncomparableTreeCrewPairs.hpp
layout: document
title: "\u7956\u5148\u95A2\u4FC2\u306B\u306A\u3044\u9802\u70B9\u306E\u6700\u5927\u975E\
  \u91CD\u8907\u30DA\u30A2\u6570"
---

## 問題

組織木から、どちらも他方の祖先でない二人を組にする。一人一組までのとき最大組数を求める。

## API

`incomparable_tree_crew_pairs(parent)`。木の祖先と子孫の関係は直接の親子に限らない。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

ある頂点は全子孫と組めない。子部分木の人数合計を $S$、最大の子の人数を $H$ とする。$H\le S/2$ なら異なる子どうしで $\lfloor S/2\rfloor$ 組作れる。そうでなければ重い子の内部最適組数 $D$ と、外の $S-H$ 人の合計が第二の上限。未使用の重い子の人を優先して外と組ませ、足りなければ内部の一組を分解すれば両上限の小さい方まで達せられる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/IncomparableTreeCrewPairs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(incomparable_tree_crew_pairs({-1,0,0,1,1})==2);
}
~~~
{% endraw %}
