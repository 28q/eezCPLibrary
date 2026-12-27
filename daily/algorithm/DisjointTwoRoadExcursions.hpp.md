---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_26.cpp
    title: tests/sequence_transport/batch2_26.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_26.cpp
    title: tests/sequence_transport/official2_26.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointTwoRoadExcursions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointTwoRoadExcursions.hpp
  bundledCode: "#line 2 \"daily/algorithm/DisjointTwoRoadExcursions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointTwoRoadExcursions.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/DisjointTwoRoadExcursions.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct DisjointTwoRoadExcursions\
    \ {\n    struct Trip{int start,via,end,first,second;};\n    static std::vector<Trip>\
    \ solve(int n,std::span<const std::pair<int,int>> e) {\n        using namespace\
    \ transport_detail;check(n>=0);int m=size(e.size());\n        std::vector<std::vector<int>>\
    \ g(n),pool(n);std::vector<int> parent(n,-2),tree(n,-1),order;\n        std::vector<char>\
    \ used(m);auto other=[&](int id,int u){auto [a,b]=e[id];return a==u?b:a;};\n \
    \       for(int i=0;i<m;++i){auto [a,b]=e[i];check(0<=a&&a<n&&0<=b&&b<n&&a!=b);g[a].push_back(i);g[b].push_back(i);}\n\
    \        for(int root=0;root<n;++root)if(parent[root]==-2){\n            std::size_t\
    \ begin=order.size();parent[root]=-1;order.push_back(root);\n            for(std::size_t\
    \ j=begin;j<order.size();++j){int u=order[j];for(int id:g[u])if(!used[id]){\n\
    \                used[id]=1;int v=other(id,u);\n                if(parent[v]==-2){parent[v]=u;tree[v]=id;order.push_back(v);}else\
    \ pool[u].push_back(id);\n            }}\n        }\n        std::vector<Trip>\
    \ out;\n        for(auto it=order.rbegin();it!=order.rend();++it){\n         \
    \   int u=*it;if(tree[u]>=0){if(pool[u].size()%2)pool[u].push_back(tree[u]);else\
    \ pool[parent[u]].push_back(tree[u]);}\n            for(std::size_t i=1;i<pool[u].size();i+=2){\n\
    \                int a=pool[u][i-1],b=pool[u][i];out.push_back({other(a,u),u,other(b,u),a,b});\n\
    \            }\n        }\n        return out;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointTwoRoadExcursions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointTwoRoadExcursions.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct DisjointTwoRoadExcursions {\n    struct Trip{int start,via,end,first,second;};\n\
    \    static std::vector<Trip> solve(int n,std::span<const std::pair<int,int>>\
    \ e) {\n        using namespace transport_detail;check(n>=0);int m=size(e.size());\n\
    \        std::vector<std::vector<int>> g(n),pool(n);std::vector<int> parent(n,-2),tree(n,-1),order;\n\
    \        std::vector<char> used(m);auto other=[&](int id,int u){auto [a,b]=e[id];return\
    \ a==u?b:a;};\n        for(int i=0;i<m;++i){auto [a,b]=e[i];check(0<=a&&a<n&&0<=b&&b<n&&a!=b);g[a].push_back(i);g[b].push_back(i);}\n\
    \        for(int root=0;root<n;++root)if(parent[root]==-2){\n            std::size_t\
    \ begin=order.size();parent[root]=-1;order.push_back(root);\n            for(std::size_t\
    \ j=begin;j<order.size();++j){int u=order[j];for(int id:g[u])if(!used[id]){\n\
    \                used[id]=1;int v=other(id,u);\n                if(parent[v]==-2){parent[v]=u;tree[v]=id;order.push_back(v);}else\
    \ pool[u].push_back(id);\n            }}\n        }\n        std::vector<Trip>\
    \ out;\n        for(auto it=order.rbegin();it!=order.rend();++it){\n         \
    \   int u=*it;if(tree[u]>=0){if(pool[u].size()%2)pool[u].push_back(tree[u]);else\
    \ pool[parent[u]].push_back(tree[u]);}\n            for(std::size_t i=1;i<pool[u].size();i+=2){\n\
    \                int a=pool[u][i-1],b=pool[u][i];out.push_back({other(a,u),u,other(b,u),a,b});\n\
    \            }\n        }\n        return out;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/DisjointTwoRoadExcursions.hpp
  requiredBy:
  - tests/sequence_transport/official2_26.cpp
  - tests/sequence_transport/batch2_26.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DisjointTwoRoadExcursions.hpp
layout: document
title: "\u9053\u8DEF\u3092\u91CD\u8907\u4F7F\u7528\u3057\u306A\u3044\u4E8C\u8FBA\u65C5\
  \u7A0B\u306E\u6700\u5927\u672C\u6570"
---

## 問題

無向道路網に対して、続けて二本の異なる道路を通る旅程をできるだけ多く作る。各道路は全旅程を通して高々一回利用する。

## API

`DisjointTwoRoadExcursions::solve(n, edges)` は `Trip{start, via, end, first, second}` の列を返す。駅と辺は 0 始まり。非連結可。自己辺なし、多重辺を与えた場合は同じ駅に戻る行程も可。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

全域森の外の各辺を片端に預け、子から順に余った辺を親へ渡す。ある頂点に集まった辺を二本ずつ組み、奇数なら最後の一本を親辺と組む。このため未使用は各成分で高々一本。成分の辺数を $m$ とした上界 $\lfloor m/2\rfloor$ を達成する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DisjointTwoRoadExcursions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> e{{0,1},{1,2},{2,3}};
    assert(DisjointTwoRoadExcursions::solve(4,e).size()==1);
}
~~~
{% endraw %}
