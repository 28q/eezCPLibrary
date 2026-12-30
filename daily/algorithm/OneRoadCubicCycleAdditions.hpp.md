---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_19.cpp
    title: tests/sequence_transport/batch2_19.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_19.cpp
    title: tests/sequence_transport/official2_19.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneRoadCubicCycleAdditions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneRoadCubicCycleAdditions.hpp
  bundledCode: "#line 2 \"daily/algorithm/OneRoadCubicCycleAdditions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OneRoadCubicCycleAdditions.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/OneRoadCubicCycleAdditions.hpp\"\
    \n\nnamespace eez::daily {\ninline std::uint64_t one_road_cubic_cycle_additions(const\
    \ std::vector<int>& p){\n    using namespace transport_detail;Tree t(p);auto adj=t.child;for(int\
    \ v:t.order)if(v!=t.root)adj[v].push_back(p[v]);\n    std::vector<char> seen(t.n);U\
    \ ans=0;\n    for(int r=0;r<t.n;++r)if(adj[r].size()==3 && !seen[r]){std::vector<int>\
    \ q{r};seen[r]=1;U boundary=0;\n        for(std::size_t i=0;i<q.size();++i)for(int\
    \ v:adj[q[i]]){if(adj[v].size()==2)++boundary;else if(adj[v].size()==3 && !seen[v]){seen[v]=1;q.push_back(v);}}\n\
    \        if(boundary)ans+=boundary*(boundary-1)/2;\n    }\n    return ans;\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneRoadCubicCycleAdditions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneRoadCubicCycleAdditions.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ one_road_cubic_cycle_additions(const std::vector<int>& p){\n    using namespace\
    \ transport_detail;Tree t(p);auto adj=t.child;for(int v:t.order)if(v!=t.root)adj[v].push_back(p[v]);\n\
    \    std::vector<char> seen(t.n);U ans=0;\n    for(int r=0;r<t.n;++r)if(adj[r].size()==3\
    \ && !seen[r]){std::vector<int> q{r};seen[r]=1;U boundary=0;\n        for(std::size_t\
    \ i=0;i<q.size();++i)for(int v:adj[q[i]]){if(adj[v].size()==2)++boundary;else\
    \ if(adj[v].size()==3 && !seen[v]){seen[v]=1;q.push_back(v);}}\n        if(boundary)ans+=boundary*(boundary-1)/2;\n\
    \    }\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/OneRoadCubicCycleAdditions.hpp
  requiredBy:
  - tests/sequence_transport/batch2_19.cpp
  - tests/sequence_transport/official2_19.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneRoadCubicCycleAdditions.hpp
layout: document
title: "\u6728\u306B\u4E00\u8FBA\u8FFD\u52A0\u3057\u3066\u5168\u9802\u70B9\u6B21\u6570\
  3\u306E\u552F\u4E00\u9589\u8DEF\u3092\u4F5C\u308B\u9802\u70B9\u5BFE\u6570"
---

## 問題

木に未設の道路を一本加える。できる唯一の環の上の駅が追加後すべて次数 3 となるような駅対の数を求める。

## API

`one_road_cubic_cycle_additions(parent)`。張る辺は未設、自己ループ不可。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

新辺の両端は元の次数 2、元の道の内部頂点はすべて次数 3 でなければならない。したがって次数 3 だけのある連結成分の境界にある異なる次数 2 の二駅を選べばよい。同じ境界駅が同じ成分に二辺で接することや、同じ対が二つの成分に現れることは木では起こらない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OneRoadCubicCycleAdditions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(one_road_cubic_cycle_additions({-1,0,0,0,1,2,3})==3);
}
~~~
{% endraw %}
