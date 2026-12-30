---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/tree/OfflineLCA.hpp
    title: "\u30AA\u30D5\u30E9\u30A4\u30F3 LCA\uFF08\u6700\u8FD1\u5171\u901A\u7956\
      \u5148\uFF09\u306E\u4E00\u62EC\u8A08\u7B97"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_28.cpp
    title: tests/sequence_transport/batch2_28.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_28.cpp
    title: tests/sequence_transport/official2_28.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRoadRemovalsForTwoZones.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleRoadRemovalsForTwoZones.hpp
  bundledCode: "#line 2 \"daily/algorithm/SingleRoadRemovalsForTwoZones.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRoadRemovalsForTwoZones.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/tree/OfflineLCA.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/OfflineLCA.hpp.html\n#include\
    \ <cstddef>\n#line 7 \"daily/tree/OfflineLCA.hpp\"\n#include <utility>\n#line\
    \ 9 \"daily/tree/OfflineLCA.hpp\"\n\nnamespace eez::daily {\n\n// Parent -1 denotes\
    \ a root. Answers are in input query order.\ninline std::vector<int> offline_lca(std::span<const\
    \ int> parent,\n                                    std::span<const std::pair<int,int>>\
    \ queries) {\n    using Id = std::size_t;\n    if (parent.size() > static_cast<Id>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"too many vertices\");\n    const int n = static_cast<int>(parent.size());\n\
    \    std::vector<std::vector<int>> children(n);\n    for (int v=0; v<n; ++v) {\n\
    \        const int p=parent[v];\n        if (p < -1 || p >= n) throw std::out_of_range(\"\
    parent vertex\");\n        if (p >= 0) children[p].push_back(v);\n    }\n    std::vector<std::vector<std::pair<int,Id>>>\
    \ at(n);\n    for (Id i=0; i<queries.size(); ++i) {\n        const auto [u,v]=queries[i];\n\
    \        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"LCA query vertex\"\
    );\n        at[u].emplace_back(v,i);\n        at[v].emplace_back(u,i);\n    }\n\
    \    std::vector<int> ans(queries.size(),-1), dsu(n), size(n,1), ancestor(n),\
    \ root(n,-1);\n    std::vector<bool> done(n);\n    auto find=[&](int u) {\n  \
    \      while (u!=dsu[u]) { dsu[u]=dsu[dsu[u]]; u=dsu[u]; }\n        return u;\n\
    \    };\n    struct Frame { int vertex; Id next; };\n    std::vector<Frame> stack;\n\
    \    int seen=0;\n    auto enter=[&](int v,int r) { dsu[v]=ancestor[v]=v; root[v]=r;\
    \ ++seen; stack.push_back({v,0}); };\n    for (int r=0; r<n; ++r) if (parent[r]==-1)\
    \ {\n        enter(r,r);\n        while (!stack.empty()) {\n            auto&\
    \ [v,i]=stack.back();\n            if (i<children[v].size()) { enter(children[v][i++],r);\
    \ continue; }\n            done[v]=true;\n            for (auto [w,id]:at[v])\
    \ if (root[w]==r && done[w]) ans[id]=ancestor[find(w)];\n            const int\
    \ u=v;\n            stack.pop_back();\n            if (!stack.empty()) {\n   \
    \             const int p=stack.back().vertex;\n                int a=find(p),b=find(u);\n\
    \                if (size[a]<size[b]) std::swap(a,b);\n                dsu[b]=a;\
    \ size[a]+=size[b]; ancestor[a]=p;\n            }\n        }\n    }\n    if (seen!=n)\
    \ throw std::invalid_argument(\"parent array contains a cycle\");\n    return\
    \ ans;\n}\n}  // namespace eez::daily\n#line 5 \"daily/algorithm/SingleRoadRemovalsForTwoZones.hpp\"\
    \n#include <numeric>\n#line 7 \"daily/algorithm/SingleRoadRemovalsForTwoZones.hpp\"\
    \n#include <array>\n\nnamespace eez::daily {\nstruct SingleRoadRemovalsForTwoZones\
    \ {\n    static std::vector<int> solve(int n,std::span<const std::pair<int,int>>\
    \ e){\n        using namespace transport_detail;check(n>=0);int m=size(e.size());std::vector<std::vector<std::pair<int,int>>>\
    \ g(n);\n        for(int i=0;i<m;++i){auto[a,b]=e[i];check(0<=a&&a<n&&0<=b&&b<n);g[a].emplace_back(b,i);g[b].emplace_back(a,i);}\n\
    \        std::vector<int> p(n,-2),in(n,-1),depth(n),order,which(m,-1);\n     \
    \   for(int s=0;s<n;++s)if(p[s]==-2){std::size_t j=order.size();p[s]=-1;order.push_back(s);\n\
    \            for(;j<order.size();++j){int u=order[j];for(auto [v,id]:g[u])if(p[v]==-2){p[v]=u;depth[v]=depth[u]+1;in[v]=id;which[id]=v;order.push_back(v);}}}\n\
    \        auto lca=offline_lca(p,e);std::vector<std::array<long long,2>> count(n);int\
    \ bad=0;std::vector<char> wrong(m);\n        for(int i=0;i<m;++i)if(which[i]<0){auto\
    \ [u,v]=e[i];int b=((depth[u]^depth[v])&1)==0;bad+=b;wrong[i]=b;\n           \
    \ ++count[u][b];++count[v][b];count[lca[i]][b]-=2;}\n        std::vector<int>\
    \ ans;if(!bad){ans.resize(m);std::iota(ans.begin(),ans.end(),0);return ans;}\n\
    \        for(auto it=order.rbegin();it!=order.rend();++it){int u=*it;if(p[u]>=0)for(int\
    \ b=0;b<2;++b)count[p[u]][b]+=count[u][b];}\n        for(int i=0;i<m;++i){int\
    \ v=which[i];if(v<0?(bad==1&&wrong[i]):(count[v][1]==bad&&!count[v][0]))ans.push_back(i);}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleRoadRemovalsForTwoZones.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRoadRemovalsForTwoZones.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../tree/OfflineLCA.hpp\"\n#include\
    \ <numeric>\n#include <utility>\n#include <array>\n\nnamespace eez::daily {\n\
    struct SingleRoadRemovalsForTwoZones {\n    static std::vector<int> solve(int\
    \ n,std::span<const std::pair<int,int>> e){\n        using namespace transport_detail;check(n>=0);int\
    \ m=size(e.size());std::vector<std::vector<std::pair<int,int>>> g(n);\n      \
    \  for(int i=0;i<m;++i){auto[a,b]=e[i];check(0<=a&&a<n&&0<=b&&b<n);g[a].emplace_back(b,i);g[b].emplace_back(a,i);}\n\
    \        std::vector<int> p(n,-2),in(n,-1),depth(n),order,which(m,-1);\n     \
    \   for(int s=0;s<n;++s)if(p[s]==-2){std::size_t j=order.size();p[s]=-1;order.push_back(s);\n\
    \            for(;j<order.size();++j){int u=order[j];for(auto [v,id]:g[u])if(p[v]==-2){p[v]=u;depth[v]=depth[u]+1;in[v]=id;which[id]=v;order.push_back(v);}}}\n\
    \        auto lca=offline_lca(p,e);std::vector<std::array<long long,2>> count(n);int\
    \ bad=0;std::vector<char> wrong(m);\n        for(int i=0;i<m;++i)if(which[i]<0){auto\
    \ [u,v]=e[i];int b=((depth[u]^depth[v])&1)==0;bad+=b;wrong[i]=b;\n           \
    \ ++count[u][b];++count[v][b];count[lca[i]][b]-=2;}\n        std::vector<int>\
    \ ans;if(!bad){ans.resize(m);std::iota(ans.begin(),ans.end(),0);return ans;}\n\
    \        for(auto it=order.rbegin();it!=order.rend();++it){int u=*it;if(p[u]>=0)for(int\
    \ b=0;b<2;++b)count[p[u]][b]+=count[u][b];}\n        for(int i=0;i<m;++i){int\
    \ v=which[i];if(v<0?(bad==1&&wrong[i]):(count[v][1]==bad&&!count[v][0]))ans.push_back(i);}\n\
    \        return ans;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/tree/OfflineLCA.hpp
  isVerificationFile: false
  path: daily/algorithm/SingleRoadRemovalsForTwoZones.hpp
  requiredBy:
  - tests/sequence_transport/batch2_28.cpp
  - tests/sequence_transport/official2_28.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleRoadRemovalsForTwoZones.hpp
layout: document
title: "\u8FBA\u4E00\u3064\u306E\u524A\u9664\u3067\u4E8C\u90E8\u30B0\u30E9\u30D5\u3068\
  \u306A\u308B\u5168\u5019\u88DC\u8FBA"
---

## 問題

無向道路を一本だけ除去し、残る各道路の両端が別の組になるよう全駅を二組に分類できるか。除去可能な道路 ID を全て列挙する。

## API

`SingleRoadRemovalsForTwoZones::solve(n, edges)`。0 始まり。非連結、多重辺、自己辺可。元が二部なら入力の全道路を返す。空列も正当な出力。

## 計算量

時間 $O((N+M)\alpha(N))$、空間 $O(N+M)$。

## なぜ正しいか

全域森を深さの偶奇で塗る。矛盾する非木辺の総数を $B$ とする。非木辺を除いて直るのはそれが唯一の矛盾のとき。木辺の場合は切り口の片側の色を反転するしかないので、矛盾 $B$ 本全てが切り口を横切り、元々整合していた非木辺が一本も横切らないことが必要十分。各非木辺の木上経路への加算を端点と LCA の差分でまとめる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SingleRoadRemovalsForTwoZones.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> e{{0,1},{1,2},{2,0},{2,3}};
    assert((SingleRoadRemovalsForTwoZones::solve(4,e)==std::vector<int>{0,1,2}));
}
~~~
{% endraw %}
