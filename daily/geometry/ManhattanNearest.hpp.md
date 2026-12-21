---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_grid_and_lattice.cpp
    title: tests/daily_grid_and_lattice.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/ManhattanNearest.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ManhattanNearest.hpp
  bundledCode: "#line 2 \"daily/geometry/ManhattanNearest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ManhattanNearest.hpp.html\n\
    #line 2 \"daily/geometry/IntegerGeometry.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/IntegerGeometry.hpp.html\n\
    #include <algorithm>\n#include <compare>\n#include <cstdint>\n\nnamespace eez::daily\
    \ {\n\n// Each coordinate must lie in [-10^9, 10^9].\nstruct IntPoint {\n    std::int64_t\
    \ x, y;\n    friend auto operator<=>(const IntPoint&, const IntPoint&) = default;\n\
    };\n\nconstexpr std::int64_t cross(IntPoint a, IntPoint b, IntPoint c) {\n   \
    \ return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);\n}\nconstexpr\
    \ int orientation(IntPoint a, IntPoint b, IntPoint c) {\n    auto v = cross(a,\
    \ b, c);\n    return (v > 0) - (v < 0);\n}\nconstexpr bool on_segment(IntPoint\
    \ a, IntPoint b, IntPoint p) {\n    return cross(a, b, p) == 0 && std::min(a,\
    \ b) <= p && p <= std::max(a, b);\n}\nconstexpr std::int64_t squared_distance(IntPoint\
    \ a, IntPoint b) {\n    auto x = a.x - b.x, y = a.y - b.y;\n    return x * x +\
    \ y * y;\n}\n\nenum class SegmentRelation { disjoint, touch, proper_cross, overlap\
    \ };\nconstexpr SegmentRelation segment_relation(IntPoint a, IntPoint b, IntPoint\
    \ c, IntPoint d) {\n    using R = SegmentRelation;\n    int x = orientation(a,\
    \ b, c), y = orientation(a, b, d);\n    int u = orientation(c, d, a), v = orientation(c,\
    \ d, b);\n    if (!(x || y || u || v)) {\n        auto lo = std::max(std::min(a,\
    \ b), std::min(c, d));\n        auto hi = std::min(std::max(a, b), std::max(c,\
    \ d));\n        return hi < lo ? R::disjoint : hi == lo ? R::touch : R::overlap;\n\
    \    }\n    if (x * y < 0 && u * v < 0) return R::proper_cross;\n    if (on_segment(a,\
    \ b, c) || on_segment(a, b, d) ||\n        on_segment(c, d, a) || on_segment(c,\
    \ d, b)) return R::touch;\n    return R::disjoint;\n}\n\n} // namespace eez::daily\n\
    #line 5 \"daily/geometry/ManhattanNearest.hpp\"\n#include <cstddef>\n#line 7 \"\
    daily/geometry/ManhattanNearest.hpp\"\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <tuple>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nstruct ManhattanNeighbor { std::size_t id; std::int64_t distance; };\n\n// Coordinates\
    \ are in [-10^9,10^9]. Ties favor the smallest site index.\ninline std::vector<std::optional<ManhattanNeighbor>>\
    \ manhattan_nearest(\n    std::span<const IntPoint> sites, std::span<const IntPoint>\
    \ queries) {\n    using I = std::int64_t;\n    using Index = std::size_t;\n  \
    \  const auto none = std::numeric_limits<Index>::max();\n    struct Event {\n\
    \        I x, y;\n        bool query;\n        Index id;\n    };\n    struct Best\
    \ { I score = 0; Index id = std::numeric_limits<Index>::max(); };\n    const auto\
    \ better = [](Best a, Best b) {\n        return b.id == std::numeric_limits<Index>::max()\
    \ ||\n               (a.id != std::numeric_limits<Index>::max() &&\n         \
    \       (a.score > b.score || (a.score == b.score && a.id < b.id)));\n    };\n\
    \    std::vector<std::optional<ManhattanNeighbor>> out(queries.size());\n    if\
    \ (sites.empty() || queries.empty()) return out;\n    for (I sx : {-1, 1}) for\
    \ (I sy : {-1, 1}) {\n        std::vector<Event> events;\n        std::vector<I>\
    \ ys;\n        for (Index i = 0; i < sites.size(); ++i) {\n            events.push_back({sx\
    \ * sites[i].x, sy * sites[i].y, false, i});\n            ys.push_back(sy * sites[i].y);\n\
    \        }\n        for (Index i = 0; i < queries.size(); ++i)\n            events.push_back({sx\
    \ * queries[i].x, sy * queries[i].y, true, i});\n        std::sort(events.begin(),\
    \ events.end(), [](const Event& a, const Event& b) {\n            return std::tie(a.x,\
    \ a.query) < std::tie(b.x, b.query);\n        });\n        std::sort(ys.begin(),\
    \ ys.end());\n        ys.erase(std::unique(ys.begin(), ys.end()), ys.end());\n\
    \        std::vector<Best> fw(ys.size() + 1);\n        for (auto e : events) {\n\
    \            Index k = std::upper_bound(ys.begin(), ys.end(), e.y) - ys.begin();\n\
    \            if (!e.query) {\n                const Best v{e.x + e.y, e.id};\n\
    \                for (; k < fw.size(); k += k & (Index(0) - k))\n            \
    \        if (better(v, fw[k])) fw[k] = v;\n            } else {\n            \
    \    Best got;\n                for (; k; k &= k - 1)\n                    if\
    \ (better(fw[k], got)) got = fw[k];\n                if (got.id == none) continue;\n\
    \                auto d = e.x + e.y - got.score;\n                auto& ans =\
    \ out[e.id];\n                if (!ans || std::tie(d, got.id) < std::tie(ans->distance,\
    \ ans->id))\n                    ans = ManhattanNeighbor{got.id, d};\n       \
    \     }\n        }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ManhattanNearest.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/ManhattanNearest.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n#include\
    \ <tuple>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct ManhattanNeighbor\
    \ { std::size_t id; std::int64_t distance; };\n\n// Coordinates are in [-10^9,10^9].\
    \ Ties favor the smallest site index.\ninline std::vector<std::optional<ManhattanNeighbor>>\
    \ manhattan_nearest(\n    std::span<const IntPoint> sites, std::span<const IntPoint>\
    \ queries) {\n    using I = std::int64_t;\n    using Index = std::size_t;\n  \
    \  const auto none = std::numeric_limits<Index>::max();\n    struct Event {\n\
    \        I x, y;\n        bool query;\n        Index id;\n    };\n    struct Best\
    \ { I score = 0; Index id = std::numeric_limits<Index>::max(); };\n    const auto\
    \ better = [](Best a, Best b) {\n        return b.id == std::numeric_limits<Index>::max()\
    \ ||\n               (a.id != std::numeric_limits<Index>::max() &&\n         \
    \       (a.score > b.score || (a.score == b.score && a.id < b.id)));\n    };\n\
    \    std::vector<std::optional<ManhattanNeighbor>> out(queries.size());\n    if\
    \ (sites.empty() || queries.empty()) return out;\n    for (I sx : {-1, 1}) for\
    \ (I sy : {-1, 1}) {\n        std::vector<Event> events;\n        std::vector<I>\
    \ ys;\n        for (Index i = 0; i < sites.size(); ++i) {\n            events.push_back({sx\
    \ * sites[i].x, sy * sites[i].y, false, i});\n            ys.push_back(sy * sites[i].y);\n\
    \        }\n        for (Index i = 0; i < queries.size(); ++i)\n            events.push_back({sx\
    \ * queries[i].x, sy * queries[i].y, true, i});\n        std::sort(events.begin(),\
    \ events.end(), [](const Event& a, const Event& b) {\n            return std::tie(a.x,\
    \ a.query) < std::tie(b.x, b.query);\n        });\n        std::sort(ys.begin(),\
    \ ys.end());\n        ys.erase(std::unique(ys.begin(), ys.end()), ys.end());\n\
    \        std::vector<Best> fw(ys.size() + 1);\n        for (auto e : events) {\n\
    \            Index k = std::upper_bound(ys.begin(), ys.end(), e.y) - ys.begin();\n\
    \            if (!e.query) {\n                const Best v{e.x + e.y, e.id};\n\
    \                for (; k < fw.size(); k += k & (Index(0) - k))\n            \
    \        if (better(v, fw[k])) fw[k] = v;\n            } else {\n            \
    \    Best got;\n                for (; k; k &= k - 1)\n                    if\
    \ (better(fw[k], got)) got = fw[k];\n                if (got.id == none) continue;\n\
    \                auto d = e.x + e.y - got.score;\n                auto& ans =\
    \ out[e.id];\n                if (!ans || std::tie(d, got.id) < std::tie(ans->distance,\
    \ ans->id))\n                    ans = ManhattanNeighbor{got.id, d};\n       \
    \     }\n        }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/ManhattanNearest.hpp
  requiredBy:
  - tests/daily_grid_and_lattice.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/ManhattanNearest.hpp
layout: document
title: "\u30DE\u30F3\u30CF\u30C3\u30BF\u30F3\u8DDD\u96E2\u306E\u4E00\u62EC\u6700\u8FD1\
  \u70B9"
---

候補点列と問い合わせ点列に対して、各問い合わせ点とのマンハッタン距離が最小の候補点と、その距離を求める。

## API

- `eez::daily::manhattan_nearest(sites,queries)`：問い合わせ順の `optional<ManhattanNeighbor>` の列。
  `id` は `sites` の0始まり添字。`distance` は $|x-x_q|+|y-y_q|$ の最小値。同距離なら最小の `id`。
- 候補点が空ならすべて `nullopt`、問い合わせが空なら結果も空。候補点の索引を保持するAPIではなく、各呼び出しで候補と問い合わせを一括処理する。

両方とも `IntPoint` の列。重複点は元の添字で区別する。各座標は $[-10^9,10^9]$ で、範囲の検査はしない。距離は `int64_t`。

点数 $N>0$、問い合わせ数 $Q>0$ に対し、時間 $O((N+Q)\log(N+Q))$、追加領域 $O(N+Q)$。$Q=0$ なら定数時間、$N=0$ なら結果の確保に $O(Q)$ 時間・領域。
座標の符号を変えた4方向の走査で、問い合わせ点の左下にある点の $x+y$ の最大値を求める。

## 使用例

~~~cpp
#include "daily/geometry/ManhattanNearest.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint sites[]{ {-1, 0}, {1, 0}, {-1, 0}};
    const IntPoint queries[]{ {0, 0}, {1, 0}};
    const auto res = manhattan_nearest(sites, queries);
    assert(res[0] && res[0]->id == 0 && res[0]->distance == 1);
    assert(res[1] && res[1]->id == 1 && res[1]->distance == 0);
}
~~~
