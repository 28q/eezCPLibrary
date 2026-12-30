---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/dynamic_star_cut.cpp
    title: tests/dynamic_star_cut.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-global-minimum-cut-of-dynamic-star-augmented-graph.test.cpp
    title: verify/verify-yosupo-graph/yosupo-global-minimum-cut-of-dynamic-star-augmented-graph.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/graph/DynamicStarCut.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/graph/DynamicStarCut.hpp
  bundledCode: "#line 2 \"fast/graph/DynamicStarCut.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/DynamicStarCut.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Undirected nonnegative graph with one extra hub. Only spokes may change.\n\
    // Static candidates via Nagamochi's minimum degree ordering (TR 2007-006, Thm\
    \ 7).\nclass DynamicStarCut {\npublic:\n    struct Edge { int u, v; long long\
    \ weight; };\n    using Wide = __int128_t;\n\nprivate:\n    struct Node {\n  \
    \      int parent = -1, heavy = -1, light = -1;\n        int leaves = 1, head\
    \ = -1, in = -1;\n    };\n    struct Best { Wide cost; int id; };\n    std::vector<long\
    \ long> spoke_;\n    std::vector<Node> nodes_;\n    std::vector<int> order_;\n\
    \    std::vector<Best> best_;\n    std::vector<Wide> lazy_;\n\n    // Indexed\
    \ heap on residual weighted degree. Only decrease-key and pop.\n    struct Peeling\
    \ {\n        std::vector<Wide> d;\n        std::vector<int> q, pos, head, next;\n\
    \        Peeling(int n,int m): d(2*n), pos(2*n), head(2*n), next(2*m) {}\n   \
    \     void place(int i,int v) { q[i] = v; pos[v] = i; }\n        void down(int\
    \ i,int v) {\n            for (int j = i*2+1; j < int(q.size()); j = i*2+1) {\n\
    \                if (j+1 < int(q.size()) && d[q[j+1]] < d[q[j]]) ++j;\n      \
    \          if (d[v] <= d[q[j]]) break;\n                place(i,q[j]);\n     \
    \           i = j;\n            }\n            place(i,v);\n        }\n      \
    \  void decrease(int v,long long w) {\n            d[v] -= w;\n            int\
    \ i = pos[v];\n            while (i && d[v] < d[q[(i-1)/2]]) {\n             \
    \   place(i,q[(i-1)/2]);\n                i = (i-1)/2;\n            }\n      \
    \      place(i,v);\n        }\n        std::pair<int,int> flat_pair(const std::vector<int>&\
    \ live,\n                                     const std::vector<Edge>& edges,\n\
    \                                     const std::vector<Wide>& cut) {\n      \
    \      q = live;\n            for (int i = 0; i < int(q.size()); ++i) {\n    \
    \            int v = q[i];\n                d[v] = cut[v];\n                pos[v]\
    \ = i;\n                head[v] = -1;\n            }\n            for (int i =\
    \ 0; i < int(edges.size()); ++i) {\n                auto [u,v,w] = edges[i];\n\
    \                next[2*i] = std::exchange(head[u],2*i);\n                next[2*i+1]\
    \ = std::exchange(head[v],2*i+1);\n            }\n            for (int i = int(q.size())/2;\
    \ i-- > 0;) down(i,q[i]);\n            while (q.size() > 2) {\n              \
    \  int x = q[0], last = q.back();\n                q.pop_back();\n           \
    \     pos[x] = -1;\n                down(0,last);\n                for (int i\
    \ = head[x]; i >= 0; i = next[i]) {\n                    auto [u,v,w] = edges[i/2];\n\
    \                    int y = i%2 ? u : v;\n                    if (pos[y] >= 0)\
    \ decrease(y,w);\n                }\n            }\n            return {q[0],q[1]};\n\
    \        }\n    };\n\n    // Every smallest optimal shore lies in one positive-edge\
    \ component.\n    // A flat pair cannot split a nonsingleton extreme shore in\
    \ the quotient.\n    std::vector<Wide> candidates(const std::vector<Edge>& edges)\
    \ {\n        const int n = int(spoke_.size());\n        std::vector<int> p(n,-1);\n\
    \        auto root = [&](int v) {\n            while (p[v] >= 0) {\n         \
    \       if (p[p[v]] >= 0) p[v] = p[p[v]];\n                v = p[v];\n       \
    \     }\n            return v;\n        };\n        std::vector<Wide> cut(2*n),\
    \ value(spoke_.begin(),spoke_.end());\n        for (auto [u,v,w] : edges) {\n\
    \            check(u); check(v);\n            if (w < 0) throw std::invalid_argument(\"\
    negative edge\");\n            if (!w || u == v) continue;\n            cut[u]\
    \ += w;\n            cut[v] += w;\n            u = root(u); v = root(v);\n   \
    \         if (u == v) continue;\n            if (p[u] > p[v]) std::swap(u,v);\n\
    \            p[u] += p[v];\n            p[v] = u;\n        }\n        std::vector<std::vector<int>>\
    \ groups(n);\n        std::vector<std::vector<Edge>> buckets(n);\n        for\
    \ (int i = 0; i < n; ++i) groups[root(i)].push_back(i);\n        for (auto e :\
    \ edges) if (e.weight && e.u != e.v)\n            buckets[root(e.u)].push_back(e);\n\
    \n        nodes_.resize(n);\n        Peeling peel(n,int(edges.size()));\n    \
    \    for (int i = 0; i < n; ++i) {\n            auto& live = groups[i];\n    \
    \        auto& es = buckets[i];\n            while (live.size() > 1) {\n     \
    \           auto [a,b] = peel.flat_pair(live,es,cut);\n                if (nodes_[a].leaves\
    \ < nodes_[b].leaves) std::swap(a,b);\n                int t = int(nodes_.size());\n\
    \                nodes_[a].parent = nodes_[b].parent = t;\n                nodes_.push_back({-1,a,b,nodes_[a].leaves+nodes_[b].leaves});\n\
    \                value.push_back(value[a]+value[b]);\n                // In the\
    \ last two-vertex graph d[a] is the weight between a,b.\n                cut[t]\
    \ = cut[a]+cut[b]-2*peel.d[a];\n                std::size_t h = 0;\n         \
    \       for (int x : live) if (x != a && x != b) live[h++] = x;\n            \
    \    live.resize(h);\n                live.push_back(t);\n                h =\
    \ 0;\n                for (auto e : es) {\n                    if (e.u == a ||\
    \ e.u == b) e.u = t;\n                    if (e.v == a || e.v == b) e.v = t;\n\
    \                    if (e.u != e.v) es[h++] = e;\n                }\n       \
    \         es.resize(h);\n            }\n        }\n        for (std::size_t i\
    \ = 0; i < nodes_.size(); ++i) value[i] += cut[i];\n        return value;\n  \
    \  }\n\n    void check(int v) const {\n        if (v < 0 || v >= int(spoke_.size()))\
    \ throw std::out_of_range(\"vertex\");\n    }\n    void pull(int p) {\n      \
    \  Best x = best_[2*p], y = best_[2*p+1];\n        if (x.cost > y.cost ||\n  \
    \          (x.cost == y.cost && nodes_[x.id].leaves > nodes_[y.id].leaves)) x\
    \ = y;\n        x.cost += lazy_[p];\n        best_[p] = x;\n    }\n    void build(int\
    \ p,int l,int r,const std::vector<Wide>& value) {\n        if (l+1 == r) {\n \
    \           int id = order_[l];\n            best_[p] = {value[id],id};\n    \
    \        return;\n        }\n        int m = (l+r)/2;\n        build(2*p,l,m,value);\n\
    \        build(2*p+1,m,r,value);\n        pull(p);\n    }\n    // An unpushed\
    \ uniform shift does not change a segment's winner.\n    void add(int p,int l,int\
    \ r,int a,int b,Wide delta) {\n        if (a <= l && r <= b) {\n            best_[p].cost\
    \ += delta;\n            lazy_[p] += delta;\n            return;\n        }\n\
    \        int m = (l+r)/2;\n        if (a < m) add(2*p,l,m,a,b,delta);\n      \
    \  if (b > m) add(2*p+1,m,r,a,b,delta);\n        pull(p);\n    }\n\npublic:\n\
    \    DynamicStarCut(const std::vector<long long>& spokes,const std::vector<Edge>&\
    \ edges) {\n        if (spokes.empty()) throw std::invalid_argument(\"empty graph\"\
    );\n        constexpr auto lim = std::size_t(std::numeric_limits<int>::max());\n\
    \        if (spokes.size() > lim/8 || edges.size() > lim/2)\n            throw\
    \ std::length_error(\"graph too large\");\n        for (long long x : spokes)\
    \ if (x < 0) throw std::invalid_argument(\"negative spoke\");\n        spoke_\
    \ = spokes;\n        auto value = candidates(edges);\n        int count = int(nodes_.size());\n\
    \        std::vector<int> pending;\n        for (int i = 0; i < count; ++i) if\
    \ (nodes_[i].parent < 0) pending.push_back(i);\n        while (!pending.empty())\
    \ {\n            int head = pending.back();\n            pending.pop_back();\n\
    \            for (int v = head; v >= 0; v = nodes_[v].heavy) {\n             \
    \   nodes_[v].in = int(order_.size());\n                nodes_[v].head = head;\n\
    \                order_.push_back(v);\n                if (nodes_[v].light >=\
    \ 0) pending.push_back(nodes_[v].light);\n            }\n        }\n        best_.resize(4*count);\n\
    \        lazy_.resize(4*count);\n        build(1,0,count,value);\n    }\n\n  \
    \  void set(int v,long long weight) {\n        check(v);\n        if (weight <\
    \ 0) throw std::invalid_argument(\"negative spoke\");\n        Wide delta = weight-spoke_[v];\n\
    \        if (!delta) return;\n        spoke_[v] = weight;\n        while (v >=\
    \ 0) {\n            int head = nodes_[v].head;\n            add(1,0,int(nodes_.size()),nodes_[head].in,nodes_[v].in+1,delta);\n\
    \            v = nodes_[head].parent;\n        }\n    }\n    Wide minimum() const\
    \ { return best_[1].cost; }\n    int shore_size() const { return nodes_[best_[1].id].leaves;\
    \ }\n    // One minimum-cardinality optimum, opposite the hub. Order unspecified.\n\
    \    std::vector<int> shore() const {\n        std::vector<int> ans;\n       \
    \ ans.reserve(shore_size());\n        int l = nodes_[best_[1].id].in;\n      \
    \  for (int i = l; i < l+2*shore_size()-1; ++i)\n            if (order_[i] < int(spoke_.size()))\
    \ ans.push_back(order_[i]);\n        return ans;\n    }\n};\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/DynamicStarCut.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/graph/DynamicStarCut.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\
    \n// Undirected nonnegative graph with one extra hub. Only spokes may change.\n\
    // Static candidates via Nagamochi's minimum degree ordering (TR 2007-006, Thm\
    \ 7).\nclass DynamicStarCut {\npublic:\n    struct Edge { int u, v; long long\
    \ weight; };\n    using Wide = __int128_t;\n\nprivate:\n    struct Node {\n  \
    \      int parent = -1, heavy = -1, light = -1;\n        int leaves = 1, head\
    \ = -1, in = -1;\n    };\n    struct Best { Wide cost; int id; };\n    std::vector<long\
    \ long> spoke_;\n    std::vector<Node> nodes_;\n    std::vector<int> order_;\n\
    \    std::vector<Best> best_;\n    std::vector<Wide> lazy_;\n\n    // Indexed\
    \ heap on residual weighted degree. Only decrease-key and pop.\n    struct Peeling\
    \ {\n        std::vector<Wide> d;\n        std::vector<int> q, pos, head, next;\n\
    \        Peeling(int n,int m): d(2*n), pos(2*n), head(2*n), next(2*m) {}\n   \
    \     void place(int i,int v) { q[i] = v; pos[v] = i; }\n        void down(int\
    \ i,int v) {\n            for (int j = i*2+1; j < int(q.size()); j = i*2+1) {\n\
    \                if (j+1 < int(q.size()) && d[q[j+1]] < d[q[j]]) ++j;\n      \
    \          if (d[v] <= d[q[j]]) break;\n                place(i,q[j]);\n     \
    \           i = j;\n            }\n            place(i,v);\n        }\n      \
    \  void decrease(int v,long long w) {\n            d[v] -= w;\n            int\
    \ i = pos[v];\n            while (i && d[v] < d[q[(i-1)/2]]) {\n             \
    \   place(i,q[(i-1)/2]);\n                i = (i-1)/2;\n            }\n      \
    \      place(i,v);\n        }\n        std::pair<int,int> flat_pair(const std::vector<int>&\
    \ live,\n                                     const std::vector<Edge>& edges,\n\
    \                                     const std::vector<Wide>& cut) {\n      \
    \      q = live;\n            for (int i = 0; i < int(q.size()); ++i) {\n    \
    \            int v = q[i];\n                d[v] = cut[v];\n                pos[v]\
    \ = i;\n                head[v] = -1;\n            }\n            for (int i =\
    \ 0; i < int(edges.size()); ++i) {\n                auto [u,v,w] = edges[i];\n\
    \                next[2*i] = std::exchange(head[u],2*i);\n                next[2*i+1]\
    \ = std::exchange(head[v],2*i+1);\n            }\n            for (int i = int(q.size())/2;\
    \ i-- > 0;) down(i,q[i]);\n            while (q.size() > 2) {\n              \
    \  int x = q[0], last = q.back();\n                q.pop_back();\n           \
    \     pos[x] = -1;\n                down(0,last);\n                for (int i\
    \ = head[x]; i >= 0; i = next[i]) {\n                    auto [u,v,w] = edges[i/2];\n\
    \                    int y = i%2 ? u : v;\n                    if (pos[y] >= 0)\
    \ decrease(y,w);\n                }\n            }\n            return {q[0],q[1]};\n\
    \        }\n    };\n\n    // Every smallest optimal shore lies in one positive-edge\
    \ component.\n    // A flat pair cannot split a nonsingleton extreme shore in\
    \ the quotient.\n    std::vector<Wide> candidates(const std::vector<Edge>& edges)\
    \ {\n        const int n = int(spoke_.size());\n        std::vector<int> p(n,-1);\n\
    \        auto root = [&](int v) {\n            while (p[v] >= 0) {\n         \
    \       if (p[p[v]] >= 0) p[v] = p[p[v]];\n                v = p[v];\n       \
    \     }\n            return v;\n        };\n        std::vector<Wide> cut(2*n),\
    \ value(spoke_.begin(),spoke_.end());\n        for (auto [u,v,w] : edges) {\n\
    \            check(u); check(v);\n            if (w < 0) throw std::invalid_argument(\"\
    negative edge\");\n            if (!w || u == v) continue;\n            cut[u]\
    \ += w;\n            cut[v] += w;\n            u = root(u); v = root(v);\n   \
    \         if (u == v) continue;\n            if (p[u] > p[v]) std::swap(u,v);\n\
    \            p[u] += p[v];\n            p[v] = u;\n        }\n        std::vector<std::vector<int>>\
    \ groups(n);\n        std::vector<std::vector<Edge>> buckets(n);\n        for\
    \ (int i = 0; i < n; ++i) groups[root(i)].push_back(i);\n        for (auto e :\
    \ edges) if (e.weight && e.u != e.v)\n            buckets[root(e.u)].push_back(e);\n\
    \n        nodes_.resize(n);\n        Peeling peel(n,int(edges.size()));\n    \
    \    for (int i = 0; i < n; ++i) {\n            auto& live = groups[i];\n    \
    \        auto& es = buckets[i];\n            while (live.size() > 1) {\n     \
    \           auto [a,b] = peel.flat_pair(live,es,cut);\n                if (nodes_[a].leaves\
    \ < nodes_[b].leaves) std::swap(a,b);\n                int t = int(nodes_.size());\n\
    \                nodes_[a].parent = nodes_[b].parent = t;\n                nodes_.push_back({-1,a,b,nodes_[a].leaves+nodes_[b].leaves});\n\
    \                value.push_back(value[a]+value[b]);\n                // In the\
    \ last two-vertex graph d[a] is the weight between a,b.\n                cut[t]\
    \ = cut[a]+cut[b]-2*peel.d[a];\n                std::size_t h = 0;\n         \
    \       for (int x : live) if (x != a && x != b) live[h++] = x;\n            \
    \    live.resize(h);\n                live.push_back(t);\n                h =\
    \ 0;\n                for (auto e : es) {\n                    if (e.u == a ||\
    \ e.u == b) e.u = t;\n                    if (e.v == a || e.v == b) e.v = t;\n\
    \                    if (e.u != e.v) es[h++] = e;\n                }\n       \
    \         es.resize(h);\n            }\n        }\n        for (std::size_t i\
    \ = 0; i < nodes_.size(); ++i) value[i] += cut[i];\n        return value;\n  \
    \  }\n\n    void check(int v) const {\n        if (v < 0 || v >= int(spoke_.size()))\
    \ throw std::out_of_range(\"vertex\");\n    }\n    void pull(int p) {\n      \
    \  Best x = best_[2*p], y = best_[2*p+1];\n        if (x.cost > y.cost ||\n  \
    \          (x.cost == y.cost && nodes_[x.id].leaves > nodes_[y.id].leaves)) x\
    \ = y;\n        x.cost += lazy_[p];\n        best_[p] = x;\n    }\n    void build(int\
    \ p,int l,int r,const std::vector<Wide>& value) {\n        if (l+1 == r) {\n \
    \           int id = order_[l];\n            best_[p] = {value[id],id};\n    \
    \        return;\n        }\n        int m = (l+r)/2;\n        build(2*p,l,m,value);\n\
    \        build(2*p+1,m,r,value);\n        pull(p);\n    }\n    // An unpushed\
    \ uniform shift does not change a segment's winner.\n    void add(int p,int l,int\
    \ r,int a,int b,Wide delta) {\n        if (a <= l && r <= b) {\n            best_[p].cost\
    \ += delta;\n            lazy_[p] += delta;\n            return;\n        }\n\
    \        int m = (l+r)/2;\n        if (a < m) add(2*p,l,m,a,b,delta);\n      \
    \  if (b > m) add(2*p+1,m,r,a,b,delta);\n        pull(p);\n    }\n\npublic:\n\
    \    DynamicStarCut(const std::vector<long long>& spokes,const std::vector<Edge>&\
    \ edges) {\n        if (spokes.empty()) throw std::invalid_argument(\"empty graph\"\
    );\n        constexpr auto lim = std::size_t(std::numeric_limits<int>::max());\n\
    \        if (spokes.size() > lim/8 || edges.size() > lim/2)\n            throw\
    \ std::length_error(\"graph too large\");\n        for (long long x : spokes)\
    \ if (x < 0) throw std::invalid_argument(\"negative spoke\");\n        spoke_\
    \ = spokes;\n        auto value = candidates(edges);\n        int count = int(nodes_.size());\n\
    \        std::vector<int> pending;\n        for (int i = 0; i < count; ++i) if\
    \ (nodes_[i].parent < 0) pending.push_back(i);\n        while (!pending.empty())\
    \ {\n            int head = pending.back();\n            pending.pop_back();\n\
    \            for (int v = head; v >= 0; v = nodes_[v].heavy) {\n             \
    \   nodes_[v].in = int(order_.size());\n                nodes_[v].head = head;\n\
    \                order_.push_back(v);\n                if (nodes_[v].light >=\
    \ 0) pending.push_back(nodes_[v].light);\n            }\n        }\n        best_.resize(4*count);\n\
    \        lazy_.resize(4*count);\n        build(1,0,count,value);\n    }\n\n  \
    \  void set(int v,long long weight) {\n        check(v);\n        if (weight <\
    \ 0) throw std::invalid_argument(\"negative spoke\");\n        Wide delta = weight-spoke_[v];\n\
    \        if (!delta) return;\n        spoke_[v] = weight;\n        while (v >=\
    \ 0) {\n            int head = nodes_[v].head;\n            add(1,0,int(nodes_.size()),nodes_[head].in,nodes_[v].in+1,delta);\n\
    \            v = nodes_[head].parent;\n        }\n    }\n    Wide minimum() const\
    \ { return best_[1].cost; }\n    int shore_size() const { return nodes_[best_[1].id].leaves;\
    \ }\n    // One minimum-cardinality optimum, opposite the hub. Order unspecified.\n\
    \    std::vector<int> shore() const {\n        std::vector<int> ans;\n       \
    \ ans.reserve(shore_size());\n        int l = nodes_[best_[1].id].in;\n      \
    \  for (int i = l; i < l+2*shore_size()-1; ++i)\n            if (order_[i] < int(spoke_.size()))\
    \ ans.push_back(order_[i]);\n        return ans;\n    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/graph/DynamicStarCut.hpp
  requiredBy:
  - tests/dynamic_star_cut.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-global-minimum-cut-of-dynamic-star-augmented-graph.test.cpp
documentation_of: fast/graph/DynamicStarCut.hpp
layout: document
title: "1\u9802\u70B9\u306B\u63A5\u7D9A\u3059\u308B\u8FBA\u306E\u5BB9\u91CF\u66F4\u65B0\
  \u3068\u5927\u57DF\u6700\u5C0F\u30AB\u30C3\u30C8"
---

固定の重み付き無向グラフにハブを1頂点追加し、全頂点とハブを
スポークで結ぶ。スポークの重みだけをオンラインで置き換えながら、
追加後のグラフの全域最小カットを求める。
任意の辺を更新できる動的最小カットではない。重み0は変更・入力とも許される。

ハブを含まない側を空でない頂点集合 `S` とすると、目的値は
固定辺のカット重み `c(S)` と、`S` に属する頂点のスポーク重みの和。
元の全頂点を `S` に選ぶこともできる（ハブだけとの分割）。

## API

`#include "fast/graph/DynamicStarCut.hpp"`、型は `eez::fast::DynamicStarCut`。

- `DynamicStarCut(const std::vector<long long>& spokes, const std::vector<Edge>& edges)`:
  頂点番号は `[0,spokes.size())`。 `Edge{u,v,weight}` は固定無向辺。
  固定辺・スポークの重みは符号付き64ビット型で非負。
  平行辺を許し、固定辺の自己ループ・重み0は目的値に寄与しない。
- `set(v,w)`: 頂点 `v` のスポークの重みを非負の `w` に置換。
  過去の更新を保持する。固定辺の変更は不可。
- `minimum()`: 現在の全域最小カットの値を `Wide = __int128_t` で返す。
- `shore_size()`: 最適解のうちハブを含まない側の頂点数の最小値。
  `shore()` はそのような最適解の頂点集合を1つ返す。
  同値・同サイズの場合にどの集合を選ぶかや、返す頂点順は指定しない。
- 頂点が空、または負の重みは `std::invalid_argument`。
  範囲外の頂点番号は `std::out_of_range`。
  `n > INT_MAX/8` または `m > INT_MAX/2` は `std::length_error`。
  これらは添字の上限であり、前処理が実用的な上限はずっと小さい。

```cpp
#include "fast/graph/DynamicStarCut.hpp"
#include <cassert>
#include <vector>

int main() {
    using Cut = eez::fast::DynamicStarCut;
    Cut g({3,2},std::vector<Cut::Edge>{ {0,1,5} });
    assert(g.minimum() == 5 && g.shore_size() == 2);
    g.set(0,10);
    assert(g.minimum() == 7 && g.shore() == std::vector<int>{1});
}
```

## 候補の構成

正重みの固定辺で作る連結成分ごとに構成する。
別成分間に正の固定コストはないので、複数成分にまたがる集合の目的値は
その成分ごとの部分集合の目的値の和。各項は非負なので、
頂点数が最小の最適集合は1成分内にある。
同様に、最適集合 `S` が空でない真部分集合 `R` を含み
`c(R) <= c(S)` なら、スポークの非負性から `R` も同等以下で
より小さい。従って最小サイズの最適集合は、全ての空でない真部分集合より
固定カット重みが真に小さい集合（極端集合）である。

一方だけを含む集合 `X` ごとに、`X` 内に
`c({v}) <= c(X)` となる頂点 `v` がいるペアを *flat pair* と呼ぶ。
極端集合が2頂点以上ならこのペアを分離できない。
よってペアを縮約しても、まだ候補に現れていない極端集合は縮約グラフ上に残る。
縮約グラフの部分集合の固定カットは元グラフに持ち上げても同じ。
単一頂点になったときの元頂点集合を全て候補に保存することで、
必要な極端集合を全て含む二分森を得る（成分全体も候補）。

flat pair は現在の誘導グラフの重み付き最小次数頂点を順に削除した
最後の2頂点である。グラフの場合は次の帰納で示せる。
最初に消す頂点を `x` とし、最後の2頂点を分離する側 `X` が `x` を
含まなければ、`G-x` に対する帰納法で `X` 内から単頂点の証人 `v` を取れる。
元のグラフに戻すと `c({v})` の増分は辺 `x-v` の重みの和で、
`c(X)` の増分（`x` から `X` 全体への辺重みの和）以下。
`X` が `x` を含む場合は反対側に先の議論を適用し、
カットの対称性と `x` の次数最小性から `x` を証人にできる。
出典は Hiroshi Nagamochi,
[A Simple Extreme Subsets Algorithm for Submodular and Posi-modular Set Functions](https://www.amp.i.kyoto-u.ac.jp/tecrep/ps_file/2007/2007-006.pdf)
（技術報告 2007-006、定理7と極端集合の縮約）。

## 更新と計算量

候補を縮約森のノードとして持ち、元頂点のスポーク更新を根までの加算にする。
重軽分解で根へのパスを区間に分け、遅延セグメント木で
`(目的値, 元頂点数)` の最小を管理する。
子孫を連続区間に並べているので、`k` 頂点の証人は `2k-1` ノードを
走査して得られる。

各セグメント木ノードに加わる遅延量は、固定された分解のもとで
同じ頂点の重み差が相殺するので、更新回数に比例して増えない。
最小次数や縮約時の重み、候補値、遅延も128ビットで保持し、
上記の頂点・辺数と符号付き64ビット入力の範囲では中間値も収まる。

前処理は保守的に `O(n(n+m) log n)` 時間、`O(n+m)` 作業領域。
前処理後の保持領域は `O(n)`。`set` は `O(log² n)`、
`minimum` と `shore_size` は `O(1)`、`shore` は出力が `k` 個なら `O(k)`。

## 実測

Linux、GCC 14.2、C++20、`-O3 -mno-avx -mno-avx2`、3シードの中央値。
固定グラフを構築した後に、スポーク更新と最小値照会を組にして測定した。

| 固定グラフ | 更新数 | 前処理 | 更新＋照会 | 比較 |
| --- | ---: | ---: | ---: | --- |
| 48頂点、240辺 | 240 | 0.154 ms | 0.0331 ms | 静的 Stoer–Wagner の毎回再計算は60.7 ms、全件一致 |
| 4,000頂点、4,000辺、連結 | 200,000 | 1.23 s | 0.139 s | 抽出した時点を独立DPで確認 |
| 同規模、4連結成分 | 200,000 | 0.218 s | 0.0933 s | 同上 |
| 同規模、固定辺重みが一様な閉路 | 200,000 | 0.294 s | 0.0562 s | 専用 multiset は初期化込み0.0398 s、全件一致 |

大規模例のピークRSSは入力、全回答の保存、抽出した証人を含め約9.6 MiB。
閉路では最適値を「全スポークの和」と「固定辺重みの2倍＋最小スポーク」の
小さい方で求められる。このような形に専用解がある場合や更新が少ない場合は、
汎用の前処理は割に合わない。

Library Checker の `global_minimum_cut_of_dynamic_star_augmented_graph` の
公式生成21ケースの最小値をローカルで照合した。
最小サイズの証人や境界ケースは独立に全列挙で検証し、オンライン提出はしていない。
