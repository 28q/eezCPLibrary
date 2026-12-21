---
data:
  _extendedDependsOn: []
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
    - https://28q.github.io/eezCPLibrary/daily/geometry/GridDistanceTransform.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/GridDistanceTransform.hpp
  bundledCode: "#line 2 \"daily/geometry/GridDistanceTransform.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/GridDistanceTransform.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct GridNearestFeature {\n    std::int64_t distance_squared\
    \ = -1;\n    std::int64_t row = -1, column = -1;\n};\n\n// Exact squared Euclidean\
    \ distances; ties use lexicographically smallest (row,column).\ninline std::vector<std::vector<GridNearestFeature>>\n\
    grid_euclidean_distance_transform(const std::vector<std::vector<bool>>& feature)\
    \ {\n    using I = std::int64_t;\n    constexpr std::size_t limit = 1'000'000'000;\n\
    \    const auto w = feature.empty() ? 0 : feature.front().size();\n    if (feature.size()\
    \ > limit || w > limit)\n        throw std::length_error(\"distance grid axis\
    \ too large\");\n    const I n = feature.size(), m = w;\n    std::vector<std::vector<GridNearestFeature>>\
    \ out;\n    out.reserve(n);\n    for (I i = 0; i < n; ++i) {\n        if (feature[i].size()\
    \ != w) throw std::invalid_argument(\"ragged distance grid\");\n        auto&\
    \ row = out.emplace_back(w);\n        I last = -1;\n        for (I j = 0; j <\
    \ m; ++j) {\n            if (feature[i][j]) last = j;\n            if (last >=\
    \ 0) row[j] = {(j-last)*(j-last), i, last};\n        }\n        last = -1;\n \
    \       for (I j = m; j-- > 0;) {\n            if (feature[i][j]) last = j;\n\
    \            if (last < 0) continue;\n            I d = (last-j)*(last-j);\n \
    \           if (row[j].distance_squared < 0 || d < row[j].distance_squared)\n\
    \                row[j] = {d, i, last};\n        }\n    }\n    struct Arc { I\
    \ first, row, col, cost; };\n    std::vector<Arc> hull;\n    hull.reserve(n);\n\
    \    for (I j = 0; j < m; ++j) {\n        hull.clear();\n        for (I i = 0;\
    \ i < n; ++i) {\n            auto [d, row, col] = out[i][j];\n            if (d\
    \ < 0) continue;\n            I first = 0;\n            while (!hull.empty())\
    \ {\n                const auto& p = hull.back();\n                const I numer\
    \ = d + i*i - p.cost - p.row*p.row;\n                const I den = 2*(i-p.row);\n\
    \                // First integer where this parabola wins strictly (earlier row\
    \ wins ties).\n                first = numer/den - (numer%den < 0) + 1;\n    \
    \            if (first > p.first) break;\n                hull.pop_back();\n \
    \           }\n            if (hull.empty()) first = 0;\n            if (first\
    \ < n) hull.push_back({first, row, col, d});\n        }\n        if (hull.empty())\
    \ continue;\n        std::size_t k = 0;\n        for (I i = 0; i < n; ++i) {\n\
    \            if (k+1 < hull.size() && hull[k+1].first == i) ++k;\n           \
    \ const auto& p = hull[k];\n            const auto dy = i-p.row;\n           \
    \ out[i][j] = {dy*dy+p.cost, p.row, p.col};\n        }\n    }\n    return out;\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/GridDistanceTransform.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/GridDistanceTransform.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct GridNearestFeature {\n    std::int64_t distance_squared\
    \ = -1;\n    std::int64_t row = -1, column = -1;\n};\n\n// Exact squared Euclidean\
    \ distances; ties use lexicographically smallest (row,column).\ninline std::vector<std::vector<GridNearestFeature>>\n\
    grid_euclidean_distance_transform(const std::vector<std::vector<bool>>& feature)\
    \ {\n    using I = std::int64_t;\n    constexpr std::size_t limit = 1'000'000'000;\n\
    \    const auto w = feature.empty() ? 0 : feature.front().size();\n    if (feature.size()\
    \ > limit || w > limit)\n        throw std::length_error(\"distance grid axis\
    \ too large\");\n    const I n = feature.size(), m = w;\n    std::vector<std::vector<GridNearestFeature>>\
    \ out;\n    out.reserve(n);\n    for (I i = 0; i < n; ++i) {\n        if (feature[i].size()\
    \ != w) throw std::invalid_argument(\"ragged distance grid\");\n        auto&\
    \ row = out.emplace_back(w);\n        I last = -1;\n        for (I j = 0; j <\
    \ m; ++j) {\n            if (feature[i][j]) last = j;\n            if (last >=\
    \ 0) row[j] = {(j-last)*(j-last), i, last};\n        }\n        last = -1;\n \
    \       for (I j = m; j-- > 0;) {\n            if (feature[i][j]) last = j;\n\
    \            if (last < 0) continue;\n            I d = (last-j)*(last-j);\n \
    \           if (row[j].distance_squared < 0 || d < row[j].distance_squared)\n\
    \                row[j] = {d, i, last};\n        }\n    }\n    struct Arc { I\
    \ first, row, col, cost; };\n    std::vector<Arc> hull;\n    hull.reserve(n);\n\
    \    for (I j = 0; j < m; ++j) {\n        hull.clear();\n        for (I i = 0;\
    \ i < n; ++i) {\n            auto [d, row, col] = out[i][j];\n            if (d\
    \ < 0) continue;\n            I first = 0;\n            while (!hull.empty())\
    \ {\n                const auto& p = hull.back();\n                const I numer\
    \ = d + i*i - p.cost - p.row*p.row;\n                const I den = 2*(i-p.row);\n\
    \                // First integer where this parabola wins strictly (earlier row\
    \ wins ties).\n                first = numer/den - (numer%den < 0) + 1;\n    \
    \            if (first > p.first) break;\n                hull.pop_back();\n \
    \           }\n            if (hull.empty()) first = 0;\n            if (first\
    \ < n) hull.push_back({first, row, col, d});\n        }\n        if (hull.empty())\
    \ continue;\n        std::size_t k = 0;\n        for (I i = 0; i < n; ++i) {\n\
    \            if (k+1 < hull.size() && hull[k+1].first == i) ++k;\n           \
    \ const auto& p = hull[k];\n            const auto dy = i-p.row;\n           \
    \ out[i][j] = {dy*dy+p.cost, p.row, p.col};\n        }\n    }\n    return out;\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/geometry/GridDistanceTransform.hpp
  requiredBy:
  - tests/daily_grid_and_lattice.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/GridDistanceTransform.hpp
layout: document
title: "\u30B0\u30EA\u30C3\u30C9\u306E\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u8DDD\u96E2\
  \u5909\u63DB"
---

真のマスを印とする長方形グリッドに対して、各マスの最近接の印と平方ユークリッド距離を求める。

## API

- `eez::daily::grid_euclidean_distance_transform(feature)`：入力と同じ行数・列数の二次元配列。行・列は0始まりで、候補印 $(u,v)$ と照会マス $(i,j)$ の距離は $(i-u)^2+(j-v)^2$ で比較する。
  各要素は `{distance_squared, row, column}`、同距離なら行・列の辞書順で最小の印の座標。印の位置自身では距離0。
  印が一つもなければ三つの値が全て `-1`。

`feature` は `vector<vector<bool>>`、`true` が印。通行可否や障害物は表さない。行長が異なれば `invalid_argument`、縦横のどちらかが $10^9$ を超えれば `length_error`。空グリッドや列幅0でも入力形状を保つ。座標と平方距離は `int64_t`。

時間 $O(HW)$、出力を除く追加領域は $O(H)$。列幅 $0$ なら行の検査と空の出力行を用意する時間は $O(H)$。
各行で水平最近点を計算し、各列で二次関数の下包絡線を構築して垂直方向を加える。

## 使用例

~~~cpp
#include "daily/geometry/GridDistanceTransform.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::vector<bool>> a{ {true, false, true}};
    const auto result = grid_euclidean_distance_transform(a);
    assert(result[0][1].distance_squared == 1 && result[0][1].column == 0);
}
~~~
