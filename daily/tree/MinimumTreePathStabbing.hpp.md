---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_rendezvous_and_routing.cpp
    title: tests/daily_rendezvous_and_routing.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/MinimumTreePathStabbing.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/MinimumTreePathStabbing.hpp
  bundledCode: "#line 2 \"daily/tree/MinimumTreePathStabbing.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/MinimumTreePathStabbing.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <numeric>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct TreePathStabbing\
    \ {\n    std::vector<int> vertices;\n    std::vector<std::size_t> disjoint_paths;\n\
    };\n\ninline TreePathStabbing minimum_tree_path_stabbing(int n,std::span<const\
    \ std::pair<int,int>> edges,\n                                               \
    \   std::span<const std::pair<int,int>> paths) {\n    using Id=std::size_t;\n\
    \    if(n<0 || n==std::numeric_limits<int>::max()) throw std::invalid_argument(\"\
    invalid path-stabbing size\");\n    auto check=[&](int u){if(u<0||u>=n)throw std::out_of_range(\"\
    path-stabbing vertex\");};\n    std::vector<std::vector<std::pair<int,Id>>> adj(n);\n\
    \    for(Id i=0;i<edges.size();++i) {\n        const auto [u,v]=edges[i];check(u);check(v);\n\
    \        adj[u].emplace_back(v,i);adj[v].emplace_back(u,i);\n    }\n    std::vector<int>\
    \ root(n,-1),parent(n),depth(n),tin(n),tout(n);\n    std::vector<Id> incoming(n,edges.size());\n\
    \    int timer=0;\n    std::vector<std::pair<int,Id>> stack;\n    for(int s=0;s<n;++s)\
    \ if(root[s]==-1) {\n        root[s]=parent[s]=s;tin[s]=timer++;stack.emplace_back(s,0);\n\
    \        while(!stack.empty()) {\n            auto& [u,i]=stack.back();\n    \
    \        if(i==adj[u].size()) { tout[u]=timer;stack.pop_back();continue; }\n \
    \           const auto [v,e]=adj[u][i++];\n            if(e==incoming[u]) continue;\n\
    \            if(root[v]!=-1) throw std::invalid_argument(\"path stabbing requires\
    \ a forest\");\n            root[v]=s;parent[v]=u;depth[v]=depth[u]+1;incoming[v]=e;tin[v]=timer++;\n\
    \            stack.emplace_back(v,0);\n        }\n    }\n    const unsigned height=std::bit_width(static_cast<unsigned>(n));\n\
    \    std::vector<std::vector<int>> up(height,parent);\n    for(unsigned k=1;k<height;++k)\
    \ for(int u=0;u<n;++u) up[k][u]=up[k-1][up[k-1][u]];\n    auto lca=[&](int a,int\
    \ b) {\n        if(depth[a]<depth[b]) std::swap(a,b);\n        for(unsigned k=0,d=static_cast<unsigned>(depth[a]-depth[b]);d;++k,d>>=1)\n\
    \            if(d&1U) a=up[k][a];\n        if(a==b) return a;\n        for(unsigned\
    \ k=height;k-->0;) if(up[k][a]!=up[k][b]) {a=up[k][a];b=up[k][b];}\n        return\
    \ parent[a];\n    };\n    std::vector<int> tops(paths.size());\n    std::vector<Id>\
    \ order(paths.size());std::iota(order.begin(),order.end(),Id{0});\n    for(Id\
    \ i=0;i<paths.size();++i) {\n        const auto [a,b]=paths[i];check(a);check(b);\n\
    \        if(root[a]!=root[b]) throw std::invalid_argument(\"path endpoints in\
    \ different trees\");\n        tops[i]=lca(a,b);\n    }\n    std::stable_sort(order.begin(),order.end(),[&](Id\
    \ a,Id b){return depth[tops[a]]>depth[tops[b]];});\n    // Mark each selected\
    \ vertex's descendant interval. A point read counts marked ancestors.\n    std::vector<int>\
    \ bit(static_cast<Id>(n)+1);\n    auto add=[&](Id p,int d){for(++p;p<bit.size();p+=p&-p)\
    \ bit[p]+=d;};\n    auto prefix=[&](int u) {\n        std::int64_t ans=0;\n  \
    \      for(Id p=static_cast<Id>(tin[u])+1;p;p-=p&-p) ans+=bit[p];\n        return\
    \ ans;\n    };\n    TreePathStabbing result;\n    for(Id i:order) {\n        auto\
    \ [a,b]=paths[i];\n        const int z=tops[i];\n        if(prefix(a)+prefix(b)==prefix(z)+(parent[z]==z?0:prefix(parent[z])))\
    \ {\n            result.vertices.push_back(z);result.disjoint_paths.push_back(i);\n\
    \            add(tin[z],1);add(tout[z],-1);\n        }\n    }\n    return result;\n\
    }\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/MinimumTreePathStabbing.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/MinimumTreePathStabbing.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <numeric>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct TreePathStabbing\
    \ {\n    std::vector<int> vertices;\n    std::vector<std::size_t> disjoint_paths;\n\
    };\n\ninline TreePathStabbing minimum_tree_path_stabbing(int n,std::span<const\
    \ std::pair<int,int>> edges,\n                                               \
    \   std::span<const std::pair<int,int>> paths) {\n    using Id=std::size_t;\n\
    \    if(n<0 || n==std::numeric_limits<int>::max()) throw std::invalid_argument(\"\
    invalid path-stabbing size\");\n    auto check=[&](int u){if(u<0||u>=n)throw std::out_of_range(\"\
    path-stabbing vertex\");};\n    std::vector<std::vector<std::pair<int,Id>>> adj(n);\n\
    \    for(Id i=0;i<edges.size();++i) {\n        const auto [u,v]=edges[i];check(u);check(v);\n\
    \        adj[u].emplace_back(v,i);adj[v].emplace_back(u,i);\n    }\n    std::vector<int>\
    \ root(n,-1),parent(n),depth(n),tin(n),tout(n);\n    std::vector<Id> incoming(n,edges.size());\n\
    \    int timer=0;\n    std::vector<std::pair<int,Id>> stack;\n    for(int s=0;s<n;++s)\
    \ if(root[s]==-1) {\n        root[s]=parent[s]=s;tin[s]=timer++;stack.emplace_back(s,0);\n\
    \        while(!stack.empty()) {\n            auto& [u,i]=stack.back();\n    \
    \        if(i==adj[u].size()) { tout[u]=timer;stack.pop_back();continue; }\n \
    \           const auto [v,e]=adj[u][i++];\n            if(e==incoming[u]) continue;\n\
    \            if(root[v]!=-1) throw std::invalid_argument(\"path stabbing requires\
    \ a forest\");\n            root[v]=s;parent[v]=u;depth[v]=depth[u]+1;incoming[v]=e;tin[v]=timer++;\n\
    \            stack.emplace_back(v,0);\n        }\n    }\n    const unsigned height=std::bit_width(static_cast<unsigned>(n));\n\
    \    std::vector<std::vector<int>> up(height,parent);\n    for(unsigned k=1;k<height;++k)\
    \ for(int u=0;u<n;++u) up[k][u]=up[k-1][up[k-1][u]];\n    auto lca=[&](int a,int\
    \ b) {\n        if(depth[a]<depth[b]) std::swap(a,b);\n        for(unsigned k=0,d=static_cast<unsigned>(depth[a]-depth[b]);d;++k,d>>=1)\n\
    \            if(d&1U) a=up[k][a];\n        if(a==b) return a;\n        for(unsigned\
    \ k=height;k-->0;) if(up[k][a]!=up[k][b]) {a=up[k][a];b=up[k][b];}\n        return\
    \ parent[a];\n    };\n    std::vector<int> tops(paths.size());\n    std::vector<Id>\
    \ order(paths.size());std::iota(order.begin(),order.end(),Id{0});\n    for(Id\
    \ i=0;i<paths.size();++i) {\n        const auto [a,b]=paths[i];check(a);check(b);\n\
    \        if(root[a]!=root[b]) throw std::invalid_argument(\"path endpoints in\
    \ different trees\");\n        tops[i]=lca(a,b);\n    }\n    std::stable_sort(order.begin(),order.end(),[&](Id\
    \ a,Id b){return depth[tops[a]]>depth[tops[b]];});\n    // Mark each selected\
    \ vertex's descendant interval. A point read counts marked ancestors.\n    std::vector<int>\
    \ bit(static_cast<Id>(n)+1);\n    auto add=[&](Id p,int d){for(++p;p<bit.size();p+=p&-p)\
    \ bit[p]+=d;};\n    auto prefix=[&](int u) {\n        std::int64_t ans=0;\n  \
    \      for(Id p=static_cast<Id>(tin[u])+1;p;p-=p&-p) ans+=bit[p];\n        return\
    \ ans;\n    };\n    TreePathStabbing result;\n    for(Id i:order) {\n        auto\
    \ [a,b]=paths[i];\n        const int z=tops[i];\n        if(prefix(a)+prefix(b)==prefix(z)+(parent[z]==z?0:prefix(parent[z])))\
    \ {\n            result.vertices.push_back(z);result.disjoint_paths.push_back(i);\n\
    \            add(tin[z],1);add(tout[z],-1);\n        }\n    }\n    return result;\n\
    }\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/MinimumTreePathStabbing.hpp
  requiredBy:
  - tests/daily_rendezvous_and_routing.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/MinimumTreePathStabbing.hpp
layout: document
title: "\u68EE\u306E\u6307\u5B9A\u30D1\u30B9\u3092\u8986\u3046\u6700\u5C0F\u9802\u70B9\
  \u96C6\u5408 (MinimumTreePathStabbing)"
---

無向森と、同じ木の中にある端点の組が複数与えられる。各パスから少なくとも一頂点を含む最小の頂点集合を求める。

## 問題例

指定されたすべての木上の経路が少なくとも一箇所の検問所を通るように、最小数の検問所を設置する。

未被覆パスのうち最小共通祖先が最も深いものを選び、その祖先を追加する。選んだパスは互いに頂点素になる。

## API

`minimum_tree_path_stabbing(n, edges, paths)`: 森の辺と各パスの端点を `pair<int,int>` の列で受け取ります。
`TreePathStabbing{vertices, disjoint_paths}` の `vertices` は要素数が最小の頂点集合です。
`disjoint_paths` は同じ個数の互いに頂点素なパスを、$0$ 始まりの入力番号で返します。
各 `vertices[i]` は対応する `disjoint_paths[i]` のパス上の頂点です。どちらの列も貪欲法の選択順で、番号順ではない。LCA の深さが同じパスは入力順に処理する。
一点パスや重複パスを許します。指定パスがなければ両方の列が空だが、森を検査して LCA の表を前処理する。
範囲外の頂点は `std::out_of_range`。別成分の端点対、閉路（自己ループ・平行辺を含む）、負の頂点数や `INT_MAX` の頂点数は `std::invalid_argument`。

## 計算量

指定パス数を $Q$ として時間 $O((N+Q)\log(N+2)+Q\log(Q+2))$、領域 $O(N\log(N+2)+Q)$。
頂点数を $N$、辺数を $M$ とします。C++20、AVX2 不要です。

```cpp
#include "daily/tree/MinimumTreePathStabbing.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int,int>> edges{ {0, 1}, {1, 2}, {2, 3} };
    const std::vector<std::pair<int,int>> paths{ {0, 1}, {1, 3} };
    const auto result = minimum_tree_path_stabbing(4, edges, paths);
    assert(result.vertices.size() == 1 && result.vertices.front() == 1);
}
```
