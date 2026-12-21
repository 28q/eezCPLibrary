---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/PlanarProjection.hpp
    title: "\u76F4\u7DDA\u30FB\u7DDA\u5206\u3078\u306E\u5C04\u5F71\u3068\u8DDD\u96E2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_convex_and_boundary.cpp
    title: tests/daily_convex_and_boundary.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/PolygonBoundaryIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolygonBoundaryIndex.hpp
  bundledCode: "#line 2 \"daily/geometry/PolygonBoundaryIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonBoundaryIndex.hpp.html\n\
    #line 2 \"daily/geometry/PlanarProjection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PlanarProjection.hpp.html\n\
    #include <algorithm>\n#include <complex>\n#include <stdexcept>\n\nnamespace eez::daily::planar\
    \ {\n\nusing Point = std::complex<long double>;\ninline long double dot(Point\
    \ a, Point b) {\n    return a.real() * b.real() + a.imag() * b.imag();\n}\ninline\
    \ long double cross(Point a, Point b) {\n    return a.real() * b.imag() - a.imag()\
    \ * b.real();\n}\ninline Point unit_vector(Point a) {\n    auto len = std::abs(a);\n\
    \    if (len == 0) throw std::invalid_argument(\"zero planar direction\");\n \
    \   return a / len;\n}\ninline Point project_line(Point p, Point a, Point b) {\n\
    \    const auto u = unit_vector(b - a);\n    return a + dot(p - a, u) * u;\n}\n\
    inline Point project_segment(Point p, Point a, Point b) {\n    const auto d =\
    \ b - a;\n    const auto len = std::abs(d);\n    if (len == 0) return a;\n   \
    \ const auto u = d / len;\n    const auto t = dot(p - a, u);\n    return t <=\
    \ 0 ? a : t >= len ? b : a + t * u;\n}\ninline Point reflect_line(Point p, Point\
    \ a, Point b) {\n    auto foot = project_line(p, a, b);\n    return foot + (foot\
    \ - p);\n}\ninline long double distance_line(Point p, Point a, Point b) {\n  \
    \  return std::abs(cross(unit_vector(b - a), p - a));\n}\ninline long double distance_segment(Point\
    \ p, Point a, Point b) {\n    return std::abs(p - project_segment(p, a, b));\n\
    }\n\n} // namespace eez::daily::planar\n#line 5 \"daily/geometry/PolygonBoundaryIndex.hpp\"\
    \n#include <cmath>\n#include <cstddef>\n#include <optional>\n#include <span>\n\
    #line 10 \"daily/geometry/PolygonBoundaryIndex.hpp\"\n#include <vector>\n\nnamespace\
    \ eez::daily::planar {\n\nstruct BoundaryPosition {\n    Point point;\n    std::size_t\
    \ edge;\n    long double offset, distance;\n};\n\nclass PolygonBoundaryIndex {\n\
    \    std::vector<Point> p_;\n    std::vector<long double> pref_{0};\n\npublic:\n\
    \    explicit PolygonBoundaryIndex(std::span<const Point> points)\n        : p_(points.begin(),points.end())\
    \ {\n        for (std::size_t i=0;i<p_.size();++i) {\n            auto length=std::abs(p_[(i+1)%p_.size()]-p_[i]);\n\
    \            auto x=pref_.back()+length;\n            if (!std::isfinite(x) ||\
    \ x<=pref_.back())\n                throw std::invalid_argument(\"invalid polygon\
    \ boundary edge\");\n            pref_.push_back(x);\n        }\n    }\n    long\
    \ double perimeter() const { return pref_.back(); }\n\n    Point at(long double\
    \ offset) const {\n        if (p_.empty() || !std::isfinite(offset))\n       \
    \     throw std::invalid_argument(\"invalid boundary offset\");\n        offset=std::fmod(offset,perimeter());\n\
    \        if (offset<0) offset+=perimeter();\n        // A tiny negative offset\
    \ may round to the full perimeter after wrapping.\n        if (offset>=perimeter())\
    \ return p_.front();\n        auto i=std::upper_bound(pref_.begin(),pref_.end(),offset)-pref_.begin()-1;\n\
    \        auto v=p_[(i+1)%p_.size()]-p_[i];\n        return p_[i]+v*((offset-pref_[i])/(pref_[i+1]-pref_[i]));\n\
    \    }\n\n    std::optional<BoundaryPosition> closest(Point q) const {\n     \
    \   std::optional<BoundaryPosition> best;\n        for (std::size_t i=0;i<p_.size();++i)\
    \ {\n            auto a=p_[i], b=p_[(i+1)%p_.size()];\n            auto foot=project_segment(q,a,b);\n\
    \            auto d=std::abs(q-foot);\n            if (best && best->distance<=d)\
    \ continue;\n            auto s=foot==b?pref_[i+1]:pref_[i]+(pref_[i+1]-pref_[i])*(std::abs(foot-a)/std::abs(b-a));\n\
    \            best=BoundaryPosition{foot,i,s>=perimeter()?0:s,d};\n        }\n\
    \        return best;\n    }\n};\n\n} // namespace eez::daily::planar\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PolygonBoundaryIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/PolygonBoundaryIndex.hpp.html\n\
    #include \"PlanarProjection.hpp\"\n#include <algorithm>\n#include <cmath>\n#include\
    \ <cstddef>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily::planar {\n\nstruct BoundaryPosition {\n  \
    \  Point point;\n    std::size_t edge;\n    long double offset, distance;\n};\n\
    \nclass PolygonBoundaryIndex {\n    std::vector<Point> p_;\n    std::vector<long\
    \ double> pref_{0};\n\npublic:\n    explicit PolygonBoundaryIndex(std::span<const\
    \ Point> points)\n        : p_(points.begin(),points.end()) {\n        for (std::size_t\
    \ i=0;i<p_.size();++i) {\n            auto length=std::abs(p_[(i+1)%p_.size()]-p_[i]);\n\
    \            auto x=pref_.back()+length;\n            if (!std::isfinite(x) ||\
    \ x<=pref_.back())\n                throw std::invalid_argument(\"invalid polygon\
    \ boundary edge\");\n            pref_.push_back(x);\n        }\n    }\n    long\
    \ double perimeter() const { return pref_.back(); }\n\n    Point at(long double\
    \ offset) const {\n        if (p_.empty() || !std::isfinite(offset))\n       \
    \     throw std::invalid_argument(\"invalid boundary offset\");\n        offset=std::fmod(offset,perimeter());\n\
    \        if (offset<0) offset+=perimeter();\n        // A tiny negative offset\
    \ may round to the full perimeter after wrapping.\n        if (offset>=perimeter())\
    \ return p_.front();\n        auto i=std::upper_bound(pref_.begin(),pref_.end(),offset)-pref_.begin()-1;\n\
    \        auto v=p_[(i+1)%p_.size()]-p_[i];\n        return p_[i]+v*((offset-pref_[i])/(pref_[i+1]-pref_[i]));\n\
    \    }\n\n    std::optional<BoundaryPosition> closest(Point q) const {\n     \
    \   std::optional<BoundaryPosition> best;\n        for (std::size_t i=0;i<p_.size();++i)\
    \ {\n            auto a=p_[i], b=p_[(i+1)%p_.size()];\n            auto foot=project_segment(q,a,b);\n\
    \            auto d=std::abs(q-foot);\n            if (best && best->distance<=d)\
    \ continue;\n            auto s=foot==b?pref_[i+1]:pref_[i]+(pref_[i+1]-pref_[i])*(std::abs(foot-a)/std::abs(b-a));\n\
    \            best=BoundaryPosition{foot,i,s>=perimeter()?0:s,d};\n        }\n\
    \        return best;\n    }\n};\n\n} // namespace eez::daily::planar\n"
  dependsOn:
  - daily/geometry/PlanarProjection.hpp
  isVerificationFile: false
  path: daily/geometry/PolygonBoundaryIndex.hpp
  requiredBy:
  - tests/daily_convex_and_boundary.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/PolygonBoundaryIndex.hpp
layout: document
title: "\u591A\u89D2\u5F62\u306E\u5468\u9577\u30FB\u5F27\u9577\u5EA7\u6A19\u30FB\u5883\
  \u754C\u6700\u8FD1\u70B9"
---

周回順の頂点列に対して、境界の長さ、始点から指定距離だけ境界に沿って移動した位置、問い合わせ点から境界までの最近点を求める。

## API

名前空間は `eez::daily::planar`、座標型は `Point`（`std::complex<long double>`）。

- `PolygonBoundaryIndex(points)`：入力順につなぎ、最後の頂点から頂点0へ戻る。始点を末尾には書かない。
  頂点1個は長さ0の辺になるため不可。2頂点の境界は同じ線分の往復。単純多角形であることは検査しない。
- `perimeter()`：周長。空の入力なら0。
- `at(offset)`：頂点0から入力順に弧長 `offset` だけ進んだ点。負の弧長は逆方向に進み、周長を法として巡回する。
  空の入力または非有限の弧長には `invalid_argument`。
- `closest(query)`：境界最近点の座標 `point`、0始まりの辺番号 `edge`、頂点0からの弧長 `offset`、点から境界までの距離 `distance`。
  数値計算上同距離なら最初の辺。入力が空なら `nullopt`。問い合わせ点が内部でも、内部から境界までの距離を返す。

実数演算には `long double` を使う。問い合わせ点は座標と距離計算の途中値が有限な範囲で与える。
構築時に周長の累積和が有限でないか、辺を加えても増加しない場合は `invalid_argument`。

## 計算量

頂点数 $N$ に対し、構築時間・領域は $O(N)$、周長取得は $O(1)$、弧長から座標への変換は $O(\log N)$、最近点照会は $O(N)$。
空の入力の構築・照会は定数時間。

## 使用例

~~~cpp
#include "daily/geometry/PolygonBoundaryIndex.hpp"
#include <array>
#include <cassert>
int main() {
    using namespace eez::daily::planar;
    const std::array<Point, 4> square{Point(0, 0), Point(2, 0), Point(2, 2), Point(0, 2)};
    const PolygonBoundaryIndex boundary(square);
    assert(boundary.perimeter() == 8 && boundary.at(-1) == Point(0, 1));
    const auto hit = boundary.closest(Point(1, 1));
    assert(hit && hit->distance == 1 && hit->edge == 0 && hit->offset == 1);
}
~~~
