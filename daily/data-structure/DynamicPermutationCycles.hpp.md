---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_ordered_query_structures.cpp
    title: tests/daily_ordered_query_structures.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicPermutationCycles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicPermutationCycles.hpp
  bundledCode: "#line 2 \"daily/data-structure/DynamicPermutationCycles.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicPermutationCycles.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass DynamicPermutationCycles\
    \ {\n    static constexpr int nil = -1;\n    struct Node { std::uint64_t priority;\
    \ int left = nil, right = nil, parent = nil, size = 1; };\n    std::vector<Node>\
    \ nodes_;\n    int count_ = 0;\n    int len(int u) const { return u == nil ? 0\
    \ : nodes_[u].size; }\n    void root(int u) { if (u != nil) nodes_[u].parent =\
    \ nil; }\n    void pull(int u) {\n        auto& a = nodes_[u];\n        a.size\
    \ = 1 + len(a.left) + len(a.right);\n        if (a.left != nil) nodes_[a.left].parent\
    \ = u;\n        if (a.right != nil) nodes_[a.right].parent = u;\n    }\n    int\
    \ merge(int a,int b) {\n        if (a == nil || b == nil) { int u = a == nil ?\
    \ b : a; root(u); return u; }\n        if (nodes_[a].priority < nodes_[b].priority)\
    \ {\n            nodes_[a].right = merge(nodes_[a].right,b);\n            pull(a);\
    \ root(a); return a;\n        }\n        nodes_[b].left = merge(a,nodes_[b].left);\n\
    \        pull(b); root(b); return b;\n    }\n    std::pair<int,int> split(int\
    \ u,int k) {\n        if (u == nil) return {nil,nil};\n        int before = len(nodes_[u].left);\n\
    \        if (k <= before) {\n            auto [a,b] = split(nodes_[u].left,k);\n\
    \            nodes_[u].left = b; pull(u); root(u);\n            return {a,u};\n\
    \        }\n        auto [a,b] = split(nodes_[u].right,k-before-1);\n        nodes_[u].right\
    \ = a; pull(u); root(u);\n        return {u,b};\n    }\n    std::pair<int,int>\
    \ root_rank(int u) const {\n        int rank = len(nodes_[u].left);\n        while\
    \ (nodes_[u].parent != nil) {\n            const int p = nodes_[u].parent;\n \
    \           if (nodes_[p].right == u) rank += 1 + len(nodes_[p].left);\n     \
    \       u = p;\n        }\n        return {u,rank};\n    }\n    int rotate_after(int\
    \ tree,int rank) {\n        auto [left,right] = split(tree,rank+1);\n        return\
    \ merge(right,left);\n    }\n    int select(int u,int i) const {\n        while\
    \ (true) {\n            int l = nodes_[u].left, before = len(l);\n           \
    \ if (i == before) return u;\n            if (i < before) u = l;\n           \
    \ else { i -= before+1; u = nodes_[u].right; }\n        }\n    }\n    void vertex(int\
    \ x) const {\n        if (x < 0 || static_cast<std::size_t>(x) >= nodes_.size())\n\
    \            throw std::out_of_range(\"DynamicPermutationCycles vertex\");\n \
    \   }\n    static std::uint64_t mix(std::uint64_t x) {\n        x = (x^(x>>30))*0xbf58476d1ce4e5b9ULL;\n\
    \        x = (x^(x>>27))*0x94d049bb133111ebULL;\n        return x^(x>>31);\n \
    \   }\n\npublic:\n    explicit DynamicPermutationCycles(const std::vector<int>&\
    \ permutation,\n                                      std::uint64_t seed = 0x1629a557baf0a63dULL)\
    \ {\n        if (permutation.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"DynamicPermutationCycles size\");\n   \
    \     std::vector<bool> seen(permutation.size());\n        for (int x : permutation)\
    \ {\n            if (x < 0 || static_cast<std::size_t>(x) >= seen.size() || seen[x])\n\
    \                throw std::invalid_argument(\"DynamicPermutationCycles invalid\
    \ permutation\");\n            seen[x] = true;\n        }\n        nodes_.reserve(permutation.size());\n\
    \        for (std::size_t i = 0; i < permutation.size(); ++i)\n            nodes_.push_back({mix(seed\
    \ += 0x9e3779b97f4a7c15ULL)});\n        seen.assign(seen.size(),false);\n    \
    \    for (int i = 0; i < static_cast<int>(permutation.size()); ++i) if (!seen[i])\
    \ {\n            ++count_;\n            int tree = nil, u = i;\n            do\
    \ {\n                seen[u] = true; tree = merge(tree,u); u = permutation[u];\n\
    \            } while (u != i);\n        }\n    }\n    int cycle_count() const\
    \ { return count_; }\n    int cycle_size(int u) const { vertex(u); return len(root_rank(u).first);\
    \ }\n    bool same_cycle(int u,int v) const { vertex(u); vertex(v); return root_rank(u).first\
    \ == root_rank(v).first; }\n    int successor(int u,std::uint64_t k = 1) const\
    \ {\n        vertex(u);\n        auto [t,r] = root_rank(u);\n        return select(t,static_cast<int>((std::uint64_t(r)\
    \ + k % std::uint64_t(len(t))) % std::uint64_t(len(t))));\n    }\n    void swap_successors(int\
    \ u,int v) {\n        vertex(u); vertex(v);\n        if (u == v) return;\n   \
    \     auto [a,i] = root_rank(u);\n        auto [b,j] = root_rank(v);\n       \
    \ a = rotate_after(a,i);\n        if (root_rank(v).first == a) {\n           \
    \ split(a,root_rank(v).second+1); ++count_;\n        } else {\n            merge(a,rotate_after(b,j));\
    \ --count_;\n        }\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/DynamicPermutationCycles.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/data-structure/DynamicPermutationCycles.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass DynamicPermutationCycles\
    \ {\n    static constexpr int nil = -1;\n    struct Node { std::uint64_t priority;\
    \ int left = nil, right = nil, parent = nil, size = 1; };\n    std::vector<Node>\
    \ nodes_;\n    int count_ = 0;\n    int len(int u) const { return u == nil ? 0\
    \ : nodes_[u].size; }\n    void root(int u) { if (u != nil) nodes_[u].parent =\
    \ nil; }\n    void pull(int u) {\n        auto& a = nodes_[u];\n        a.size\
    \ = 1 + len(a.left) + len(a.right);\n        if (a.left != nil) nodes_[a.left].parent\
    \ = u;\n        if (a.right != nil) nodes_[a.right].parent = u;\n    }\n    int\
    \ merge(int a,int b) {\n        if (a == nil || b == nil) { int u = a == nil ?\
    \ b : a; root(u); return u; }\n        if (nodes_[a].priority < nodes_[b].priority)\
    \ {\n            nodes_[a].right = merge(nodes_[a].right,b);\n            pull(a);\
    \ root(a); return a;\n        }\n        nodes_[b].left = merge(a,nodes_[b].left);\n\
    \        pull(b); root(b); return b;\n    }\n    std::pair<int,int> split(int\
    \ u,int k) {\n        if (u == nil) return {nil,nil};\n        int before = len(nodes_[u].left);\n\
    \        if (k <= before) {\n            auto [a,b] = split(nodes_[u].left,k);\n\
    \            nodes_[u].left = b; pull(u); root(u);\n            return {a,u};\n\
    \        }\n        auto [a,b] = split(nodes_[u].right,k-before-1);\n        nodes_[u].right\
    \ = a; pull(u); root(u);\n        return {u,b};\n    }\n    std::pair<int,int>\
    \ root_rank(int u) const {\n        int rank = len(nodes_[u].left);\n        while\
    \ (nodes_[u].parent != nil) {\n            const int p = nodes_[u].parent;\n \
    \           if (nodes_[p].right == u) rank += 1 + len(nodes_[p].left);\n     \
    \       u = p;\n        }\n        return {u,rank};\n    }\n    int rotate_after(int\
    \ tree,int rank) {\n        auto [left,right] = split(tree,rank+1);\n        return\
    \ merge(right,left);\n    }\n    int select(int u,int i) const {\n        while\
    \ (true) {\n            int l = nodes_[u].left, before = len(l);\n           \
    \ if (i == before) return u;\n            if (i < before) u = l;\n           \
    \ else { i -= before+1; u = nodes_[u].right; }\n        }\n    }\n    void vertex(int\
    \ x) const {\n        if (x < 0 || static_cast<std::size_t>(x) >= nodes_.size())\n\
    \            throw std::out_of_range(\"DynamicPermutationCycles vertex\");\n \
    \   }\n    static std::uint64_t mix(std::uint64_t x) {\n        x = (x^(x>>30))*0xbf58476d1ce4e5b9ULL;\n\
    \        x = (x^(x>>27))*0x94d049bb133111ebULL;\n        return x^(x>>31);\n \
    \   }\n\npublic:\n    explicit DynamicPermutationCycles(const std::vector<int>&\
    \ permutation,\n                                      std::uint64_t seed = 0x1629a557baf0a63dULL)\
    \ {\n        if (permutation.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"DynamicPermutationCycles size\");\n   \
    \     std::vector<bool> seen(permutation.size());\n        for (int x : permutation)\
    \ {\n            if (x < 0 || static_cast<std::size_t>(x) >= seen.size() || seen[x])\n\
    \                throw std::invalid_argument(\"DynamicPermutationCycles invalid\
    \ permutation\");\n            seen[x] = true;\n        }\n        nodes_.reserve(permutation.size());\n\
    \        for (std::size_t i = 0; i < permutation.size(); ++i)\n            nodes_.push_back({mix(seed\
    \ += 0x9e3779b97f4a7c15ULL)});\n        seen.assign(seen.size(),false);\n    \
    \    for (int i = 0; i < static_cast<int>(permutation.size()); ++i) if (!seen[i])\
    \ {\n            ++count_;\n            int tree = nil, u = i;\n            do\
    \ {\n                seen[u] = true; tree = merge(tree,u); u = permutation[u];\n\
    \            } while (u != i);\n        }\n    }\n    int cycle_count() const\
    \ { return count_; }\n    int cycle_size(int u) const { vertex(u); return len(root_rank(u).first);\
    \ }\n    bool same_cycle(int u,int v) const { vertex(u); vertex(v); return root_rank(u).first\
    \ == root_rank(v).first; }\n    int successor(int u,std::uint64_t k = 1) const\
    \ {\n        vertex(u);\n        auto [t,r] = root_rank(u);\n        return select(t,static_cast<int>((std::uint64_t(r)\
    \ + k % std::uint64_t(len(t))) % std::uint64_t(len(t))));\n    }\n    void swap_successors(int\
    \ u,int v) {\n        vertex(u); vertex(v);\n        if (u == v) return;\n   \
    \     auto [a,i] = root_rank(u);\n        auto [b,j] = root_rank(v);\n       \
    \ a = rotate_after(a,i);\n        if (root_rank(v).first == a) {\n           \
    \ split(a,root_rank(v).second+1); ++count_;\n        } else {\n            merge(a,rotate_after(b,j));\
    \ --count_;\n        }\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/data-structure/DynamicPermutationCycles.hpp
  requiredBy:
  - tests/daily_ordered_query_structures.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/data-structure/DynamicPermutationCycles.hpp
layout: document
title: "\u51FA\u8FBA\u4EA4\u63DB\u3067\u304D\u308B\u7F6E\u63DB\u306E\u5DE1\u56DE"
---

置換 $p$ に対し、指定した二頂点の行き先を交換する操作が与えられる。各時点の巡回の個数、所属する巡回、または $p^k(v)$ を求める。

## API

- `DynamicPermutationCycles(p,seed)`：$0,\ldots,N-1$ の置換から構築。既定 seed で再現可能。値の重複や範囲外の要素は `std::invalid_argument`、長さが `INT_MAX` を超えれば `std::length_error`。空置換の巡回数は 0。
- `swap_successors(u,v)`：現在の $p(u)$ と $p(v)$ を交換する。頂点の名前や入辺は入れ替えない。同じ頂点を指定すると何もしない。
- `successor(v,k)`：$p^k(v)$。$k$ は符号なし64ビットで、省略時は $1$。$k=0$ なら $v$ 自身で、大きな $k$ は巡回長で剰余を取る。
- `cycle_count()`、`cycle_size(v)`、`same_cycle(u,v)`：巡回数、長さ、同じ巡回かどうか。

頂点を指定する照会・更新では、存在しない頂点は `std::out_of_range`。
異なる頂点での出辺交換は、同じ巡回なら 2 つに分割し、別々の巡回なら 1 つに併合する。
期待時間は優先度の seed と操作列が独立なときの値。意図的に固定 seed に合わせた入力に対する均衡は保証しない。

## 計算量

頂点数 $N$ に対し、構築は期待 $O(N\log N)$、異なる頂点の出辺交換と個別照会は期待 $O(\log N)$。$N\le1$ では構築・個別照会・有効な更新は定数時間。
巡回数、同じ有効頂点を指定する出辺交換は $O(1)$、領域は $O(N)$。木が偏ったときの一操作は最悪 $O(N)$。
