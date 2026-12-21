---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/TopologicalSort.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u3068\u6709\u5411\u9589\
      \u8DEF"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_online_incremental_scc.cpp
    title: tests/daily_online_incremental_scc.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/OnlineIncrementalSCC.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/OnlineIncrementalSCC.hpp
  bundledCode: "#line 2 \"daily/graph/OnlineIncrementalSCC.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/OnlineIncrementalSCC.hpp.html\n\
    #line 2 \"daily/graph/TopologicalSort.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/TopologicalSort.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <queue>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct TopologicalOrder {\n    std::vector<int>\
    \ order, cycle; // cycle omits the repeated closing vertex\n    bool unique; //\
    \ false if the graph is cyclic\n    bool acyclic() const { return cycle.empty();\
    \ }\n};\n\ninline TopologicalOrder topological_sort(const std::vector<std::vector<int>>&\
    \ g,\n                                         bool lexicographic = false) {\n\
    \    int n = static_cast<int>(g.size());\n    std::vector<std::size_t> deg(n);\n\
    \    for (const auto& row : g) for (int v : row) ++deg.at(v);\n    TopologicalOrder\
    \ r{ {}, {}, true };\n    auto kahn = [&](auto& q, auto top) {\n        for (int\
    \ v = 0; v < n; ++v) if (!deg[v]) q.push(v);\n        while (!q.empty()) {\n \
    \           r.unique &= q.size() == 1;\n            int v = top(q); q.pop(); r.order.push_back(v);\n\
    \            for (int w : g[v]) if (!--deg[w]) q.push(w);\n        }\n    };\n\
    \    if (lexicographic) {\n        std::priority_queue<int,std::vector<int>,std::greater<int>>\
    \ q;\n        kahn(q, [](auto& h){return h.top();});\n    } else {\n        std::queue<int>\
    \ q;\n        kahn(q, [](auto& h){return h.front();});\n    }\n    if (static_cast<int>(r.order.size())\
    \ != n) {\n        r.unique = false;\n        // Every remaining vertex has a\
    \ remaining predecessor. Follow them to a cycle.\n        std::vector<int> pred(n,\
    \ -1), seen(n, -1);\n        int v = -1;\n        for (int u = 0; u < n; ++u)\
    \ if (deg[u]) {\n            v = u;\n            for (int w : g[u]) if (deg[w])\
    \ pred[w] = u;\n        }\n        while (seen[v] < 0) {\n            seen[v]\
    \ = static_cast<int>(r.cycle.size());\n            r.cycle.push_back(v); v = pred[v];\n\
    \        }\n        r.cycle.erase(r.cycle.begin(), r.cycle.begin()+seen[v]);\n\
    \        std::reverse(r.cycle.begin(), r.cycle.end());\n    }\n    return r;\n\
    }\n} // namespace eez::daily\n#line 6 \"daily/graph/OnlineIncrementalSCC.hpp\"\
    \n#include <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #line 11 \"daily/graph/OnlineIncrementalSCC.hpp\"\n\nnamespace eez::daily {\n\n\
    // Insertion-only SCC maintenance. An SCC's representative is an original\n//\
    \ vertex, and can change on a merge.\nclass OnlineIncrementalSCC {\n    std::vector<int>\
    \ rep,topo,rank;\n    std::vector<std::vector<int>> members_,out,in;\n    std::vector<std::pair<int,int>>\
    \ arcs; // Current condensation arcs, with duplicates.\n    std::vector<bool>\
    \ seen_f,seen_b;\n    std::vector<int> f,b,positions;\n    int count;\n\n    static\
    \ std::size_t checked(int n) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative incremental SCC size\");\n        return n;\n    }\n    void check(int\
    \ v) const {\n        if (v < 0 || static_cast<std::size_t>(v) >= rep.size())\n\
    \            throw std::out_of_range(\"incremental SCC vertex\");\n    }\n   \
    \ void add(int u,int v) {\n        out[u].push_back(v); in[v].push_back(u);\n\
    \        arcs.emplace_back(u,v);\n    }\n    void rebuild() {\n        out = std::vector<std::vector<int>>(rep.size());\n\
    \        in = std::vector<std::vector<int>>(rep.size());\n        std::vector<std::pair<int,int>>\
    \ kept;\n        for (auto [u,v] : arcs) {\n            u = rep[u]; v = rep[v];\n\
    \            if (u != v) {\n                kept.emplace_back(u,v);\n        \
    \        out[u].push_back(v); in[v].push_back(u);\n            }\n        }\n\
    \        arcs = std::move(kept);\n        auto order = topological_sort(out);\n\
    \        if (!order.acyclic()) throw std::logic_error(\"cyclic SCC condensation\"\
    );\n        topo = std::move(order.order);\n        for (std::size_t i = 0; i\
    \ < topo.size(); ++i) rank[topo[i]] = static_cast<int>(i);\n    }\n\npublic:\n\
    \    explicit OnlineIncrementalSCC(int n)\n        : rep(checked(n)),topo(n),rank(n),members_(n),out(n),in(n),seen_f(n),seen_b(n),count(n)\
    \ {\n        std::iota(rep.begin(),rep.end(),0);\n        std::iota(topo.begin(),topo.end(),0);\n\
    \        std::iota(rank.begin(),rank.end(),0);\n        for (int v = 0; v < n;\
    \ ++v) members_[v].push_back(v);\n    }\n    int representative(int v) const {\
    \ check(v); return rep[v]; }\n    int component_count() const { return count;\
    \ }\n    int component_size(int v) const { return static_cast<int>(members_[representative(v)].size());\
    \ }\n    bool same(int u,int v) const { return representative(u) == representative(v);\
    \ }\n    std::span<const int> members(int v) const { return members_[representative(v)];\
    \ }\n\n    // Return the number of old components merged, or 0 if none.\n    int\
    \ insert(int u,int v) {\n        u = representative(u); v = representative(v);\n\
    \        if (u == v) return 0;\n        const int lo = rank[v],hi = rank[u];\n\
    \        if (hi < lo) { add(u,v); return 0; }\n\n        f.assign(1,v); seen_f[v]\
    \ = true;\n        for (std::size_t i = 0; i < f.size(); ++i)\n            for\
    \ (int w : out[f[i]]) if (rank[w] <= hi && !seen_f[w]) {\n                seen_f[w]\
    \ = true; f.push_back(w);\n            }\n        b.assign(1,u); seen_b[u] = true;\n\
    \        for (std::size_t i = 0; i < b.size(); ++i)\n            for (int w :\
    \ in[b[i]]) if (rank[w] >= lo && !seen_b[w]) {\n                seen_b[w] = true;\
    \ b.push_back(w);\n            }\n\n        if (seen_f[u]) {\n            int\
    \ start = u,merged = 0;\n            for (int x : b) if (seen_f[x] && members_[x].size()\
    \ > members_[start].size()) start = x;\n            for (int x : b) if (seen_f[x])\
    \ {\n                ++merged;\n                if (x == start) continue;\n  \
    \              for (int w : members_[x]) { rep[w] = start; members_[start].push_back(w);\
    \ }\n                std::vector<int>().swap(members_[x]);\n            }\n  \
    \          count -= merged-1;\n            for (int x : f) seen_f[x] = false;\n\
    \            for (int x : b) seen_b[x] = false;\n            // The new edge connects\
    \ two members of the merged SCC, so it\n            // does not need to be stored\
    \ in the new condensation.\n            rebuild();\n            return merged;\n\
    \        }\n        auto before = [&](int x,int y) { return rank[x] < rank[y];\
    \ };\n        std::sort(b.begin(),b.end(),before);\n        std::sort(f.begin(),f.end(),before);\n\
    \        positions.clear();\n        std::size_t i = 0,j = 0;\n        while (i\
    \ < b.size() || j < f.size()) {\n            if (j == f.size() || (i < b.size()\
    \ && before(b[i],f[j]))) positions.push_back(rank[b[i++]]);\n            else\
    \ positions.push_back(rank[f[j++]]);\n        }\n        i = 0;\n        for (int\
    \ x : b) { seen_b[x] = false; rank[x] = positions[i++]; topo[rank[x]] = x; }\n\
    \        for (int x : f) { seen_f[x] = false; rank[x] = positions[i++]; topo[rank[x]]\
    \ = x; }\n        add(u,v);\n        return 0;\n    }\n\n    std::vector<int>\
    \ component_order() const {\n        std::vector<int> answer;\n        answer.reserve(count);\n\
    \        for (int x : topo) if (rep[x] == x) answer.push_back(x);\n        return\
    \ answer;\n    }\n    std::vector<std::pair<int,int>> condensation_edges() const\
    \ {\n        std::vector<int> stamp(rep.size(),-1);\n        std::vector<std::pair<int,int>>\
    \ answer;\n        for (int u : topo) for (int v : out[u]) if (stamp[v] != u)\
    \ {\n            stamp[v] = u; answer.emplace_back(u,v);\n        }\n        return\
    \ answer;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/OnlineIncrementalSCC.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/OnlineIncrementalSCC.hpp.html\n\
    #include \"TopologicalSort.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\n// Insertion-only SCC maintenance. An\
    \ SCC's representative is an original\n// vertex, and can change on a merge.\n\
    class OnlineIncrementalSCC {\n    std::vector<int> rep,topo,rank;\n    std::vector<std::vector<int>>\
    \ members_,out,in;\n    std::vector<std::pair<int,int>> arcs; // Current condensation\
    \ arcs, with duplicates.\n    std::vector<bool> seen_f,seen_b;\n    std::vector<int>\
    \ f,b,positions;\n    int count;\n\n    static std::size_t checked(int n) {\n\
    \        if (n < 0) throw std::invalid_argument(\"negative incremental SCC size\"\
    );\n        return n;\n    }\n    void check(int v) const {\n        if (v < 0\
    \ || static_cast<std::size_t>(v) >= rep.size())\n            throw std::out_of_range(\"\
    incremental SCC vertex\");\n    }\n    void add(int u,int v) {\n        out[u].push_back(v);\
    \ in[v].push_back(u);\n        arcs.emplace_back(u,v);\n    }\n    void rebuild()\
    \ {\n        out = std::vector<std::vector<int>>(rep.size());\n        in = std::vector<std::vector<int>>(rep.size());\n\
    \        std::vector<std::pair<int,int>> kept;\n        for (auto [u,v] : arcs)\
    \ {\n            u = rep[u]; v = rep[v];\n            if (u != v) {\n        \
    \        kept.emplace_back(u,v);\n                out[u].push_back(v); in[v].push_back(u);\n\
    \            }\n        }\n        arcs = std::move(kept);\n        auto order\
    \ = topological_sort(out);\n        if (!order.acyclic()) throw std::logic_error(\"\
    cyclic SCC condensation\");\n        topo = std::move(order.order);\n        for\
    \ (std::size_t i = 0; i < topo.size(); ++i) rank[topo[i]] = static_cast<int>(i);\n\
    \    }\n\npublic:\n    explicit OnlineIncrementalSCC(int n)\n        : rep(checked(n)),topo(n),rank(n),members_(n),out(n),in(n),seen_f(n),seen_b(n),count(n)\
    \ {\n        std::iota(rep.begin(),rep.end(),0);\n        std::iota(topo.begin(),topo.end(),0);\n\
    \        std::iota(rank.begin(),rank.end(),0);\n        for (int v = 0; v < n;\
    \ ++v) members_[v].push_back(v);\n    }\n    int representative(int v) const {\
    \ check(v); return rep[v]; }\n    int component_count() const { return count;\
    \ }\n    int component_size(int v) const { return static_cast<int>(members_[representative(v)].size());\
    \ }\n    bool same(int u,int v) const { return representative(u) == representative(v);\
    \ }\n    std::span<const int> members(int v) const { return members_[representative(v)];\
    \ }\n\n    // Return the number of old components merged, or 0 if none.\n    int\
    \ insert(int u,int v) {\n        u = representative(u); v = representative(v);\n\
    \        if (u == v) return 0;\n        const int lo = rank[v],hi = rank[u];\n\
    \        if (hi < lo) { add(u,v); return 0; }\n\n        f.assign(1,v); seen_f[v]\
    \ = true;\n        for (std::size_t i = 0; i < f.size(); ++i)\n            for\
    \ (int w : out[f[i]]) if (rank[w] <= hi && !seen_f[w]) {\n                seen_f[w]\
    \ = true; f.push_back(w);\n            }\n        b.assign(1,u); seen_b[u] = true;\n\
    \        for (std::size_t i = 0; i < b.size(); ++i)\n            for (int w :\
    \ in[b[i]]) if (rank[w] >= lo && !seen_b[w]) {\n                seen_b[w] = true;\
    \ b.push_back(w);\n            }\n\n        if (seen_f[u]) {\n            int\
    \ start = u,merged = 0;\n            for (int x : b) if (seen_f[x] && members_[x].size()\
    \ > members_[start].size()) start = x;\n            for (int x : b) if (seen_f[x])\
    \ {\n                ++merged;\n                if (x == start) continue;\n  \
    \              for (int w : members_[x]) { rep[w] = start; members_[start].push_back(w);\
    \ }\n                std::vector<int>().swap(members_[x]);\n            }\n  \
    \          count -= merged-1;\n            for (int x : f) seen_f[x] = false;\n\
    \            for (int x : b) seen_b[x] = false;\n            // The new edge connects\
    \ two members of the merged SCC, so it\n            // does not need to be stored\
    \ in the new condensation.\n            rebuild();\n            return merged;\n\
    \        }\n        auto before = [&](int x,int y) { return rank[x] < rank[y];\
    \ };\n        std::sort(b.begin(),b.end(),before);\n        std::sort(f.begin(),f.end(),before);\n\
    \        positions.clear();\n        std::size_t i = 0,j = 0;\n        while (i\
    \ < b.size() || j < f.size()) {\n            if (j == f.size() || (i < b.size()\
    \ && before(b[i],f[j]))) positions.push_back(rank[b[i++]]);\n            else\
    \ positions.push_back(rank[f[j++]]);\n        }\n        i = 0;\n        for (int\
    \ x : b) { seen_b[x] = false; rank[x] = positions[i++]; topo[rank[x]] = x; }\n\
    \        for (int x : f) { seen_f[x] = false; rank[x] = positions[i++]; topo[rank[x]]\
    \ = x; }\n        add(u,v);\n        return 0;\n    }\n\n    std::vector<int>\
    \ component_order() const {\n        std::vector<int> answer;\n        answer.reserve(count);\n\
    \        for (int x : topo) if (rep[x] == x) answer.push_back(x);\n        return\
    \ answer;\n    }\n    std::vector<std::pair<int,int>> condensation_edges() const\
    \ {\n        std::vector<int> stamp(rep.size(),-1);\n        std::vector<std::pair<int,int>>\
    \ answer;\n        for (int u : topo) for (int v : out[u]) if (stamp[v] != u)\
    \ {\n            stamp[v] = u; answer.emplace_back(u,v);\n        }\n        return\
    \ answer;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/graph/TopologicalSort.hpp
  isVerificationFile: false
  path: daily/graph/OnlineIncrementalSCC.hpp
  requiredBy:
  - tests/daily_online_incremental_scc.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/OnlineIncrementalSCC.hpp
layout: document
title: "\u8FBA\u8FFD\u52A0\u306B\u5BFE\u5FDC\u3059\u308B\u30AA\u30F3\u30E9\u30A4\u30F3\
  \u5F37\u9023\u7D50\u6210\u5206 (OnlineIncrementalSCC)"
---

辺がない有向グラフから始めて、辺を一本ずつ追加する。追加後の強連結成分の個数、各頂点の所属や、成分同士を結ぶ縮約グラフを求める。

## 問題例

依存関係が一件ずつ追加される。互いに到達可能になった項目は一グループにまとめ、現在のグループの一覧と、その間の依存関係を確認する。

## API

- `OnlineIncrementalSCC(n)`: 頂点数を指定して辺のないグラフを作る。`insert(u,v)` は有向辺を追加し、併合された旧成分の個数（併合がなければ 0）を返す。
- `representative(v)` は元頂点番号で表した代表。併合により変わりうる。`same(u,v)`、`component_count()`、`component_size(v)` は定数時間。
- `members(v)` は成分内の頂点の参照。次の辺追加で変わりうる。`component_order()` は代表のトポロジカル順、`condensation_edges()` は代表間の重複を除いた辺。
- 初めから全ての辺追加列が分かり、併合時点だけが欲しい場合は `incremental_scc_events` を検討する。辺削除は未対応。

## 計算量

前向き追加 $O(1)$、逆向き・併合なし $O(E_A+A\log A)$、併合 $O(N+M)$、領域 $O(N+M)$。到達頂点数が $1$ 以下のときは $O(E_A)$ に定数時間を加える。
$N$ は元頂点数、$M$ は現在保持する成分間辺数（重複込み）、$A$ は探索頂点数、$E_A$ は走査辺数。前向き追加は配列拡張について償却。縮約グラフ出力は $O(N+M)$。 C++20、AVX2 不要です。

強連結成分のトポロジカル順を保持する。逆向きの辺を追加したときだけ探索し、閉路ができれば終点から到達でき、かつ始点に到達できる成分を全て縮約する。

```cpp
#include "daily/graph/OnlineIncrementalSCC.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        OnlineIncrementalSCC s(3);
        assert(s.insert(1,2)==0 && s.insert(2,0)==0);
        assert(s.insert(0,1)==3 && s.component_count()==1);
        assert(s.same(0,2) && s.component_size(1)==3);
}
```
