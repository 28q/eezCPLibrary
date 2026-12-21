---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_curve_and_box.cpp
    title: tests/daily_curve_and_box.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/DiscreteFrechet.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/DiscreteFrechet.hpp
  bundledCode: "#line 2 \"daily/geometry/DiscreteFrechet.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/DiscreteFrechet.hpp.html\n\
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
    #line 5 \"daily/geometry/DiscreteFrechet.hpp\"\n#include <cstddef>\n#line 7 \"\
    daily/geometry/DiscreteFrechet.hpp\"\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct DiscreteFrechetResult {\n    std::int64_t distance_squared;\n\
    \    std::vector<std::pair<std::size_t,std::size_t>> correspondence;\n};\n\ninline\
    \ std::optional<DiscreteFrechetResult> discrete_frechet(\n    std::span<const\
    \ IntPoint> a,std::span<const IntPoint> b,bool reconstruct=true) {\n    const\
    \ auto n=a.size(),m=b.size();\n    if(!n||!m){\n        if(n||m)return std::nullopt;\n\
    \        return DiscreteFrechetResult{0,{}};\n    }\n    constexpr auto inf=std::numeric_limits<std::int64_t>::max();\n\
    \    std::vector<std::int64_t> row(m,inf),next(m,inf);\n    std::vector<std::uint8_t>\
    \ parent;\n    if(reconstruct){\n        if(n>parent.max_size()/m)throw std::length_error(\"\
    Fr\xE9chet correspondence too large\");\n        parent.resize(n*m);\n    }\n\
    \    for(std::size_t i=0;i<n;++i){\n        for(std::size_t j=0;j<m;++j){\n  \
    \          std::int64_t best=inf;\n            std::uint8_t which=0;\n       \
    \     if(i&&j){best=row[j-1];which=1;}\n            if(i&&row[j]<best){best=row[j];which=2;}\n\
    \            if(j&&next[j-1]<best){best=next[j-1];which=3;}\n            if(!i&&!j)best=0;\n\
    \            next[j]=std::max(best,squared_distance(a[i],b[j]));\n           \
    \ if(reconstruct)parent[i*m+j]=which;\n        }\n        row.swap(next);\n  \
    \  }\n    DiscreteFrechetResult out{row.back(),{}};\n    if(reconstruct){\n  \
    \      auto i=n-1,j=m-1;\n        for(;;){\n            out.correspondence.emplace_back(i,j);\n\
    \            auto k=parent[i*m+j];\n            if(!k)break;\n            if(k==1||k==2)--i;\n\
    \            if(k==1||k==3)--j;\n        }\n        std::reverse(out.correspondence.begin(),out.correspondence.end());\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/DiscreteFrechet.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/DiscreteFrechet.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nstruct DiscreteFrechetResult {\n    std::int64_t distance_squared;\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ correspondence;\n};\n\ninline std::optional<DiscreteFrechetResult> discrete_frechet(\n\
    \    std::span<const IntPoint> a,std::span<const IntPoint> b,bool reconstruct=true)\
    \ {\n    const auto n=a.size(),m=b.size();\n    if(!n||!m){\n        if(n||m)return\
    \ std::nullopt;\n        return DiscreteFrechetResult{0,{}};\n    }\n    constexpr\
    \ auto inf=std::numeric_limits<std::int64_t>::max();\n    std::vector<std::int64_t>\
    \ row(m,inf),next(m,inf);\n    std::vector<std::uint8_t> parent;\n    if(reconstruct){\n\
    \        if(n>parent.max_size()/m)throw std::length_error(\"Fr\xE9chet correspondence\
    \ too large\");\n        parent.resize(n*m);\n    }\n    for(std::size_t i=0;i<n;++i){\n\
    \        for(std::size_t j=0;j<m;++j){\n            std::int64_t best=inf;\n \
    \           std::uint8_t which=0;\n            if(i&&j){best=row[j-1];which=1;}\n\
    \            if(i&&row[j]<best){best=row[j];which=2;}\n            if(j&&next[j-1]<best){best=next[j-1];which=3;}\n\
    \            if(!i&&!j)best=0;\n            next[j]=std::max(best,squared_distance(a[i],b[j]));\n\
    \            if(reconstruct)parent[i*m+j]=which;\n        }\n        row.swap(next);\n\
    \    }\n    DiscreteFrechetResult out{row.back(),{}};\n    if(reconstruct){\n\
    \        auto i=n-1,j=m-1;\n        for(;;){\n            out.correspondence.emplace_back(i,j);\n\
    \            auto k=parent[i*m+j];\n            if(!k)break;\n            if(k==1||k==2)--i;\n\
    \            if(k==1||k==3)--j;\n        }\n        std::reverse(out.correspondence.begin(),out.correspondence.end());\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/DiscreteFrechet.hpp
  requiredBy:
  - tests/daily_curve_and_box.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/DiscreteFrechet.hpp
layout: document
title: "\u6298\u308C\u7DDA\u306E\u96E2\u6563\u30D5\u30EC\u30B7\u30A7\u8DDD\u96E2\u3068\
  \u5BFE\u5FDC"
---

2つの点列に対して、両方の連続した順序を保つ添字の対応のうち、対応点間の最大ユークリッド距離を最小にした値を求める。

## API

- `eez::daily::discrete_frechet(a,b,reconstruct=true)`：`distance_squared` は離散フレシェ距離の正確な平方値。復元が有効なら `correspondence` に0始まり添字の組を始点から順に並べる。無効なら対応列は空。
- 対応は両方の始点から終点まで進み、各ステップで一方または両方の添字を1増やす。どちらの点列でも点を飛ばさない。折れ線の辺内部は使わず、連続フレシェ距離は求めない。
- 片方だけが空なら `nullopt`。両方が空なら距離0・対応空。座標は `IntPoint` の $[-10^9,10^9]$。範囲の検査はしない。

両方の点列が非空なら点数 $N,M$ に対して時間 $O(NM)$。復元なしの追加領域は第2引数の長さに対して $O(M)$、復元ありは $O(NM)$。
復元表が大きすぎる場合は `length_error`。復元する対応の長さは高々 $N+M-1$。空の入力を含む場合は定数時間・空間。

## 適用例

「時刻のずれを許しながら、2つの移動軌跡が最大何メートル離れるかを最小化する対応を復元する」。

## 使用例

~~~cpp
#include "daily/geometry/DiscreteFrechet.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint a[]{ {0, 0}, {1, 0}, {2, 0}}, b[]{ {0, 0}, {2, 0}};
    const auto result = discrete_frechet(a, b);
    assert(result && result->distance_squared == 1);
    assert(result->correspondence.size() == 3);
}
~~~
