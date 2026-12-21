---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_exact_planar_affine_map.cpp
    title: tests/daily_exact_planar_affine_map.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/ExactPlanarAffineMap.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ExactPlanarAffineMap.hpp
  bundledCode: "#line 2 \"daily/geometry/ExactPlanarAffineMap.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ExactPlanarAffineMap.hpp.html\n\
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
    #line 4 \"daily/geometry/ExactPlanarAffineMap.hpp\"\n#include <array>\n#line 6\
    \ \"daily/geometry/ExactPlanarAffineMap.hpp\"\n#include <numeric>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n\nnamespace eez::daily {\n\nstruct PlanarAffineCorrespondence\
    \ { IntPoint source, target; };\nstruct RationalPlanarImage { IntPoint numerator;\
    \ std::int64_t denominator; };\n\nclass ExactPlanarAffineMap {\npublic:\n    using\
    \ Matrix = std::array<std::array<std::int64_t, 2>, 2>;\n\n    static std::optional<ExactPlanarAffineMap>\
    \ fit(std::span<const PlanarAffineCorrespondence> pairs) {\n        for (const\
    \ auto& p : pairs) {\n            validate(p.source);\n            validate(p.target);\n\
    \        }\n        ExactPlanarAffineMap map;\n        if (pairs.empty()) {\n\
    \            map.linear_[0][0] = map.linear_[1][1] = 1;\n            return map;\n\
    \        }\n        const auto base = pairs.front();\n        map.source_ = base.source;\n\
    \        map.target_ = base.target;\n        const auto first = [&]() {\n    \
    \        for (const auto& p : pairs)\n                if (p.source != base.source)\
    \ return &p;\n            return static_cast<const PlanarAffineCorrespondence*>(nullptr);\n\
    \        }();\n        if (first) {\n            const auto u = subtract(first->source,\
    \ base.source);\n            const auto s = subtract(first->target, base.target);\n\
    \            map.rank_ = 1;\n            for (const auto& p : pairs) {\n     \
    \           const auto v = subtract(p.source, base.source);\n                const\
    \ auto det = u.x * v.y - u.y * v.x;\n                if (det == 0) continue;\n\
    \                const auto t = subtract(p.target, base.target);\n           \
    \     map.rank_ = 2;\n                map.denominator_ = det;\n              \
    \  map.linear_[0] = {s.x * v.y - t.x * u.y, t.x * u.x - s.x * v.x};\n        \
    \        map.linear_[1] = {s.y * v.y - t.y * u.y, t.y * u.x - s.y * v.x};\n  \
    \              break;\n            }\n            if (map.rank_ == 1) {\n    \
    \            const unsigned axis = (u.x == 0);\n                map.denominator_\
    \ = axis ? u.y : u.x;\n                map.linear_[0][axis] = s.x;\n         \
    \       map.linear_[1][axis] = s.y;\n            }\n        }\n        map.normalize();\n\
    \        for (const auto& p : pairs) {\n            const auto got = map.image_numerator(p.source);\n\
    \            if (got.x != p.target.x * map.denominator_ ||\n                got.y\
    \ != p.target.y * map.denominator_) return std::nullopt;\n        }\n        return\
    \ map;\n    }\n\n    RationalPlanarImage apply(IntPoint p) const {\n        validate(p);\n\
    \        return {image_numerator(p), denominator_};\n    }\n\n    unsigned source_rank()\
    \ const { return rank_; }\n    IntPoint source_anchor() const { return source_;\
    \ }\n    IntPoint target_anchor() const { return target_; }\n    const Matrix&\
    \ linear_numerator() const { return linear_; }\n    std::int64_t denominator()\
    \ const { return denominator_; }\n\nprivate:\n    ExactPlanarAffineMap() = default;\n\
    \n    IntPoint source_{}, target_{};\n    Matrix linear_{};\n    std::int64_t\
    \ denominator_ = 1;\n    unsigned rank_ = 0;\n\n    static void validate(IntPoint\
    \ p) {\n        constexpr auto limit = 500000LL;\n        if (p.x < -limit ||\
    \ p.x > limit || p.y < -limit || p.y > limit)\n            throw std::invalid_argument(\"\
    exact planar affine map coordinate outside [-500000,500000]\");\n    }\n    static\
    \ IntPoint subtract(IntPoint a, IntPoint b) { return {a.x - b.x, a.y - b.y}; }\n\
    \    IntPoint image_numerator(IntPoint p) const {\n        const auto z = subtract(p,\
    \ source_);\n        return {target_.x * denominator_ + linear_[0][0] * z.x +\
    \ linear_[0][1] * z.y,\n                target_.y * denominator_ + linear_[1][0]\
    \ * z.x + linear_[1][1] * z.y};\n    }\n    void normalize() {\n        auto g\
    \ = denominator_;\n        for (const auto& row : linear_)\n            for (const\
    \ auto x : row) g = std::gcd(g, x);\n        if (denominator_ < 0) g = -g;\n \
    \       denominator_ /= g;\n        for (auto& row : linear_)\n            for\
    \ (auto& x : row) x /= g;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ExactPlanarAffineMap.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/ExactPlanarAffineMap.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <array>\n#include <cstdint>\n#include\
    \ <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\nnamespace\
    \ eez::daily {\n\nstruct PlanarAffineCorrespondence { IntPoint source, target;\
    \ };\nstruct RationalPlanarImage { IntPoint numerator; std::int64_t denominator;\
    \ };\n\nclass ExactPlanarAffineMap {\npublic:\n    using Matrix = std::array<std::array<std::int64_t,\
    \ 2>, 2>;\n\n    static std::optional<ExactPlanarAffineMap> fit(std::span<const\
    \ PlanarAffineCorrespondence> pairs) {\n        for (const auto& p : pairs) {\n\
    \            validate(p.source);\n            validate(p.target);\n        }\n\
    \        ExactPlanarAffineMap map;\n        if (pairs.empty()) {\n           \
    \ map.linear_[0][0] = map.linear_[1][1] = 1;\n            return map;\n      \
    \  }\n        const auto base = pairs.front();\n        map.source_ = base.source;\n\
    \        map.target_ = base.target;\n        const auto first = [&]() {\n    \
    \        for (const auto& p : pairs)\n                if (p.source != base.source)\
    \ return &p;\n            return static_cast<const PlanarAffineCorrespondence*>(nullptr);\n\
    \        }();\n        if (first) {\n            const auto u = subtract(first->source,\
    \ base.source);\n            const auto s = subtract(first->target, base.target);\n\
    \            map.rank_ = 1;\n            for (const auto& p : pairs) {\n     \
    \           const auto v = subtract(p.source, base.source);\n                const\
    \ auto det = u.x * v.y - u.y * v.x;\n                if (det == 0) continue;\n\
    \                const auto t = subtract(p.target, base.target);\n           \
    \     map.rank_ = 2;\n                map.denominator_ = det;\n              \
    \  map.linear_[0] = {s.x * v.y - t.x * u.y, t.x * u.x - s.x * v.x};\n        \
    \        map.linear_[1] = {s.y * v.y - t.y * u.y, t.y * u.x - s.y * v.x};\n  \
    \              break;\n            }\n            if (map.rank_ == 1) {\n    \
    \            const unsigned axis = (u.x == 0);\n                map.denominator_\
    \ = axis ? u.y : u.x;\n                map.linear_[0][axis] = s.x;\n         \
    \       map.linear_[1][axis] = s.y;\n            }\n        }\n        map.normalize();\n\
    \        for (const auto& p : pairs) {\n            const auto got = map.image_numerator(p.source);\n\
    \            if (got.x != p.target.x * map.denominator_ ||\n                got.y\
    \ != p.target.y * map.denominator_) return std::nullopt;\n        }\n        return\
    \ map;\n    }\n\n    RationalPlanarImage apply(IntPoint p) const {\n        validate(p);\n\
    \        return {image_numerator(p), denominator_};\n    }\n\n    unsigned source_rank()\
    \ const { return rank_; }\n    IntPoint source_anchor() const { return source_;\
    \ }\n    IntPoint target_anchor() const { return target_; }\n    const Matrix&\
    \ linear_numerator() const { return linear_; }\n    std::int64_t denominator()\
    \ const { return denominator_; }\n\nprivate:\n    ExactPlanarAffineMap() = default;\n\
    \n    IntPoint source_{}, target_{};\n    Matrix linear_{};\n    std::int64_t\
    \ denominator_ = 1;\n    unsigned rank_ = 0;\n\n    static void validate(IntPoint\
    \ p) {\n        constexpr auto limit = 500000LL;\n        if (p.x < -limit ||\
    \ p.x > limit || p.y < -limit || p.y > limit)\n            throw std::invalid_argument(\"\
    exact planar affine map coordinate outside [-500000,500000]\");\n    }\n    static\
    \ IntPoint subtract(IntPoint a, IntPoint b) { return {a.x - b.x, a.y - b.y}; }\n\
    \    IntPoint image_numerator(IntPoint p) const {\n        const auto z = subtract(p,\
    \ source_);\n        return {target_.x * denominator_ + linear_[0][0] * z.x +\
    \ linear_[0][1] * z.y,\n                target_.y * denominator_ + linear_[1][0]\
    \ * z.x + linear_[1][1] * z.y};\n    }\n    void normalize() {\n        auto g\
    \ = denominator_;\n        for (const auto& row : linear_)\n            for (const\
    \ auto x : row) g = std::gcd(g, x);\n        if (denominator_ < 0) g = -g;\n \
    \       denominator_ /= g;\n        for (auto& row : linear_)\n            for\
    \ (auto& x : row) x /= g;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/ExactPlanarAffineMap.hpp
  requiredBy:
  - tests/daily_exact_planar_affine_map.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/ExactPlanarAffineMap.hpp
layout: document
title: "\u6574\u6570\u306E\u5BFE\u5FDC\u70B9\u3092\u901A\u308B\u5E73\u9762\u30A2\u30D5\
  \u30A3\u30F3\u5909\u63DB"
---

## 問題

整数座標の対応点の列 $(p_i,q_i)$ に対して、すべての $p_i$ を対応する $q_i$ に写すアフィン変換を求める。
存在しない場合はその旨を返す。回転・拡大縮小に限らず、せん断や次元のつぶれる変換も許す。

## API

- `eez::daily::ExactPlanarAffineMap::fit(pairs)`：`PlanarAffineCorrespondence{source,target}` の列から変換を返す。矛盾があれば `nullopt`。
- `apply(p)`：点を写した有理座標を `RationalPlanarImage{numerator,denominator}` で返す。分子の両座標を共通の正の分母で割る。各座標を個別に既約化はしない。
- 変換は $q_0 + A(p-p_0)/d$。基準点の組 $p_0,q_0$ は `source_anchor()` と `target_anchor()`、整数行列 $A$ は `linear_numerator()`、分母 $d$ は `denominator()`。
- `source_rank()` は入力点のアフィン包の次元。2なら写像が一意、1なら最初の非零差分の $x$ 成分が非零なら $x$ 軸、そうでなければ $y$ 軸だけを参照する一例。0なら定数写像。
  これは入力側のランクであり、出力が一直線や1点に潰れる場合も2になり得る。空入力は例外的に恒等写像でランク0。
- 入力および評価点の各座標は $[-500000,500000]$。範囲外は `invalid_argument`。出力はこの範囲である必要はない。

~~~cpp
#include "daily/geometry/ExactPlanarAffineMap.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const PlanarAffineCorrespondence p[]{ { {0,0}, {1,0} }, { {2,0}, {2,0} }, { {0,1}, {2,1} } };
    const auto map = ExactPlanarAffineMap::fit(p);
    assert(map && map->source_rank() == 2);
    const auto q = map->apply({1,0});
    assert(q.numerator.x == 3 && q.numerator.y == 0 && q.denominator == 2);
}
~~~

## 計算量

差分ベクトルの基底を取り、行列式を使って係数を求める。その後、全点を有理数で照合する。
点の組数 $N$ に対して構築時間 $O(N)$、追加領域 $O(1)$。空入力の構築と1点の評価は $O(1)$。
