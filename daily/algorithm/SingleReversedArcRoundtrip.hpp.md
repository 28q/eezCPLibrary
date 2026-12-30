---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/graph/StronglyConnectedComponents.hpp
    title: "\u5F37\u9023\u7D50\u6210\u5206\u5206\u89E3\u3068\u7E2E\u7D04 DAG"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_05.cpp
    title: tests/sequence_transport/batch2_05.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_05.cpp
    title: tests/sequence_transport/official2_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleReversedArcRoundtrip.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleReversedArcRoundtrip.hpp
  bundledCode: "#line 2 \"daily/algorithm/SingleReversedArcRoundtrip.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleReversedArcRoundtrip.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/graph/StronglyConnectedComponents.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/StronglyConnectedComponents.hpp.html\n\
    #line 4 \"daily/graph/StronglyConnectedComponents.hpp\"\n#include <cstddef>\n\
    #include <utility>\n#line 7 \"daily/graph/StronglyConnectedComponents.hpp\"\n\n\
    namespace eez::daily {\n// Vertices are 0..n-1. IDs increase along every edge\
    \ between distinct SCCs.\nstruct SCCIds { int count; std::vector<int> id; };\n\
    \ninline SCCIds scc_ids(const std::vector<std::vector<int>>& g) {\n    const int\
    \ n = static_cast<int>(g.size());\n    std::vector<std::vector<int>> rev(n);\n\
    \    for (int v = 0; v < n; ++v) for (int u : g[v]) rev.at(u).push_back(v);\n\
    \    std::vector<int> order, stack, id(n, -1);\n    std::vector<unsigned char>\
    \ seen(n);\n    std::vector<std::size_t> next(n);\n    for (int s = 0; s < n;\
    \ ++s) if (!seen[s]) {\n        seen[s] = 1; stack.push_back(s);\n        while\
    \ (!stack.empty()) {\n            int v = stack.back();\n            if (next[v]\
    \ == g[v].size()) { order.push_back(v); stack.pop_back(); }\n            else\
    \ if (int u = g[v][next[v]++]; !seen[u]) {\n                seen[u] = 1; stack.push_back(u);\n\
    \            }\n        }\n    }\n    int k = 0;\n    std::reverse(order.begin(),\
    \ order.end());\n    for (int s : order) if (id[s] < 0) {\n        id[s] = k;\
    \ stack.push_back(s);\n        while (!stack.empty()) {\n            int v = stack.back();\
    \ stack.pop_back();\n            for (int u : rev[v]) if (id[u] < 0) { id[u] =\
    \ k; stack.push_back(u); }\n        }\n        ++k;\n    }\n    return {k, std::move(id)};\n\
    }\n\nstruct SCCDecomposition {\n    std::vector<int> id;\n    std::vector<std::vector<int>>\
    \ groups, dag;\n};\n\ninline SCCDecomposition strongly_connected_components(const\
    \ std::vector<std::vector<int>>& g) {\n    auto [k, id] = scc_ids(g);\n    std::vector<std::vector<int>>\
    \ groups(k), dag(k);\n    for (int v = 0; v < static_cast<int>(g.size()); ++v)\
    \ groups[id[v]].push_back(v);\n    std::vector<int> last(k, -1);\n    for (int\
    \ i = 0; i < k; ++i) for (int v : groups[i]) for (int u : g[v]) {\n        int\
    \ j = id[u];\n        if (j != i && last[j] != i) { dag[i].push_back(j); last[j]\
    \ = i; }\n    }\n    return {std::move(id), std::move(groups), std::move(dag)};\n\
    }\n} // namespace eez::daily\n#line 6 \"daily/algorithm/SingleReversedArcRoundtrip.hpp\"\
    \n\nnamespace eez::daily {\ninline int single_reverse_roundtrip(int n,std::span<const\
    \ std::pair<int,int>>arcs,int s){\n    using namespace transport_detail;check(s>=0&&s<n);std::vector<std::vector<int>>\
    \ g(n);\n    for(auto [u,v]:arcs){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(v);}auto\
    \ sc=strongly_connected_components(g);\n    int k=size(sc.groups.size()),home=sc.id[s];std::vector<int>p(k,-1),q(k,-1);p[home]=q[home]=size(sc.groups[home].size());\n\
    \    for(int u=0;u<k;++u)if(p[u]>=0)for(int v:sc.dag[u])p[v]=std::max(p[v],p[u]+size(sc.groups[v].size()));\n\
    \    for(int u=k-1;u>=0;--u)for(int v:sc.dag[u])if(q[v]>=0)q[u]=std::max(q[u],q[v]+size(sc.groups[u].size()));\n\
    \    int ans=p[home];for(int u=0;u<k;++u)for(int v:sc.dag[u])if(q[u]>=0&&p[v]>=0)ans=std::max(ans,q[u]-q[home]+p[v]);return\
    \ ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleReversedArcRoundtrip.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleReversedArcRoundtrip.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/StronglyConnectedComponents.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\ninline int single_reverse_roundtrip(int\
    \ n,std::span<const std::pair<int,int>>arcs,int s){\n    using namespace transport_detail;check(s>=0&&s<n);std::vector<std::vector<int>>\
    \ g(n);\n    for(auto [u,v]:arcs){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(v);}auto\
    \ sc=strongly_connected_components(g);\n    int k=size(sc.groups.size()),home=sc.id[s];std::vector<int>p(k,-1),q(k,-1);p[home]=q[home]=size(sc.groups[home].size());\n\
    \    for(int u=0;u<k;++u)if(p[u]>=0)for(int v:sc.dag[u])p[v]=std::max(p[v],p[u]+size(sc.groups[v].size()));\n\
    \    for(int u=k-1;u>=0;--u)for(int v:sc.dag[u])if(q[v]>=0)q[u]=std::max(q[u],q[v]+size(sc.groups[u].size()));\n\
    \    int ans=p[home];for(int u=0;u<k;++u)for(int v:sc.dag[u])if(q[u]>=0&&p[v]>=0)ans=std::max(ans,q[u]-q[home]+p[v]);return\
    \ ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/StronglyConnectedComponents.hpp
  isVerificationFile: false
  path: daily/algorithm/SingleReversedArcRoundtrip.hpp
  requiredBy:
  - tests/sequence_transport/official2_05.cpp
  - tests/sequence_transport/batch2_05.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleReversedArcRoundtrip.hpp
layout: document
title: "\u4E00\u5EA6\u306E\u8FBA\u9006\u8D70\u3092\u8A31\u3059\u6709\u5411\u30B0\u30E9\
  \u30D5\u306E\u6700\u5927\u7570\u306A\u308B\u9802\u70B9\u6570\u306E\u9589\u6B69\u9053"
---

## 問題

指定地点から戻る閉歩道で高々一度だけ道路を逆向きに通る。訪問した異なる頂点数の最大値。

## API

`single_reverse_roundtrip(n,arcs,s)` は各辺を通常は順方向に通り、全行程で高々一度だけ一辺を逆向きに通る閉歩道の最大訪問数。始点も 1 頂点に数える。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

強連結成分は通過の際に全頂点を訪ねられる。縮約 DAG 上で、逆に使う辺を $v\to u$ とすると、行きは $s$ から $u$、帰りは $v$ から $s$ の順向き経路。二経路は始点成分以外で交わると DAG に閉路ができるため独立に最大化できる。最大経路重みの二つの DP 表で各辺を照合する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SingleReversedArcRoundtrip.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>>e{{0,1},{2,1},{2,0}};
    assert(single_reverse_roundtrip(3,e,0)==3);
}
~~~
{% endraw %}
