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
    links: []
  bundledCode: "#line 2 \"daily/geometry/PlanarProjection.hpp\"\n#include <algorithm>\n\
    #include <complex>\n#include <stdexcept>\n\nnamespace eez::daily::planar {\n\n\
    using Point = std::complex<long double>;\ninline long double dot(Point a, Point\
    \ b) {\n    return a.real() * b.real() + a.imag() * b.imag();\n}\ninline long\
    \ double cross(Point a, Point b) {\n    return a.real() * b.imag() - a.imag()\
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
    }\n\n} // namespace eez::daily::planar\n#line 4 \"daily/geometry/PolygonBoundaryIndex.hpp\"\
    \n#include <cmath>\n#include <cstddef>\n#include <optional>\n#include <span>\n\
    #line 9 \"daily/geometry/PolygonBoundaryIndex.hpp\"\n#include <vector>\n\nnamespace\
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
  code: "#pragma once\n#include \"PlanarProjection.hpp\"\n#include <algorithm>\n#include\
    \ <cmath>\n#include <cstddef>\n#include <optional>\n#include <span>\n#include\
    \ <stdexcept>\n#include <vector>\n\nnamespace eez::daily::planar {\n\nstruct BoundaryPosition\
    \ {\n    Point point;\n    std::size_t edge;\n    long double offset, distance;\n\
    };\n\nclass PolygonBoundaryIndex {\n    std::vector<Point> p_;\n    std::vector<long\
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
  timestamp: '2026-12-19 01:57:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/PolygonBoundaryIndex.hpp
layout: document
title: "\u591A\u89D2\u5F62\u306E\u5468\u9577\u30FB\u5F27\u9577\u5EA7\u6A19\u30FB\u5883\
  \u754C\u6700\u8FD1\u70B9"
---

多角形と頂点0から境界に沿った移動距離、または問い合わせ点に対して、境界上の座標、または最も近い境界点を求める。

## API

名前空間は `eez::daily::planar`、頂点型は `Point`。

- `PolygonBoundaryIndex(points)`：入力の周回順で弧長を前計算する。明示的に終点へ始点を追加しない。2点なら往復する線分。
- `perimeter()`：周長。空の入力なら0。
- `at(offset)`：有限な符号付き弧長に対応する座標。負や周長を超える値は、周長で巡回する。空の入力に対する照会は例外。
- `closest(query)`：境界最近点の `point, edge, offset, distance`。数値的に同距離なら最初の辺。入力が空なら `nullopt`。内部点にも境界までの距離を返す。

頂点数 $N$ に対し、構築時間・領域は $O(N)$、弧長から座標への変換は $O(\log N)$、最近点照会は $O(N)$。
辺の長さは正で、周長の累積和が各辺で厳密に増える精度の範囲で使う。
