---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/CircleIntersection.hpp
    title: "\u5186\u30FB\u76F4\u7DDA\u304A\u3088\u3073\u4E8C\u5186\u306E\u4EA4\u70B9"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/ConvexHull.hpp
    title: "\u70B9\u96C6\u5408\u306E\u51F8\u5305"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/PointSetDiameter.hpp
    title: "\u70B9\u96C6\u5408\u306E\u76F4\u5F84\u30FB\u6700\u9060\u70B9\u5BFE"
  - icon: ':warning:'
    path: daily/geometry/SimplePolygon.hpp
    title: "\u5358\u7D14\u591A\u89D2\u5F62\u306E\u9762\u7A4D\u3068\u5185\u5916\u5224\
      \u5B9A"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/CircleIntersection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/CircleIntersection.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cmath>\n#include <limits>\n\
    #include <stdexcept>\n\nnamespace eez::daily {\n\nstruct RealPoint { long double\
    \ x, y; };\nstruct Circle { RealPoint center; long double radius; };\nenum class\
    \ IntersectionCount { none, one, two, coincident };\nstruct CircleIntersection\
    \ {\n    IntersectionCount count;\n    std::array<RealPoint, 2> points{};\n};\n\
    \nnamespace circle_intersection_detail {\ninline CircleIntersection chord(RealPoint\
    \ p, RealPoint normal, long double half, bool tangent) {\n    if (tangent) return\
    \ {IntersectionCount::one, {p, p}};\n    return {IntersectionCount::two, {{{p.x\
    \ - half * normal.x, p.y - half * normal.y},\n                               \
    \       {p.x + half * normal.x, p.y + half * normal.y}}}};\n}\ninline void validate(Circle\
    \ c, long double eps) {\n    if (!std::isfinite(c.radius) || c.radius < 0 || !std::isfinite(eps)\
    \ || eps < 0)\n        throw std::invalid_argument(\"invalid radius or epsilon\"\
    );\n}\n}\n\ninline constexpr long double circle_intersection_epsilon =\n    64\
    \ * std::numeric_limits<long double>::epsilon();\n\n// Intersection with the infinite\
    \ line through distinct points a and b.\ninline CircleIntersection intersect_circle_line(Circle\
    \ c, RealPoint a, RealPoint b,\n                                             \
    \   long double eps = circle_intersection_epsilon) {\n    using namespace circle_intersection_detail;\n\
    \    validate(c, eps);\n    auto dx = b.x - a.x, dy = b.y - a.y, len = std::hypot(dx,\
    \ dy);\n    if (len == 0) throw std::invalid_argument(\"line needs distinct points\"\
    );\n    RealPoint d{dx / len, dy / len};\n    const auto v = (c.center.x - a.x)\
    \ * d.y - (c.center.y - a.y) * d.x;\n    auto h = std::abs(v), r = c.radius, tol\
    \ = eps * std::max(h, r);\n    if (h - r > tol) return {IntersectionCount::none};\n\
    \    RealPoint foot{c.center.x - v * d.y, c.center.y + v * d.x};\n    const bool\
    \ tangent = std::abs(h - r) <= tol;\n    return chord(foot, d, tangent ? 0 : std::sqrt((r\
    \ - h) * (r + h)), tangent);\n}\n\ninline CircleIntersection intersect_circles(Circle\
    \ a, Circle b,\n                                           long double eps = circle_intersection_epsilon)\
    \ {\n    using namespace circle_intersection_detail;\n    validate(a, eps); validate(b,\
    \ eps);\n    auto dx = b.center.x - a.center.x, dy = b.center.y - a.center.y;\n\
    \    auto d = std::hypot(dx, dy), r = a.radius, s = b.radius;\n    if (d == 0)\
    \ {\n        if (r != s) return {IntersectionCount::none};\n        if (r == 0)\
    \ return {IntersectionCount::one, {a.center, a.center}};\n        return {IntersectionCount::coincident};\n\
    \    }\n    const auto sum = r + s, diff = std::abs(r - s);\n    const auto outer_tol\
    \ = eps * std::max(d, sum), inner_tol = eps * std::max(d, diff);\n    const auto\
    \ outer = sum - d, inner = d - diff;\n    if (outer < -outer_tol || inner < -inner_tol)\
    \ return {IntersectionCount::none};\n    const auto x = ((r - s) / d * (r + s)\
    \ + d) / 2;\n    RealPoint v{dx / d, dy / d}, mid{a.center.x + x * v.x, a.center.y\
    \ + x * v.y};\n    const bool tangent = outer <= outer_tol || inner <= inner_tol;\n\
    \    // Factorization avoids subtracting nearly equal squares close to tangency.\n\
    \    auto half = tangent ? 0 : std::sqrt((outer * (sum + d)) * ((inner / d) *\
    \ ((d + diff) / d))) / 2;\n    return chord(mid, {-v.y, v.x}, half, tangent);\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/PointSetDiameter.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/PointSetDiameter.hpp.html\n\
    #line 2 \"daily/geometry/ConvexHull.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexHull.hpp.html\n\
    #line 2 \"daily/geometry/IntegerGeometry.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/IntegerGeometry.hpp.html\n\
    #line 4 \"daily/geometry/IntegerGeometry.hpp\"\n#include <compare>\n#include <cstdint>\n\
    \nnamespace eez::daily {\n\n// Each coordinate must lie in [-10^9, 10^9].\nstruct\
    \ IntPoint {\n    std::int64_t x, y;\n    friend auto operator<=>(const IntPoint&,\
    \ const IntPoint&) = default;\n};\n\nconstexpr std::int64_t cross(IntPoint a,\
    \ IntPoint b, IntPoint c) {\n    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y)\
    \ * (c.x - a.x);\n}\nconstexpr int orientation(IntPoint a, IntPoint b, IntPoint\
    \ c) {\n    auto v = cross(a, b, c);\n    return (v > 0) - (v < 0);\n}\nconstexpr\
    \ bool on_segment(IntPoint a, IntPoint b, IntPoint p) {\n    return cross(a, b,\
    \ p) == 0 && std::min(a, b) <= p && p <= std::max(a, b);\n}\nconstexpr std::int64_t\
    \ squared_distance(IntPoint a, IntPoint b) {\n    auto x = a.x - b.x, y = a.y\
    \ - b.y;\n    return x * x + y * y;\n}\n\nenum class SegmentRelation { disjoint,\
    \ touch, proper_cross, overlap };\nconstexpr SegmentRelation segment_relation(IntPoint\
    \ a, IntPoint b, IntPoint c, IntPoint d) {\n    using R = SegmentRelation;\n \
    \   int x = orientation(a, b, c), y = orientation(a, b, d);\n    int u = orientation(c,\
    \ d, a), v = orientation(c, d, b);\n    if (!(x || y || u || v)) {\n        auto\
    \ lo = std::max(std::min(a, b), std::min(c, d));\n        auto hi = std::min(std::max(a,\
    \ b), std::max(c, d));\n        return hi < lo ? R::disjoint : hi == lo ? R::touch\
    \ : R::overlap;\n    }\n    if (x * y < 0 && u * v < 0) return R::proper_cross;\n\
    \    if (on_segment(a, b, c) || on_segment(a, b, d) ||\n        on_segment(c,\
    \ d, a) || on_segment(c, d, b)) return R::touch;\n    return R::disjoint;\n}\n\
    \n} // namespace eez::daily\n#line 5 \"daily/geometry/ConvexHull.hpp\"\n#include\
    \ <cstddef>\n#include <vector>\n\nnamespace eez::daily {\n\n// Counterclockwise\
    \ from the lexicographic minimum, without a repeated endpoint.\ninline std::vector<IntPoint>\
    \ convex_hull(std::vector<IntPoint> p, bool keep_collinear = false) {\n    std::sort(p.begin(),\
    \ p.end());\n    p.erase(std::unique(p.begin(), p.end()), p.end());\n    if (p.size()\
    \ < 3) return p;\n    if (keep_collinear &&\n        std::all_of(p.begin(), p.end(),\
    \ [&](IntPoint x) { return cross(p.front(), p.back(), x) == 0; }))\n        return\
    \ p;\n    std::vector<IntPoint> h;\n    auto add = [&](IntPoint x, std::size_t\
    \ start) {\n        while (h.size() >= start + 2) {\n            auto z = cross(h[h.size()\
    \ - 2], h.back(), x);\n            if (z > 0 || (keep_collinear && z == 0)) break;\n\
    \            h.pop_back();\n        }\n        h.push_back(x);\n    };\n    for\
    \ (auto x : p) add(x, 0);\n    const auto start = h.size() - 1;\n    for (std::size_t\
    \ i = p.size() - 1; i > 0; --i) add(p[i - 1], start);\n    h.pop_back();\n   \
    \ return h;\n}\n\n} // namespace eez::daily\n#line 7 \"daily/geometry/PointSetDiameter.hpp\"\
    \n#include <optional>\n#include <span>\n#include <utility>\n#line 11 \"daily/geometry/PointSetDiameter.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct PointSetDiameter {\n    std::size_t first,\
    \ second;\n    std::int64_t distance_squared;\n};\n\n// Choose the lexicographically\
    \ smallest sorted index pair among ties.\ninline std::optional<PointSetDiameter>\
    \ point_set_diameter(std::span<const IntPoint> p) {\n    if (p.empty()) return\
    \ std::nullopt;\n    auto h = convex_hull(std::vector<IntPoint>(p.begin(), p.end()));\n\
    \    if (h.size() == 1) return PointSetDiameter{0, p.size() > 1 ? std::size_t{1}\
    \ : std::size_t{0}, 0};\n    std::vector<std::pair<IntPoint, std::size_t>> keys;\n\
    \    keys.reserve(p.size());\n    for (std::size_t i = 0; i < p.size(); ++i) keys.emplace_back(p[i],\
    \ i);\n    std::sort(keys.begin(), keys.end());\n    std::vector<std::size_t>\
    \ ids;\n    for (auto q : h) ids.push_back(std::lower_bound(keys.begin(), keys.end(),\
    \ std::pair{q, std::size_t{0}})->second);\n    PointSetDiameter best{0, 0, -1};\n\
    \    auto test = [&](std::size_t i, std::size_t j) {\n        auto [a, b] = std::minmax(ids[i],\
    \ ids[j]);\n        auto d = squared_distance(h[i], h[j]);\n        if (d > best.distance_squared\
    \ ||\n            (d == best.distance_squared && std::pair{a, b} < std::pair{best.first,\
    \ best.second}))\n            best = {a, b, d};\n    };\n    const auto m = h.size();\n\
    \    if (m == 2) test(0, 1);\n    else for (std::size_t i = 0, j = 1; i < m; ++i)\
    \ {\n        auto ni = (i + 1) % m;\n        auto area = [&](std::size_t k) {\
    \ return cross(h[i], h[ni], h[k]); };\n        while (area((j + 1) % m) > area(j))\
    \ j = (j + 1) % m;\n        test(i, j); test(ni, j);\n        auto nj = (j + 1)\
    \ % m;\n        if (area(j) == area(nj)) { test(i, nj); test(ni, nj); }\n    }\n\
    \    return best;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/SimplePolygon.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/SimplePolygon.hpp.html\n\
    #line 10 \"daily/geometry/SimplePolygon.hpp\"\n\nnamespace eez::daily {\n\ninline\
    \ std::int64_t signed_area_twice(std::span<const IntPoint> p) {\n    std::int64_t\
    \ sum = 0;\n    for (std::size_t i = 0, j = p.empty() ? 0 : p.size() - 1; i <\
    \ p.size(); j = i++) {\n        const auto a = p[j], b = p[i];\n        const\
    \ auto v = a.x * b.y - a.y * b.x;\n        if ((v > 0 && sum > std::numeric_limits<std::int64_t>::max()\
    \ - v) ||\n            (v < 0 && sum < std::numeric_limits<std::int64_t>::min()\
    \ - v))\n            throw std::overflow_error(\"polygon signed area prefix overflows\"\
    );\n        sum += v;\n    }\n    return sum;\n}\n\nenum class PolygonLocation\
    \ { outside, boundary, inside };\ninline PolygonLocation polygon_location(std::span<const\
    \ IntPoint> p, IntPoint q) {\n    bool inside = false;\n    for (std::size_t i\
    \ = 0, j = p.empty() ? 0 : p.size() - 1; i < p.size(); j = i++) {\n        auto\
    \ a = p[j], b = p[i];\n        if (on_segment(a, b, q)) return PolygonLocation::boundary;\n\
    \        if (a.y > b.y) std::swap(a, b);\n        if (a.y <= q.y && q.y < b.y\
    \ && cross(a, b, q) > 0) inside = !inside;\n    }\n    return inside ? PolygonLocation::inside\
    \ : PolygonLocation::outside;\n}\n\n} // namespace eez::daily\n#line 4 \"tests/daily_geometry_basics.cpp\"\
    \n#include <cassert>\n#line 6 \"tests/daily_geometry_basics.cpp\"\n#include <random>\n\
    #include <set>\n#include <tuple>\n\nusing namespace eez::daily;\n\nlong long det(IntPoint\
    \ a, IntPoint b, IntPoint c) {\n    return a.x * (b.y - c.y) + b.x * (c.y - a.y)\
    \ + c.x * (a.y - b.y);\n}\n\nint main() {\n    using S = SegmentRelation;\n  \
    \  assert(segment_relation({0,0},{3,2},{0,2},{3,0}) == S::proper_cross);\n   \
    \ assert(segment_relation({0,0},{2,2},{1,1},{4,4}) == S::overlap);\n    assert(segment_relation({0,0},{2,2},{2,2},{2,2})\
    \ == S::touch);\n    assert(segment_relation({0,0},{2,2},{1,2},{1,2}) == S::disjoint);\n\
    \    assert(segment_relation({0,0},{0,0},{1,1},{1,1}) == S::disjoint);\n    assert(squared_distance({-1000000000,-1000000000},\
    \ {1000000000,1000000000}) == 8000000000000000000LL);\n    std::mt19937 rng(6934812);\n\
    \    for (int k = 0; k < 2200; ++k) {\n        std::vector<IntPoint> p(k % 37);\n\
    \        for (auto& a : p) a = {int(rng()%21)-10, int(rng()%21)-10};\n       \
    \ if (k % 7 == 0) for (auto& a : p) a.y = a.x * 3;\n        auto z = point_set_diameter(p);\n\
    \        assert(z.has_value() == !p.empty());\n        if (!z) continue;\n   \
    \     std::tuple<long long, int, int> best{1,0,0};\n        if (p.size() == 1)\
    \ best = {0,0,0};\n        for (int i = 0; i < int(p.size()); ++i)\n         \
    \   for (int j = i+1; j < int(p.size()); ++j) {\n                long long x =\
    \ p[i].x-p[j].x, y = p[i].y-p[j].y;\n                best = std::min(best, std::tuple{-x*x-y*y,\
    \ i, j});\n            }\n        assert((best == std::tuple{-z->distance_squared,\
    \ int(z->first), int(z->second)}));\n        auto h = convex_hull(p);\n      \
    \  auto boundary = convex_hull(p, true);\n        if (p.size() > 17) continue;\n\
    \        const std::set<IntPoint> pts(p.begin(), p.end());\n        std::set<IntPoint>\
    \ expected;\n        for (auto a : pts) for (auto b : pts) {\n            if (a\
    \ == b) continue;\n            if (std::all_of(pts.begin(), pts.end(), [&](auto\
    \ c){return det(a,b,c)>=0;})) {\n                for (auto c : pts) if (!det(a,b,c))\
    \ expected.insert(c);\n            }\n        }\n        if (pts.size() <= 1)\
    \ expected = pts;\n        assert((expected == std::set<IntPoint>{boundary.begin(),boundary.end()}));\n\
    \        assert(boundary.size() == expected.size());\n        if (h.size() >=\
    \ 3) for (std::size_t i = 0; i < h.size(); ++i) {\n            auto a = h[i],\
    \ b = h[(i+1)%h.size()], c = h[(i+2)%h.size()];\n            assert(det(a,b,c)\
    \ > 0);\n            for (auto d : p) assert(det(a,b,d) >= 0);\n        }\n  \
    \  }\n    using P = PolygonLocation;\n    for (int k = 0; k < 500; ++k) {\n  \
    \      int w = 2+int(rng()%20), h=2+int(rng()%20), a=1+int(rng()%(w-1)), b=1+int(rng()%(h-1));\n\
    \        std::vector<IntPoint> p{{0,0},{w,0},{w,b},{a,b},{a,h},{0,h}};\n     \
    \   const auto area = 2LL*(w*b + a*(h-b));\n        assert(signed_area_twice(p)\
    \ == area);\n        if (k%2) std::reverse(p.begin(), p.end());\n        assert(signed_area_twice(p)\
    \ == (k%2 ? -area : area));\n        for (int x=-1; x<=w+1; ++x) for(int y=-1;y<=h+1;++y)\
    \ {\n            bool nonoutside = (x>=0&&x<=w&&y>=0&&y<=b)||(x>=0&&x<=a&&y>=0&&y<=h);\n\
    \            bool strictly = (x>0&&x<w&&y>0&&y<b)||(x>0&&x<a&&y>0&&y<h);\n   \
    \         assert(polygon_location(p,{x,y}) == (strictly ? P::inside : nonoutside\
    \ ? P::boundary : P::outside));\n        }\n    }\n    using C = IntersectionCount;\n\
    \    assert(intersect_circles({{0,0},2},{{0,0},2}).count == C::coincident);\n\
    \    assert(intersect_circles({{0,0},0},{{0,0},0}).count == C::one);\n    assert(intersect_circles({{0,0},1},{{0,0},2}).count\
    \ == C::none);\n    auto near_concentric = intersect_circles({{0,0},1e12L}, {{1e-12L,0},1e12L});\n\
    \    assert(near_concentric.count == C::two);\n    assert(std::abs(near_concentric.points[0].x\
    \ - 5e-13L) < 1e-20L);\n    assert(std::abs(near_concentric.points[0].y + 1e12L)\
    \ < 1e-3L);\n    assert(std::abs(near_concentric.points[1].y - 1e12L) < 1e-3L);\n\
    \    for (int k=0;k<7000;++k) {\n        int x=1+int(rng()%30), r=1+int(rng()%30),\
    \ s=1+int(rng()%30);\n        C expect = (x>r+s || x<std::abs(r-s)) ? C::none\
    \ : (x==r+s || x==std::abs(r-s)) ? C::one : C::two;\n        auto z=intersect_circles({{20,-4},static_cast<long\
    \ double>(r)},{{20.L+x,-4},static_cast<long double>(s)});\n        assert(z.count==expect);\n\
    \        if (expect!=C::none) for (auto q:z.points) {\n            assert(std::abs(std::hypot(q.x-20,q.y+4)-r)<1e-10L);\n\
    \            assert(std::abs(std::hypot(q.x-20-x,q.y+4)-s)<1e-10L);\n        }\n\
    \        auto l=intersect_circle_line({{0,0},static_cast<long double>(r)}, {2,static_cast<long\
    \ double>(x)}, {4,static_cast<long double>(x)});\n        assert(l.count==(x>r?C::none:x==r?C::one:C::two));\n\
    \        if (l.count!=C::none) for (auto q:l.points) {\n            assert(q.y==x\
    \ && std::abs(std::hypot(q.x,q.y)-r)<1e-10L);\n        }\n    }\n}\n"
  code: "#include \"../daily/geometry/CircleIntersection.hpp\"\n#include \"../daily/geometry/PointSetDiameter.hpp\"\
    \n#include \"../daily/geometry/SimplePolygon.hpp\"\n#include <cassert>\n#include\
    \ <cmath>\n#include <random>\n#include <set>\n#include <tuple>\n\nusing namespace\
    \ eez::daily;\n\nlong long det(IntPoint a, IntPoint b, IntPoint c) {\n    return\
    \ a.x * (b.y - c.y) + b.x * (c.y - a.y) + c.x * (a.y - b.y);\n}\n\nint main()\
    \ {\n    using S = SegmentRelation;\n    assert(segment_relation({0,0},{3,2},{0,2},{3,0})\
    \ == S::proper_cross);\n    assert(segment_relation({0,0},{2,2},{1,1},{4,4}) ==\
    \ S::overlap);\n    assert(segment_relation({0,0},{2,2},{2,2},{2,2}) == S::touch);\n\
    \    assert(segment_relation({0,0},{2,2},{1,2},{1,2}) == S::disjoint);\n    assert(segment_relation({0,0},{0,0},{1,1},{1,1})\
    \ == S::disjoint);\n    assert(squared_distance({-1000000000,-1000000000}, {1000000000,1000000000})\
    \ == 8000000000000000000LL);\n    std::mt19937 rng(6934812);\n    for (int k =\
    \ 0; k < 2200; ++k) {\n        std::vector<IntPoint> p(k % 37);\n        for (auto&\
    \ a : p) a = {int(rng()%21)-10, int(rng()%21)-10};\n        if (k % 7 == 0) for\
    \ (auto& a : p) a.y = a.x * 3;\n        auto z = point_set_diameter(p);\n    \
    \    assert(z.has_value() == !p.empty());\n        if (!z) continue;\n       \
    \ std::tuple<long long, int, int> best{1,0,0};\n        if (p.size() == 1) best\
    \ = {0,0,0};\n        for (int i = 0; i < int(p.size()); ++i)\n            for\
    \ (int j = i+1; j < int(p.size()); ++j) {\n                long long x = p[i].x-p[j].x,\
    \ y = p[i].y-p[j].y;\n                best = std::min(best, std::tuple{-x*x-y*y,\
    \ i, j});\n            }\n        assert((best == std::tuple{-z->distance_squared,\
    \ int(z->first), int(z->second)}));\n        auto h = convex_hull(p);\n      \
    \  auto boundary = convex_hull(p, true);\n        if (p.size() > 17) continue;\n\
    \        const std::set<IntPoint> pts(p.begin(), p.end());\n        std::set<IntPoint>\
    \ expected;\n        for (auto a : pts) for (auto b : pts) {\n            if (a\
    \ == b) continue;\n            if (std::all_of(pts.begin(), pts.end(), [&](auto\
    \ c){return det(a,b,c)>=0;})) {\n                for (auto c : pts) if (!det(a,b,c))\
    \ expected.insert(c);\n            }\n        }\n        if (pts.size() <= 1)\
    \ expected = pts;\n        assert((expected == std::set<IntPoint>{boundary.begin(),boundary.end()}));\n\
    \        assert(boundary.size() == expected.size());\n        if (h.size() >=\
    \ 3) for (std::size_t i = 0; i < h.size(); ++i) {\n            auto a = h[i],\
    \ b = h[(i+1)%h.size()], c = h[(i+2)%h.size()];\n            assert(det(a,b,c)\
    \ > 0);\n            for (auto d : p) assert(det(a,b,d) >= 0);\n        }\n  \
    \  }\n    using P = PolygonLocation;\n    for (int k = 0; k < 500; ++k) {\n  \
    \      int w = 2+int(rng()%20), h=2+int(rng()%20), a=1+int(rng()%(w-1)), b=1+int(rng()%(h-1));\n\
    \        std::vector<IntPoint> p{{0,0},{w,0},{w,b},{a,b},{a,h},{0,h}};\n     \
    \   const auto area = 2LL*(w*b + a*(h-b));\n        assert(signed_area_twice(p)\
    \ == area);\n        if (k%2) std::reverse(p.begin(), p.end());\n        assert(signed_area_twice(p)\
    \ == (k%2 ? -area : area));\n        for (int x=-1; x<=w+1; ++x) for(int y=-1;y<=h+1;++y)\
    \ {\n            bool nonoutside = (x>=0&&x<=w&&y>=0&&y<=b)||(x>=0&&x<=a&&y>=0&&y<=h);\n\
    \            bool strictly = (x>0&&x<w&&y>0&&y<b)||(x>0&&x<a&&y>0&&y<h);\n   \
    \         assert(polygon_location(p,{x,y}) == (strictly ? P::inside : nonoutside\
    \ ? P::boundary : P::outside));\n        }\n    }\n    using C = IntersectionCount;\n\
    \    assert(intersect_circles({{0,0},2},{{0,0},2}).count == C::coincident);\n\
    \    assert(intersect_circles({{0,0},0},{{0,0},0}).count == C::one);\n    assert(intersect_circles({{0,0},1},{{0,0},2}).count\
    \ == C::none);\n    auto near_concentric = intersect_circles({{0,0},1e12L}, {{1e-12L,0},1e12L});\n\
    \    assert(near_concentric.count == C::two);\n    assert(std::abs(near_concentric.points[0].x\
    \ - 5e-13L) < 1e-20L);\n    assert(std::abs(near_concentric.points[0].y + 1e12L)\
    \ < 1e-3L);\n    assert(std::abs(near_concentric.points[1].y - 1e12L) < 1e-3L);\n\
    \    for (int k=0;k<7000;++k) {\n        int x=1+int(rng()%30), r=1+int(rng()%30),\
    \ s=1+int(rng()%30);\n        C expect = (x>r+s || x<std::abs(r-s)) ? C::none\
    \ : (x==r+s || x==std::abs(r-s)) ? C::one : C::two;\n        auto z=intersect_circles({{20,-4},static_cast<long\
    \ double>(r)},{{20.L+x,-4},static_cast<long double>(s)});\n        assert(z.count==expect);\n\
    \        if (expect!=C::none) for (auto q:z.points) {\n            assert(std::abs(std::hypot(q.x-20,q.y+4)-r)<1e-10L);\n\
    \            assert(std::abs(std::hypot(q.x-20-x,q.y+4)-s)<1e-10L);\n        }\n\
    \        auto l=intersect_circle_line({{0,0},static_cast<long double>(r)}, {2,static_cast<long\
    \ double>(x)}, {4,static_cast<long double>(x)});\n        assert(l.count==(x>r?C::none:x==r?C::one:C::two));\n\
    \        if (l.count!=C::none) for (auto q:l.points) {\n            assert(q.y==x\
    \ && std::abs(std::hypot(q.x,q.y)-r)<1e-10L);\n        }\n    }\n}\n"
  dependsOn:
  - daily/geometry/CircleIntersection.hpp
  - daily/geometry/PointSetDiameter.hpp
  - daily/geometry/ConvexHull.hpp
  - daily/geometry/IntegerGeometry.hpp
  - daily/geometry/SimplePolygon.hpp
  isVerificationFile: false
  path: tests/daily_geometry_basics.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_geometry_basics.cpp
layout: document
redirect_from:
- /library/tests/daily_geometry_basics.cpp
- /library/tests/daily_geometry_basics.cpp.html
title: tests/daily_geometry_basics.cpp
---
