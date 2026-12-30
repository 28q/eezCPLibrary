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
    path: tests/sequence_transport/batch2_25.cpp
    title: tests/sequence_transport/batch2_25.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_25.cpp
    title: tests/sequence_transport/official2_25.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BestNoWorseGiftRedistribution.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BestNoWorseGiftRedistribution.hpp
  bundledCode: "#line 2 \"daily/algorithm/BestNoWorseGiftRedistribution.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/BestNoWorseGiftRedistribution.hpp.html\n\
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
    }\n} // namespace eez::daily\n#line 5 \"daily/algorithm/BestNoWorseGiftRedistribution.hpp\"\
    \n\nnamespace eez::daily {\ninline std::vector<int> best_no_worse_gift_redistribution(const\
    \ std::vector<std::vector<int>>& preference){\n    using namespace transport_detail;int\
    \ n=size(preference.size());std::vector<std::vector<int>> ok(n);std::vector<int>\
    \ seen(n,-1);\n    for(int i=0;i<n;++i){check(preference[i].size()==preference.size());bool\
    \ permit=true;for(int x:preference[i]){check(x>=0 && x<n && seen[x]!=i);seen[x]=i;\n\
    \            if(permit)ok[i].push_back(x);\n            if(x==i)permit=false;}}\n\
    \    auto comp=scc_ids(ok).id;std::vector<int> best(n);\n    for(int i=0;i<n;++i)for(int\
    \ j:ok[i])if(comp[i]==comp[j]){best[i]=j;break;}\n    return best;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BestNoWorseGiftRedistribution.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BestNoWorseGiftRedistribution.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/StronglyConnectedComponents.hpp\"\
    \n\nnamespace eez::daily {\ninline std::vector<int> best_no_worse_gift_redistribution(const\
    \ std::vector<std::vector<int>>& preference){\n    using namespace transport_detail;int\
    \ n=size(preference.size());std::vector<std::vector<int>> ok(n);std::vector<int>\
    \ seen(n,-1);\n    for(int i=0;i<n;++i){check(preference[i].size()==preference.size());bool\
    \ permit=true;for(int x:preference[i]){check(x>=0 && x<n && seen[x]!=i);seen[x]=i;\n\
    \            if(permit)ok[i].push_back(x);\n            if(x==i)permit=false;}}\n\
    \    auto comp=scc_ids(ok).id;std::vector<int> best(n);\n    for(int i=0;i<n;++i)for(int\
    \ j:ok[i])if(comp[i]==comp[j]){best[i]=j;break;}\n    return best;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/StronglyConnectedComponents.hpp
  isVerificationFile: false
  path: daily/algorithm/BestNoWorseGiftRedistribution.hpp
  requiredBy:
  - tests/sequence_transport/official2_25.cpp
  - tests/sequence_transport/batch2_25.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BestNoWorseGiftRedistribution.hpp
layout: document
title: "\u5404\u8981\u7D20\u306E\u521D\u671F\u5272\u5F53\u4EE5\u4E0A\u306E\u9078\u597D\
  \u3092\u4FDD\u3064\u518D\u5272\u5F53\u3067\u306E\u6700\u826F\u5019\u88DC"
---

## 問題

各人が一品を持ち、全品の厳密な好み順を持つ。全員が元の品以上に好む品を一つずつ得る配り直しの中で、各人にとって可能な最高の品を求める。

## API

`best_no_worse_gift_redistribution(preference)`。人 $i$ の当初品は $i$。各行は $0,\dots,N-1$ の順列で先頭が一番好み。

## 計算量

時間・空間 $O(N^2)$。

## なぜ正しいか

各人から元以上に好む品の所有者に弧を張る。人 $i$ が品 $j$ を受け取れるなら、配り直しの置換において弧 $i\to j$ はサイクルにある。逆に同じ強連結成分内の弧なら閉じた受渡しを作れ、それ以外の人は当初品を保てる。各行で最もよいこのような品を選べばよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/BestNoWorseGiftRedistribution.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto z=best_no_worse_gift_redistribution({{1,0},{0,1}});
    assert((z==std::vector<int>{1,0}));
}
~~~
{% endraw %}
