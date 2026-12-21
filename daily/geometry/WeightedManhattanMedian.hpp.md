---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_weighted_manhattan_median.cpp
    title: tests/daily_weighted_manhattan_median.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/WeightedManhattanMedian.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/WeightedManhattanMedian.hpp
  bundledCode: "#line 2 \"daily/geometry/WeightedManhattanMedian.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/WeightedManhattanMedian.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily::planar {\n\nstruct WeightedManhattanPoint {\n    std::int64_t\
    \ x,y;\n    std::uint64_t weight;\n};\nstruct ManhattanMedianBox {\n    std::int64_t\
    \ min_x=INT64_MIN,max_x=INT64_MAX;\n    std::int64_t min_y=INT64_MIN,max_y=INT64_MAX;\n\
    };\nstruct WeightedManhattanMedianResult {\n    ManhattanMedianBox minimizers;\n\
    \    std::optional<std::uint64_t> cost;\n};\n\n// All sides are inclusive. If\
    \ the cost cannot fit in uint64_t, the box\n// is still exact and cost is nullopt.\n\
    inline WeightedManhattanMedianResult weighted_manhattan_median(\n        std::span<const\
    \ WeightedManhattanPoint> points,ManhattanMedianBox bounds={}) {\n    using I=std::int64_t;\n\
    \    using U=std::uint64_t;\n    constexpr auto max=std::numeric_limits<U>::max();\n\
    \    if(bounds.min_x>bounds.max_x||bounds.min_y>bounds.max_y)\n        throw std::invalid_argument(\"\
    empty Manhattan median box\");\n    U total=0;\n    for(auto p:points){\n    \
    \    if(p.weight>max-total)throw std::overflow_error(\"Manhattan median total\
    \ weight\");\n        total+=p.weight;\n    }\n    if(!total)return {bounds,U{0}};\n\
    \    std::vector<std::pair<I,U>> coords;\n    coords.reserve(points.size());\n\
    \    auto axis=[&](bool y,I low,I high){\n        coords.clear();\n        for(auto\
    \ p:points)if(p.weight)coords.emplace_back(y?p.y:p.x,p.weight);\n        std::sort(coords.begin(),coords.end());\n\
    \        // The two central ranks of the expanded weighted list.\n        U a=(total-1)/2,b=total/2;\n\
    \        I left=0,right=0;\n        bool found=false;\n        for(auto [x,w]:coords){\n\
    \            if(!found){\n                if(a<w){left=x;found=true;}\n      \
    \          else a-=w;\n            }\n            if(b<w){right=x;break;}\n  \
    \          b-=w;\n        }\n        return std::pair{std::clamp(left,low,high),std::clamp(right,low,high)};\n\
    \    };\n    auto [lx,rx]=axis(false,bounds.min_x,bounds.max_x);\n    auto [ly,ry]=axis(true,bounds.min_y,bounds.max_y);\n\
    \    const auto dist=[](I a,I b){return a<b?U(b)-U(a):U(a)-U(b);};\n    U cost=0;\n\
    \    WeightedManhattanMedianResult out{{lx,rx,ly,ry},std::nullopt};\n    for(auto\
    \ p:points)if(p.weight){\n        for(U d:{dist(p.x,lx),dist(p.y,ly)}){\n    \
    \        if(d>(max-cost)/p.weight)return out;\n            cost+=d*p.weight;\n\
    \        }\n    }\n    out.cost=cost;\n    return out;\n}\n\n} // namespace eez::daily::planar\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/WeightedManhattanMedian.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/WeightedManhattanMedian.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily::planar {\n\nstruct WeightedManhattanPoint {\n    std::int64_t\
    \ x,y;\n    std::uint64_t weight;\n};\nstruct ManhattanMedianBox {\n    std::int64_t\
    \ min_x=INT64_MIN,max_x=INT64_MAX;\n    std::int64_t min_y=INT64_MIN,max_y=INT64_MAX;\n\
    };\nstruct WeightedManhattanMedianResult {\n    ManhattanMedianBox minimizers;\n\
    \    std::optional<std::uint64_t> cost;\n};\n\n// All sides are inclusive. If\
    \ the cost cannot fit in uint64_t, the box\n// is still exact and cost is nullopt.\n\
    inline WeightedManhattanMedianResult weighted_manhattan_median(\n        std::span<const\
    \ WeightedManhattanPoint> points,ManhattanMedianBox bounds={}) {\n    using I=std::int64_t;\n\
    \    using U=std::uint64_t;\n    constexpr auto max=std::numeric_limits<U>::max();\n\
    \    if(bounds.min_x>bounds.max_x||bounds.min_y>bounds.max_y)\n        throw std::invalid_argument(\"\
    empty Manhattan median box\");\n    U total=0;\n    for(auto p:points){\n    \
    \    if(p.weight>max-total)throw std::overflow_error(\"Manhattan median total\
    \ weight\");\n        total+=p.weight;\n    }\n    if(!total)return {bounds,U{0}};\n\
    \    std::vector<std::pair<I,U>> coords;\n    coords.reserve(points.size());\n\
    \    auto axis=[&](bool y,I low,I high){\n        coords.clear();\n        for(auto\
    \ p:points)if(p.weight)coords.emplace_back(y?p.y:p.x,p.weight);\n        std::sort(coords.begin(),coords.end());\n\
    \        // The two central ranks of the expanded weighted list.\n        U a=(total-1)/2,b=total/2;\n\
    \        I left=0,right=0;\n        bool found=false;\n        for(auto [x,w]:coords){\n\
    \            if(!found){\n                if(a<w){left=x;found=true;}\n      \
    \          else a-=w;\n            }\n            if(b<w){right=x;break;}\n  \
    \          b-=w;\n        }\n        return std::pair{std::clamp(left,low,high),std::clamp(right,low,high)};\n\
    \    };\n    auto [lx,rx]=axis(false,bounds.min_x,bounds.max_x);\n    auto [ly,ry]=axis(true,bounds.min_y,bounds.max_y);\n\
    \    const auto dist=[](I a,I b){return a<b?U(b)-U(a):U(a)-U(b);};\n    U cost=0;\n\
    \    WeightedManhattanMedianResult out{{lx,rx,ly,ry},std::nullopt};\n    for(auto\
    \ p:points)if(p.weight){\n        for(U d:{dist(p.x,lx),dist(p.y,ly)}){\n    \
    \        if(d>(max-cost)/p.weight)return out;\n            cost+=d*p.weight;\n\
    \        }\n    }\n    out.cost=cost;\n    return out;\n}\n\n} // namespace eez::daily::planar\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/geometry/WeightedManhattanMedian.hpp
  requiredBy:
  - tests/daily_weighted_manhattan_median.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/WeightedManhattanMedian.hpp
layout: document
title: "\u91CD\u307F\u4ED8\u304D\u30DE\u30F3\u30CF\u30C3\u30BF\u30F3\u8DDD\u96E2\u548C\
  \u306E\u6700\u5C0F\u5316"
---

非負の重みを持つ整数座標の点列と、選択可能な位置を表す軸平行長方形に対して、
距離和 $\sum_i w_i(|x-x_i|+|y-y_i|)$ の最小値と、最小値を取る位置の全体を求める。

## API

- `eez::daily::planar::weighted_manhattan_median(points,bounds)`：
  `WeightedManhattanPoint{x,y,weight}` の列と
  `ManhattanMedianBox{min_x,max_x,min_y,max_y}` を渡す。点・端点の座標は `int64_t`、重みは `uint64_t`。端点はいずれも両側を含む。
- 結果の `minimizers` は、目的関数を最小化するすべての整数座標を含む長方形。
  `bounds` を省略すると、両座標は `int64_t` の全範囲を取れる。
- 結果の `cost` は最小距離和。値が `uint64_t` に収まらない場合は `nullopt` だが、
  `minimizers` はその場合も厳密。最小距離和が表現可能かどうかの判定は厳密で、ちょうど `UINT64_MAX` の距離和は値として返す。
- 空の点列、または全重みが0の場合、最適解は指定範囲の全体で距離和は 0。
  範囲の上下が逆なら `invalid_argument`、重み和が `uint64_t` を超える場合は `overflow_error`。

## 計算量

点数を $N$ とすると、時間 $O(N\log N)$、追加領域 $O(N)$。
座標ごとに目的関数を分離し、重み付き中央値の両端を許容範囲に収める。

## 適用例

倉庫の位置と出荷量、配送拠点を置ける区画に対して、マンハッタン距離で測った輸送費の最小値と候補地の範囲を求める。
