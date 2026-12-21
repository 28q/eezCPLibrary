---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/string/PrefixFunction.hpp
    title: "\u63A5\u982D\u8F9E\u95A2\u6570\u3068 KMP \u6587\u5B57\u5217\u691C\u7D22"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_polygon_cycle_isometries.cpp
    title: tests/daily_polygon_cycle_isometries.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/PolygonCycleIsometries.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolygonCycleIsometries.hpp
  bundledCode: "#line 2 \"daily/geometry/PolygonCycleIsometries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonCycleIsometries.hpp.html\n\
    #line 2 \"daily/string/PrefixFunction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/string/PrefixFunction.hpp.html\n\
    #include <cstddef>\n#include <numeric>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Seq>\nstd::vector<std::size_t> prefix_function(const Seq&\
    \ s) {\n    const std::size_t n = s.size();\n    std::vector<std::size_t> pi(n);\n\
    \    for (std::size_t i = 1; i < n; ++i) {\n        auto k = pi[i - 1];\n    \
    \    while (k && !(s[i] == s[k])) k = pi[k - 1];\n        if (s[i] == s[k]) ++k;\n\
    \        pi[i] = k;\n    }\n    return pi;\n}\n\ntemplate<class Text, class Pattern>\n\
    std::vector<std::size_t> kmp_occurrences(const Text& text, const Pattern& pattern)\
    \ {\n    const std::size_t n = text.size(), m = pattern.size();\n    if (!m) {\n\
    \        std::vector<std::size_t> out(n + 1);\n        std::iota(out.begin(),\
    \ out.end(), std::size_t{0});\n        return out;\n    }\n    if (m > n) return\
    \ {};\n    const auto pi = eez::daily::prefix_function(pattern);\n    std::vector<std::size_t>\
    \ out;\n    for (std::size_t i = 0, k = 0; i < n; ++i) {\n        while (k &&\
    \ !(text[i] == pattern[k])) k = pi[k - 1];\n        if (text[i] == pattern[k])\
    \ ++k;\n        if (k == m) {\n            out.push_back(i + 1 - m);\n       \
    \     k = pi[k - 1];\n        }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n\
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
    #line 6 \"daily/geometry/PolygonCycleIsometries.hpp\"\n#include <array>\n#line\
    \ 9 \"daily/geometry/PolygonCycleIsometries.hpp\"\n#include <limits>\n#include\
    \ <span>\n#include <stdexcept>\n#line 13 \"daily/geometry/PolygonCycleIsometries.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct PolygonCycleReflection {\n    std::size_t\
    \ vertex0_image;\n    std::size_t axis_source,axis_image; // perpendicular bisector\
    \ of these two vertices\n};\nstruct PolygonCycleIsometries {\n    std::vector<std::size_t>\
    \ rotations;\n    std::vector<PolygonCycleReflection> reflections;\n};\n\n// All\
    \ plane isometries preserving the marked vertices of a simple polygon.\ninline\
    \ PolygonCycleIsometries polygon_cycle_isometries(std::span<const IntPoint> polygon)\
    \ {\n    using Id=std::size_t;\n    using I=std::int64_t;\n    using Signature=std::array<I,3>;\n\
    \    const Id n=polygon.size();\n    if (n<3) throw std::invalid_argument(\"polygon\
    \ cycle isometries need at least three vertices\");\n    if (n>std::numeric_limits<Id>::max()/2)\
    \ throw std::length_error(\"polygon cycle too large\");\n    for (const auto p:polygon)\n\
    \        if (p.x < -1000000000LL || p.x > 1000000000LL ||\n            p.y < -1000000000LL\
    \ || p.y > 1000000000LL)\n            throw std::invalid_argument(\"polygon cycle\
    \ coordinate outside [-1e9,1e9]\");\n    std::vector<IntPoint> edges;\n    edges.reserve(n);\n\
    \    for (Id i=0;i<n;++i) {\n        const auto a=polygon[i],b=polygon[(i+1)%n];\n\
    \        if (a==b) throw std::invalid_argument(\"polygon cycle has a zero edge\"\
    );\n        edges.push_back({b.x-a.x,b.y-a.y});\n    }\n    std::vector<Signature>\
    \ forward;\n    forward.reserve(n);\n    for (Id i=0;i<n;++i) {\n        const\
    \ auto a=edges[i],b=edges[(i+1)%n];\n        forward.push_back({a.x*a.x+a.y*a.y,a.x*b.x+a.y*b.y,a.x*b.y-a.y*b.x});\n\
    \    }\n\n    struct CycleView {\n        const std::vector<Signature>& sig;\n\
    \        std::size_t size() const {return 2*sig.size()-1;}\n        const Signature&\
    \ operator[](Id i) const {return sig[i%sig.size()];}\n    };\n    PolygonCycleIsometries\
    \ out;\n    out.rotations=kmp_occurrences(CycleView{forward},forward);\n    //\
    \ Reverse the vertex cycle and mirror it. The two reversals of the\n    // determinant\
    \ sign cancel; the length still belongs to the first edge.\n    std::vector<Signature>\
    \ mirrored;\n    mirrored.reserve(n);\n    for (Id i=0;i<n;++i) {\n        const\
    \ Id j=n-1-i,k=j ? j-1 : n-1;\n        mirrored.push_back({forward[j][0],forward[k][1],forward[k][2]});\n\
    \    }\n    for (const auto k:kmp_occurrences(CycleView{mirrored},forward)) {\n\
    \        const Id image=k ? n-k : 0;\n        out.reflections.push_back(image\
    \ ? PolygonCycleReflection{image,0,image}\n                                  \
    \      : PolygonCycleReflection{0,1,n-1});\n    }\n    const auto first=out.reflections.begin()+\n\
    \        (!out.reflections.empty() && out.reflections.front().vertex0_image==0);\n\
    \    std::reverse(first,out.reflections.end());\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolygonCycleIsometries.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/PolygonCycleIsometries.hpp.html\n\
    #include \"../string/PrefixFunction.hpp\"\n#include \"IntegerGeometry.hpp\"\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\n\
    namespace eez::daily {\n\nstruct PolygonCycleReflection {\n    std::size_t vertex0_image;\n\
    \    std::size_t axis_source,axis_image; // perpendicular bisector of these two\
    \ vertices\n};\nstruct PolygonCycleIsometries {\n    std::vector<std::size_t>\
    \ rotations;\n    std::vector<PolygonCycleReflection> reflections;\n};\n\n// All\
    \ plane isometries preserving the marked vertices of a simple polygon.\ninline\
    \ PolygonCycleIsometries polygon_cycle_isometries(std::span<const IntPoint> polygon)\
    \ {\n    using Id=std::size_t;\n    using I=std::int64_t;\n    using Signature=std::array<I,3>;\n\
    \    const Id n=polygon.size();\n    if (n<3) throw std::invalid_argument(\"polygon\
    \ cycle isometries need at least three vertices\");\n    if (n>std::numeric_limits<Id>::max()/2)\
    \ throw std::length_error(\"polygon cycle too large\");\n    for (const auto p:polygon)\n\
    \        if (p.x < -1000000000LL || p.x > 1000000000LL ||\n            p.y < -1000000000LL\
    \ || p.y > 1000000000LL)\n            throw std::invalid_argument(\"polygon cycle\
    \ coordinate outside [-1e9,1e9]\");\n    std::vector<IntPoint> edges;\n    edges.reserve(n);\n\
    \    for (Id i=0;i<n;++i) {\n        const auto a=polygon[i],b=polygon[(i+1)%n];\n\
    \        if (a==b) throw std::invalid_argument(\"polygon cycle has a zero edge\"\
    );\n        edges.push_back({b.x-a.x,b.y-a.y});\n    }\n    std::vector<Signature>\
    \ forward;\n    forward.reserve(n);\n    for (Id i=0;i<n;++i) {\n        const\
    \ auto a=edges[i],b=edges[(i+1)%n];\n        forward.push_back({a.x*a.x+a.y*a.y,a.x*b.x+a.y*b.y,a.x*b.y-a.y*b.x});\n\
    \    }\n\n    struct CycleView {\n        const std::vector<Signature>& sig;\n\
    \        std::size_t size() const {return 2*sig.size()-1;}\n        const Signature&\
    \ operator[](Id i) const {return sig[i%sig.size()];}\n    };\n    PolygonCycleIsometries\
    \ out;\n    out.rotations=kmp_occurrences(CycleView{forward},forward);\n    //\
    \ Reverse the vertex cycle and mirror it. The two reversals of the\n    // determinant\
    \ sign cancel; the length still belongs to the first edge.\n    std::vector<Signature>\
    \ mirrored;\n    mirrored.reserve(n);\n    for (Id i=0;i<n;++i) {\n        const\
    \ Id j=n-1-i,k=j ? j-1 : n-1;\n        mirrored.push_back({forward[j][0],forward[k][1],forward[k][2]});\n\
    \    }\n    for (const auto k:kmp_occurrences(CycleView{mirrored},forward)) {\n\
    \        const Id image=k ? n-k : 0;\n        out.reflections.push_back(image\
    \ ? PolygonCycleReflection{image,0,image}\n                                  \
    \      : PolygonCycleReflection{0,1,n-1});\n    }\n    const auto first=out.reflections.begin()+\n\
    \        (!out.reflections.empty() && out.reflections.front().vertex0_image==0);\n\
    \    std::reverse(first,out.reflections.end());\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/string/PrefixFunction.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/PolygonCycleIsometries.hpp
  requiredBy:
  - tests/daily_polygon_cycle_isometries.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/PolygonCycleIsometries.hpp
layout: document
title: "\u591A\u89D2\u5F62\u306E\u9802\u70B9\u5217\u3092\u4FDD\u3064\u56DE\u8EE2\u3068\
  \u93E1\u6620"
---

## 問題

整数頂点を周回順に並べた単純多角形に対して、印を付けた頂点の集合を変えないすべての回転と鏡映を求める。
一直線上の中間頂点も印の一部とする。

## API

- `eez::daily::polygon_cycle_isometries(polygon)`：周回順の `IntPoint` 列を渡す。時計回り・反時計回りとも可。単純性は前提で検査しない。
- `rotations` は回転で頂点0が写る番号 $k$ の昇順。恒等変換 $k=0$ を含む。頂点 $i$ の像は $(k+i)\bmod N$。
- `reflections` は `vertex0_image=k` の昇順。頂点 $i$ の像は $(k-i)\bmod N$。`axis_source,axis_image` は写り合う異なる頂点番号で、2点の垂直二等分線が鏡映軸。
- 頂点3個未満、長さ0の辺、$[-10^9,10^9]$ 外の座標は `invalid_argument`。

~~~cpp
#include "daily/geometry/PolygonCycleIsometries.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntPoint sq[]{ {0,0},{1,0},{1,1},{0,1} };
    const auto v=polygon_cycle_isometries(sq);
    assert(v.rotations.size()==4 && v.reflections.size()==4);
}
~~~

## 計算量

各辺の長さの二乗と、次の辺との内積・外積を巡回列にする。
最初の辺を写す変換が決まれば、次の辺は内積と外積から一意に定まる。
巡回列をKMPで照合し、逆順と鏡映を組み合わせた列も同様に照合する。

頂点数 $N$ に対して時間・領域ともに $O(N)$。
