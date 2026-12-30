---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_cuts_paths_cycles.cpp
    title: tests/daily_graph_cuts_paths_cycles.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/OfflineDynamicBipartite.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/OfflineDynamicBipartite.hpp
  bundledCode: "#line 2 \"daily/graph/OfflineDynamicBipartite.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/OfflineDynamicBipartite.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct ActiveBipartiteEdge { std::int64_t\
    \ begin,end; int u,v; };\nstruct TemporalParityQuery { std::int64_t time; int\
    \ u=-1,v=-1; };\nenum class ParityStatus { not_queried, disconnected, inconsistent,\
    \ same, opposite };\nstruct TemporalBipartiteAnswer {\n    int components,non_bipartite;\n\
    \    ParityStatus relation;\n    bool bipartite() const { return non_bipartite==0;\
    \ }\n};\n\ninline std::vector<TemporalBipartiteAnswer> offline_dynamic_bipartite(\n\
    \    int n,std::span<const ActiveBipartiteEdge> edges,std::span<const TemporalParityQuery>\
    \ queries) {\n    using Size=std::size_t;\n    if (n<0) throw std::invalid_argument(\"\
    negative temporal graph size\");\n    auto check=[&](int a) { if (a<0 || a>=n)\
    \ throw std::out_of_range(\"temporal vertex\"); };\n    for (auto [l,r,u,v]:edges)\
    \ {\n        check(u);check(v);\n        if (l>r) throw std::invalid_argument(\"\
    reversed temporal interval\");\n    }\n    for (auto [time,u,v]:queries) { (void)time;\
    \ if (u!=-1 || v!=-1) { check(u); check(v); } }\n    const Size q=queries.size();\n\
    \    if (!q) return {};\n    std::vector<Size> order(q);\n    std::iota(order.begin(),order.end(),Size{0});\n\
    \    std::sort(order.begin(),order.end(),[&](Size a,Size b){return queries[a].time<queries[b].time;});\n\
    \    Size base=1;\n    while (base<q) {\n        if (base>std::numeric_limits<Size>::max()/2)\
    \ throw std::length_error(\"too many temporal queries\");\n        base*=2;\n\
    \    }\n    if (base>std::vector<std::vector<std::pair<int,int>>>{}.max_size()/2)\n\
    \        throw std::length_error(\"too many temporal queries\");\n    std::vector<std::vector<std::pair<int,int>>>\
    \ bucket(2*base);\n    auto rank=[&](std::int64_t t) {\n        return base+static_cast<Size>(std::lower_bound(order.begin(),order.end(),t,[&](Size\
    \ i,std::int64_t x){\n            return queries[i].time<x;\n        })-order.begin());\n\
    \    };\n    for (auto [a,b,u,v]:edges) {\n        for (Size l=rank(a),r=rank(b);l<r;l/=2,r/=2)\
    \ {\n            if (l&1) bucket[l++].emplace_back(u,v);\n            if (r&1)\
    \ bucket[--r].emplace_back(u,v);\n        }\n    }\n\n    std::vector<int> parent(n),size(n,1),parity(n);\n\
    \    std::iota(parent.begin(),parent.end(),0);\n    std::vector<bool> bad(n);\n\
    \    int components=n,broken=0;\n    struct Change { int root,child,old_size,prev_components,prev_broken;\
    \ bool old_bad; };\n    std::vector<Change> history;\n    auto find=[&](int v)\
    \ {\n        int p=0;\n        while (v!=parent[v]) { p^=parity[v]; v=parent[v];\
    \ }\n        return std::pair{v,p};\n    };\n    auto apply=[&](int u,int v) {\n\
    \        auto [a,x]=find(u);\n        auto [b,y]=find(v);\n        if (a==b) {\n\
    \            if (x==y && !bad[a]) {\n                history.push_back({a,-1,size[a],components,broken,false});\n\
    \                bad[a]=true; ++broken;\n            }\n            return;\n\
    \        }\n        if (size[a]<size[b]) std::swap(a,b);\n        history.push_back({a,b,size[a],components,broken,bad[a]});\n\
    \        broken-=int(bad[a])+int(bad[b]);\n        parent[b]=a; parity[b]=x^y^1;\
    \ size[a]+=size[b]; bad[a]=bad[a] || bad[b];\n        broken+=int(bad[a]); --components;\n\
    \    };\n    std::vector<TemporalBipartiteAnswer> ans(q);\n    auto dfs=[&](auto&&\
    \ self,Size k)->void {\n        const Size saved=history.size();\n        for\
    \ (auto [u,v]:bucket[k]) apply(u,v);\n        if (k<base) { self(self,2*k); self(self,2*k+1);\
    \ }\n        else if (k-base<q) {\n            const Size id=order[k-base];\n\
    \            const auto [time,u,v]=queries[id]; (void)time;\n            auto\
    \ relation=ParityStatus::not_queried;\n            if (u!=-1) {\n            \
    \    const auto [a,x]=find(u); const auto [b,y]=find(v);\n                if (a!=b)\
    \ relation=ParityStatus::disconnected;\n                else if (bad[a]) relation=ParityStatus::inconsistent;\n\
    \                else relation=x==y ? ParityStatus::same : ParityStatus::opposite;\n\
    \            }\n            ans[id]={components,broken,relation};\n        }\n\
    \        while (history.size()>saved) {\n            const auto h=history.back();\
    \ history.pop_back();\n            bad[h.root]=h.old_bad; size[h.root]=h.old_size;\n\
    \            components=h.prev_components; broken=h.prev_broken;\n           \
    \ if (h.child!=-1) { parent[h.child]=h.child; parity[h.child]=0; }\n        }\n\
    \    };\n    dfs(dfs,1);\n    return ans;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/OfflineDynamicBipartite.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/OfflineDynamicBipartite.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct ActiveBipartiteEdge { std::int64_t\
    \ begin,end; int u,v; };\nstruct TemporalParityQuery { std::int64_t time; int\
    \ u=-1,v=-1; };\nenum class ParityStatus { not_queried, disconnected, inconsistent,\
    \ same, opposite };\nstruct TemporalBipartiteAnswer {\n    int components,non_bipartite;\n\
    \    ParityStatus relation;\n    bool bipartite() const { return non_bipartite==0;\
    \ }\n};\n\ninline std::vector<TemporalBipartiteAnswer> offline_dynamic_bipartite(\n\
    \    int n,std::span<const ActiveBipartiteEdge> edges,std::span<const TemporalParityQuery>\
    \ queries) {\n    using Size=std::size_t;\n    if (n<0) throw std::invalid_argument(\"\
    negative temporal graph size\");\n    auto check=[&](int a) { if (a<0 || a>=n)\
    \ throw std::out_of_range(\"temporal vertex\"); };\n    for (auto [l,r,u,v]:edges)\
    \ {\n        check(u);check(v);\n        if (l>r) throw std::invalid_argument(\"\
    reversed temporal interval\");\n    }\n    for (auto [time,u,v]:queries) { (void)time;\
    \ if (u!=-1 || v!=-1) { check(u); check(v); } }\n    const Size q=queries.size();\n\
    \    if (!q) return {};\n    std::vector<Size> order(q);\n    std::iota(order.begin(),order.end(),Size{0});\n\
    \    std::sort(order.begin(),order.end(),[&](Size a,Size b){return queries[a].time<queries[b].time;});\n\
    \    Size base=1;\n    while (base<q) {\n        if (base>std::numeric_limits<Size>::max()/2)\
    \ throw std::length_error(\"too many temporal queries\");\n        base*=2;\n\
    \    }\n    if (base>std::vector<std::vector<std::pair<int,int>>>{}.max_size()/2)\n\
    \        throw std::length_error(\"too many temporal queries\");\n    std::vector<std::vector<std::pair<int,int>>>\
    \ bucket(2*base);\n    auto rank=[&](std::int64_t t) {\n        return base+static_cast<Size>(std::lower_bound(order.begin(),order.end(),t,[&](Size\
    \ i,std::int64_t x){\n            return queries[i].time<x;\n        })-order.begin());\n\
    \    };\n    for (auto [a,b,u,v]:edges) {\n        for (Size l=rank(a),r=rank(b);l<r;l/=2,r/=2)\
    \ {\n            if (l&1) bucket[l++].emplace_back(u,v);\n            if (r&1)\
    \ bucket[--r].emplace_back(u,v);\n        }\n    }\n\n    std::vector<int> parent(n),size(n,1),parity(n);\n\
    \    std::iota(parent.begin(),parent.end(),0);\n    std::vector<bool> bad(n);\n\
    \    int components=n,broken=0;\n    struct Change { int root,child,old_size,prev_components,prev_broken;\
    \ bool old_bad; };\n    std::vector<Change> history;\n    auto find=[&](int v)\
    \ {\n        int p=0;\n        while (v!=parent[v]) { p^=parity[v]; v=parent[v];\
    \ }\n        return std::pair{v,p};\n    };\n    auto apply=[&](int u,int v) {\n\
    \        auto [a,x]=find(u);\n        auto [b,y]=find(v);\n        if (a==b) {\n\
    \            if (x==y && !bad[a]) {\n                history.push_back({a,-1,size[a],components,broken,false});\n\
    \                bad[a]=true; ++broken;\n            }\n            return;\n\
    \        }\n        if (size[a]<size[b]) std::swap(a,b);\n        history.push_back({a,b,size[a],components,broken,bad[a]});\n\
    \        broken-=int(bad[a])+int(bad[b]);\n        parent[b]=a; parity[b]=x^y^1;\
    \ size[a]+=size[b]; bad[a]=bad[a] || bad[b];\n        broken+=int(bad[a]); --components;\n\
    \    };\n    std::vector<TemporalBipartiteAnswer> ans(q);\n    auto dfs=[&](auto&&\
    \ self,Size k)->void {\n        const Size saved=history.size();\n        for\
    \ (auto [u,v]:bucket[k]) apply(u,v);\n        if (k<base) { self(self,2*k); self(self,2*k+1);\
    \ }\n        else if (k-base<q) {\n            const Size id=order[k-base];\n\
    \            const auto [time,u,v]=queries[id]; (void)time;\n            auto\
    \ relation=ParityStatus::not_queried;\n            if (u!=-1) {\n            \
    \    const auto [a,x]=find(u); const auto [b,y]=find(v);\n                if (a!=b)\
    \ relation=ParityStatus::disconnected;\n                else if (bad[a]) relation=ParityStatus::inconsistent;\n\
    \                else relation=x==y ? ParityStatus::same : ParityStatus::opposite;\n\
    \            }\n            ans[id]={components,broken,relation};\n        }\n\
    \        while (history.size()>saved) {\n            const auto h=history.back();\
    \ history.pop_back();\n            bad[h.root]=h.old_bad; size[h.root]=h.old_size;\n\
    \            components=h.prev_components; broken=h.prev_broken;\n           \
    \ if (h.child!=-1) { parent[h.child]=h.child; parity[h.child]=0; }\n        }\n\
    \    };\n    dfs(dfs,1);\n    return ans;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/OfflineDynamicBipartite.hpp
  requiredBy:
  - tests/daily_graph_cuts_paths_cycles.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/OfflineDynamicBipartite.hpp
layout: document
title: "\u8FBA\u306E\u8FFD\u52A0\u30FB\u524A\u9664\u4ED8\u304D\u4E8C\u90E8\u30B0\u30E9\
  \u30D5\u5224\u5B9A\uFF08\u30AA\u30D5\u30E9\u30A4\u30F3\uFF09"
---

各無向辺が有効な時間区間と照会時刻の列に対し、各時刻の二部性、非二部連結成分数、指定頂点対の色の関係を求める。

辺の有効区間は $[begin,end)$。時刻は `int64_t` で、負の時刻も使えます。空区間は辺が有効になりません。自己ループは非二部成分を作る。並行辺・同時刻照会を許す。連結な頂点対でも、属する成分に奇閉路があると色の関係は矛盾とする。

## 問題例

有効期間付き無向辺に対し、各時刻の二部グラフ判定、指定二頂点の連結性・二部彩色での色の関係を求める。

## API

`offline_dynamic_bipartite(n, edges, queries)`。辺型は `ActiveBipartiteEdge{begin,end,u,v}`、質問型は `TemporalParityQuery{time,u,v}`。頂点番号は $0$ 始まり。両端を $-1$ にしたときだけ全体の照会になり、一方だけの省略はできません。
- `components, non_bipartite, bipartite()`: 連結成分数、非二部成分数、全体の二部性。
- `relation`：順に `ParityStatus::not_queried`、`disconnected`、`inconsistent`、`same`、`opposite` のいずれか。別成分の矛盾は、指定対が属する二部成分内での色の関係には影響しません。

結果は照会の入力順。負の頂点数・逆転した有効区間は `std::invalid_argument`。範囲外の頂点は `std::out_of_range`（空区間の辺も端点を検査する）。

## 計算量

頂点数を $N$、辺数を $M$、照会数を $Q$、うち頂点対を指定した数を $B$ とする。
照会を同時刻のものも含めて時刻順に並べ、辺の有効区間をセグメント木の基本区間に分解した登録件数を $A$ とする。どの照会時刻にも有効でない辺は登録されない。

- $Q>0$：時間 $O(N+(M+Q)\log(Q+1)+(A+B)\log(N+2))$、領域 $O(N+Q+A)$。$A=O(M\log(Q+1))$。
- $Q=0$：頂点数と辺の検査のみ。時間 $O(M)$、追加領域 $O(1)$。この検査は辺がなければ定数時間。

時刻のセグメント木をたどりながら、パリティ付き Union–Find を巻き戻す。

```cpp
#include "daily/graph/OfflineDynamicBipartite.hpp"
int main() {
    std::vector<eez::daily::ActiveBipartiteEdge> e={ {0,5,0,1},{1,3,1,1} };
    std::vector<eez::daily::TemporalParityQuery> q={ {1},{3,0,1} };
    auto a=eez::daily::offline_dynamic_bipartite(2,e,q);
    return !(!a[0].bipartite() && a[1].relation==eez::daily::ParityStatus::opposite);
}
```
