---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/HeaviestRoadPathFrequencies.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HeaviestRoadPathFrequencies.hpp
  bundledCode: "#line 2 \"daily/algorithm/HeaviestRoadPathFrequencies.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/HeaviestRoadPathFrequencies.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/data-structure/UnionFind.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#line 7 \"daily/data-structure/UnionFind.hpp\"\n#include <utility>\n\
    #line 9 \"daily/data-structure/UnionFind.hpp\"\n\nstruct UnionFind {\n    explicit\
    \ UnionFind(std::uint32_t n) : parent_(checked(n), -1), components_(n) {}\n\n\
    \    std::int32_t leader(std::int32_t x) noexcept {\n        while (parent_[x]\
    \ >= 0) {\n            const auto p = parent_[x];\n            if (parent_[p]\
    \ >= 0) parent_[x] = parent_[p];\n            x = p;\n        }\n        return\
    \ x;\n    }\n    bool same(std::int32_t x, std::int32_t y) noexcept { return leader(x)\
    \ == leader(y); }\n    bool merge(std::int32_t x, std::int32_t y) noexcept {\n\
    \        x = leader(x); y = leader(y);\n        if (x == y) return false;\n  \
    \      if (parent_[x] > parent_[y]) std::swap(x, y);\n        parent_[x] += parent_[y];\n\
    \        parent_[y] = x;\n        --components_;\n        return true;\n    }\n\
    \    std::int32_t size(std::int32_t x) noexcept { return -parent_[leader(x)];\
    \ }\n    std::uint32_t component_count() const noexcept { return components_;\
    \ }\n\n    std::vector<std::vector<std::int32_t>> groups() {\n        std::vector<std::vector<std::int32_t>>\
    \ result;\n        result.reserve(components_);\n        std::vector<std::int32_t>\
    \ id(parent_.size(), -1);\n        for (std::int32_t v = 0; std::size_t(v) < parent_.size();\
    \ ++v) {\n            const auto r = leader(v);\n            if (id[r] < 0) {\n\
    \                id[r] = static_cast<std::int32_t>(result.size());\n         \
    \       result.emplace_back().reserve(-parent_[r]);\n            }\n         \
    \   result[id[r]].push_back(v);\n        }\n        return result;\n    }\n\n\
    private:\n    static std::size_t checked(std::uint32_t n) {\n        if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n\
    \            throw std::length_error(\"UnionFind size\");\n        return n;\n\
    \    }\n    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n\
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 5 \"daily/algorithm/HeaviestRoadPathFrequencies.hpp\"\
    \n#include <numeric>\n#line 7 \"daily/algorithm/HeaviestRoadPathFrequencies.hpp\"\
    \n\nnamespace eez::daily {\nstruct HeaviestRoadPathFrequencies {\n    struct Road{int\
    \ u,v;std::int64_t weight;};\n    static std::vector<std::uint64_t> solve(int\
    \ n,std::span<const Road> e) {\n        using namespace transport_detail;check(n>0&&size(e.size())==n-1);UnionFind\
    \ d(n);\n        std::vector<int> ids(n-1);std::iota(ids.begin(),ids.end(),0);\n\
    \        for(auto r:e)check(0<=r.u&&r.u<n&&0<=r.v&&r.v<n&&d.merge(r.u,r.v));\n\
    \        d=UnionFind(n);std::sort(ids.begin(),ids.end(),[&](int a,int b){return\
    \ e[a].weight<e[b].weight;});\n        std::vector<U> ans(n-1),sub(n);std::vector<std::vector<std::pair<int,int>>>\
    \ adj(n);\n        std::vector<int> parent(n,-2),edge(n,-1);\n        for(int\
    \ l=0,r;l<n-1;l=r){\n            r=l;std::vector<int> touched;\n            while(r<n-1&&e[ids[r]].weight==e[ids[l]].weight){\n\
    \                int id=ids[r++],u=d.leader(e[id].u),v=d.leader(e[id].v);\n  \
    \              if(adj[u].empty())touched.push_back(u);\n                if(adj[v].empty())touched.push_back(v);\n\
    \                adj[u].emplace_back(v,id);adj[v].emplace_back(u,id);\n      \
    \      }\n            for(int root:touched) if(parent[root]==-2){\n          \
    \      parent[root]=-1;std::vector<int> q{root};U total=0;\n                for(std::size_t\
    \ i=0;i<q.size();++i){int u=q[i];sub[u]=d.size(u);total+=sub[u];\n           \
    \         for(auto [v,id]:adj[u])if(v!=parent[u]){parent[v]=u;edge[v]=id;q.push_back(v);}\n\
    \                }\n                for(auto it=q.rbegin();it!=q.rend();++it){int\
    \ u=*it;if(parent[u]>=0){\n                    ans[edge[u]]=2*sub[u]*(total-sub[u]);sub[parent[u]]+=sub[u];\n\
    \                }}\n            }\n            for(int v:touched){adj[v].clear();parent[v]=-2;}\n\
    \            for(int i=l;i<r;++i){auto x=e[ids[i]];d.merge(x.u,x.v);}\n      \
    \  }\n        return ans;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HeaviestRoadPathFrequencies.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/HeaviestRoadPathFrequencies.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <numeric>\n#include <utility>\n\nnamespace eez::daily {\nstruct HeaviestRoadPathFrequencies\
    \ {\n    struct Road{int u,v;std::int64_t weight;};\n    static std::vector<std::uint64_t>\
    \ solve(int n,std::span<const Road> e) {\n        using namespace transport_detail;check(n>0&&size(e.size())==n-1);UnionFind\
    \ d(n);\n        std::vector<int> ids(n-1);std::iota(ids.begin(),ids.end(),0);\n\
    \        for(auto r:e)check(0<=r.u&&r.u<n&&0<=r.v&&r.v<n&&d.merge(r.u,r.v));\n\
    \        d=UnionFind(n);std::sort(ids.begin(),ids.end(),[&](int a,int b){return\
    \ e[a].weight<e[b].weight;});\n        std::vector<U> ans(n-1),sub(n);std::vector<std::vector<std::pair<int,int>>>\
    \ adj(n);\n        std::vector<int> parent(n,-2),edge(n,-1);\n        for(int\
    \ l=0,r;l<n-1;l=r){\n            r=l;std::vector<int> touched;\n            while(r<n-1&&e[ids[r]].weight==e[ids[l]].weight){\n\
    \                int id=ids[r++],u=d.leader(e[id].u),v=d.leader(e[id].v);\n  \
    \              if(adj[u].empty())touched.push_back(u);\n                if(adj[v].empty())touched.push_back(v);\n\
    \                adj[u].emplace_back(v,id);adj[v].emplace_back(u,id);\n      \
    \      }\n            for(int root:touched) if(parent[root]==-2){\n          \
    \      parent[root]=-1;std::vector<int> q{root};U total=0;\n                for(std::size_t\
    \ i=0;i<q.size();++i){int u=q[i];sub[u]=d.size(u);total+=sub[u];\n           \
    \         for(auto [v,id]:adj[u])if(v!=parent[u]){parent[v]=u;edge[v]=id;q.push_back(v);}\n\
    \                }\n                for(auto it=q.rbegin();it!=q.rend();++it){int\
    \ u=*it;if(parent[u]>=0){\n                    ans[edge[u]]=2*sub[u]*(total-sub[u]);sub[parent[u]]+=sub[u];\n\
    \                }}\n            }\n            for(int v:touched){adj[v].clear();parent[v]=-2;}\n\
    \            for(int i=l;i<r;++i){auto x=e[ids[i]];d.merge(x.u,x.v);}\n      \
    \  }\n        return ans;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/HeaviestRoadPathFrequencies.hpp
  requiredBy:
  - tests/sequence_transport/batch2_26.cpp
  - tests/sequence_transport/official2_26.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/HeaviestRoadPathFrequencies.hpp
layout: document
title: "\u5358\u7D14\u8DEF\u3067\u6700\u3082\u91CD\u3044\u9053\u8DEF\u306B\u9078\u3070\
  \u308C\u308B\u5168\u9053\u8DEF\u5225\u983B\u5EA6"
---

## 問題

重み付き木で、始終点の異なる全旅程を対象に、各道路が旅程内の最大重みを取る回数を求める。同じ最大重みが複数なら全て数える。

## API

`HeaviestRoadPathFrequencies::solve(n, edges)` は `vector<uint64_t>` を返す。`Road{u,v,weight}` の端点は 0 始まり、重みは符号付き 64 bit。入力は空でない木に限る。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

重み $w$ 未満の辺を縮約した後、重み $w$ の辺をまとめて足すと森になる。ある辺を切り分けた両側に元の駅が $s,T-s$ 個あれば、その辺が最大に並ぶ順序対は $2s(T-s)$ 個。等しい重みを同時に扱うため同率を落とさない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/HeaviestRoadPathFrequencies.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using R=HeaviestRoadPathFrequencies;
    const std::vector<R::Road> r{{0,1,4},{1,2,4}};
    assert((R::solve(3,r)==std::vector<std::uint64_t>{4,4}));
}
~~~
{% endraw %}
