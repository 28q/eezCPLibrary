---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_point_line_cover.cpp
    title: tests/daily_point_line_cover.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/PointLineCover.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PointLineCover.hpp
  bundledCode: "#line 2 \"daily/geometry/PointLineCover.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PointLineCover.hpp.html\n\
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
    #line 5 \"daily/geometry/PointLineCover.hpp\"\n#include <cstddef>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct PointCoverLine {\n    std::size_t\
    \ first, second;\n    // Distinct IDs describe their supporting line. Identical\
    \ IDs describe y = points[first].y.\n};\n\n// Returns at most k lines covering\
    \ the input, or nullopt. Not a minimum-cardinality witness.\ninline std::optional<std::vector<PointCoverLine>>\n\
    point_line_cover(std::span<const IntPoint> points, std::size_t k) {\n    using\
    \ Id = std::size_t;\n    for (const auto p : points)\n        if (p.x < -1000000000LL\
    \ || p.x > 1000000000LL ||\n            p.y < -1000000000LL || p.y > 1000000000LL)\n\
    \            throw std::invalid_argument(\"point_line_cover coordinate outside\
    \ [-1e9,1e9]\");\n    if (points.empty()) return std::vector<PointCoverLine>{};\n\
    \    if (k == 0) return std::nullopt;\n    std::vector<Id> ids(points.size());\n\
    \    std::iota(ids.begin(), ids.end(), Id(0));\n    std::sort(ids.begin(), ids.end(),\
    \ [&](Id a, Id b) {\n        return points[a] != points[b] ? points[a] < points[b]\
    \ : a < b;\n    });\n    ids.erase(std::unique(ids.begin(), ids.end(), [&](Id\
    \ a, Id b) {\n        return points[a] == points[b];\n    }), ids.end());\n  \
    \  std::vector<PointCoverLine> out;\n    const auto dfs = [&](auto&& self, const\
    \ std::vector<Id>& rem, Id left) -> bool {\n        const Id m = rem.size();\n\
    \        if (m == 0) return true;\n        if (left == 0) return false;\n    \
    \    if (left >= m / 2 + m % 2) {\n            for (Id i = 0; i + 1 < m; i +=\
    \ 2)\n                out.push_back({rem[i], rem[i + 1]});\n            if (m\
    \ % 2) out.push_back({rem.back(), rem.back()});\n            return true;\n  \
    \      }\n        std::vector<Id> next;\n        next.reserve(m - 2);\n      \
    \  // At least two of these left+1 distinct positions share a line in any solution.\n\
    \        for (Id i = 0; i <= left; ++i) {\n            for (Id j = 0; j < i; ++j)\
    \ {\n                const Id a = rem[j], b = rem[i];\n                next.clear();\n\
    \                for (const Id c : rem)\n                    if (cross(points[a],\
    \ points[b], points[c]) != 0) next.push_back(c);\n                out.push_back({a,\
    \ b});\n                if (self(self, next, left - 1)) return true;\n       \
    \         out.pop_back();\n            }\n        }\n        return false;\n \
    \   };\n    if (!dfs(dfs, ids, k)) return std::nullopt;\n    return out;\n}\n\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PointLineCover.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/PointLineCover.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct PointCoverLine\
    \ {\n    std::size_t first, second;\n    // Distinct IDs describe their supporting\
    \ line. Identical IDs describe y = points[first].y.\n};\n\n// Returns at most\
    \ k lines covering the input, or nullopt. Not a minimum-cardinality witness.\n\
    inline std::optional<std::vector<PointCoverLine>>\npoint_line_cover(std::span<const\
    \ IntPoint> points, std::size_t k) {\n    using Id = std::size_t;\n    for (const\
    \ auto p : points)\n        if (p.x < -1000000000LL || p.x > 1000000000LL ||\n\
    \            p.y < -1000000000LL || p.y > 1000000000LL)\n            throw std::invalid_argument(\"\
    point_line_cover coordinate outside [-1e9,1e9]\");\n    if (points.empty()) return\
    \ std::vector<PointCoverLine>{};\n    if (k == 0) return std::nullopt;\n    std::vector<Id>\
    \ ids(points.size());\n    std::iota(ids.begin(), ids.end(), Id(0));\n    std::sort(ids.begin(),\
    \ ids.end(), [&](Id a, Id b) {\n        return points[a] != points[b] ? points[a]\
    \ < points[b] : a < b;\n    });\n    ids.erase(std::unique(ids.begin(), ids.end(),\
    \ [&](Id a, Id b) {\n        return points[a] == points[b];\n    }), ids.end());\n\
    \    std::vector<PointCoverLine> out;\n    const auto dfs = [&](auto&& self, const\
    \ std::vector<Id>& rem, Id left) -> bool {\n        const Id m = rem.size();\n\
    \        if (m == 0) return true;\n        if (left == 0) return false;\n    \
    \    if (left >= m / 2 + m % 2) {\n            for (Id i = 0; i + 1 < m; i +=\
    \ 2)\n                out.push_back({rem[i], rem[i + 1]});\n            if (m\
    \ % 2) out.push_back({rem.back(), rem.back()});\n            return true;\n  \
    \      }\n        std::vector<Id> next;\n        next.reserve(m - 2);\n      \
    \  // At least two of these left+1 distinct positions share a line in any solution.\n\
    \        for (Id i = 0; i <= left; ++i) {\n            for (Id j = 0; j < i; ++j)\
    \ {\n                const Id a = rem[j], b = rem[i];\n                next.clear();\n\
    \                for (const Id c : rem)\n                    if (cross(points[a],\
    \ points[b], points[c]) != 0) next.push_back(c);\n                out.push_back({a,\
    \ b});\n                if (self(self, next, left - 1)) return true;\n       \
    \         out.pop_back();\n            }\n        }\n        return false;\n \
    \   };\n    if (!dfs(dfs, ids, k)) return std::nullopt;\n    return out;\n}\n\n\
    } // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/PointLineCover.hpp
  requiredBy:
  - tests/daily_point_line_cover.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/PointLineCover.hpp
layout: document
title: "\u5C11\u6570\u306E\u76F4\u7DDA\u306B\u3088\u308B\u70B9\u96C6\u5408\u306E\u88AB\
  \u8986"
---

## 問題

整数座標の点列と非負整数 $K$ に対して、全点が高々 $K$ 本の直線のいずれかに乗るか判定する。
乗る場合は覆う直線の一例を求める。

## API

- `eez::daily::point_line_cover(points, k)`：`std::span<const IntPoint>` の列を渡す。結果は `std::optional<std::vector<PointCoverLine>>` で、覆えなければ `std::nullopt`。
- 結果の各 `PointCoverLine{first, second}` は元の入力の0始まりの番号。番号が異なるときは2点を通る直線、同じときはその点を通る水平線。
- 重複座標を許し、同一座標の代表は最小の入力番号。空入力は空の直線列。最小本数、直線順、返す直線同士が異なることは保証しない。
- 各座標は $[-10^9,10^9]$。範囲外は `invalid_argument`。

~~~cpp
#include "daily/geometry/PointLineCover.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint p[]{ {0,0}, {0,1}, {1,1}, {1,-1}, {2,2} };
    assert(!point_line_cover(p, 1));
    const auto cover = point_line_cover(p, 2);
    assert(cover && cover->size() == 2);
}
~~~

## 計算量

残る直線数を $k$ とすると、残りの点のうち異なる $k+1$ 点を選ぶ。
覆えるなら、選んだ点のある2点が同じ直線に乗る。その候補を試し、直線上の全点を除いて再帰する。

入力長 $N\ge1$、$K\ge1$ の場合、時間 $O(N(\log N+\binom{K+1}{2}^{K}))$、追加空間 $O(N\min(N,K+1))$。
小さい $K$ 用。残りが $m$ 点で $\lceil m/2\rceil$ 本以上使える場合は、点を順に2個ずつ結んで終了する。$K=0$ でも全座標を検査し、空入力のみ覆える。空入力の処理は定数時間・領域。

## 検証問題

- [Codeforces 961D: Pair Of Lines](https://codeforces.com/problemset/problem/961/D)（$K=2$ の判定）
