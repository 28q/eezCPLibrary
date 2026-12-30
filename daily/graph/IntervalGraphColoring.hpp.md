---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/interval_graph_distance_index.cpp
    title: benchmarks/interval_graph_distance_index.cpp
  - icon: ':warning:'
    path: fast/graph/IntervalGraphDistanceIndex.hpp
    title: "\u533A\u9593\u4EA4\u5DEE\u30B0\u30E9\u30D5\u306E\u6700\u77ED\u8DDD\u96E2\
      \u30FB\u7D4C\u8DEF\u5FA9\u5143"
  - icon: ':warning:'
    path: tests/daily_interval_graph_coloring.cpp
    title: tests/daily_interval_graph_coloring.cpp
  - icon: ':warning:'
    path: tests/interval_graph_distance_index.cpp
    title: tests/interval_graph_distance_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/IntervalGraphColoring.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/IntervalGraphColoring.hpp
  bundledCode: "#line 2 \"daily/graph/IntervalGraphColoring.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/IntervalGraphColoring.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <numeric>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct ColorInterval { std::int64_t left,right; };\nenum class\
    \ IntervalOverlap { HalfOpen, Closed };\nstruct IntervalGraphColoring {\n    std::size_t\
    \ color_count;\n    std::vector<std::size_t> color,clique;\n    std::optional<std::int64_t>\
    \ overlap_point;\n};\n\n// Half-open empty intervals are isolated graph vertices.\n\
    inline IntervalGraphColoring color_interval_graph(std::span<const ColorInterval>\
    \ intervals,\n    IntervalOverlap mode=IntervalOverlap::HalfOpen) {\n    using\
    \ Id=std::size_t;\n    using I=std::int64_t;\n    using Room=std::pair<I,Id>;\n\
    \    for(auto [l,r]:intervals) if(r<l) throw std::invalid_argument(\"reversed\
    \ color interval\");\n    const bool closed=mode==IntervalOverlap::Closed;\n \
    \   std::vector<Id> order(intervals.size());std::iota(order.begin(),order.end(),Id{0});\n\
    \    std::sort(order.begin(),order.end(),[&](Id i,Id j) {\n        const auto\
    \ [li,ri]=intervals[i];const auto [lj,rj]=intervals[j];\n        return std::tuple{li,ri,i}<std::tuple{lj,rj,j};\n\
    \    });\n    std::priority_queue<Room,std::vector<Room>,std::greater<Room>> occupied;\n\
    \    std::priority_queue<Id,std::vector<Id>,std::greater<Id>> available;\n   \
    \ IntervalGraphColoring ans{0,std::vector<Id>(intervals.size()),{},std::nullopt};\n\
    \    for(Id i:order) {\n        const auto [l,r]=intervals[i];\n        if(!closed\
    \ && l==r) continue;\n        while(!occupied.empty() && (closed?occupied.top().first<l:occupied.top().first<=l))\
    \ {\n            available.push(occupied.top().second);occupied.pop();\n     \
    \   }\n        Id c;\n        if(available.empty()) {\n            c=ans.color_count++;ans.overlap_point=l;\n\
    \        } else { c=available.top();available.pop(); }\n        ans.color[i]=c;\n\
    \        occupied.emplace(r,c);\n    }\n    if(ans.overlap_point) {\n        const\
    \ I t=*ans.overlap_point;\n        ans.clique.reserve(ans.color_count);\n    \
    \    for(Id i=0;i<intervals.size();++i) {\n            auto [l,r]=intervals[i];\n\
    \            if(l<=t && (closed?t<=r:t<r)) ans.clique.push_back(i);\n        }\n\
    \    } else if(!intervals.empty()) {\n        ans.color_count=1;\n        ans.clique.push_back(0);\n\
    \    }\n    return ans;\n}\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/IntervalGraphColoring.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/IntervalGraphColoring.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <numeric>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\nstruct ColorInterval { std::int64_t left,right; };\nenum class\
    \ IntervalOverlap { HalfOpen, Closed };\nstruct IntervalGraphColoring {\n    std::size_t\
    \ color_count;\n    std::vector<std::size_t> color,clique;\n    std::optional<std::int64_t>\
    \ overlap_point;\n};\n\n// Half-open empty intervals are isolated graph vertices.\n\
    inline IntervalGraphColoring color_interval_graph(std::span<const ColorInterval>\
    \ intervals,\n    IntervalOverlap mode=IntervalOverlap::HalfOpen) {\n    using\
    \ Id=std::size_t;\n    using I=std::int64_t;\n    using Room=std::pair<I,Id>;\n\
    \    for(auto [l,r]:intervals) if(r<l) throw std::invalid_argument(\"reversed\
    \ color interval\");\n    const bool closed=mode==IntervalOverlap::Closed;\n \
    \   std::vector<Id> order(intervals.size());std::iota(order.begin(),order.end(),Id{0});\n\
    \    std::sort(order.begin(),order.end(),[&](Id i,Id j) {\n        const auto\
    \ [li,ri]=intervals[i];const auto [lj,rj]=intervals[j];\n        return std::tuple{li,ri,i}<std::tuple{lj,rj,j};\n\
    \    });\n    std::priority_queue<Room,std::vector<Room>,std::greater<Room>> occupied;\n\
    \    std::priority_queue<Id,std::vector<Id>,std::greater<Id>> available;\n   \
    \ IntervalGraphColoring ans{0,std::vector<Id>(intervals.size()),{},std::nullopt};\n\
    \    for(Id i:order) {\n        const auto [l,r]=intervals[i];\n        if(!closed\
    \ && l==r) continue;\n        while(!occupied.empty() && (closed?occupied.top().first<l:occupied.top().first<=l))\
    \ {\n            available.push(occupied.top().second);occupied.pop();\n     \
    \   }\n        Id c;\n        if(available.empty()) {\n            c=ans.color_count++;ans.overlap_point=l;\n\
    \        } else { c=available.top();available.pop(); }\n        ans.color[i]=c;\n\
    \        occupied.emplace(r,c);\n    }\n    if(ans.overlap_point) {\n        const\
    \ I t=*ans.overlap_point;\n        ans.clique.reserve(ans.color_count);\n    \
    \    for(Id i=0;i<intervals.size();++i) {\n            auto [l,r]=intervals[i];\n\
    \            if(l<=t && (closed?t<=r:t<r)) ans.clique.push_back(i);\n        }\n\
    \    } else if(!intervals.empty()) {\n        ans.color_count=1;\n        ans.clique.push_back(0);\n\
    \    }\n    return ans;\n}\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/IntervalGraphColoring.hpp
  requiredBy:
  - fast/graph/IntervalGraphDistanceIndex.hpp
  - benchmarks/interval_graph_distance_index.cpp
  - tests/interval_graph_distance_index.cpp
  - tests/daily_interval_graph_coloring.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/IntervalGraphColoring.hpp
layout: document
title: "\u533A\u9593\u30B0\u30E9\u30D5\u306E\u6700\u5C0F\u5F69\u8272 (IntervalGraphColoring)"
---

区間が複数与えられる。重なる区間を別の色に分けるのに必要な最小の色数と、各区間の色を求める。

## 問題例

区間集合を互いに重ならない部分集合に最小個数で分割し、各区間の色を構成する。

## API

- `color_interval_graph(intervals, mode)`: 各区間は `ColorInterval{left,right}`。符号付き 64 ビット座標で `left <= right`。逆順の端点は std::invalid_argument。
- `mode` は既定の `IntervalOverlap::HalfOpen`（右端を含まない）か `Closed`（両端を含む）。
- `color_count` は最小色数、`color[i]` は区間 $i$ の0 始まりの色番号、`clique` は色数と同じサイズのグラフ上のクリークの入力 ID 列。
- `overlap_point` は `clique` の各区間が含む一点。入力が空、または全区間が半開の空区間なら `nullopt`。後者はグラフ上の1頂点クリークを返すが、共通する座標があるわけではない。`overlap_point` が存在する場合は、最大数の区間が重なる最小の座標で、`clique` はその点を含む全区間を入力順に並べたもの。
- 半開の空区間は孤立頂点とし、ほかのどの区間とも色を共有できる。非空の入力が空区間のみなら色数は 1。入力自体が空なら色数 0。閉区間 `[x,x]` は空ではなく、点 x を含む。端が等しい `[a,b]` と `[b,c]` は重なるが、半開の `[a,b)` と `[b,c)` は重ならない。座標の加減算はしないため、符号付き64ビットの両端も使える。

## 計算量

時間 $O(N\log N)$、領域 $O(N)$。

入力サイズが $1$ 以下なら定数時間・領域。
$N$ は入力区間数です。重なる区間対を列挙しません。 C++20、AVX2 不要です。

開始順に処理して使用が終わった色を再利用する。新しい色が必要な時点では、すべての使用中区間が新しい区間と同時に重なる。

```cpp
#include "daily/graph/IntervalGraphColoring.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<ColorInterval> intervals{ {0, 3}, {3, 5}, {2, 4} };
    const auto result = color_interval_graph(intervals);
    assert(result.color_count == 2 && result.clique.size() == 2);
}
```
