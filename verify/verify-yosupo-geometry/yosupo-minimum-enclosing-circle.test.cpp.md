---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/MinimumEnclosingCircle.hpp
    title: "\u6574\u6570\u5EA7\u6A19\u306E\u6700\u5C0F\u5305\u542B\u5186"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/minimum_enclosing_circle
    links:
    - https://judge.yosupo.jp/problem/minimum_enclosing_circle
  bundledCode: "#line 1 \"verify/verify-yosupo-geometry/yosupo-minimum-enclosing-circle.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/minimum_enclosing_circle\"\
    \n#line 2 \"daily/geometry/MinimumEnclosingCircle.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/MinimumEnclosingCircle.hpp.html\n\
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
    \ // namespace eez::daily\n#line 3 \"verify/verify-yosupo-geometry/yosupo-minimum-enclosing-circle.test.cpp\"\
    \n#include <iostream>\n#line 5 \"verify/verify-yosupo-geometry/yosupo-minimum-enclosing-circle.test.cpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n;\n    if (!(std::cin >> n)) return 0;\n    std::vector<eez::daily::CirclePoint>\
    \ p(n);\n    for (auto& e : p) std::cin >> e.x >> e.y;\n    const eez::daily::MinimumEnclosingCircle\
    \ circle(p);\n    for (const auto& e : p)\n        std::cout << (circle.locate(e)\
    \ == eez::daily::MinimumEnclosingCircle::Location::boundary);\n    std::cout <<\
    \ '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/minimum_enclosing_circle\"\
    \n#include \"../../daily/geometry/MinimumEnclosingCircle.hpp\"\n#include <iostream>\n\
    #include <vector>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n   \
    \ std::cin.tie(nullptr);\n    int n;\n    if (!(std::cin >> n)) return 0;\n  \
    \  std::vector<eez::daily::CirclePoint> p(n);\n    for (auto& e : p) std::cin\
    \ >> e.x >> e.y;\n    const eez::daily::MinimumEnclosingCircle circle(p);\n  \
    \  for (const auto& e : p)\n        std::cout << (circle.locate(e) == eez::daily::MinimumEnclosingCircle::Location::boundary);\n\
    \    std::cout << '\\n';\n}\n"
  dependsOn:
  - daily/geometry/MinimumEnclosingCircle.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-geometry/yosupo-minimum-enclosing-circle.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-geometry/yosupo-minimum-enclosing-circle.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-geometry/yosupo-minimum-enclosing-circle.test.cpp
- /verify/verify/verify-yosupo-geometry/yosupo-minimum-enclosing-circle.test.cpp.html
title: verify/verify-yosupo-geometry/yosupo-minimum-enclosing-circle.test.cpp
---
