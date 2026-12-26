---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_12.cpp
    title: tests/sequence_transport/batch2_12.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_12.cpp
    title: tests/sequence_transport/official2_12.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AncestralDistanceLimitPruning.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AncestralDistanceLimitPruning.hpp
  bundledCode: "#line 2 \"daily/algorithm/AncestralDistanceLimitPruning.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/AncestralDistanceLimitPruning.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/AncestralDistanceLimitPruning.hpp\"\
    \n\nnamespace eez::daily {\ninline std::vector<int> ancestral_distance_limit_pruning(const\
    \ std::vector<int>&parent,const std::vector<std::int32_t>&edge_to_parent,\n  \
    \  const std::vector<std::uint32_t>&limit){\n    using namespace transport_detail;check(parent.size()==edge_to_parent.size()&&parent.size()==limit.size());if(parent.empty())return\
    \ {};\n    Tree t(parent);std::vector<std::int64_t>excess(t.n);std::vector<bool>drop(t.n);for(int\
    \ v:t.order)if(parent[v]>=0){\n        int p=parent[v];excess[v]=std::max<std::int64_t>(0,excess[p]+edge_to_parent[v]);drop[v]=drop[p]||excess[v]>limit[v];}\n\
    \    std::vector<int>r;for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(drop[*it])r.push_back(*it);return\
    \ r;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AncestralDistanceLimitPruning.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AncestralDistanceLimitPruning.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\ninline std::vector<int>\
    \ ancestral_distance_limit_pruning(const std::vector<int>&parent,const std::vector<std::int32_t>&edge_to_parent,\n\
    \    const std::vector<std::uint32_t>&limit){\n    using namespace transport_detail;check(parent.size()==edge_to_parent.size()&&parent.size()==limit.size());if(parent.empty())return\
    \ {};\n    Tree t(parent);std::vector<std::int64_t>excess(t.n);std::vector<bool>drop(t.n);for(int\
    \ v:t.order)if(parent[v]>=0){\n        int p=parent[v];excess[v]=std::max<std::int64_t>(0,excess[p]+edge_to_parent[v]);drop[v]=drop[p]||excess[v]>limit[v];}\n\
    \    std::vector<int>r;for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(drop[*it])r.push_back(*it);return\
    \ r;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/AncestralDistanceLimitPruning.hpp
  requiredBy:
  - tests/sequence_transport/batch2_12.cpp
  - tests/sequence_transport/official2_12.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AncestralDistanceLimitPruning.hpp
layout: document
title: "\u7956\u5148\u304B\u3089\u306E\u8DDD\u96E2\u4E0A\u9650\u3092\u7834\u308B\u9802\
  \u70B9\u3092\u306A\u304F\u3059\u6700\u5C11\u306E\u8449\u64A4\u53BB"
---

## 問題

負の辺長もある根付き木で、各頂点までの任意の祖先からの経路和がその頂点の上限以下となるよう、最少数の葉を順に消す。

## API

`ancestral_distance_limit_pruning(parent, edge_to_parent, limit)`。辺長は符号付き 32 bit、頂点上限は非負の `uint32_t`。根に対応する辺長だけは無視する。返す頂点を順に消すと、それぞれ削除時点で葉。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

頂点 $v$ で終わる祖先からの経路和の最大を $f(v)$ とすると $f(v)=\max(0,f(p)+w_{pv})$。これが上限を超えた頂点 $v$ を残すには祖先も残す必要があり、違反を避けられない。したがって $v$ と子孫はすべて撤去必須。違反頂点の部分木の和集合を葉側から消せばすべての上限を守れる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AncestralDistanceLimitPruning.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((ancestral_distance_limit_pruning({-1,0,1},{0,7,-8},{0,3,0})==std::vector<int>{2,1}));
}
~~~
{% endraw %}
