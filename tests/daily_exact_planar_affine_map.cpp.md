---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/ExactPlanarAffineMap.hpp
    title: "\u6574\u6570\u306E\u5BFE\u5FDC\u70B9\u3092\u901A\u308B\u5E73\u9762\u30A2\
      \u30D5\u30A3\u30F3\u5909\u63DB"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \ (auto& x : row) x /= g;\n    }\n};\n\n} // namespace eez::daily\n#line 3 \"\
    tests/daily_exact_planar_affine_map.cpp\"\n#include <cassert>\n#include <random>\n\
    #include <vector>\n\nusing namespace eez::daily;\nusing Pairs = std::vector<PlanarAffineCorrespondence>;\n\
    using Row = std::array<std::int64_t,3>;\n\nstatic int rank(const std::vector<Row>&\
    \ rows, int columns) {\n    int best = 0;\n    for (const auto& a : rows) {\n\
    \        for (int i = 0; i < columns; ++i) if (a[i]) best = std::max(best, 1);\n\
    \        for (const auto& b : rows) {\n            for (int i = 0; i < columns;\
    \ ++i)\n                for (int j = i + 1; j < columns; ++j)\n              \
    \      if (a[i] * b[j] != a[j] * b[i]) best = std::max(best, 2);\n           \
    \ if (columns == 3) for (const auto& c : rows) {\n                const auto d\
    \ = a[0]*b[1]*c[2] + b[0]*c[1]*a[2] + c[0]*a[1]*b[2]\n                    - a[0]*c[1]*b[2]\
    \ - b[0]*a[1]*c[2] - c[0]*b[1]*a[2];\n                if (d != 0) return 3;\n\
    \            }\n        }\n    }\n    return best;\n}\n\nstatic void check(const\
    \ Pairs& p) {\n    std::vector<Row> x, y;\n    for (const auto r : p) {\n    \
    \    const auto s = p[0];\n        const auto a = r.source.x - s.source.x, b =\
    \ r.source.y - s.source.y;\n        x.push_back({a, b, r.target.x - s.target.x});\n\
    \        y.push_back({a, b, r.target.y - s.target.y});\n    }\n    const auto\
    \ r = rank(x,2);\n    const auto fit = ExactPlanarAffineMap::fit(p);\n    assert(fit.has_value()\
    \ == (r == rank(x,3) && r == rank(y,3)));\n    if (fit) {\n        assert(fit->source_rank()\
    \ == unsigned(r));\n        for (const auto a : p) {\n            const auto v\
    \ = fit->apply(a.source);\n            assert(v.denominator > 0);\n          \
    \  const IntPoint want{a.target.x * v.denominator, a.target.y * v.denominator};\n\
    \            assert(v.numerator == want);\n        }\n    }\n}\n\nint main() {\n\
    \    const auto unrestricted = ExactPlanarAffineMap::fit({});\n    assert(unrestricted\
    \ && unrestricted->source_rank() == 0);\n    assert(unrestricted->apply({-8,9}).denominator\
    \ == 1);\n    assert((unrestricted->apply({-8,9}).numerator == IntPoint{-8,9}));\n\
    \    check({ { {2,-2}, {8,5} }, { {2,-2}, {8,5} } });\n    check({ { {2,-2}, {8,5}\
    \ }, { {2,-2}, {8,6} } });\n    const auto vertical = ExactPlanarAffineMap::fit(Pairs{\
    \ { {2,2}, {0,0} }, { {2,-4}, {-2,3} } });\n    assert(vertical && vertical->source_rank()\
    \ == 1);\n    assert(vertical->apply({500000,1}).denominator == 6);\n    assert((vertical->apply({500000,1}).numerator\
    \ == IntPoint{-2,3}));\n\n    const Pairs boundary{ { {-500000,-500000}, {-500000,500000}\
    \ },\n                          { {500000,499999}, {500000,-500000} },\n     \
    \                     { {499999,499998}, {-500000,500000} } };\n    for (unsigned\
    \ t = 0; t < 2; ++t) {\n        Pairs q(boundary);\n        if (t) std::swap(q[1],\
    \ q[2]);\n        const auto fit = ExactPlanarAffineMap::fit(q);\n        assert(fit\
    \ && fit->source_rank() == 2);\n        const auto ans = fit->apply({500000,-500000});\n\
    \        assert(ans.denominator == 1);\n        assert((ans.numerator == IntPoint{-999998000000500000LL,\
    \ 999998000000500000LL}));\n        for (const auto a : q)\n            assert(fit->apply(a.source).numerator\
    \ == a.target);\n    }\n\n    bool caught = false;\n    try { (void) unrestricted->apply({0,500001});\
    \ } catch (const std::invalid_argument&) { caught = true; }\n    assert(caught);\n\
    \    caught = false;\n    try { (void) ExactPlanarAffineMap::fit(Pairs{ { {0,0},\
    \ {-500001,0} } }); }\n    catch (const std::invalid_argument&) { caught = true;\
    \ }\n    assert(caught);\n\n    std::mt19937 rng(460992);\n    const auto v =\
    \ [&]() { return int(rng() % 15) - 7; };\n    for (int t = 0; t < 12000; ++t)\
    \ {\n        Pairs p(rng() % 10);\n        const int a = v(), b = v(), c = v(),\
    \ d = v(), e = v(), f = v();\n        for (auto& r : p) {\n            const auto\
    \ x = v(), y = t % 5 ? v() : 2*x;\n            r.source = {x, y};\n          \
    \  if (t % 3) r.target = {a*x+b*y+c, d*x+e*y+f};\n            else r.target =\
    \ {v(), v()};\n        }\n        if (t % 7 == 0 && !p.empty()) ++p[rng() % p.size()].target.x;\n\
    \        check(p);\n        if (t % 3 && t % 7 && p.size() > 2) {\n          \
    \  const auto fit = ExactPlanarAffineMap::fit(p);\n            assert(fit);\n\
    \            if (fit->source_rank() == 2) {\n                const auto x = v()\
    \ * 1000, y = v() * 1000;\n                const auto out = fit->apply({x,y});\n\
    \                const IntPoint expected{a*x+b*y+c, d*x+e*y+f};\n            \
    \    assert(out.denominator == 1 && out.numerator == expected);\n            }\n\
    \        }\n    }\n    Pairs stress;\n    for (int i = 0; i < 180000; ++i)\n \
    \       stress.push_back({ {i / 2,i % 2}, {i / 2, i / 2 + i % 2} });\n    const\
    \ auto fit = ExactPlanarAffineMap::fit(stress);\n    assert(fit && fit->source_rank()\
    \ == 2);\n    assert((fit->apply({-500000,500000}).numerator == IntPoint{-500000,0}));\n\
    }\n"
  code: "#include \"../daily/geometry/ExactPlanarAffineMap.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <random>\n#include <vector>\n\nusing namespace eez::daily;\n\
    using Pairs = std::vector<PlanarAffineCorrespondence>;\nusing Row = std::array<std::int64_t,3>;\n\
    \nstatic int rank(const std::vector<Row>& rows, int columns) {\n    int best =\
    \ 0;\n    for (const auto& a : rows) {\n        for (int i = 0; i < columns; ++i)\
    \ if (a[i]) best = std::max(best, 1);\n        for (const auto& b : rows) {\n\
    \            for (int i = 0; i < columns; ++i)\n                for (int j = i\
    \ + 1; j < columns; ++j)\n                    if (a[i] * b[j] != a[j] * b[i])\
    \ best = std::max(best, 2);\n            if (columns == 3) for (const auto& c\
    \ : rows) {\n                const auto d = a[0]*b[1]*c[2] + b[0]*c[1]*a[2] +\
    \ c[0]*a[1]*b[2]\n                    - a[0]*c[1]*b[2] - b[0]*a[1]*c[2] - c[0]*b[1]*a[2];\n\
    \                if (d != 0) return 3;\n            }\n        }\n    }\n    return\
    \ best;\n}\n\nstatic void check(const Pairs& p) {\n    std::vector<Row> x, y;\n\
    \    for (const auto r : p) {\n        const auto s = p[0];\n        const auto\
    \ a = r.source.x - s.source.x, b = r.source.y - s.source.y;\n        x.push_back({a,\
    \ b, r.target.x - s.target.x});\n        y.push_back({a, b, r.target.y - s.target.y});\n\
    \    }\n    const auto r = rank(x,2);\n    const auto fit = ExactPlanarAffineMap::fit(p);\n\
    \    assert(fit.has_value() == (r == rank(x,3) && r == rank(y,3)));\n    if (fit)\
    \ {\n        assert(fit->source_rank() == unsigned(r));\n        for (const auto\
    \ a : p) {\n            const auto v = fit->apply(a.source);\n            assert(v.denominator\
    \ > 0);\n            const IntPoint want{a.target.x * v.denominator, a.target.y\
    \ * v.denominator};\n            assert(v.numerator == want);\n        }\n   \
    \ }\n}\n\nint main() {\n    const auto unrestricted = ExactPlanarAffineMap::fit({});\n\
    \    assert(unrestricted && unrestricted->source_rank() == 0);\n    assert(unrestricted->apply({-8,9}).denominator\
    \ == 1);\n    assert((unrestricted->apply({-8,9}).numerator == IntPoint{-8,9}));\n\
    \    check({ { {2,-2}, {8,5} }, { {2,-2}, {8,5} } });\n    check({ { {2,-2}, {8,5}\
    \ }, { {2,-2}, {8,6} } });\n    const auto vertical = ExactPlanarAffineMap::fit(Pairs{\
    \ { {2,2}, {0,0} }, { {2,-4}, {-2,3} } });\n    assert(vertical && vertical->source_rank()\
    \ == 1);\n    assert(vertical->apply({500000,1}).denominator == 6);\n    assert((vertical->apply({500000,1}).numerator\
    \ == IntPoint{-2,3}));\n\n    const Pairs boundary{ { {-500000,-500000}, {-500000,500000}\
    \ },\n                          { {500000,499999}, {500000,-500000} },\n     \
    \                     { {499999,499998}, {-500000,500000} } };\n    for (unsigned\
    \ t = 0; t < 2; ++t) {\n        Pairs q(boundary);\n        if (t) std::swap(q[1],\
    \ q[2]);\n        const auto fit = ExactPlanarAffineMap::fit(q);\n        assert(fit\
    \ && fit->source_rank() == 2);\n        const auto ans = fit->apply({500000,-500000});\n\
    \        assert(ans.denominator == 1);\n        assert((ans.numerator == IntPoint{-999998000000500000LL,\
    \ 999998000000500000LL}));\n        for (const auto a : q)\n            assert(fit->apply(a.source).numerator\
    \ == a.target);\n    }\n\n    bool caught = false;\n    try { (void) unrestricted->apply({0,500001});\
    \ } catch (const std::invalid_argument&) { caught = true; }\n    assert(caught);\n\
    \    caught = false;\n    try { (void) ExactPlanarAffineMap::fit(Pairs{ { {0,0},\
    \ {-500001,0} } }); }\n    catch (const std::invalid_argument&) { caught = true;\
    \ }\n    assert(caught);\n\n    std::mt19937 rng(460992);\n    const auto v =\
    \ [&]() { return int(rng() % 15) - 7; };\n    for (int t = 0; t < 12000; ++t)\
    \ {\n        Pairs p(rng() % 10);\n        const int a = v(), b = v(), c = v(),\
    \ d = v(), e = v(), f = v();\n        for (auto& r : p) {\n            const auto\
    \ x = v(), y = t % 5 ? v() : 2*x;\n            r.source = {x, y};\n          \
    \  if (t % 3) r.target = {a*x+b*y+c, d*x+e*y+f};\n            else r.target =\
    \ {v(), v()};\n        }\n        if (t % 7 == 0 && !p.empty()) ++p[rng() % p.size()].target.x;\n\
    \        check(p);\n        if (t % 3 && t % 7 && p.size() > 2) {\n          \
    \  const auto fit = ExactPlanarAffineMap::fit(p);\n            assert(fit);\n\
    \            if (fit->source_rank() == 2) {\n                const auto x = v()\
    \ * 1000, y = v() * 1000;\n                const auto out = fit->apply({x,y});\n\
    \                const IntPoint expected{a*x+b*y+c, d*x+e*y+f};\n            \
    \    assert(out.denominator == 1 && out.numerator == expected);\n            }\n\
    \        }\n    }\n    Pairs stress;\n    for (int i = 0; i < 180000; ++i)\n \
    \       stress.push_back({ {i / 2,i % 2}, {i / 2, i / 2 + i % 2} });\n    const\
    \ auto fit = ExactPlanarAffineMap::fit(stress);\n    assert(fit && fit->source_rank()\
    \ == 2);\n    assert((fit->apply({-500000,500000}).numerator == IntPoint{-500000,0}));\n\
    }\n"
  dependsOn:
  - daily/geometry/ExactPlanarAffineMap.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: tests/daily_exact_planar_affine_map.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_exact_planar_affine_map.cpp
layout: document
redirect_from:
- /library/tests/daily_exact_planar_affine_map.cpp
- /library/tests/daily_exact_planar_affine_map.cpp.html
title: tests/daily_exact_planar_affine_map.cpp
---
