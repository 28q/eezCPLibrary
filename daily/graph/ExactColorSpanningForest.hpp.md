---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_exact_color_spanning_forest.cpp
    title: tests/daily_exact_color_spanning_forest.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/ExactColorSpanningForest.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ExactColorSpanningForest.hpp
  bundledCode: "#line 2 \"daily/graph/ExactColorSpanningForest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/ExactColorSpanningForest.hpp.html\n\
    #line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nstruct UnionFind {\n    explicit UnionFind(std::uint32_t\
    \ n) : parent_(checked(n), -1), components_(n) {}\n\n    std::int32_t leader(std::int32_t\
    \ x) noexcept {\n        while (parent_[x] >= 0) {\n            const auto p =\
    \ parent_[x];\n            if (parent_[p] >= 0) parent_[x] = parent_[p];\n   \
    \         x = p;\n        }\n        return x;\n    }\n    bool same(std::int32_t\
    \ x, std::int32_t y) noexcept { return leader(x) == leader(y); }\n    bool merge(std::int32_t\
    \ x, std::int32_t y) noexcept {\n        x = leader(x); y = leader(y);\n     \
    \   if (x == y) return false;\n        if (parent_[x] > parent_[y]) std::swap(x,\
    \ y);\n        parent_[x] += parent_[y];\n        parent_[y] = x;\n        --components_;\n\
    \        return true;\n    }\n    std::int32_t size(std::int32_t x) noexcept {\
    \ return -parent_[leader(x)]; }\n    std::uint32_t component_count() const noexcept\
    \ { return components_; }\n\n    std::vector<std::vector<std::int32_t>> groups()\
    \ {\n        std::vector<std::vector<std::int32_t>> result;\n        result.reserve(components_);\n\
    \        std::vector<std::int32_t> id(parent_.size(), -1);\n        for (std::int32_t\
    \ v = 0; std::size_t(v) < parent_.size(); ++v) {\n            const auto r = leader(v);\n\
    \            if (id[r] < 0) {\n                id[r] = static_cast<std::int32_t>(result.size());\n\
    \                result.emplace_back().reserve(-parent_[r]);\n            }\n\
    \            result[id[r]].push_back(v);\n        }\n        return result;\n\
    \    }\n\nprivate:\n    static std::size_t checked(std::uint32_t n) {\n      \
    \  if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n        \
    \    throw std::length_error(\"UnionFind size\");\n        return n;\n    }\n\
    \    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n};\n\n\
    namespace eez::daily { using ::UnionFind; }\n#line 4 \"daily/graph/ExactColorSpanningForest.hpp\"\
    \n#include <algorithm>\n#line 8 \"daily/graph/ExactColorSpanningForest.hpp\"\n\
    #include <optional>\n#include <span>\n#line 12 \"daily/graph/ExactColorSpanningForest.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct ColoredSpanningEdge { int u,v; std::int32_t\
    \ weight; bool marked; };\nstruct ExactColorSpanningForest { long long cost =\
    \ 0; std::vector<std::size_t> edge_ids; };\n\n// Span every original component\
    \ using exactly k marked edges in total.\ninline std::optional<ExactColorSpanningForest>\
    \ minimum_exact_color_spanning_forest(\n    int n,std::span<const ColoredSpanningEdge>\
    \ edges,int k) {\n    if (n < 0 || k < 0) throw std::invalid_argument(\"negative\
    \ spanning forest size or marked count\");\n    using Id = std::size_t;\n    std::vector<Id>\
    \ blue, red;\n    auto low = std::numeric_limits<std::int32_t>::max(), high =\
    \ std::numeric_limits<std::int32_t>::min();\n    for (Id i = 0; i < edges.size();\
    \ ++i) {\n        const auto [u,v,w,marked] = edges[i];\n        if (u < 0 ||\
    \ u >= n || v < 0 || v >= n)\n            throw std::out_of_range(\"colored spanning\
    \ forest endpoint\");\n        if (u != v) {\n            (marked ? red : blue).push_back(i);\n\
    \            low = std::min(low,w); high = std::max(high,w);\n        }\n    }\n\
    \    if (red.empty() && blue.empty())\n        return k == 0 ? std::optional{ExactColorSpanningForest{}}\
    \ : std::nullopt;\n    auto by_weight = [&](Id a,Id b) {\n        return edges[a].weight\
    \ != edges[b].weight ? edges[a].weight < edges[b].weight : a < b;\n    };\n  \
    \  std::sort(blue.begin(),blue.end(),by_weight);\n    std::sort(red.begin(),red.end(),by_weight);\n\
    \    auto weight = [&](Id e,long long penalty) -> long long {\n        return\
    \ static_cast<long long>(edges[e].weight)+(edges[e].marked ? penalty : 0);\n \
    \   };\n    auto each = [&](long long penalty,bool red_first,auto emit) {\n  \
    \      Id b = 0,r = 0;\n        while (b < blue.size() || r < red.size()) {\n\
    \            if (b == blue.size() || (r < red.size() &&\n                weight(red[r],penalty)-static_cast<int>(red_first)\
    \ < weight(blue[b],penalty)))\n                emit(red[r++]);\n            else\
    \ emit(blue[b++]);\n        }\n    };\n    auto count = [&](long long penalty,bool\
    \ red_first) {\n        UnionFind uf(n);\n        int total = 0;\n        each(penalty,red_first,[&](Id\
    \ i) {\n            const auto e = edges[i];\n            if (uf.merge(e.u,e.v)\
    \ && e.marked) ++total;\n        });\n        return total;\n    };\n    const\
    \ long long bound = static_cast<long long>(high)-low+1;\n    if (k < count(bound,false)\
    \ || k > count(-bound,true)) return std::nullopt;\n    long long l = -bound, r\
    \ = bound;\n    while (l < r) {\n        const long long mid = l+(r-l)/2;\n  \
    \      if (count(mid,false) <= k) r = mid;\n        else l = mid+1;\n    }\n \
    \   const long long penalty = l;\n    int extra = k-count(penalty,false);\n  \
    \  std::vector<Id> order;\n    order.reserve(blue.size()+red.size());\n    each(penalty,false,[&](Id\
    \ i) { order.push_back(i); });\n\n    UnionFind global(n);\n    std::vector<int>\
    \ local(n,-1), touched;\n    struct LocalEdge { int u,v; Id id; };\n    std::vector<LocalEdge>\
    \ batch, seed;\n    ExactColorSpanningForest answer;\n    for (Id begin = 0; begin\
    \ < order.size();) {\n        const auto w = weight(order[begin],penalty);\n \
    \       auto local_id = [&](int u) {\n            if (local[u] < 0) {\n      \
    \          local[u] = static_cast<int>(touched.size());\n                touched.push_back(u);\n\
    \            }\n            return local[u];\n        };\n        do {\n     \
    \       const Id e = order[begin++];\n            const int u = global.leader(edges[e].u),\
    \ v = global.leader(edges[e].v);\n            if (u != v) batch.push_back({local_id(u),local_id(v),e});\n\
    \        } while (begin < order.size() && weight(order[begin],penalty) == w);\n\
    \        UnionFind min_red(touched.size()), chosen(touched.size());\n        for\
    \ (auto [u,v,e] : batch) if (!edges[e].marked) min_red.merge(u,v);\n        for\
    \ (auto item : batch) if (edges[item.id].marked && min_red.merge(item.u,item.v))\n\
    \            seed.push_back(item);\n\n        auto append = [&](LocalEdge item)\
    \ {\n            if (!chosen.merge(item.u,item.v)) return false;\n           \
    \ const auto e = edges[item.id];\n            global.merge(e.u,e.v);\n       \
    \     answer.cost += e.weight;\n            answer.edge_ids.push_back(item.id);\n\
    \            return true;\n        };\n        // These red edges already connect\
    \ the blue-only components as much as possible.\n        // Extend them by more\
    \ independent red edges, then complete with blue edges.\n        for (auto item\
    \ : seed) append(item);\n        for (auto item : batch)\n            if (extra\
    \ > 0 && edges[item.id].marked && append(item)) --extra;\n        for (auto item\
    \ : batch) if (!edges[item.id].marked) append(item);\n        for (int u : touched)\
    \ local[u] = -1;\n        touched.clear(); batch.clear(); seed.clear();\n    }\n\
    \    if (extra) throw std::logic_error(\"missing marked spanning forest exchanges\"\
    );\n    return answer;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ExactColorSpanningForest.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/ExactColorSpanningForest.hpp.html\n\
    #include \"../data-structure/UnionFind.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct ColoredSpanningEdge\
    \ { int u,v; std::int32_t weight; bool marked; };\nstruct ExactColorSpanningForest\
    \ { long long cost = 0; std::vector<std::size_t> edge_ids; };\n\n// Span every\
    \ original component using exactly k marked edges in total.\ninline std::optional<ExactColorSpanningForest>\
    \ minimum_exact_color_spanning_forest(\n    int n,std::span<const ColoredSpanningEdge>\
    \ edges,int k) {\n    if (n < 0 || k < 0) throw std::invalid_argument(\"negative\
    \ spanning forest size or marked count\");\n    using Id = std::size_t;\n    std::vector<Id>\
    \ blue, red;\n    auto low = std::numeric_limits<std::int32_t>::max(), high =\
    \ std::numeric_limits<std::int32_t>::min();\n    for (Id i = 0; i < edges.size();\
    \ ++i) {\n        const auto [u,v,w,marked] = edges[i];\n        if (u < 0 ||\
    \ u >= n || v < 0 || v >= n)\n            throw std::out_of_range(\"colored spanning\
    \ forest endpoint\");\n        if (u != v) {\n            (marked ? red : blue).push_back(i);\n\
    \            low = std::min(low,w); high = std::max(high,w);\n        }\n    }\n\
    \    if (red.empty() && blue.empty())\n        return k == 0 ? std::optional{ExactColorSpanningForest{}}\
    \ : std::nullopt;\n    auto by_weight = [&](Id a,Id b) {\n        return edges[a].weight\
    \ != edges[b].weight ? edges[a].weight < edges[b].weight : a < b;\n    };\n  \
    \  std::sort(blue.begin(),blue.end(),by_weight);\n    std::sort(red.begin(),red.end(),by_weight);\n\
    \    auto weight = [&](Id e,long long penalty) -> long long {\n        return\
    \ static_cast<long long>(edges[e].weight)+(edges[e].marked ? penalty : 0);\n \
    \   };\n    auto each = [&](long long penalty,bool red_first,auto emit) {\n  \
    \      Id b = 0,r = 0;\n        while (b < blue.size() || r < red.size()) {\n\
    \            if (b == blue.size() || (r < red.size() &&\n                weight(red[r],penalty)-static_cast<int>(red_first)\
    \ < weight(blue[b],penalty)))\n                emit(red[r++]);\n            else\
    \ emit(blue[b++]);\n        }\n    };\n    auto count = [&](long long penalty,bool\
    \ red_first) {\n        UnionFind uf(n);\n        int total = 0;\n        each(penalty,red_first,[&](Id\
    \ i) {\n            const auto e = edges[i];\n            if (uf.merge(e.u,e.v)\
    \ && e.marked) ++total;\n        });\n        return total;\n    };\n    const\
    \ long long bound = static_cast<long long>(high)-low+1;\n    if (k < count(bound,false)\
    \ || k > count(-bound,true)) return std::nullopt;\n    long long l = -bound, r\
    \ = bound;\n    while (l < r) {\n        const long long mid = l+(r-l)/2;\n  \
    \      if (count(mid,false) <= k) r = mid;\n        else l = mid+1;\n    }\n \
    \   const long long penalty = l;\n    int extra = k-count(penalty,false);\n  \
    \  std::vector<Id> order;\n    order.reserve(blue.size()+red.size());\n    each(penalty,false,[&](Id\
    \ i) { order.push_back(i); });\n\n    UnionFind global(n);\n    std::vector<int>\
    \ local(n,-1), touched;\n    struct LocalEdge { int u,v; Id id; };\n    std::vector<LocalEdge>\
    \ batch, seed;\n    ExactColorSpanningForest answer;\n    for (Id begin = 0; begin\
    \ < order.size();) {\n        const auto w = weight(order[begin],penalty);\n \
    \       auto local_id = [&](int u) {\n            if (local[u] < 0) {\n      \
    \          local[u] = static_cast<int>(touched.size());\n                touched.push_back(u);\n\
    \            }\n            return local[u];\n        };\n        do {\n     \
    \       const Id e = order[begin++];\n            const int u = global.leader(edges[e].u),\
    \ v = global.leader(edges[e].v);\n            if (u != v) batch.push_back({local_id(u),local_id(v),e});\n\
    \        } while (begin < order.size() && weight(order[begin],penalty) == w);\n\
    \        UnionFind min_red(touched.size()), chosen(touched.size());\n        for\
    \ (auto [u,v,e] : batch) if (!edges[e].marked) min_red.merge(u,v);\n        for\
    \ (auto item : batch) if (edges[item.id].marked && min_red.merge(item.u,item.v))\n\
    \            seed.push_back(item);\n\n        auto append = [&](LocalEdge item)\
    \ {\n            if (!chosen.merge(item.u,item.v)) return false;\n           \
    \ const auto e = edges[item.id];\n            global.merge(e.u,e.v);\n       \
    \     answer.cost += e.weight;\n            answer.edge_ids.push_back(item.id);\n\
    \            return true;\n        };\n        // These red edges already connect\
    \ the blue-only components as much as possible.\n        // Extend them by more\
    \ independent red edges, then complete with blue edges.\n        for (auto item\
    \ : seed) append(item);\n        for (auto item : batch)\n            if (extra\
    \ > 0 && edges[item.id].marked && append(item)) --extra;\n        for (auto item\
    \ : batch) if (!edges[item.id].marked) append(item);\n        for (int u : touched)\
    \ local[u] = -1;\n        touched.clear(); batch.clear(); seed.clear();\n    }\n\
    \    if (extra) throw std::logic_error(\"missing marked spanning forest exchanges\"\
    );\n    return answer;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/graph/ExactColorSpanningForest.hpp
  requiredBy:
  - tests/daily_exact_color_spanning_forest.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/ExactColorSpanningForest.hpp
layout: document
title: "\u6307\u5B9A\u8272\u306E\u8FBA\u6570\u304C\u3061\u3087\u3046\u3069 K \u306E\
  \u6700\u5C0F\u5168\u57DF\u68EE (ExactColorSpanningForest)"
---

重み付き無向グラフ、各辺が指定色かどうか、整数 $K$ が与えられる。元の各連結成分を張り、指定色の辺をちょうど $K$ 本含む全域森の最小重みと辺集合を求める。

## 問題例

二種類の道路があるグラフで、指定された種類をちょうど $K$ 本使い、各連結成分を接続する費用の総和を最小化する。

## API

- `minimum_exact_color_spanning_forest(n,edges,k)`: `ColoredSpanningEdge{u,v,weight,marked}` に対し、`marked` が真の辺をちょうど `k` 本含む最適解を返す。
- 可能なら元の辺重みの和 `cost` と、採用した辺の $0$ 始まりの入力 ID を列挙した `edge_ids` を返す。ID は昇順とは限らない。実現不可能なら `nullopt`。元の各連結成分を内部で連結にするので、孤立頂点を含む非連結入力も可。
- 重みは符号付き 32 ビット。自己ループは選ばず、多重辺は異なる候補として扱う。
頂点は $0$ 始まり。頂点数や $K$ が負、または辺の端点が範囲外なら例外。

## 計算量

時間 $O(M\log(M+2)+(N+M\alpha(N))\log(W+2))$、領域 $O(N+M)$。
$N$ は頂点数、$M$ は辺数、$W$ は自己ループを除いた辺の重みの最大と最小の差。自己ループ以外の辺がなければ、入力を検査するだけなので時間 $O(M)$、追加領域 $O(1)$。この検査は辺がなければ定数時間。二色を別々に整列し、料金を変えるたびに二つの列を併合します。 C++20、AVX2 不要です。

指定色への追加料金を二分探索する。修正後の重みが同じ辺は一つのグループとして扱い、最小重みを保ったままグループ内の指定色本数を調整する。

```cpp
#include "daily/graph/ExactColorSpanningForest.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<ColoredSpanningEdge> edges{ {0,1,1,true}, {1,2,2,true}, {0,2,4,false} };
        const auto a = minimum_exact_color_spanning_forest(3,edges,1);
        assert(a && a->cost == 5);
        assert(!minimum_exact_color_spanning_forest(3,edges,0));
}
```
