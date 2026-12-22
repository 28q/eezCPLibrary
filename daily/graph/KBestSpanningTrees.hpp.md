---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/graph/KruskalForest.hpp
    title: "Kruskal \u6CD5\u306B\u3088\u308B\u6700\u5C0F\u30FB\u6700\u5927\u5168\u57DF\
      \u68EE"
  - icon: ':heavy_check_mark:'
    path: daily/graph/detail/WideGraphSum.hpp
    title: "\u30B0\u30E9\u30D5\u91CD\u307F\u306E\u62E1\u5F35\u548C\u306E\u5185\u90E8\
      \u88DC\u52A9"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_constrained_spanning.cpp
    title: tests/daily_graph_constrained_spanning.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/k_best_spanning_trees_mst_projection.test.cpp
    title: verify/verify-yosupo-graph/k_best_spanning_trees_mst_projection.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/KBestSpanningTrees.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/KBestSpanningTrees.hpp
  bundledCode: "#line 2 \"daily/graph/KBestSpanningTrees.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/KBestSpanningTrees.hpp.html\n\
    #line 2 \"daily/graph/KruskalForest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/KruskalForest.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    #line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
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
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 12 \"daily/graph/KruskalForest.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct KruskalEdge { int u, v; std::int64_t weight;\
    \ };\nstruct KruskalForest { int components; std::vector<int> edge_ids; };\n\n\
    // Equal-weight edges are considered in input order. Sum only if needed, in\n\
    // a type appropriate for the caller's constraints.\ntemplate<class Compare =\
    \ std::less<>>\nKruskalForest kruskal_forest(int n, std::span<const KruskalEdge>\
    \ edges, Compare before = {}) {\n    if (n < 0) throw std::invalid_argument(\"\
    negative graph size\");\n    if (edges.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many graph edges\");\n    for (const auto&\
    \ e : edges)\n        if (e.u < 0 || e.v < 0 || e.u >= n || e.v >= n) throw std::out_of_range(\"\
    graph endpoint\");\n    std::vector<int> ids(edges.size());\n    std::iota(ids.begin(),\
    \ ids.end(), 0);\n    std::sort(ids.begin(), ids.end(), [&](int a, int b) {\n\
    \        if (before(edges[a].weight, edges[b].weight)) return true;\n        if\
    \ (before(edges[b].weight, edges[a].weight)) return false;\n        return a <\
    \ b;\n    });\n    ::UnionFind uf(n);\n    KruskalForest ans{n, {}};\n    for\
    \ (int i : ids) if (uf.merge(edges[i].u, edges[i].v)) {\n        ans.edge_ids.push_back(i);\
    \ --ans.components;\n    }\n    return ans;\n}\n\n} // namespace eez::daily\n\
    #line 2 \"daily/graph/detail/WideGraphSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/detail/WideGraphSum.hpp.html\n\
    #include <bit>\n#include <compare>\n#line 8 \"daily/graph/detail/WideGraphSum.hpp\"\
    \n\nnamespace eez::daily::wide_graph_detail {\n// Enough for sums of at most int-sized\
    \ many int64 integers.\nstruct WideSum {\n    std::int64_t hi;\n    std::uint64_t\
    \ lo;\n    explicit WideSum(std::int64_t value=0):hi(value<0 ? -1 : 0),lo(static_cast<std::uint64_t>(value))\
    \ {}\n    friend WideSum operator+(WideSum a,WideSum b) {\n        const auto\
    \ sum=a.lo+b.lo;\n        a.hi+=b.hi+static_cast<std::int64_t>(sum<a.lo);\n  \
    \      a.lo=sum;\n        return a;\n    }\n    friend auto operator<=>(WideSum,WideSum)=default;\n\
    \    std::int64_t narrow() const {\n        constexpr auto sign=std::uint64_t{1}<<63;\n\
    \        if ((hi==0 && lo<sign) || (hi==-1 && lo>=sign)) return std::bit_cast<std::int64_t>(lo);\n\
    \        throw std::overflow_error(\"graph sum outside signed64\");\n    }\n};\n\
    }  // namespace eez::daily::wide_graph_detail\n#line 9 \"daily/graph/KBestSpanningTrees.hpp\"\
    \n#include <optional>\n#include <queue>\n#line 15 \"daily/graph/KBestSpanningTrees.hpp\"\
    \n\nnamespace eez::daily {\nstruct RankedSpanningTree { std::int64_t weight; std::vector<std::size_t>\
    \ edges; };\n\n// Lawler partitioning: each child forbids the first differing\
    \ edge of its parent optimum.\ninline std::vector<RankedSpanningTree> k_best_spanning_trees(\n\
    \    int n,std::span<const KruskalEdge> edges,std::size_t k) {\n    using Id=std::size_t;\n\
    \    using wide_graph_detail::WideSum;\n    if (n<0) throw std::invalid_argument(\"\
    negative ranked spanning-tree size\");\n    for (auto [u,v,w]:edges) {\n     \
    \   (void)w; if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"ranked\
    \ spanning-tree edge\");\n    }\n    if (!k) return {};\n    if (!n) return {{0,{}}};\n\
    \    std::vector<Id> ranks(edges.size()); std::iota(ranks.begin(),ranks.end(),Id{0});\n\
    \    std::sort(ranks.begin(),ranks.end(),[&](Id a,Id b){\n        return std::pair{edges[a].weight,a}<std::pair{edges[b].weight,b};\n\
    \    });\n    struct Problem {\n        std::vector<Id> forced,forbidden,tree;\n\
    \        WideSum weight;\n    };\n    auto solve=[&](const std::vector<Id>& forced,const\
    \ std::vector<Id>& forbidden)->std::optional<Problem> {\n        std::vector<bool>\
    \ blocked(edges.size());\n        for (Id e:forbidden) blocked[e]=true;\n    \
    \    Problem p{forced,forbidden,{},WideSum{}};\n        UnionFind uf(n);\n   \
    \     auto take=[&](Id e) {\n            const auto [u,v,w]=edges[e];\n      \
    \      if (!uf.merge(u,v)) return false;\n            p.tree.push_back(e); p.weight=p.weight+WideSum(w);\n\
    \            return true;\n        };\n        for (Id e:forced) if (blocked[e]\
    \ || !take(e)) return std::nullopt;\n        for (Id e:ranks) {\n            if\
    \ (p.tree.size()==static_cast<Id>(n-1)) break;\n            if (!blocked[e]) take(e);\n\
    \        }\n        if (p.tree.size()!=static_cast<Id>(n-1)) return std::nullopt;\n\
    \        return p;\n    };\n    auto greater=[](const Problem& a,const Problem&\
    \ b) {return a.weight>b.weight;};\n    std::priority_queue<Problem,std::vector<Problem>,decltype(greater)>\
    \ queue(greater);\n    if (auto p=solve({},{})) queue.push(std::move(*p));\n \
    \   std::vector<RankedSpanningTree> out;\n    while (!queue.empty() && out.size()<k)\
    \ {\n        auto p=queue.top(); queue.pop();\n        out.push_back({p.weight.narrow(),p.tree});\n\
    \        if (out.size()==k) break;\n        // solve pushes the forced edges at\
    \ the front, in their given order.\n        for (Id i=p.forced.size();i<p.tree.size();++i)\
    \ {\n            const Id e=p.tree[i];\n            p.forbidden.push_back(e);\n\
    \            if (auto child=solve(p.forced,p.forbidden)) queue.push(std::move(*child));\n\
    \            p.forbidden.pop_back(); p.forced.push_back(e);\n        }\n    }\n\
    \    return out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/KBestSpanningTrees.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/KBestSpanningTrees.hpp.html\n\
    #include \"KruskalForest.hpp\"\n#include \"detail/WideGraphSum.hpp\"\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n#include\
    \ <optional>\n#include <queue>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct RankedSpanningTree\
    \ { std::int64_t weight; std::vector<std::size_t> edges; };\n\n// Lawler partitioning:\
    \ each child forbids the first differing edge of its parent optimum.\ninline std::vector<RankedSpanningTree>\
    \ k_best_spanning_trees(\n    int n,std::span<const KruskalEdge> edges,std::size_t\
    \ k) {\n    using Id=std::size_t;\n    using wide_graph_detail::WideSum;\n   \
    \ if (n<0) throw std::invalid_argument(\"negative ranked spanning-tree size\"\
    );\n    for (auto [u,v,w]:edges) {\n        (void)w; if (u<0 || u>=n || v<0 ||\
    \ v>=n) throw std::out_of_range(\"ranked spanning-tree edge\");\n    }\n    if\
    \ (!k) return {};\n    if (!n) return {{0,{}}};\n    std::vector<Id> ranks(edges.size());\
    \ std::iota(ranks.begin(),ranks.end(),Id{0});\n    std::sort(ranks.begin(),ranks.end(),[&](Id\
    \ a,Id b){\n        return std::pair{edges[a].weight,a}<std::pair{edges[b].weight,b};\n\
    \    });\n    struct Problem {\n        std::vector<Id> forced,forbidden,tree;\n\
    \        WideSum weight;\n    };\n    auto solve=[&](const std::vector<Id>& forced,const\
    \ std::vector<Id>& forbidden)->std::optional<Problem> {\n        std::vector<bool>\
    \ blocked(edges.size());\n        for (Id e:forbidden) blocked[e]=true;\n    \
    \    Problem p{forced,forbidden,{},WideSum{}};\n        UnionFind uf(n);\n   \
    \     auto take=[&](Id e) {\n            const auto [u,v,w]=edges[e];\n      \
    \      if (!uf.merge(u,v)) return false;\n            p.tree.push_back(e); p.weight=p.weight+WideSum(w);\n\
    \            return true;\n        };\n        for (Id e:forced) if (blocked[e]\
    \ || !take(e)) return std::nullopt;\n        for (Id e:ranks) {\n            if\
    \ (p.tree.size()==static_cast<Id>(n-1)) break;\n            if (!blocked[e]) take(e);\n\
    \        }\n        if (p.tree.size()!=static_cast<Id>(n-1)) return std::nullopt;\n\
    \        return p;\n    };\n    auto greater=[](const Problem& a,const Problem&\
    \ b) {return a.weight>b.weight;};\n    std::priority_queue<Problem,std::vector<Problem>,decltype(greater)>\
    \ queue(greater);\n    if (auto p=solve({},{})) queue.push(std::move(*p));\n \
    \   std::vector<RankedSpanningTree> out;\n    while (!queue.empty() && out.size()<k)\
    \ {\n        auto p=queue.top(); queue.pop();\n        out.push_back({p.weight.narrow(),p.tree});\n\
    \        if (out.size()==k) break;\n        // solve pushes the forced edges at\
    \ the front, in their given order.\n        for (Id i=p.forced.size();i<p.tree.size();++i)\
    \ {\n            const Id e=p.tree[i];\n            p.forbidden.push_back(e);\n\
    \            if (auto child=solve(p.forced,p.forbidden)) queue.push(std::move(*child));\n\
    \            p.forbidden.pop_back(); p.forced.push_back(e);\n        }\n    }\n\
    \    return out;\n}\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/graph/KruskalForest.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/graph/detail/WideGraphSum.hpp
  isVerificationFile: false
  path: daily/graph/KBestSpanningTrees.hpp
  requiredBy:
  - tests/daily_graph_constrained_spanning.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/k_best_spanning_trees_mst_projection.test.cpp
documentation_of: daily/graph/KBestSpanningTrees.hpp
layout: document
title: "\u91CD\u307F\u9806\u306E\u4E0A\u4F4D K \u5168\u57DF\u6728 (KBestSpanningTrees)"
---

重み付き無向グラフと整数 $K$ が与えられる。異なる入力辺集合を持つ全域木を、重みの非減少順で先頭から高々 $K$ 個求める。

## 問題例

代替設備を比較するため、総工費が小さい順に複数の異なる全域木を求める。

辺の採用・不採用制約で候補を重複なく分割し、各部分の最良木を Kruskal 法で求める。

## API

`k_best_spanning_trees(n, edges, k)`: `KruskalEdge{u,v,weight}` を受け取ります。
`RankedSpanningTree{weight, edges}` の `edges` は入力の添字を使う辺 ID の列で、列自体は添字の昇順ではありません。
同じ重みの順序は未規定。平行辺は別の辺で、自己ループは採用されません。
非連結または $K=0$ なら空。$K>0$ で頂点数 $0$ または $1$ の場合、重み $0$ の空集合を一つ返す。
端点は 0 始まりで、$K=0$ でも入力端点を検査する。
負重みを許します。列挙順の比較では広い整数で総和を保持するが、返す総和が一つでも `int64_t` の範囲外なら `std::overflow_error`。少数の代替木を列挙する用途を想定します。

## 計算量

時間 $O(M\log(M+2)+KN(M\alpha(N)+N+K))$、領域 $O(M+KN(N+K))$。
頂点数を $N$、辺数を $M$ とします。$K=0$ の場合は、端点の検査だけを $O(M)$ 時間・$O(1)$ 追加領域で行います。この検査は辺がなければ定数時間。C++20、AVX2 不要です。

```cpp
#include "daily/graph/KBestSpanningTrees.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<KruskalEdge> edges{ {0, 1, 1}, {1, 2, 2}, {0, 2, 4} };
    const auto trees = k_best_spanning_trees(3, edges, 2);
    assert(trees[0].weight == 3 && trees[1].weight == 5);
}
```
