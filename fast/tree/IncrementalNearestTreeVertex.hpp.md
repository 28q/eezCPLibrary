---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/tree/LinearVertexDecomposition.hpp
    title: "\u90E8\u5206\u6728\u30B5\u30A4\u30BA\u306E XOR \u306B\u3088\u308B\u7DDA\
      \u5F62\u6642\u9593\u306E\u9802\u70B9\u5206\u89E3"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/linear_vertex_decomposition.cpp
    title: tests/linear_vertex_decomposition.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/tree/IncrementalNearestTreeVertex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/tree/IncrementalNearestTreeVertex.hpp
  bundledCode: "#line 2 \"fast/tree/IncrementalNearestTreeVertex.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/tree/IncrementalNearestTreeVertex.hpp.html\n\
    #line 2 \"fast/tree/LinearVertexDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/tree/LinearVertexDecomposition.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\
    \nnamespace vertex_decomposition_detail {\n// A preorder with contiguous subtrees,\
    \ shared with the constant-time LCA index.\nstruct Forest {\n    std::vector<int>\
    \ parent, order;\n    Forest(int n, std::span<const std::pair<int,int>> edges)\
    \ {\n        if (n < 0 || edges.size() > std::size_t(n ? n-1 : 0))\n         \
    \   throw std::invalid_argument(\"expected a forest\");\n        std::vector<std::vector<int>>\
    \ g(n);\n        for (auto [u,v] : edges) {\n            if (u < 0 || v < 0 ||\
    \ u >= n || v >= n)\n                throw std::out_of_range(\"forest endpoint\"\
    );\n            g[u].push_back(v);\n            g[v].push_back(u);\n        }\n\
    \        parent.assign(n,-2);\n        order.reserve(n);\n        std::vector<int>\
    \ stack;\n        for (int r=0; r<n; ++r) if (parent[r] == -2) {\n           \
    \ stack.push_back(r);\n            parent[r] = -1;\n            while (!stack.empty())\
    \ {\n                int u = stack.back();\n                stack.pop_back();\n\
    \                order.push_back(u);\n                for (int v : g[u]) if (v\
    \ != parent[u]) {\n                    if (parent[v] != -2) throw std::invalid_argument(\"\
    cycle in forest\");\n                    parent[v] = u;\n                    stack.push_back(v);\n\
    \                }\n            }\n        }\n    }\n};\n\n// https://www.luogu.com.cn/article/2mnmg3kj\n\
    struct Ranking {\n    std::vector<int> up, key;\n\nprivate:\n\n    // Merge the\
    \ two upward paths, leaving the untouched tail in place.\n    void link(int x,\
    \ int y) {\n        int first;\n        int* tail = &first;\n        while (x\
    \ != -1 && y != -1) {\n            if (key[x] > key[y]) std::swap(x,y);\n    \
    \        *tail = x;\n            tail = &up[x];\n            x = *tail;\n    \
    \    }\n        *tail = (x == -1 ? y : x);\n    }\n\npublic:\n    explicit Ranking(const\
    \ Forest& f) : up(f.order.size(),-1), key(f.order.size()) {\n        std::vector<int>\
    \ size(f.order.size(),1);\n        for (auto it=f.order.rbegin(); it!=f.order.rend();\
    \ ++it) {\n            int u=*it, p=f.parent[u];\n            key[u] ^= size[u];\n\
    \            if (p != -1) {\n                size[p] += size[u];\n           \
    \     key[p] ^= size[u];\n            }\n        }\n        // Priorities are\
    \ fixed before any edge is added.\n        for (int v : f.order) if (f.parent[v]\
    \ != -1) link(v,f.parent[v]);\n    }\n};\n} // namespace vertex_decomposition_detail\n\
    \n// Vertex ranking by subtree-size carries. The separators need not be centroids.\n\
    class LinearVertexDecomposition {\n    vertex_decomposition_detail::Ranking rank_;\n\
    \    std::vector<int> roots_;\n    std::vector<std::vector<int>> children_;\n\n\
    public:\n    LinearVertexDecomposition(int n, std::span<const std::pair<int,int>>\
    \ edges)\n        : rank_(vertex_decomposition_detail::Forest(n,edges)), children_(n)\
    \ {\n        for (int v=0; v<n; ++v) {\n            if (parent(v) == -1) roots_.push_back(v);\n\
    \            else children_[parent(v)].push_back(v);\n        }\n    }\n\n   \
    \ int size() const { return int(rank_.up.size()); }\n    int parent(int v) const\
    \ { return rank_.up.at(v); }\n    int priority(int v) const { return rank_.key.at(v);\
    \ }\n    int level(int v) const { return std::bit_width(unsigned(priority(v)))-1;\
    \ }\n    int get_root() const { return roots_.empty() ? -1 : roots_.front(); }\n\
    \    const std::vector<int>& roots() const { return roots_; }\n    const std::vector<std::vector<int>>&\
    \ get() const { return children_; }\n};\n\n} // namespace eez::fast\n#line 4 \"\
    fast/tree/IncrementalNearestTreeVertex.hpp\"\n#include <cstdint>\n#include <optional>\n\
    \nnamespace eez::fast {\n\nclass IncrementalNearestTreeVertex {\npublic:\n   \
    \ struct Hit { int vertex; std::int64_t distance; };\n\nprivate:\n    using Forest\
    \ = vertex_decomposition_detail::Forest;\n    // Schieber-Vishkin LCA on the original\
    \ forest. Each strip consists of\n    // vertices with the same inlabel. Only\
    \ same-component pairs are queried.\n    std::vector<int> parent_, depth_, head_,\
    \ up_;\n    std::vector<unsigned> label_, mask_;\n    std::vector<std::pair<int,int>>\
    \ best_;\n    std::vector<bool> active_;\n\n    static unsigned low(unsigned x)\
    \ { return x & -x; }\n\n    // The first vertex of the common strip encountered\
    \ when climbing from v.\n    int enter(int v, unsigned strip) const {\n      \
    \  if (low(label_[v]) == strip) return v;\n        unsigned child = std::bit_floor(mask_[v]\
    \ & (strip-1));\n        unsigned id = (label_[v] & -(child << 1)) | child;\n\
    \        return parent_[head_[id]];\n    }\n    int distance(int u, int v) const\
    \ {\n        unsigned split = std::bit_floor(label_[u] ^ label_[v]);\n       \
    \ unsigned strip = low(mask_[u] & mask_[v] & (split ? -split : ~0u));\n      \
    \  int a = enter(u,strip), b = enter(v,strip);\n        int d = std::min(depth_[a],depth_[b]);\n\
    \        return (depth_[u]-d) + (depth_[v]-d);\n    }\n\n    explicit IncrementalNearestTreeVertex(Forest\
    \ f)\n        : depth_(f.order.size()), head_(f.order.size()+1),\n          label_(f.order.size()),\
    \ mask_(f.order.size()),\n          best_(f.order.size(),{int(f.order.size()),-1}),\
    \ active_(f.order.size()) {\n        up_ = vertex_decomposition_detail::Ranking(f).up;\n\
    \        parent_ = std::move(f.parent);\n        unsigned timer = 0;\n       \
    \ for (int v : f.order) label_[v] = ++timer;\n        // In each subtree select\
    \ the preorder number with largest lowbit.\n        for (auto it=f.order.rbegin();\
    \ it!=f.order.rend(); ++it) {\n            int v=*it, p=parent_[v];\n        \
    \    head_[label_[v]] = v;\n            if (p != -1 && low(label_[v]) > low(label_[p]))\
    \ label_[p] = label_[v];\n        }\n        for (int v : f.order) {\n       \
    \     int p = parent_[v];\n            if (p != -1) {\n                depth_[v]\
    \ = depth_[p]+1;\n                mask_[v] = mask_[p];\n            }\n      \
    \      mask_[v] |= low(label_[v]);\n        }\n    }\n\npublic:\n    IncrementalNearestTreeVertex(int\
    \ n, std::span<const std::pair<int,int>> edges)\n        : IncrementalNearestTreeVertex(Forest(n,edges))\
    \ {}\n\n    bool active(int v) const { return active_.at(v); }\n    bool activate(int\
    \ v) {\n        if (active(v)) return false;\n        active_[v] = true;\n   \
    \     for (int c=v; c!=-1; c=up_[c])\n            best_[c] = std::min(best_[c],std::pair{distance(v,c),v});\n\
    \        return true;\n    }\n    std::optional<Hit> nearest(int v) const {\n\
    \        if (active(v)) return Hit{v,0};\n        std::optional<Hit> ans;\n  \
    \      for (int c=v; c!=-1; c=up_[c]) {\n            auto [d,w] = best_[c];\n\
    \            if (w == -1) continue;\n            std::int64_t cost = std::int64_t(d)\
    \ + distance(v,c);\n            if (!ans || cost < ans->distance || (cost == ans->distance\
    \ && w < ans->vertex))\n                ans = Hit{w,cost};\n        }\n      \
    \  return ans;\n    }\n};\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/tree/IncrementalNearestTreeVertex.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/tree/IncrementalNearestTreeVertex.hpp.html\n\
    #include \"LinearVertexDecomposition.hpp\"\n#include <cstdint>\n#include <optional>\n\
    \nnamespace eez::fast {\n\nclass IncrementalNearestTreeVertex {\npublic:\n   \
    \ struct Hit { int vertex; std::int64_t distance; };\n\nprivate:\n    using Forest\
    \ = vertex_decomposition_detail::Forest;\n    // Schieber-Vishkin LCA on the original\
    \ forest. Each strip consists of\n    // vertices with the same inlabel. Only\
    \ same-component pairs are queried.\n    std::vector<int> parent_, depth_, head_,\
    \ up_;\n    std::vector<unsigned> label_, mask_;\n    std::vector<std::pair<int,int>>\
    \ best_;\n    std::vector<bool> active_;\n\n    static unsigned low(unsigned x)\
    \ { return x & -x; }\n\n    // The first vertex of the common strip encountered\
    \ when climbing from v.\n    int enter(int v, unsigned strip) const {\n      \
    \  if (low(label_[v]) == strip) return v;\n        unsigned child = std::bit_floor(mask_[v]\
    \ & (strip-1));\n        unsigned id = (label_[v] & -(child << 1)) | child;\n\
    \        return parent_[head_[id]];\n    }\n    int distance(int u, int v) const\
    \ {\n        unsigned split = std::bit_floor(label_[u] ^ label_[v]);\n       \
    \ unsigned strip = low(mask_[u] & mask_[v] & (split ? -split : ~0u));\n      \
    \  int a = enter(u,strip), b = enter(v,strip);\n        int d = std::min(depth_[a],depth_[b]);\n\
    \        return (depth_[u]-d) + (depth_[v]-d);\n    }\n\n    explicit IncrementalNearestTreeVertex(Forest\
    \ f)\n        : depth_(f.order.size()), head_(f.order.size()+1),\n          label_(f.order.size()),\
    \ mask_(f.order.size()),\n          best_(f.order.size(),{int(f.order.size()),-1}),\
    \ active_(f.order.size()) {\n        up_ = vertex_decomposition_detail::Ranking(f).up;\n\
    \        parent_ = std::move(f.parent);\n        unsigned timer = 0;\n       \
    \ for (int v : f.order) label_[v] = ++timer;\n        // In each subtree select\
    \ the preorder number with largest lowbit.\n        for (auto it=f.order.rbegin();\
    \ it!=f.order.rend(); ++it) {\n            int v=*it, p=parent_[v];\n        \
    \    head_[label_[v]] = v;\n            if (p != -1 && low(label_[v]) > low(label_[p]))\
    \ label_[p] = label_[v];\n        }\n        for (int v : f.order) {\n       \
    \     int p = parent_[v];\n            if (p != -1) {\n                depth_[v]\
    \ = depth_[p]+1;\n                mask_[v] = mask_[p];\n            }\n      \
    \      mask_[v] |= low(label_[v]);\n        }\n    }\n\npublic:\n    IncrementalNearestTreeVertex(int\
    \ n, std::span<const std::pair<int,int>> edges)\n        : IncrementalNearestTreeVertex(Forest(n,edges))\
    \ {}\n\n    bool active(int v) const { return active_.at(v); }\n    bool activate(int\
    \ v) {\n        if (active(v)) return false;\n        active_[v] = true;\n   \
    \     for (int c=v; c!=-1; c=up_[c])\n            best_[c] = std::min(best_[c],std::pair{distance(v,c),v});\n\
    \        return true;\n    }\n    std::optional<Hit> nearest(int v) const {\n\
    \        if (active(v)) return Hit{v,0};\n        std::optional<Hit> ans;\n  \
    \      for (int c=v; c!=-1; c=up_[c]) {\n            auto [d,w] = best_[c];\n\
    \            if (w == -1) continue;\n            std::int64_t cost = std::int64_t(d)\
    \ + distance(v,c);\n            if (!ans || cost < ans->distance || (cost == ans->distance\
    \ && w < ans->vertex))\n                ans = Hit{w,cost};\n        }\n      \
    \  return ans;\n    }\n};\n\n} // namespace eez::fast\n"
  dependsOn:
  - fast/tree/LinearVertexDecomposition.hpp
  isVerificationFile: false
  path: fast/tree/IncrementalNearestTreeVertex.hpp
  requiredBy:
  - tests/linear_vertex_decomposition.cpp
  timestamp: '2026-12-30 14:00:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/tree/IncrementalNearestTreeVertex.hpp
layout: document
title: "\u68EE\u3067\u306E\u9802\u70B9\u306E\u6709\u52B9\u5316\u3068\u6700\u5BC4\u308A\
  \u6709\u52B9\u9802\u70B9\u306E\u691C\u7D22\uFF08\u8FFD\u52A0\u306E\u307F\uFF09"
---

辺重みなしの無向森で頂点に色を付けながら、指定頂点から最も近い色付き頂点と距離を求める。
同距離なら頂点番号が小さい方を返す。色の解除も必要なら [NearestActiveTreeVertex](https://28q.github.io/eezCPLibrary/daily/tree/NearestActiveTreeVertex.hpp.html) を使う。

## 使い方

```cpp
#include "fast/tree/IncrementalNearestTreeVertex.hpp"
#include <cassert>

int main() {
    std::vector<std::pair<int,int>> edges{ {0,1}, {1,2}, {1,3} };
    eez::fast::IncrementalNearestTreeVertex t(5,edges);
    t.activate(2);
    t.activate(0);
    auto p=t.nearest(3);
    assert(p && p->vertex==0 && p->distance==2);
    assert(!t.nearest(4)); // 孤立点
}
```

## API と計算量

頂点は 0 始まり。初期状態ではすべて無効。構築後に辺は変更できない。

| 操作 | 内容 | 最悪時間 |
| --- | --- | --- |
| `IncrementalNearestTreeVertex(n, edges)` | 頂点数と無向辺の端点対から構築 | $O(N)$ |
| `activate(v)` | 有効化できたら true、すでに有効なら false | $O(\log N)$ |
| `active(v)` | 有効かどうかを返す | $O(1)$ |
| `nearest(v)` | 同じ木の最寄りの有効頂点を `std::optional<Hit>` で返す | $O(\log N)$ |

領域は $O(N)$。重複した有効化は $O(1)$。
`Hit` の `vertex` は頂点番号、`distance` は辺数。同じ木に有効頂点がなければ `std::nullopt`。
空の森も構築できる。負の頂点数・辺数過多・閉路（自己ループ、平行辺を含む）は
`std::invalid_argument`、範囲外の頂点番号は `std::out_of_range`。

## 仕組み

[線形時間の頂点分解](https://28q.github.io/eezCPLibrary/fast/tree/LinearVertexDecomposition.hpp.html) を使う。各中心 $c$ には分解木の部分木に含まれる
有効頂点 $w$ のうち、$(d(c,w),w)$ が辞書順最小のものを記録する。
有効化では自分から分解木の根までこの最小値を更新する。
照会では同じく祖先をたどり、$(d(v,c)+d(c,w),w)$ の辞書順最小を取る。

候補の距離は三角不等式から実際の距離以上になる。最寄りの有効頂点を $w$ とすれば、
分解木での $v,w$ の LCA は元のパス上にあるので、この中心では最適値を達成できる。
距離の計算には元の森の DFS 順を使う Schieber–Vishkin 法を用いる。
部分木内で最下位の 1 の位置が最大の DFS 番号をラベルとし、同じラベルを持つ祖先の鎖をまとめる。
根までの鎖をビット集合で記録して LCA を $O(1)$ で求めるため、祖先ごとの距離表は不要。
