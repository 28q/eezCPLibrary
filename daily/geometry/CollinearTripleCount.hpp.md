---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_collinear_triple_count.cpp
    title: tests/daily_collinear_triple_count.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/CollinearTripleCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/CollinearTripleCount.hpp
  bundledCode: "#line 2 \"daily/geometry/CollinearTripleCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/CollinearTripleCount.hpp.html\n\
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
    #line 5 \"daily/geometry/CollinearTripleCount.hpp\"\n#include <cstddef>\n#line\
    \ 7 \"daily/geometry/CollinearTripleCount.hpp\"\n#include <numeric>\n#include\
    \ <span>\n#include <stdexcept>\n#include <tuple>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nstruct CollinearTripleCounts {\n    std::uint64_t collinear\
    \ = 0, noncollinear = 0;\n    std::vector<std::uint64_t> collinear_through;\n\n\
    \    std::uint64_t noncollinear_through(std::size_t i) const {\n        const\
    \ auto equal = collinear_through.at(i);\n        const auto n = std::uint64_t(collinear_through.size());\n\
    \        return n < 3 ? 0 : (n - 1) * (n - 2) / 2 - equal;\n    }\n};\n\ninline\
    \ CollinearTripleCounts collinear_triple_counts(std::span<const IntPoint> points)\
    \ {\n    using U = std::uint64_t;\n    using I = std::size_t;\n    const I n =\
    \ points.size();\n    if (n > 4800000) throw std::length_error(\"collinear triple\
    \ count needs at most 4800000 points\");\n    for (const auto p : points)\n  \
    \      if (p.x < -1000000000LL || p.x > 1000000000LL ||\n            p.y < -1000000000LL\
    \ || p.y > 1000000000LL)\n            throw std::invalid_argument(\"collinear\
    \ triple count coordinate outside [-1e9,1e9]\");\n    CollinearTripleCounts out;\n\
    \    out.collinear_through.resize(n);\n    if (n < 3) return out;\n\n    std::vector<I>\
    \ order(n);\n    std::iota(order.begin(), order.end(), I(0));\n    std::sort(order.begin(),\
    \ order.end(), [&](I a, I b) { return points[a] < points[b]; });\n    std::vector<I>\
    \ first{0};\n    for (I i = 1; i < n; ++i)\n        if (points[order[i-1]] !=\
    \ points[order[i]]) first.push_back(i);\n    first.push_back(n);\n\n    const\
    \ auto choose2 = [](U x) -> U { return x < 2 ? 0 : x * (x - 1) / 2; };\n    using\
    \ Entry = std::tuple<std::int64_t, std::int64_t, U>;\n    const I unique = first.size()\
    \ - 1;\n    std::vector<Entry> dirs;\n    dirs.reserve(unique - 1);\n    U quotient\
    \ = 0, remainder = 0;\n    for (I i = 0; i < unique; ++i) {\n        const U same\
    \ = first[i+1] - first[i];\n        const auto p = points[order[first[i]]];\n\
    \        dirs.clear();\n        for (I j = 0; j < unique; ++j) {\n           \
    \ if (i == j) continue;\n            const auto q = points[order[first[j]]];\n\
    \            const auto dx = q.x - p.x, dy = q.y - p.y;\n            auto g =\
    \ std::gcd(dx, dy);\n            if (dx < 0 || (dx == 0 && dy < 0)) g = -g;\n\
    \            dirs.emplace_back(dx/g, dy/g, first[j+1] - first[j]);\n        }\n\
    \        U through = choose2(same - 1) + (same - 1) * (n - same);\n        std::sort(dirs.begin(),\
    \ dirs.end());\n        for (I j = 0; j < dirs.size();) {\n            auto [x,y,weight]\
    \ = dirs[j++];\n            while (j < dirs.size() && std::get<0>(dirs[j]) ==\
    \ x && std::get<1>(dirs[j]) == y)\n                weight += std::get<2>(dirs[j++]);\n\
    \            through += choose2(weight);\n        }\n        for (I j = first[i];\
    \ j < first[i+1]; ++j) out.collinear_through[order[j]] = through;\n        //\
    \ Each triple has three pivot IDs; divide before aggregation to avoid overflow.\n\
    \        quotient += (through / 3) * same;\n        remainder += (through % 3)\
    \ * same;\n    }\n    out.collinear = quotient + remainder / 3;\n    U a = n,\
    \ b = n - 1, c = n - 2;\n    if (a % 2 == 0) a /= 2; else b /= 2;\n    if (a %\
    \ 3 == 0) a /= 3; else if (b % 3 == 0) b /= 3; else c /= 3;\n    out.noncollinear\
    \ = a * b * c - out.collinear;\n    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/CollinearTripleCount.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/CollinearTripleCount.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <numeric>\n#include <span>\n#include <stdexcept>\n#include\
    \ <tuple>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct CollinearTripleCounts\
    \ {\n    std::uint64_t collinear = 0, noncollinear = 0;\n    std::vector<std::uint64_t>\
    \ collinear_through;\n\n    std::uint64_t noncollinear_through(std::size_t i)\
    \ const {\n        const auto equal = collinear_through.at(i);\n        const\
    \ auto n = std::uint64_t(collinear_through.size());\n        return n < 3 ? 0\
    \ : (n - 1) * (n - 2) / 2 - equal;\n    }\n};\n\ninline CollinearTripleCounts\
    \ collinear_triple_counts(std::span<const IntPoint> points) {\n    using U = std::uint64_t;\n\
    \    using I = std::size_t;\n    const I n = points.size();\n    if (n > 4800000)\
    \ throw std::length_error(\"collinear triple count needs at most 4800000 points\"\
    );\n    for (const auto p : points)\n        if (p.x < -1000000000LL || p.x >\
    \ 1000000000LL ||\n            p.y < -1000000000LL || p.y > 1000000000LL)\n  \
    \          throw std::invalid_argument(\"collinear triple count coordinate outside\
    \ [-1e9,1e9]\");\n    CollinearTripleCounts out;\n    out.collinear_through.resize(n);\n\
    \    if (n < 3) return out;\n\n    std::vector<I> order(n);\n    std::iota(order.begin(),\
    \ order.end(), I(0));\n    std::sort(order.begin(), order.end(), [&](I a, I b)\
    \ { return points[a] < points[b]; });\n    std::vector<I> first{0};\n    for (I\
    \ i = 1; i < n; ++i)\n        if (points[order[i-1]] != points[order[i]]) first.push_back(i);\n\
    \    first.push_back(n);\n\n    const auto choose2 = [](U x) -> U { return x <\
    \ 2 ? 0 : x * (x - 1) / 2; };\n    using Entry = std::tuple<std::int64_t, std::int64_t,\
    \ U>;\n    const I unique = first.size() - 1;\n    std::vector<Entry> dirs;\n\
    \    dirs.reserve(unique - 1);\n    U quotient = 0, remainder = 0;\n    for (I\
    \ i = 0; i < unique; ++i) {\n        const U same = first[i+1] - first[i];\n \
    \       const auto p = points[order[first[i]]];\n        dirs.clear();\n     \
    \   for (I j = 0; j < unique; ++j) {\n            if (i == j) continue;\n    \
    \        const auto q = points[order[first[j]]];\n            const auto dx =\
    \ q.x - p.x, dy = q.y - p.y;\n            auto g = std::gcd(dx, dy);\n       \
    \     if (dx < 0 || (dx == 0 && dy < 0)) g = -g;\n            dirs.emplace_back(dx/g,\
    \ dy/g, first[j+1] - first[j]);\n        }\n        U through = choose2(same -\
    \ 1) + (same - 1) * (n - same);\n        std::sort(dirs.begin(), dirs.end());\n\
    \        for (I j = 0; j < dirs.size();) {\n            auto [x,y,weight] = dirs[j++];\n\
    \            while (j < dirs.size() && std::get<0>(dirs[j]) == x && std::get<1>(dirs[j])\
    \ == y)\n                weight += std::get<2>(dirs[j++]);\n            through\
    \ += choose2(weight);\n        }\n        for (I j = first[i]; j < first[i+1];\
    \ ++j) out.collinear_through[order[j]] = through;\n        // Each triple has\
    \ three pivot IDs; divide before aggregation to avoid overflow.\n        quotient\
    \ += (through / 3) * same;\n        remainder += (through % 3) * same;\n    }\n\
    \    out.collinear = quotient + remainder / 3;\n    U a = n, b = n - 1, c = n\
    \ - 2;\n    if (a % 2 == 0) a /= 2; else b /= 2;\n    if (a % 3 == 0) a /= 3;\
    \ else if (b % 3 == 0) b /= 3; else c /= 3;\n    out.noncollinear = a * b * c\
    \ - out.collinear;\n    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/CollinearTripleCount.hpp
  requiredBy:
  - tests/daily_collinear_triple_count.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/CollinearTripleCount.hpp
layout: document
title: "\u540C\u4E00\u76F4\u7DDA\u4E0A\u306B\u3042\u308B\u4E09\u70B9\u7D44\u306E\u6570"
---

## 問題

整数座標の点列に対して、異なる入力番号からなる三点組のうち、同一直線上にある組と正の面積の三角形をなす組を数える。
各点を含む三点組についても同様に数える。同じ位置の点を別の入力番号で選べる。

## API

- `eez::daily::collinear_triple_counts(points)`：`IntPoint` の列を渡す。返値の `collinear` と `noncollinear` は全体の組数。
- `collinear_through[i]`、`noncollinear_through(i)` は0始まりの番号 $i$ を含む組の数。番号は順不同。同じ座標の点を2個以上含む組は面積0。
  `noncollinear_through(i)` の範囲外の番号は `std::out_of_range`。点数が3未満なら有効な各番号の個数は0。
- 各座標は $[-10^9,10^9]$。範囲外なら `invalid_argument`。点数上限は $4\,800\,000$、超過なら `length_error`。個数は `uint64_t`。

~~~cpp
#include "daily/geometry/CollinearTripleCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint p[]{ {0,0}, {0,0}, {2,0}, {0,1} };
    const auto count = collinear_triple_counts(p);
    assert(count.collinear == 2 && count.noncollinear == 2);
    assert(count.collinear_through[0] == 2 && count.noncollinear_through(0) == 1);
}
~~~

## 計算量

同じ座標の点をまとめ、基準点からの差分を符号込みで正規化する。向きが逆でも同じ直線の組として数える。
各組が基準番号ごとの集計に3回現れるので、合計を3で割る。

入力長 $N$、異なる座標数 $U$ に対して時間 $O(N\log N+U^2\log U)$、領域 $O(N)$。
$N$ の上限は個数の型に由来し、$U$ が大きい場合は二乗時間に注意。

## 検証問題

- [AtCoder ABC224 C: Triangle?](https://atcoder.jp/contests/abc224/tasks/abc224_c)（座標が重複しない場合の非共線な組の数）
