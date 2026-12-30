---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/tree/CentroidDecomposition.hpp
    title: "\u91CD\u5FC3\u5206\u89E3\uFF08\u91CD\u5FC3\u6728\u30FB\u91CD\u5FC3\u7956\
      \u5148\u307E\u3067\u306E\u8DDD\u96E2\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_tree_color_and_cardinality.cpp
    title: tests/daily_tree_color_and_cardinality.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/NearestTreeColor.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/NearestTreeColor.hpp
  bundledCode: "#line 2 \"daily/tree/NearestTreeColor.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/NearestTreeColor.hpp.html\n\
    #line 2 \"daily/tree/CentroidDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/CentroidDecomposition.hpp.html\n\
    #include <algorithm>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Unweighted forest. dist[v][i]\
    \ is the original-tree distance to the\n// centroid ancestor at depth i (if distances\
    \ were requested).\nstruct CentroidDecomposition {\n    std::vector<int> parent,\
    \ level;\n    std::vector<std::vector<int>> dist;\n\n    CentroidDecomposition(int\
    \ n, std::span<const std::pair<int,int>> edges,\n                          bool\
    \ store_distances = false) {\n        if (n < 0 || edges.size() > (n ? std::size_t(n\
    \ - 1) : 0))\n            throw std::invalid_argument(\"expected a forest\");\n\
    \        std::vector<std::vector<int>> adj(n);\n        for (auto [u, v] : edges)\
    \ {\n            if (u < 0 || v < 0 || u >= n || v >= n) throw std::out_of_range(\"\
    forest endpoint\");\n            adj[u].push_back(v); adj[v].push_back(u);\n \
    \       }\n        parent.assign(n, -1); level.assign(n, -1);\n        if (store_distances)\
    \ dist.resize(n);\n        std::vector<int> tree_parent(n), sub(n), seen(n, -1),\
    \ order;\n        std::vector<std::pair<int,int>> todo;\n        int epoch = 0;\n\
    \        for (int root = 0; root < n; ++root) if (level[root] < 0) {\n       \
    \     todo.emplace_back(root, -1);\n            while (!todo.empty()) {\n    \
    \            auto [s, p] = todo.back(); todo.pop_back();\n                order.assign(1,\
    \ s); tree_parent[s] = -1; seen[s] = epoch;\n                for (std::size_t\
    \ k = 0; k < order.size(); ++k) {\n                    int u = order[k]; sub[u]\
    \ = 1;\n                    for (int v : adj[u]) if (level[v] < 0 && v != tree_parent[u])\
    \ {\n                        if (seen[v] == epoch) throw std::invalid_argument(\"\
    forest has a cycle\");\n                        seen[v] = epoch; tree_parent[v]\
    \ = u; order.push_back(v);\n                    }\n                }\n       \
    \         ++epoch;\n                const int count = int(order.size());\n   \
    \             // Follow the only child whose subtree exceeds half, if it exists.\n\
    \                int c = s;\n                for (auto it = order.rbegin(); it\
    \ != order.rend(); ++it) {\n                    int u = *it;\n               \
    \     if (tree_parent[u] >= 0) sub[tree_parent[u]] += sub[u];\n              \
    \      if (sub[u] > count / 2 && c == s) c = u;\n                }\n         \
    \       parent[c] = p; level[c] = p == -1 ? 0 : level[p] + 1;\n              \
    \  if (store_distances) {\n                    order.assign(1, c); tree_parent[c]\
    \ = -1; dist[c].push_back(0);\n                    for (std::size_t k = 0; k <\
    \ order.size(); ++k) {\n                        int u = order[k];\n          \
    \              for (int v : adj[u]) if (level[v] < 0 && v != tree_parent[u]) {\n\
    \                            tree_parent[v] = u; dist[v].push_back(dist[u].back()\
    \ + 1);\n                            order.push_back(v);\n                   \
    \     }\n                    }\n                }\n                for (int v\
    \ : adj[c]) if (level[v] < 0) todo.emplace_back(v, c);\n            }\n      \
    \  }\n    }\n};\n\n} // namespace eez::daily\n#line 5 \"daily/tree/NearestTreeColor.hpp\"\
    \n#include <concepts>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#line 14 \"daily/tree/NearestTreeColor.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct NearestTreeColorMatch { int vertex,distance; };\n\ntemplate<std::totally_ordered\
    \ Color=int>\nclass NearestTreeColor {\n    struct Record { Color color; int distance,vertex;\
    \ };\n    CentroidDecomposition centroid_;\n    std::vector<std::vector<Record>>\
    \ records_;\n\n    static int checked_size(std::size_t n) {\n        if(n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"nearest tree color size\");\n        return\
    \ static_cast<int>(n);\n    }\n    void check(int v) const {\n        if(v<0 ||\
    \ static_cast<std::size_t>(v)>=records_.size())\n            throw std::out_of_range(\"\
    nearest tree color vertex\");\n    }\n\npublic:\n    NearestTreeColor(std::span<const\
    \ Color> colors,std::span<const std::pair<int,int>> edges)\n        :centroid_(checked_size(colors.size()),edges,true),records_(colors.size())\
    \ {\n        for(int v=0;v<static_cast<int>(colors.size());++v)\n            for(int\
    \ c=v;c>=0;c=centroid_.parent[c])\n                records_[c].push_back({colors[v],centroid_.dist[v][centroid_.level[c]],v});\n\
    \        for(auto& row:records_) {\n            std::sort(row.begin(),row.end(),[](const\
    \ Record& a,const Record& b) {\n                if(a.color!=b.color) return a.color<b.color;\n\
    \                return std::pair{a.distance,a.vertex}<std::pair{b.distance,b.vertex};\n\
    \            });\n            std::size_t out=0;\n            for(std::size_t\
    \ i=0;i<row.size();) {\n                std::size_t end=i+1;\n               \
    \ while(end<row.size() && row[end].color==row[i].color) ++end;\n             \
    \   const std::size_t keep_end=std::min(end,i+2);\n                for(;i<keep_end;++i,++out)\
    \ if(i!=out) row[out]=std::move(row[i]);\n                i=end;\n           \
    \ }\n            row.erase(row.begin()+out,row.end());\n        }\n    }\n\n \
    \   std::optional<NearestTreeColorMatch> nearest(int v,const Color& color,\n \
    \                                               std::optional<int> excluded=std::nullopt)\
    \ const {\n        check(v);\n        if(excluded) check(*excluded);\n       \
    \ std::pair<std::int64_t,int> best{std::numeric_limits<std::int64_t>::max(),-1};\n\
    \        for(int c=v;c>=0;c=centroid_.parent[c]) {\n            const auto& row=records_[c];\n\
    \            auto it=std::lower_bound(row.begin(),row.end(),color,\n         \
    \                           [](const Record& a,const Color& b){return a.color<b;});\n\
    \            if(it!=row.end() && it->color==color && excluded && it->vertex==*excluded)\
    \ ++it;\n            if(it==row.end() || it->color!=color) continue;\n       \
    \     const std::int64_t d=std::int64_t(it->distance)+centroid_.dist[v][centroid_.level[c]];\n\
    \            best=std::min(best,std::pair{d,it->vertex});\n        }\n       \
    \ if(best.second<0) return std::nullopt;\n        return NearestTreeColorMatch{best.second,static_cast<int>(best.first)};\n\
    \    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/NearestTreeColor.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/NearestTreeColor.hpp.html\n#include\
    \ \"CentroidDecomposition.hpp\"\n#include <algorithm>\n#include <concepts>\n#include\
    \ <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct NearestTreeColorMatch { int vertex,distance; };\n\ntemplate<std::totally_ordered\
    \ Color=int>\nclass NearestTreeColor {\n    struct Record { Color color; int distance,vertex;\
    \ };\n    CentroidDecomposition centroid_;\n    std::vector<std::vector<Record>>\
    \ records_;\n\n    static int checked_size(std::size_t n) {\n        if(n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"nearest tree color size\");\n        return\
    \ static_cast<int>(n);\n    }\n    void check(int v) const {\n        if(v<0 ||\
    \ static_cast<std::size_t>(v)>=records_.size())\n            throw std::out_of_range(\"\
    nearest tree color vertex\");\n    }\n\npublic:\n    NearestTreeColor(std::span<const\
    \ Color> colors,std::span<const std::pair<int,int>> edges)\n        :centroid_(checked_size(colors.size()),edges,true),records_(colors.size())\
    \ {\n        for(int v=0;v<static_cast<int>(colors.size());++v)\n            for(int\
    \ c=v;c>=0;c=centroid_.parent[c])\n                records_[c].push_back({colors[v],centroid_.dist[v][centroid_.level[c]],v});\n\
    \        for(auto& row:records_) {\n            std::sort(row.begin(),row.end(),[](const\
    \ Record& a,const Record& b) {\n                if(a.color!=b.color) return a.color<b.color;\n\
    \                return std::pair{a.distance,a.vertex}<std::pair{b.distance,b.vertex};\n\
    \            });\n            std::size_t out=0;\n            for(std::size_t\
    \ i=0;i<row.size();) {\n                std::size_t end=i+1;\n               \
    \ while(end<row.size() && row[end].color==row[i].color) ++end;\n             \
    \   const std::size_t keep_end=std::min(end,i+2);\n                for(;i<keep_end;++i,++out)\
    \ if(i!=out) row[out]=std::move(row[i]);\n                i=end;\n           \
    \ }\n            row.erase(row.begin()+out,row.end());\n        }\n    }\n\n \
    \   std::optional<NearestTreeColorMatch> nearest(int v,const Color& color,\n \
    \                                               std::optional<int> excluded=std::nullopt)\
    \ const {\n        check(v);\n        if(excluded) check(*excluded);\n       \
    \ std::pair<std::int64_t,int> best{std::numeric_limits<std::int64_t>::max(),-1};\n\
    \        for(int c=v;c>=0;c=centroid_.parent[c]) {\n            const auto& row=records_[c];\n\
    \            auto it=std::lower_bound(row.begin(),row.end(),color,\n         \
    \                           [](const Record& a,const Color& b){return a.color<b;});\n\
    \            if(it!=row.end() && it->color==color && excluded && it->vertex==*excluded)\
    \ ++it;\n            if(it==row.end() || it->color!=color) continue;\n       \
    \     const std::int64_t d=std::int64_t(it->distance)+centroid_.dist[v][centroid_.level[c]];\n\
    \            best=std::min(best,std::pair{d,it->vertex});\n        }\n       \
    \ if(best.second<0) return std::nullopt;\n        return NearestTreeColorMatch{best.second,static_cast<int>(best.first)};\n\
    \    }\n};\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/tree/CentroidDecomposition.hpp
  isVerificationFile: false
  path: daily/tree/NearestTreeColor.hpp
  requiredBy:
  - tests/daily_tree_color_and_cardinality.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/NearestTreeColor.hpp
layout: document
title: "\u68EE\u306E\u6307\u5B9A\u8272\u3078\u306E\u6700\u8FD1\u508D (NearestTreeColor)"
---

頂点に色が付いた無向森が与えられる。各クエリの頂点から、指定色を持つ最も近い頂点と距離を求める。

## 問題例

無重みの森の各色の頂点集合に対し、指定頂点から指定色の頂点への最小距離を求める。候補から一頂点を除外することもできる。

## API

- `NearestTreeColor<Color>(colors, edges)`: 頂点色と無重みの森の辺を受け取る。色型は整合する比較 `<` と等値比較を備える全順序の型で、既定は `int`。頂点番号は色配列の添字。頂点数は `INT_MAX` 以下で、超過は `std::length_error`。範囲外の辺端点は `std::out_of_range`。自己ループ・平行辺・閉路は `std::invalid_argument`。
- `nearest(v, color, excluded = nullopt)`: `NearestTreeColorMatch{vertex,distance}`。距離はパスの辺数。等距離なら頂点 ID 最小。
- 同じ連結成分だけを対象にする。色が一致すれば照会元自身も候補で距離 0。`excluded` は候補から除く 1 頂点で、照会元に限らない。
- 候補なしは `nullopt`。照会元と除外頂点は範囲内が必要で、別の連結成分にある除外頂点は有効だが結果に影響しない。
  範囲外の頂点は `std::out_of_range`。指定色がどこにもない場合も頂点番号を検査する。色と辺は固定で、空の森には有効な照会がない。

## 計算量

構築 $O(N\log^2 N)$、クエリ $O(\log^2 N)$、領域 $O(N\log N)$。

頂点数 $1$ 以下では、構築と有効な各操作の時間・領域は定数。
$N$ は頂点数、色のコピー・比較を定数時間とします。 C++20、AVX2 不要です。

重心ごとに、色別に距離・頂点 ID が小さい候補を二つ残す。始点の重心祖先をたどり、除外頂点を飛ばして各候補への距離を比較する。

```cpp
#include "daily/tree/NearestTreeColor.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<int> colors{5, 5, 2};
    const std::vector<std::pair<int,int>> edges{ {0, 1}, {1, 2} };
    const NearestTreeColor<> index(colors, edges);
    assert(index.nearest(0, 5, 0)->vertex == 1);
}
```
