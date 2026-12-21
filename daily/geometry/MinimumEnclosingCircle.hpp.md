---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-geometry/yosupo-minimum-enclosing-circle.test.cpp
    title: verify/verify-yosupo-geometry/yosupo-minimum-enclosing-circle.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/MinimumEnclosingCircle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/MinimumEnclosingCircle.hpp
  bundledCode: "#line 2 \"daily/geometry/MinimumEnclosingCircle.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/MinimumEnclosingCircle.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cmath>\n#include <cstddef>\n\
    #include <cstdint>\n#include <numeric>\n#include <optional>\n#include <random>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct CirclePoint { std::int64_t x, y; };\n\nclass MinimumEnclosingCircle\
    \ {\n    using W = __int128_t;\n    using U = __uint128_t;\n    using Size = std::size_t;\n\
    \    struct Vec { W x, y; };\n    std::array<CirclePoint, 3> points_{};\n    std::array<Size,\
    \ 3> ids_{};\n    Size size_ = 0;\n\n    static void validate(CirclePoint p) {\n\
    \        constexpr std::int64_t bound = std::int64_t(1) << 30;\n        if (p.x\
    \ < -bound || p.x > bound || p.y < -bound || p.y > bound)\n            throw std::out_of_range(\"\
    minimum enclosing circle coordinates exceed 2^30\");\n    }\n    static Vec diff(CirclePoint\
    \ a, CirclePoint b) { return {W(a.x) - b.x, W(a.y) - b.y}; }\n    static W dot(Vec\
    \ a, Vec b) { return a.x * b.x + a.y * b.y; }\n    static W cross(Vec a, Vec b)\
    \ { return a.x * b.y - a.y * b.x; }\n    static W dist2(CirclePoint a, CirclePoint\
    \ b) { const auto d = diff(a, b); return dot(d, d); }\n\n    void set(std::span<const\
    \ CirclePoint> p, Size i) {\n        size_ = 1; ids_[0] = i; points_[0] = p[i];\n\
    \    }\n    void set(std::span<const CirclePoint> p, Size i, Size j) {\n     \
    \   set(p, i);\n        size_ = 2; ids_[1] = j; points_[1] = p[j];\n    }\n  \
    \  void set(std::span<const CirclePoint> p, Size i, Size j, Size k) {\n      \
    \  const auto a = p[i], b = p[j], c = p[k];\n        if (!cross(diff(b, a), diff(c,\
    \ a))) {\n            const W ab = dist2(a, b), bc = dist2(b, c), ca = dist2(c,\
    \ a);\n            if (ab >= bc && ab >= ca) set(p, i, j);\n            else if\
    \ (bc >= ca) set(p, j, k);\n            else set(p, k, i);\n        } else {\n\
    \            set(p, i, j);\n            size_ = 3; ids_[2] = k; points_[2] = c;\n\
    \        }\n    }\n\npublic:\n    enum class Location { outside, boundary, inside\
    \ };\n    struct RationalCenter { W x_numerator, y_numerator, denominator; };\n\
    \nprivate:\n    Location locate_unchecked(CirclePoint p) const {\n        if (size_\
    \ == 0) return Location::outside;\n        const auto a = diff(points_[0], p);\n\
    \        if (size_ == 1) return !a.x && !a.y ? Location::boundary : Location::outside;\n\
    \        const auto b = diff(points_[1], p);\n        if (size_ == 2) {\n    \
    \        const W d = dot(a, b);\n            return d < 0 ? Location::inside :\
    \ d > 0 ? Location::outside : Location::boundary;\n        }\n        const auto\
    \ c = diff(points_[2], p);\n        // Each signed term fits. Compare two unsigned\
    \ sums instead of a signed sum.\n        U plus = 0, minus = 0;\n        for (W\
    \ x : {dot(a, a) * cross(b, c), dot(b, b) * cross(c, a), dot(c, c) * cross(a,\
    \ b)})\n            if (x < 0) minus += U(-x); else plus += U(x);\n        if\
    \ (plus == minus) return Location::boundary;\n        const bool ccw = cross(diff(points_[1],\
    \ points_[0]), diff(points_[2], points_[0])) > 0;\n        return (plus > minus)\
    \ == ccw ? Location::inside : Location::outside;\n    }\n\npublic:\n    explicit\
    \ MinimumEnclosingCircle(std::span<const CirclePoint> points,\n              \
    \                      std::uint64_t seed = 0x34a7ba8007981fd1ULL) {\n       \
    \ for (auto p : points) validate(p);\n        std::vector<Size> order(points.size());\n\
    \        std::iota(order.begin(), order.end(), Size(0));\n        std::mt19937_64\
    \ rng(seed);\n        std::shuffle(order.begin(), order.end(), rng);\n       \
    \ for (Size i = 0; i < order.size(); ++i) {\n            if (locate_unchecked(points[order[i]])\
    \ != Location::outside) continue;\n            set(points, order[i]);\n      \
    \      for (Size j = 0; j < i; ++j) {\n                if (locate_unchecked(points[order[j]])\
    \ != Location::outside) continue;\n                set(points, order[i], order[j]);\n\
    \                for (Size k = 0; k < j; ++k)\n                    if (locate_unchecked(points[order[k]])\
    \ == Location::outside)\n                        set(points, order[i], order[j],\
    \ order[k]);\n            }\n        }\n    }\n\n    std::span<const Size> support()\
    \ const { return {ids_.data(), size_}; }\n\n    Location locate(CirclePoint p)\
    \ const { validate(p); return locate_unchecked(p); }\n\n    std::optional<RationalCenter>\
    \ center() const {\n        if (!size_) return std::nullopt;\n        const auto\
    \ a = points_[0];\n        if (size_ == 1) return RationalCenter{a.x, a.y, 1};\n\
    \        const auto b = points_[1];\n        if (size_ == 2) return RationalCenter{W(a.x)\
    \ + b.x, W(a.y) + b.y, 2};\n        const auto u = diff(b, a), v = diff(points_[2],\
    \ a);\n        W d = 2 * cross(u, v);\n        const W uu = dot(u, u), vv = dot(v,\
    \ v);\n        W x = W(a.x) * d + uu * v.y - vv * u.y;\n        W y = W(a.y) *\
    \ d + u.x * vv - v.x * uu;\n        if (d < 0) { d = -d; x = -x; y = -y; }\n \
    \       return RationalCenter{x, y, d};\n    }\n\n    std::optional<long double>\
    \ approximate_radius() const {\n        const auto c = center();\n        if (!c)\
    \ return std::nullopt;\n        const W dx = c->x_numerator - W(points_[0].x)\
    \ * c->denominator;\n        const W dy = c->y_numerator - W(points_[0].y) * c->denominator;\n\
    \        return std::hypot(static_cast<long double>(dx), static_cast<long double>(dy))\
    \ /\n               static_cast<long double>(c->denominator);\n    }\n};\n\n}\
    \ // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/MinimumEnclosingCircle.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/MinimumEnclosingCircle.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cmath>\n#include <cstddef>\n\
    #include <cstdint>\n#include <numeric>\n#include <optional>\n#include <random>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct CirclePoint { std::int64_t x, y; };\n\nclass MinimumEnclosingCircle\
    \ {\n    using W = __int128_t;\n    using U = __uint128_t;\n    using Size = std::size_t;\n\
    \    struct Vec { W x, y; };\n    std::array<CirclePoint, 3> points_{};\n    std::array<Size,\
    \ 3> ids_{};\n    Size size_ = 0;\n\n    static void validate(CirclePoint p) {\n\
    \        constexpr std::int64_t bound = std::int64_t(1) << 30;\n        if (p.x\
    \ < -bound || p.x > bound || p.y < -bound || p.y > bound)\n            throw std::out_of_range(\"\
    minimum enclosing circle coordinates exceed 2^30\");\n    }\n    static Vec diff(CirclePoint\
    \ a, CirclePoint b) { return {W(a.x) - b.x, W(a.y) - b.y}; }\n    static W dot(Vec\
    \ a, Vec b) { return a.x * b.x + a.y * b.y; }\n    static W cross(Vec a, Vec b)\
    \ { return a.x * b.y - a.y * b.x; }\n    static W dist2(CirclePoint a, CirclePoint\
    \ b) { const auto d = diff(a, b); return dot(d, d); }\n\n    void set(std::span<const\
    \ CirclePoint> p, Size i) {\n        size_ = 1; ids_[0] = i; points_[0] = p[i];\n\
    \    }\n    void set(std::span<const CirclePoint> p, Size i, Size j) {\n     \
    \   set(p, i);\n        size_ = 2; ids_[1] = j; points_[1] = p[j];\n    }\n  \
    \  void set(std::span<const CirclePoint> p, Size i, Size j, Size k) {\n      \
    \  const auto a = p[i], b = p[j], c = p[k];\n        if (!cross(diff(b, a), diff(c,\
    \ a))) {\n            const W ab = dist2(a, b), bc = dist2(b, c), ca = dist2(c,\
    \ a);\n            if (ab >= bc && ab >= ca) set(p, i, j);\n            else if\
    \ (bc >= ca) set(p, j, k);\n            else set(p, k, i);\n        } else {\n\
    \            set(p, i, j);\n            size_ = 3; ids_[2] = k; points_[2] = c;\n\
    \        }\n    }\n\npublic:\n    enum class Location { outside, boundary, inside\
    \ };\n    struct RationalCenter { W x_numerator, y_numerator, denominator; };\n\
    \nprivate:\n    Location locate_unchecked(CirclePoint p) const {\n        if (size_\
    \ == 0) return Location::outside;\n        const auto a = diff(points_[0], p);\n\
    \        if (size_ == 1) return !a.x && !a.y ? Location::boundary : Location::outside;\n\
    \        const auto b = diff(points_[1], p);\n        if (size_ == 2) {\n    \
    \        const W d = dot(a, b);\n            return d < 0 ? Location::inside :\
    \ d > 0 ? Location::outside : Location::boundary;\n        }\n        const auto\
    \ c = diff(points_[2], p);\n        // Each signed term fits. Compare two unsigned\
    \ sums instead of a signed sum.\n        U plus = 0, minus = 0;\n        for (W\
    \ x : {dot(a, a) * cross(b, c), dot(b, b) * cross(c, a), dot(c, c) * cross(a,\
    \ b)})\n            if (x < 0) minus += U(-x); else plus += U(x);\n        if\
    \ (plus == minus) return Location::boundary;\n        const bool ccw = cross(diff(points_[1],\
    \ points_[0]), diff(points_[2], points_[0])) > 0;\n        return (plus > minus)\
    \ == ccw ? Location::inside : Location::outside;\n    }\n\npublic:\n    explicit\
    \ MinimumEnclosingCircle(std::span<const CirclePoint> points,\n              \
    \                      std::uint64_t seed = 0x34a7ba8007981fd1ULL) {\n       \
    \ for (auto p : points) validate(p);\n        std::vector<Size> order(points.size());\n\
    \        std::iota(order.begin(), order.end(), Size(0));\n        std::mt19937_64\
    \ rng(seed);\n        std::shuffle(order.begin(), order.end(), rng);\n       \
    \ for (Size i = 0; i < order.size(); ++i) {\n            if (locate_unchecked(points[order[i]])\
    \ != Location::outside) continue;\n            set(points, order[i]);\n      \
    \      for (Size j = 0; j < i; ++j) {\n                if (locate_unchecked(points[order[j]])\
    \ != Location::outside) continue;\n                set(points, order[i], order[j]);\n\
    \                for (Size k = 0; k < j; ++k)\n                    if (locate_unchecked(points[order[k]])\
    \ == Location::outside)\n                        set(points, order[i], order[j],\
    \ order[k]);\n            }\n        }\n    }\n\n    std::span<const Size> support()\
    \ const { return {ids_.data(), size_}; }\n\n    Location locate(CirclePoint p)\
    \ const { validate(p); return locate_unchecked(p); }\n\n    std::optional<RationalCenter>\
    \ center() const {\n        if (!size_) return std::nullopt;\n        const auto\
    \ a = points_[0];\n        if (size_ == 1) return RationalCenter{a.x, a.y, 1};\n\
    \        const auto b = points_[1];\n        if (size_ == 2) return RationalCenter{W(a.x)\
    \ + b.x, W(a.y) + b.y, 2};\n        const auto u = diff(b, a), v = diff(points_[2],\
    \ a);\n        W d = 2 * cross(u, v);\n        const W uu = dot(u, u), vv = dot(v,\
    \ v);\n        W x = W(a.x) * d + uu * v.y - vv * u.y;\n        W y = W(a.y) *\
    \ d + u.x * vv - v.x * uu;\n        if (d < 0) { d = -d; x = -x; y = -y; }\n \
    \       return RationalCenter{x, y, d};\n    }\n\n    std::optional<long double>\
    \ approximate_radius() const {\n        const auto c = center();\n        if (!c)\
    \ return std::nullopt;\n        const W dx = c->x_numerator - W(points_[0].x)\
    \ * c->denominator;\n        const W dy = c->y_numerator - W(points_[0].y) * c->denominator;\n\
    \        return std::hypot(static_cast<long double>(dx), static_cast<long double>(dy))\
    \ /\n               static_cast<long double>(c->denominator);\n    }\n};\n\n}\
    \ // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/geometry/MinimumEnclosingCircle.hpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-geometry/yosupo-minimum-enclosing-circle.test.cpp
documentation_of: daily/geometry/MinimumEnclosingCircle.hpp
layout: document
title: "\u6574\u6570\u5EA7\u6A19\u306E\u6700\u5C0F\u5305\u542B\u5186"
---

整数点集合に対して、全点を含む最小円の支持点と有理数の中心を求める。円と照会点の位置関係は厳密に判定する。
重複点や、全点が同じ直線上にある場合にも対応します。

## API

`eez::daily` 名前空間にあります。

- `MinimumEnclosingCircle(points, seed)`：`std::span<const CirclePoint>` から構築します。
  `CirclePoint{x,y}` は `int64_t` の組です。構築値・照会値ともに各座標の絶対値は
  $2^{30}$ 以下とし、範囲外なら `out_of_range`。`seed` は並べ替え用の `uint64_t` で、既定値は固定。
- `support()`：円を定める最大3点の元の0始まり添字。支持点はすべて円周上にあるが、円周上の入力点をすべて列挙するわけではない。結果は内部データへの `span`。
- `locate(p)`：`Location::inside`、`Location::boundary`、`Location::outside` のいずれかを厳密に返します。
- `center()`：中心の分子 `x_numerator`・`y_numerator` と共通分母 `denominator`。
  分母は正です。約分はしません。
- `approximate_radius()`：半径の `long double` 近似。厳密判定には `locate` を使ってください。

空入力では支持点は空、有効範囲の照会点はすべて `outside`、中心と半径は `nullopt`。
構築後は入力の点列を保持しておく必要はありません。

```cpp
#include "daily/geometry/MinimumEnclosingCircle.hpp"
#include <cassert>
#include <vector>

int main() {
    using namespace eez::daily;
    const std::vector<CirclePoint> p{ {0, 0}, {4, 0}, {0, 3}, {1, 1} };
    const MinimumEnclosingCircle circle(p);
    using L = MinimumEnclosingCircle::Location;
    assert(circle.locate({0, 0}) == L::boundary);
    assert(circle.locate({1, 1}) == L::inside);
    assert(circle.locate({4, 4}) == L::outside);
}
```

## 計算量

点数 $N>0$ で、ランダムな並べ替えに対する期待構築時間 $O(N)$、作業領域 $O(N)$。
3重の逐次走査による最悪時間の上界は $O(N^3)$。固定seedで任意の入力に対する線形時間の保証はない。空入力の構築・構築後の保持領域・各照会は $O(1)$。

円が新しい点を含まなければ、その点を円周上に固定して構築し直します。
支持点が2つなら直径の内積で、3つなら向き付き円内判定の行列式で位置を判定します。
行列式は正負の項を別々の符号なし128ビット整数に加算して比較します。
GCC / Clang の128ビット整数拡張を使いますが、SIMD は不要です。

参考：[Welzl, Smallest enclosing disks (balls and ellipsoids)](https://www.ibr.cs.tu-bs.de/courses/ws2122/ag/otherstuff/smallest-disk-welzl.pdf)。
検証：[Minimum Enclosing Circle](https://judge.yosupo.jp/problem/minimum_enclosing_circle)。
