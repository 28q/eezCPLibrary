---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/chordal.cpp
    title: tests/chordal.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-chordal-graph-recognition.test.cpp
    title: verify/verify-yosupo-graph/yosupo-chordal-graph-recognition.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/graph/Chordal.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/graph/Chordal.hpp
  bundledCode: "#line 2 \"fast/graph/Chordal.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/Chordal.hpp.html\n\
    #include <algorithm>\n#include <climits>\n#include <cstddef>\n#include <cstdint>\n\
    #include <numeric>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast {\n\nclass Chordal {\n    using V = std::vector<int>;\n\
    \    using Graph = std::vector<V>;\n    V order_, hole_, color_, clique_, parent_;\n\
    \    Graph bags_;\n\n    // Only used on failure. Components of the as yet unchosen\
    \ subgraph\n    // at selection time v are subtrees of a reverse union forest.\n\
    \    static V obstruction(const Graph& g, const V& seq, const V& pos) {\n    \
    \    int n = int(seq.size());\n        V dsu(n,-1), rep(n), size(n);\n       \
    \ auto find = [&](int v) {\n            while (dsu[v]>=0) {\n                if\
    \ (dsu[dsu[v]]>=0) dsu[v] = dsu[dsu[v]];\n                v = dsu[v];\n      \
    \      }\n            return v;\n        };\n        Graph child(n);\n       \
    \ for (int i=n-1; i>=0; --i) {\n            int v = seq[i], a = v;\n         \
    \   for (int w : g[v]) if (pos[w] > i) {\n                int b = find(w);\n \
    \               if (a == b) continue;\n                child[v].push_back(rep[b]);\n\
    \                if (dsu[a] > dsu[b]) std::swap(a,b);\n                dsu[a]\
    \ += dsu[b]; dsu[b] = a;\n            }\n            rep[a] = v;\n           \
    \ size[v] = -dsu[a];\n        }\n\n        // Distinct earlier neighbors of a\
    \ subtree, minus internal vertices\n        // having a later neighbor, gives\
    \ its external boundary cardinality.\n        V stack, post;\n        for (int\
    \ v=0; v<n; ++v) if (dsu[v]<0) stack.push_back(rep[v]);\n        while (!stack.empty())\
    \ {\n            int v = stack.back(); stack.pop_back();\n            post.push_back(v);\n\
    \            for (int w : child[v]) stack.push_back(w);\n        }\n        std::reverse(post.begin(),post.end());\n\
    \        V bit(n+1), last(n), inside(n+1);\n        auto add = [&](int i,int d){\
    \ for (; i<=n; i+=i&-i) bit[i]+=d; };\n        auto sum = [&](int i){ int s=0;\
    \ for (; i; i-=i&-i) s+=bit[i]; return s; };\n        int first = n;\n       \
    \ for (int i=1; i<=n; ++i) {\n            int v = post[i-1], earlier = 0;\n  \
    \          for (int w : g[v]) if (pos[w]<pos[v]) {\n                ++earlier;\n\
    \                if (last[w]) add(last[w],-1);\n                add(i,1);\n  \
    \              last[w] = i;\n            }\n            inside[i] = inside[i-1]+(earlier\
    \ < int(g[v].size()));\n            int j = i-size[v];\n            int boundary\
    \ = sum(i)-sum(j)-(inside[i]-inside[j]);\n            if (boundary > earlier)\
    \ first = std::min(first,pos[v]);\n        }\n        if (first == n) throw std::logic_error(\"\
    Chordal boundary\");\n        int p = seq[first], w = -1, u = -1;\n        V pred(n,-1),\
    \ adj(n), queue{p};\n        for (int v : g[p]) adj[v] = 1;\n        pred[p] =\
    \ p;\n        for (int i=0; i<int(queue.size()) && u<0; ++i) {\n            int\
    \ v = queue[i];\n            for (int x : g[v]) {\n                if (pos[x]<first)\
    \ {\n                    if (!adj[x]) { w = v; u = x; break; }\n             \
    \   } else if (pred[x]<0) {\n                    pred[x] = v;\n              \
    \      queue.push_back(x);\n                }\n            }\n        }\n    \
    \    if (u<0) throw std::logic_error(\"Chordal path\");\n\n        // Here u is\
    \ not adjacent to p but belongs to the clique boundary.\n        // MCS guarantees\
    \ some earlier neighbor x of p is not adjacent to w.\n        std::fill(adj.begin(),adj.end(),0);\n\
    \        for (int v : g[w]) adj[v] = 1;\n        int x = -1;\n        for (int\
    \ v : g[p]) if (pos[v]<first && !adj[v]) { x = v; break; }\n        if (x<0) throw\
    \ std::logic_error(\"Chordal witness\");\n        std::fill(adj.begin(),adj.end(),0);\n\
    \        for (int v : g[x]) adj[v] = 1;\n        V cycle{u};\n        for (int\
    \ v=w;; v=pred[v]) {\n            cycle.push_back(v);\n            if (adj[v])\
    \ break;\n        }\n        cycle.push_back(x);\n        return cycle;\n    }\n\
    \npublic:\n    struct Solution {\n        __int128_t weight = 0;\n        V ids;\n\
    \        std::vector<long long> cover; // multiplicity of each elimination clique\n\
    \    };\n\n    Chordal(int n,const std::vector<std::pair<int,int>>& edges) {\n\
    \        if (n<0) throw std::invalid_argument(\"Chordal size\");\n        if (n>INT_MAX/4)\
    \ throw std::length_error(\"Chordal size\");\n        Graph g(n);\n        for\
    \ (auto [u,v] : edges) {\n            if (u<0 || v<0 || u>=n || v>=n) throw std::out_of_range(\"\
    Chordal endpoint\");\n            if (u!=v) { g[u].push_back(v); g[v].push_back(u);\
    \ }\n        }\n        V mark(n,-1);\n        for (int v=0; v<n; ++v) {\n   \
    \         int k = 0;\n            for (int w : g[v]) if (mark[w]!=v) {\n     \
    \           mark[w] = v;\n                g[v][k++] = w;\n            }\n    \
    \        g[v].resize(k);\n        }\n        // Maximum cardinality search with\
    \ stale entries in lower buckets.\n        Graph bucket(n), children(n), bag(n);\n\
    \        V seq, degree(n), pos(n,-1), parent(n,-1);\n        int best = 0;\n \
    \       for (int i=0; i<n; ++i) bucket[0].push_back(i);\n        for (int i=0;\
    \ i<n; ++i) {\n            while (bucket[best].empty() || pos[bucket[best].back()]>=0)\
    \ {\n                if (bucket[best].empty()) --best;\n                else bucket[best].pop_back();\n\
    \            }\n            int v = bucket[best].back();\n            bucket[best].pop_back();\n\
    \            seq.push_back(v);\n            pos[v] = i;\n            bag[v].push_back(v);\n\
    \            for (int w : g[v]) {\n                if (pos[w]<0) {\n         \
    \           bucket[++degree[w]].push_back(w);\n                    best = std::max(best,degree[w]);\n\
    \                } else {\n                    bag[v].push_back(w);\n        \
    \            if (parent[v]<0 || pos[w]>pos[parent[v]]) parent[v] = w;\n      \
    \          }\n            }\n            if (parent[v]>=0) children[parent[v]].push_back(v);\n\
    \        }\n        // The earlier neighbors of v must lie in the clique of the\n\
    \        // latest such neighbor. Group by that parent for a linear check.\n \
    \       std::fill(mark.begin(),mark.end(),-1);\n        for (int p : seq) {\n\
    \            for (int x : bag[p]) mark[x] = p;\n            for (int v : children[p])\
    \ for (int x : bag[v]) if (x!=v && mark[x]!=p) {\n                hole_ = obstruction(g,seq,pos);\n\
    \                return;\n            }\n        }\n        color_.assign(n,-1);\n\
    \        std::fill(mark.begin(),mark.end(),-1);\n        int largest = -1;\n \
    \       for (int v : seq) {\n            if (largest<0 || bag[v].size()>bag[largest].size())\
    \ largest = v;\n            for (int w : bag[v]) if (w!=v) mark[color_[w]] = v;\n\
    \            int c = 0;\n            while (mark[c]==v) ++c;\n            color_[v]\
    \ = c;\n        }\n        if (largest>=0) clique_ = bag[largest];\n        order_.assign(seq.rbegin(),seq.rend());\n\
    \        parent_ = std::move(parent);\n        bags_ = std::move(bag);\n    }\n\
    \    bool chordal() const { return hole_.empty(); }\n    const V& order() const\
    \ { return order_; }\n    const V& hole() const { return hole_; }\n    const V&\
    \ color() const { return color_; }\n    const V& clique() const { return clique_;\
    \ }\n    const Graph& bags() const { return bags_; }\n    const V& parent() const\
    \ { return parent_; }\n\n    // Raise a clique price only when its first eliminated\
    \ vertex is still\n    // undercovered. In reverse, hit every positive-price clique\
    \ exactly once.\n    Solution independent(const std::vector<long long>& weights)\
    \ const {\n        if (!chordal()) throw std::logic_error(\"Chordal hole\");\n\
    \        if (weights.size()!=order_.size()) throw std::invalid_argument(\"Chordal\
    \ weights\");\n        Solution ans;\n        ans.cover.assign(weights.size(),0);\n\
    \        std::vector<__int128_t> need(weights.begin(),weights.end());\n      \
    \  for (int v : order_) if (need[v]>0) {\n            auto d = static_cast<long\
    \ long>(need[v]);\n            ans.cover[v] = d;\n            for (int w : bags_[v])\
    \ need[w]-=d;\n        }\n        std::vector<unsigned char> used(weights.size());\n\
    \        for (auto it=order_.rbegin(); it!=order_.rend(); ++it) {\n          \
    \  int v = *it;\n            if (!ans.cover[v]) continue;\n            bool hit\
    \ = false;\n            for (int w : bags_[v]) if (used[w]) { hit = true; break;\
    \ }\n            if (!hit) {\n                ans.ids.push_back(v);\n        \
    \        used[v] = 1;\n                ans.weight += weights[v];\n           \
    \ }\n        }\n        return ans;\n    }\n};\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/Chordal.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/graph/Chordal.hpp.html\n#include <algorithm>\n\
    #include <climits>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\nclass Chordal {\n    using V = std::vector<int>;\n    using Graph = std::vector<V>;\n\
    \    V order_, hole_, color_, clique_, parent_;\n    Graph bags_;\n\n    // Only\
    \ used on failure. Components of the as yet unchosen subgraph\n    // at selection\
    \ time v are subtrees of a reverse union forest.\n    static V obstruction(const\
    \ Graph& g, const V& seq, const V& pos) {\n        int n = int(seq.size());\n\
    \        V dsu(n,-1), rep(n), size(n);\n        auto find = [&](int v) {\n   \
    \         while (dsu[v]>=0) {\n                if (dsu[dsu[v]]>=0) dsu[v] = dsu[dsu[v]];\n\
    \                v = dsu[v];\n            }\n            return v;\n        };\n\
    \        Graph child(n);\n        for (int i=n-1; i>=0; --i) {\n            int\
    \ v = seq[i], a = v;\n            for (int w : g[v]) if (pos[w] > i) {\n     \
    \           int b = find(w);\n                if (a == b) continue;\n        \
    \        child[v].push_back(rep[b]);\n                if (dsu[a] > dsu[b]) std::swap(a,b);\n\
    \                dsu[a] += dsu[b]; dsu[b] = a;\n            }\n            rep[a]\
    \ = v;\n            size[v] = -dsu[a];\n        }\n\n        // Distinct earlier\
    \ neighbors of a subtree, minus internal vertices\n        // having a later neighbor,\
    \ gives its external boundary cardinality.\n        V stack, post;\n        for\
    \ (int v=0; v<n; ++v) if (dsu[v]<0) stack.push_back(rep[v]);\n        while (!stack.empty())\
    \ {\n            int v = stack.back(); stack.pop_back();\n            post.push_back(v);\n\
    \            for (int w : child[v]) stack.push_back(w);\n        }\n        std::reverse(post.begin(),post.end());\n\
    \        V bit(n+1), last(n), inside(n+1);\n        auto add = [&](int i,int d){\
    \ for (; i<=n; i+=i&-i) bit[i]+=d; };\n        auto sum = [&](int i){ int s=0;\
    \ for (; i; i-=i&-i) s+=bit[i]; return s; };\n        int first = n;\n       \
    \ for (int i=1; i<=n; ++i) {\n            int v = post[i-1], earlier = 0;\n  \
    \          for (int w : g[v]) if (pos[w]<pos[v]) {\n                ++earlier;\n\
    \                if (last[w]) add(last[w],-1);\n                add(i,1);\n  \
    \              last[w] = i;\n            }\n            inside[i] = inside[i-1]+(earlier\
    \ < int(g[v].size()));\n            int j = i-size[v];\n            int boundary\
    \ = sum(i)-sum(j)-(inside[i]-inside[j]);\n            if (boundary > earlier)\
    \ first = std::min(first,pos[v]);\n        }\n        if (first == n) throw std::logic_error(\"\
    Chordal boundary\");\n        int p = seq[first], w = -1, u = -1;\n        V pred(n,-1),\
    \ adj(n), queue{p};\n        for (int v : g[p]) adj[v] = 1;\n        pred[p] =\
    \ p;\n        for (int i=0; i<int(queue.size()) && u<0; ++i) {\n            int\
    \ v = queue[i];\n            for (int x : g[v]) {\n                if (pos[x]<first)\
    \ {\n                    if (!adj[x]) { w = v; u = x; break; }\n             \
    \   } else if (pred[x]<0) {\n                    pred[x] = v;\n              \
    \      queue.push_back(x);\n                }\n            }\n        }\n    \
    \    if (u<0) throw std::logic_error(\"Chordal path\");\n\n        // Here u is\
    \ not adjacent to p but belongs to the clique boundary.\n        // MCS guarantees\
    \ some earlier neighbor x of p is not adjacent to w.\n        std::fill(adj.begin(),adj.end(),0);\n\
    \        for (int v : g[w]) adj[v] = 1;\n        int x = -1;\n        for (int\
    \ v : g[p]) if (pos[v]<first && !adj[v]) { x = v; break; }\n        if (x<0) throw\
    \ std::logic_error(\"Chordal witness\");\n        std::fill(adj.begin(),adj.end(),0);\n\
    \        for (int v : g[x]) adj[v] = 1;\n        V cycle{u};\n        for (int\
    \ v=w;; v=pred[v]) {\n            cycle.push_back(v);\n            if (adj[v])\
    \ break;\n        }\n        cycle.push_back(x);\n        return cycle;\n    }\n\
    \npublic:\n    struct Solution {\n        __int128_t weight = 0;\n        V ids;\n\
    \        std::vector<long long> cover; // multiplicity of each elimination clique\n\
    \    };\n\n    Chordal(int n,const std::vector<std::pair<int,int>>& edges) {\n\
    \        if (n<0) throw std::invalid_argument(\"Chordal size\");\n        if (n>INT_MAX/4)\
    \ throw std::length_error(\"Chordal size\");\n        Graph g(n);\n        for\
    \ (auto [u,v] : edges) {\n            if (u<0 || v<0 || u>=n || v>=n) throw std::out_of_range(\"\
    Chordal endpoint\");\n            if (u!=v) { g[u].push_back(v); g[v].push_back(u);\
    \ }\n        }\n        V mark(n,-1);\n        for (int v=0; v<n; ++v) {\n   \
    \         int k = 0;\n            for (int w : g[v]) if (mark[w]!=v) {\n     \
    \           mark[w] = v;\n                g[v][k++] = w;\n            }\n    \
    \        g[v].resize(k);\n        }\n        // Maximum cardinality search with\
    \ stale entries in lower buckets.\n        Graph bucket(n), children(n), bag(n);\n\
    \        V seq, degree(n), pos(n,-1), parent(n,-1);\n        int best = 0;\n \
    \       for (int i=0; i<n; ++i) bucket[0].push_back(i);\n        for (int i=0;\
    \ i<n; ++i) {\n            while (bucket[best].empty() || pos[bucket[best].back()]>=0)\
    \ {\n                if (bucket[best].empty()) --best;\n                else bucket[best].pop_back();\n\
    \            }\n            int v = bucket[best].back();\n            bucket[best].pop_back();\n\
    \            seq.push_back(v);\n            pos[v] = i;\n            bag[v].push_back(v);\n\
    \            for (int w : g[v]) {\n                if (pos[w]<0) {\n         \
    \           bucket[++degree[w]].push_back(w);\n                    best = std::max(best,degree[w]);\n\
    \                } else {\n                    bag[v].push_back(w);\n        \
    \            if (parent[v]<0 || pos[w]>pos[parent[v]]) parent[v] = w;\n      \
    \          }\n            }\n            if (parent[v]>=0) children[parent[v]].push_back(v);\n\
    \        }\n        // The earlier neighbors of v must lie in the clique of the\n\
    \        // latest such neighbor. Group by that parent for a linear check.\n \
    \       std::fill(mark.begin(),mark.end(),-1);\n        for (int p : seq) {\n\
    \            for (int x : bag[p]) mark[x] = p;\n            for (int v : children[p])\
    \ for (int x : bag[v]) if (x!=v && mark[x]!=p) {\n                hole_ = obstruction(g,seq,pos);\n\
    \                return;\n            }\n        }\n        color_.assign(n,-1);\n\
    \        std::fill(mark.begin(),mark.end(),-1);\n        int largest = -1;\n \
    \       for (int v : seq) {\n            if (largest<0 || bag[v].size()>bag[largest].size())\
    \ largest = v;\n            for (int w : bag[v]) if (w!=v) mark[color_[w]] = v;\n\
    \            int c = 0;\n            while (mark[c]==v) ++c;\n            color_[v]\
    \ = c;\n        }\n        if (largest>=0) clique_ = bag[largest];\n        order_.assign(seq.rbegin(),seq.rend());\n\
    \        parent_ = std::move(parent);\n        bags_ = std::move(bag);\n    }\n\
    \    bool chordal() const { return hole_.empty(); }\n    const V& order() const\
    \ { return order_; }\n    const V& hole() const { return hole_; }\n    const V&\
    \ color() const { return color_; }\n    const V& clique() const { return clique_;\
    \ }\n    const Graph& bags() const { return bags_; }\n    const V& parent() const\
    \ { return parent_; }\n\n    // Raise a clique price only when its first eliminated\
    \ vertex is still\n    // undercovered. In reverse, hit every positive-price clique\
    \ exactly once.\n    Solution independent(const std::vector<long long>& weights)\
    \ const {\n        if (!chordal()) throw std::logic_error(\"Chordal hole\");\n\
    \        if (weights.size()!=order_.size()) throw std::invalid_argument(\"Chordal\
    \ weights\");\n        Solution ans;\n        ans.cover.assign(weights.size(),0);\n\
    \        std::vector<__int128_t> need(weights.begin(),weights.end());\n      \
    \  for (int v : order_) if (need[v]>0) {\n            auto d = static_cast<long\
    \ long>(need[v]);\n            ans.cover[v] = d;\n            for (int w : bags_[v])\
    \ need[w]-=d;\n        }\n        std::vector<unsigned char> used(weights.size());\n\
    \        for (auto it=order_.rbegin(); it!=order_.rend(); ++it) {\n          \
    \  int v = *it;\n            if (!ans.cover[v]) continue;\n            bool hit\
    \ = false;\n            for (int w : bags_[v]) if (used[w]) { hit = true; break;\
    \ }\n            if (!hit) {\n                ans.ids.push_back(v);\n        \
    \        used[v] = 1;\n                ans.weight += weights[v];\n           \
    \ }\n        }\n        return ans;\n    }\n};\n\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/graph/Chordal.hpp
  requiredBy:
  - tests/chordal.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-chordal-graph-recognition.test.cpp
documentation_of: fast/graph/Chordal.hpp
layout: document
title: "\u5F26\u30B0\u30E9\u30D5\u306E\u5224\u5B9A\u30FB\u5F69\u8272\u30FB\u6700\u5927\
  \u30AF\u30EA\u30FC\u30AF\u30FB\u6700\u5927\u91CD\u307F\u72EC\u7ACB\u96C6\u5408"
---

長さ 4 以上の誘導閉路（hole）を持たない無向グラフを弦グラフという。弦グラフなら完全消去順・最小彩色・最大クリークを返し、重みを変えた独立集合の照会にも使える。弦グラフでない場合は反例の誘導閉路を返す。

## API

`eez::fast::Chordal(n,edges)`。頂点は 0-index。ループを無視し、平行辺を一つにまとめた単純グラフとして扱う。

- `chordal()`: 弦グラフなら true（空グラフを含む）。
- `order()`: 完全消去順（どの頂点も、その頂点より後の隣接頂点がクリーク）。`bags()[v]` は頂点 $$v$$ 自身と後ろの隣接頂点のクリーク。添字は元の頂点 ID。`parent()[v]` は後ろで最も近い隣接頂点、なければ −1。
- `color()`: 最小彩色の各頂点の色（0-index）。`clique()`: 最大クリークの頂点列。消去順・クリーク・彩色に辞書順最小の保証はない。
- `hole()`: 弦グラフでないときの誘導閉路を巡回順で返す（先頭を末尾に繰り返さない）。弦グラフでないとき、消去順・バッグ・親・彩色・クリークは空。
- `independent(weights)`: 弦グラフ上で符号付き 64 bit の頂点重み和を最大にする。空集合可。返却値の `ids` は選んだ頂点、`weight` は符号付き 128 bit の重み和。`cover[v]` は $$v$$ の消去クリークの非負整数価格（符号付き 64 bit）。各頂点を含む消去クリークの価格和がその頂点重み以上で、全価格の和が最適重みに等しい。元のグラフや以前の照会は変更しない。

負の頂点数・重み長の不一致は `std::invalid_argument`、範囲外の端点は `std::out_of_range`、$$n>\texttt{INT_MAX/4}$$ は `std::length_error`。弦グラフでない場合の `independent` は `std::logic_error`。

```cpp
#include "fast/graph/Chordal.hpp"
#include <cassert>
int main(){
    eez::fast::Chordal g(4, { {0,1},{0,2},{1,2},{2,3} });
    assert(g.chordal() && g.clique().size()==3);
    auto ans=g.independent({2,4,5,3});
    assert(ans.weight==7);
    assert(ans.ids.size()==2);
}
```

## 仕組みと計算量

最大濃度探索（MCS）では、選択済みの隣接頂点数が最大の未選択頂点を選ぶ。バケットに候補を追加し、すでに選んだ古い項目は捨てる。後ろから選択順を読むと弦グラフでの完全消去順になる。消去クリークの隣接点が、その最も近い後続頂点の消去クリークにすべて入るかを親ごとにまとめて確認する。MCS 順の貪欲彩色では、既に彩色した隣接点がクリークなので、最大クリークサイズと同じ色数で足りる。

誘導閉路を構成するときは、未選択連結成分の「選択済みの隣接頂点集合」を境界と呼ぶ。選ぶ頂点 $$p$$ が自成分の境界すべてに隣接する限り、選択後の各子成分の境界は前の境界に $$p$$ を足した集合の部分集合なので、クリーク性が保たれる。初めて境界の一部に隣接しない $$p$$ を求めれば、その時点の境界はクリーク。これを逆順 DSU の併合森、後行順の区間内の異なる頂点数を数える Fenwick 木で探す（区間内にある頂点自身を除く）。

未選択成分内で $$p$$ から BFS し、$$p$$ に隣接しない境界頂点 $$u$$ に触れる最短の頂点 $$w$$ を探す。MCS により $$w$$ の選択済み隣接数は $$p$$ 以下で、$$w$$ は $$u$$ に隣接する。したがって $$p$$ の選択済み隣接点に $$w$$ と辺を持たない $$x$$ がある。$$u,x$$ は境界クリーク内なので隣接。BFS 路を $$w$$ から戻り最初の $$x$$ の隣接点で止めると、$$u,w,\ldots,x,u$$ は長さ 4 以上の誘導閉路になる。BFS の最短性により経路の内部に余分な辺がなく、$$u,x$$ と途中の頂点を結ぶ余分な辺も探索・停止条件から存在しない。

重み付き独立集合には、各消去クリークを単位にした被覆価格を使う。消去順に見て、価格合計が重みに足りない頂点 $$v$$ に出会ったら、その不足分を $$v$$ のクリークの価格にする。その後のクリークは $$v$$ を含まないので、正価格を置いた頂点自身の被覆量はそこで重みに一致する。逆順で正価格のクリークを見て、まだ選択頂点が含まれなければそのクリークの代表を選ぶ。後ろの隣接頂点は全てこのクリークに入るから独立性を保ち、各正価格クリークはちょうど一つ選択点を含む。したがって選択重み和とクリーク全価格が一致する。単一価格は正重みの不足量以下、差分や総和の絶対値は $$O(n\cdot 2^{63})$$ であり 128 bit に収まる。

入力辺数を $$m$$ として、弦グラフの場合の構築と 1 回の独立集合照会は $$O(n+m)$$。非弦グラフの場合は誘導閉路の構成込みで $$O((n+m)\log n)$$。いずれもメモリ $$O(n+m)$$。

## 実測と verify

Linux / GCC / C++20 `-O3 -mno-avx -mno-avx2`、3 試行中央値。20 頂点の 4-tree、8 種の符号付き重みでは、構築 0.0152 ms＋照会 0.0182 ms、厳密部分集合 DP 56.3 ms。10 万頂点・約 40 万辺の 4-tree、12 照会では 0.132 秒＋0.0893 秒。20 万頂点・約 160 万辺の 8-tree、6 照会では 0.473 秒＋0.139 秒、独立検証込み約 87 MiB。全ての照会で独立集合と被覆価格を照合した。20 万頂点の一本道、12 照会では本実装の構築 57.1 ms＋照会 41.6 ms に対し専用走査 DP 3.89 ms。制約が分かる場合は専用法が有利。

20 万頂点の誘導閉路は 0.125 秒、20 万頂点の先頭に埋めた 4 頂点の誘導閉路は 0.0818 秒で返した。[Library Checker: Chordal Graph Recognition](https://judge.yosupo.jp/problem/chordal_graph_recognition) の公式 22 ケースをローカルで照合（完全消去順または誘導閉路）。重み付き独立集合・被覆価格・彩色・最大クリークは独立テストで確認する。
