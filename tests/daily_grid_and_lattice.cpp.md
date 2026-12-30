---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/MonotoneNeighbors.hpp
    title: "\u5DE6\u53F3\u306E\u6700\u8FD1\u508D\u3068\u30D2\u30B9\u30C8\u30B0\u30E9\
      \u30E0\u306E\u6700\u5927\u9577\u65B9\u5F62"
  - icon: ':warning:'
    path: daily/geometry/BinaryGridRectangles.hpp
    title: "\u4E8C\u5024\u683C\u5B50\u306E\u5168\u8981\u7D20 1 \u306E\u9577\u65B9\u5F62\
      \u306E\u500B\u6570\u30FB\u6700\u5927\u9762\u7A4D"
  - icon: ':warning:'
    path: daily/geometry/GridDistanceTransform.hpp
    title: "\u30B0\u30EA\u30C3\u30C9\u306E\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\u8DDD\
      \u96E2\u5909\u63DB"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/LatticePolygon.hpp
    title: "\u683C\u5B50\u591A\u89D2\u5F62\u306E\u5185\u90E8\u70B9\u30FB\u5883\u754C\
      \u70B9\u306E\u500B\u6570"
  - icon: ':warning:'
    path: daily/geometry/ManhattanNearest.hpp
    title: "\u30DE\u30F3\u30CF\u30C3\u30BF\u30F3\u8DDD\u96E2\u306E\u4E00\u62EC\u6700\
      \u8FD1\u70B9"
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
  bundledCode: "#line 2 \"daily/geometry/BinaryGridRectangles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/BinaryGridRectangles.hpp.html\n\
    #line 2 \"daily/algorithm/MonotoneNeighbors.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneNeighbors.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <stdexcept>\n#include <type_traits>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nenum class NeighborSide { left, right };\nenum class NeighborOrder { strict,\
    \ or_equal };\n\n// Missing neighbors use a.size(). better selects smaller or\
    \ larger elements.\ntemplate<class Seq, class Better = std::less<>>\nstd::vector<std::size_t>\
    \ nearest_better(const Seq& a, NeighborSide side,\n    NeighborOrder order = NeighborOrder::strict,\
    \ Better better = {}) {\n    const auto n = a.size();\n    std::vector<std::size_t>\
    \ ans(n,n), st;\n    for (std::size_t t=0; t<n; ++t) {\n        auto i = side\
    \ == NeighborSide::left ? t : n-1-t;\n        while (!st.empty() && (order==NeighborOrder::strict\
    \ ? !better(a[st.back()],a[i])\n                                             \
    \                : better(a[i],a[st.back()]))) st.pop_back();\n        if (!st.empty())\
    \ ans[i]=st.back();\n        st.push_back(i);\n    }\n    return ans;\n}\n\nstruct\
    \ HistogramRectangle {\n    std::size_t left=0, right=0;  // half-open [left,right)\n\
    \    std::uint64_t height=0, area=0;\n};\ntemplate<class Seq>\nHistogramRectangle\
    \ largest_histogram_rectangle(const Seq& h) {\n    using T = std::remove_cvref_t<decltype(h[0])>;\n\
    \    static_assert(std::is_integral_v<T> && sizeof(T)<=8);\n    HistogramRectangle\
    \ ans;\n    std::vector<std::size_t> st;\n    auto flush = [&](std::size_t r)\
    \ {\n        const auto height = static_cast<std::uint64_t>(h[st.back()]);\n \
    \       st.pop_back();\n        const auto l = st.empty() ? 0 : st.back()+1;\n\
    \        const auto width = r-l;\n        if (height > std::numeric_limits<std::uint64_t>::max()/width)\n\
    \            throw std::overflow_error(\"histogram area exceeds uint64_t\");\n\
    \        if (height*width>ans.area) ans={l,r,height,height*width};\n    };\n \
    \   for (std::size_t i=0; i<h.size(); ++i) {\n        if constexpr (std::is_signed_v<T>)\
    \ if (h[i]<0) throw std::invalid_argument(\"negative height\");\n        while\
    \ (!st.empty() && h[st.back()]>=h[i]) flush(i);\n        st.push_back(i);\n  \
    \  }\n    while (!st.empty()) flush(h.size());\n    return ans;\n}\n\n} // namespace\
    \ eez::daily\n#line 9 \"daily/geometry/BinaryGridRectangles.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct BinaryGridRectangleStats {\n    std::uint64_t count =\
    \ 0, max_area = 0;\n    std::size_t top = 0, bottom = 0, left = 0, right = 0;\n\
    };\n\ninline BinaryGridRectangleStats binary_grid_rectangles(\n    const std::vector<std::vector<bool>>&\
    \ cells) {\n    using U = std::uint64_t;\n    constexpr U max = std::numeric_limits<U>::max();\n\
    \    const auto w = cells.empty() ? 0 : cells[0].size();\n    std::vector<U> heights(w);\n\
    \    struct Run { U height, width; };\n    std::vector<Run> stack;\n    stack.reserve(w);\n\
    \    BinaryGridRectangleStats ans;\n    for (std::size_t i = 0; i < cells.size();\
    \ ++i) {\n        if (cells[i].size() != w) throw std::invalid_argument(\"ragged\
    \ binary grid\");\n        stack.clear();\n        U endings = 0;\n        for\
    \ (std::size_t j = 0; j < w; ++j) {\n            const U h = heights[j] = cells[i][j]\
    \ ? heights[j] + 1 : 0;\n            U width = 1;\n            while (!stack.empty()\
    \ && stack.back().height >= h) {\n                auto [old_height, old_width]\
    \ = stack.back();\n                stack.pop_back();\n                endings\
    \ -= old_height * old_width;\n                width += old_width;\n          \
    \  }\n            if (h && width > (max-endings)/h)\n                throw std::overflow_error(\"\
    binary grid rectangle count overflow\");\n            endings += h*width;\n  \
    \          if (ans.count > max-endings)\n                throw std::overflow_error(\"\
    binary grid rectangle count overflow\");\n            ans.count += endings;\n\
    \            stack.push_back({h, width});\n        }\n        auto r = largest_histogram_rectangle(heights);\n\
    \        if (r.area > ans.max_area) {\n            ans.max_area = r.area;\n  \
    \          ans.top = i+1-r.height;\n            ans.bottom = i+1;\n          \
    \  ans.left = r.left;\n            ans.right = r.right;\n        }\n    }\n  \
    \  return ans;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/GridDistanceTransform.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/GridDistanceTransform.hpp.html\n\
    #line 7 \"daily/geometry/GridDistanceTransform.hpp\"\n\nnamespace eez::daily {\n\
    \nstruct GridNearestFeature {\n    std::int64_t distance_squared = -1;\n    std::int64_t\
    \ row = -1, column = -1;\n};\n\n// Exact squared Euclidean distances; ties use\
    \ lexicographically smallest (row,column).\ninline std::vector<std::vector<GridNearestFeature>>\n\
    grid_euclidean_distance_transform(const std::vector<std::vector<bool>>& feature)\
    \ {\n    using I = std::int64_t;\n    constexpr std::size_t limit = 1'000'000'000;\n\
    \    const auto w = feature.empty() ? 0 : feature.front().size();\n    if (feature.size()\
    \ > limit || w > limit)\n        throw std::length_error(\"distance grid axis\
    \ too large\");\n    const I n = feature.size(), m = w;\n    std::vector<std::vector<GridNearestFeature>>\
    \ out;\n    out.reserve(n);\n    for (I i = 0; i < n; ++i) {\n        if (feature[i].size()\
    \ != w) throw std::invalid_argument(\"ragged distance grid\");\n        auto&\
    \ row = out.emplace_back(w);\n        I last = -1;\n        for (I j = 0; j <\
    \ m; ++j) {\n            if (feature[i][j]) last = j;\n            if (last >=\
    \ 0) row[j] = {(j-last)*(j-last), i, last};\n        }\n        last = -1;\n \
    \       for (I j = m; j-- > 0;) {\n            if (feature[i][j]) last = j;\n\
    \            if (last < 0) continue;\n            I d = (last-j)*(last-j);\n \
    \           if (row[j].distance_squared < 0 || d < row[j].distance_squared)\n\
    \                row[j] = {d, i, last};\n        }\n    }\n    struct Arc { I\
    \ first, row, col, cost; };\n    std::vector<Arc> hull;\n    hull.reserve(n);\n\
    \    for (I j = 0; j < m; ++j) {\n        hull.clear();\n        for (I i = 0;\
    \ i < n; ++i) {\n            auto [d, row, col] = out[i][j];\n            if (d\
    \ < 0) continue;\n            I first = 0;\n            while (!hull.empty())\
    \ {\n                const auto& p = hull.back();\n                const I numer\
    \ = d + i*i - p.cost - p.row*p.row;\n                const I den = 2*(i-p.row);\n\
    \                // First integer where this parabola wins strictly (earlier row\
    \ wins ties).\n                first = numer/den - (numer%den < 0) + 1;\n    \
    \            if (first > p.first) break;\n                hull.pop_back();\n \
    \           }\n            if (hull.empty()) first = 0;\n            if (first\
    \ < n) hull.push_back({first, row, col, d});\n        }\n        if (hull.empty())\
    \ continue;\n        std::size_t k = 0;\n        for (I i = 0; i < n; ++i) {\n\
    \            if (k+1 < hull.size() && hull[k+1].first == i) ++k;\n           \
    \ const auto& p = hull[k];\n            const auto dy = i-p.row;\n           \
    \ out[i][j] = {dy*dy+p.cost, p.row, p.col};\n        }\n    }\n    return out;\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/LatticePolygon.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/LatticePolygon.hpp.html\n\
    #line 2 \"daily/geometry/SimplePolygon.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/SimplePolygon.hpp.html\n\
    #line 2 \"daily/geometry/IntegerGeometry.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/IntegerGeometry.hpp.html\n\
    #include <algorithm>\n#include <compare>\n#line 6 \"daily/geometry/IntegerGeometry.hpp\"\
    \n\nnamespace eez::daily {\n\n// Each coordinate must lie in [-10^9, 10^9].\n\
    struct IntPoint {\n    std::int64_t x, y;\n    friend auto operator<=>(const IntPoint&,\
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
    \n} // namespace eez::daily\n#line 7 \"daily/geometry/SimplePolygon.hpp\"\n#include\
    \ <span>\n#line 9 \"daily/geometry/SimplePolygon.hpp\"\n#include <utility>\n\n\
    namespace eez::daily {\n\ninline std::int64_t signed_area_twice(std::span<const\
    \ IntPoint> p) {\n    std::int64_t sum = 0;\n    for (std::size_t i = 0, j = p.empty()\
    \ ? 0 : p.size() - 1; i < p.size(); j = i++) {\n        const auto a = p[j], b\
    \ = p[i];\n        const auto v = a.x * b.y - a.y * b.x;\n        if ((v > 0 &&\
    \ sum > std::numeric_limits<std::int64_t>::max() - v) ||\n            (v < 0 &&\
    \ sum < std::numeric_limits<std::int64_t>::min() - v))\n            throw std::overflow_error(\"\
    polygon signed area prefix overflows\");\n        sum += v;\n    }\n    return\
    \ sum;\n}\n\nenum class PolygonLocation { outside, boundary, inside };\ninline\
    \ PolygonLocation polygon_location(std::span<const IntPoint> p, IntPoint q) {\n\
    \    bool inside = false;\n    for (std::size_t i = 0, j = p.empty() ? 0 : p.size()\
    \ - 1; i < p.size(); j = i++) {\n        auto a = p[j], b = p[i];\n        if\
    \ (on_segment(a, b, q)) return PolygonLocation::boundary;\n        if (a.y > b.y)\
    \ std::swap(a, b);\n        if (a.y <= q.y && q.y < b.y && cross(a, b, q) > 0)\
    \ inside = !inside;\n    }\n    return inside ? PolygonLocation::inside : PolygonLocation::outside;\n\
    }\n\n} // namespace eez::daily\n#line 7 \"daily/geometry/LatticePolygon.hpp\"\n\
    #include <numeric>\n#line 11 \"daily/geometry/LatticePolygon.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct LatticePolygonCounts {\n    std::uint64_t area_twice,\
    \ boundary, interior;\n};\n\n// Simple outer ring, disjoint simple holes strictly\
    \ inside it. Orientation is irrelevant.\ninline LatticePolygonCounts lattice_polygon_counts(\n\
    \    std::span<const IntPoint> outer, std::span<const std::vector<IntPoint>> holes\
    \ = {}) {\n    using U = std::uint64_t;\n    const auto magnitude = [](std::int64_t\
    \ x) {\n        return x < 0 ? U(0) - U(x) : U(x);\n    };\n    const auto area\
    \ = [&](std::span<const IntPoint> ring) {\n        if (ring.size() < 3) throw\
    \ std::invalid_argument(\"lattice ring has fewer than three vertices\");\n   \
    \     auto a = magnitude(signed_area_twice(ring));\n        if (a == 0) throw\
    \ std::invalid_argument(\"zero lattice ring area\");\n        return a;\n    };\n\
    \    U a = area(outer), b = 0;\n    const auto add_boundary = [&](std::span<const\
    \ IntPoint> ring) {\n        auto p = ring.back();\n        for (auto q : ring)\
    \ {\n            auto g = std::gcd(magnitude(q.x - p.x), magnitude(q.y - p.y));\n\
    \            if (g == 0) throw std::invalid_argument(\"repeated lattice ring vertex\"\
    );\n            if (b > std::numeric_limits<U>::max() - g)\n                throw\
    \ std::overflow_error(\"lattice polygon boundary overflow\");\n            b +=\
    \ g;\n            p = q;\n        }\n    };\n    add_boundary(outer);\n    for\
    \ (const auto& h : holes) {\n        auto z = area(h);\n        if (z >= a) throw\
    \ std::invalid_argument(\"holes consume the outer area\");\n        a -= z;\n\
    \        add_boundary(h);\n    }\n    auto left = a / 2 + 1;\n    if ((a ^ b)\
    \ & 1 || left < b / 2 || left - b / 2 < holes.size())\n        throw std::invalid_argument(\"\
    inconsistent lattice polygon\");\n    return {a, b, left - b / 2 - holes.size()};\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/ManhattanNearest.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/ManhattanNearest.hpp.html\n\
    #line 8 \"daily/geometry/ManhattanNearest.hpp\"\n#include <optional>\n#line 10\
    \ \"daily/geometry/ManhattanNearest.hpp\"\n#include <tuple>\n#line 12 \"daily/geometry/ManhattanNearest.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct ManhattanNeighbor { std::size_t id; std::int64_t\
    \ distance; };\n\n// Coordinates are in [-10^9,10^9]. Ties favor the smallest\
    \ site index.\ninline std::vector<std::optional<ManhattanNeighbor>> manhattan_nearest(\n\
    \    std::span<const IntPoint> sites, std::span<const IntPoint> queries) {\n \
    \   using I = std::int64_t;\n    using Index = std::size_t;\n    const auto none\
    \ = std::numeric_limits<Index>::max();\n    struct Event {\n        I x, y;\n\
    \        bool query;\n        Index id;\n    };\n    struct Best { I score = 0;\
    \ Index id = std::numeric_limits<Index>::max(); };\n    const auto better = [](Best\
    \ a, Best b) {\n        return b.id == std::numeric_limits<Index>::max() ||\n\
    \               (a.id != std::numeric_limits<Index>::max() &&\n              \
    \  (a.score > b.score || (a.score == b.score && a.id < b.id)));\n    };\n    std::vector<std::optional<ManhattanNeighbor>>\
    \ out(queries.size());\n    if (sites.empty() || queries.empty()) return out;\n\
    \    for (I sx : {-1, 1}) for (I sy : {-1, 1}) {\n        std::vector<Event> events;\n\
    \        std::vector<I> ys;\n        for (Index i = 0; i < sites.size(); ++i)\
    \ {\n            events.push_back({sx * sites[i].x, sy * sites[i].y, false, i});\n\
    \            ys.push_back(sy * sites[i].y);\n        }\n        for (Index i =\
    \ 0; i < queries.size(); ++i)\n            events.push_back({sx * queries[i].x,\
    \ sy * queries[i].y, true, i});\n        std::sort(events.begin(), events.end(),\
    \ [](const Event& a, const Event& b) {\n            return std::tie(a.x, a.query)\
    \ < std::tie(b.x, b.query);\n        });\n        std::sort(ys.begin(), ys.end());\n\
    \        ys.erase(std::unique(ys.begin(), ys.end()), ys.end());\n        std::vector<Best>\
    \ fw(ys.size() + 1);\n        for (auto e : events) {\n            Index k = std::upper_bound(ys.begin(),\
    \ ys.end(), e.y) - ys.begin();\n            if (!e.query) {\n                const\
    \ Best v{e.x + e.y, e.id};\n                for (; k < fw.size(); k += k & (Index(0)\
    \ - k))\n                    if (better(v, fw[k])) fw[k] = v;\n            } else\
    \ {\n                Best got;\n                for (; k; k &= k - 1)\n      \
    \              if (better(fw[k], got)) got = fw[k];\n                if (got.id\
    \ == none) continue;\n                auto d = e.x + e.y - got.score;\n      \
    \          auto& ans = out[e.id];\n                if (!ans || std::tie(d, got.id)\
    \ < std::tie(ans->distance, ans->id))\n                    ans = ManhattanNeighbor{got.id,\
    \ d};\n            }\n        }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n\
    #line 5 \"tests/daily_grid_and_lattice.cpp\"\n\n#line 7 \"tests/daily_grid_and_lattice.cpp\"\
    \n#include <cassert>\n#line 9 \"tests/daily_grid_and_lattice.cpp\"\n#include <cstdlib>\n\
    #line 11 \"tests/daily_grid_and_lattice.cpp\"\n#include <random>\n#line 15 \"\
    tests/daily_grid_and_lattice.cpp\"\n\nusing namespace eez::daily;\nusing I = std::int64_t;\n\
    using U = std::uint64_t;\n\nstatic std::vector<IntPoint> box(I l, I b, I r, I\
    \ t) {\n    return {{l,b},{r,b},{r,t},{l,t}};\n}\n\nstatic void polygon_test(std::mt19937&\
    \ rng) {\n    for (int rep = 0; rep < 1700; ++rep) {\n        I w = 8+rng()%14,\
    \ h = 8+rng()%14;\n        I notch_w = 1+rng()%(w-1), notch_h = 1+rng()%(h-1);\n\
    \        std::vector<IntPoint> p = {{0,0},{w,0},{w,h-notch_h},{w-notch_w,h-notch_h},\n\
    \                                   {w-notch_w,h},{0,h}};\n        std::vector<std::vector<IntPoint>>\
    \ holes;\n        if (w-notch_w >= 4 && h-notch_h >= 4) holes.push_back(box(1,1,3,3));\n\
    \        if (w-notch_w >= 7 && h-notch_h >= 4 && rng()%2) holes.push_back(box(4,1,6,3));\n\
    \        if (rng()%2) std::reverse(p.begin(), p.end());\n        for (auto& q\
    \ : holes) if (rng()%2) std::reverse(q.begin(), q.end());\n        auto q = lattice_polygon_counts(p,holes);\n\
    \        U in = 0,border = 0;\n        // Closed membership in the axis-aligned\
    \ L region and its rectangular holes.\n        for (I y = 0; y <= h; ++y) for\
    \ (I x = 0; x <= w; ++x) {\n            if (x > w-notch_w && y > h-notch_h) continue;\n\
    \            bool inside_hole = false, on_hole = false;\n            for (const\
    \ auto& g : holes) {\n                I lx=g[0].x, rx=g[2].x, by=g[0].y, ty=g[2].y;\n\
    \                for (auto z : g) {\n                    lx=std::min(lx,z.x);rx=std::max(rx,z.x);\n\
    \                    by=std::min(by,z.y);ty=std::max(ty,z.y);\n              \
    \  }\n                bool closed=lx<=x&&x<=rx&&by<=y&&y<=ty;\n              \
    \  bool open=lx<x&&x<rx&&by<y&&y<ty;\n                inside_hole |= open;\n \
    \               on_hole |= closed&&!open;\n            }\n            if (inside_hole)\
    \ continue;\n            bool on_outer = x==0 || x==w || y==0 || y==h ||\n   \
    \                         (x==w-notch_w&&y>=h-notch_h) ||\n                  \
    \          (y==h-notch_h&&x>=w-notch_w);\n            if (on_outer || on_hole)\
    \ ++border;\n            else ++in;\n        }\n        assert(q.area_twice ==\
    \ U(2*(w*h-notch_w*notch_h))-8*holes.size());\n        assert(q.interior==in &&\
    \ q.boundary==border);\n    }\n    const I lim = 1'000'000'000;\n    auto r =\
    \ lattice_polygon_counts(box(-lim,-lim,lim,lim));\n    assert(r.area_twice==8'000'000'000'000'000'000ULL);\n\
    \    assert(r.boundary==8'000'000'000ULL);\n    assert(r.interior==3'999'999'996'000'000'001ULL);\n\
    \    auto t = lattice_polygon_counts(std::vector<IntPoint>{{0,0},{1,0},{0,1}});\n\
    \    assert(t.area_twice == 1 && t.boundary == 3 && t.interior == 0);\n}\n\nstatic\
    \ void nearest_test(std::mt19937& rng) {\n    for (int rep=0;rep<2400;++rep) {\n\
    \        std::vector<IntPoint> sites(rng()%26), queries(rng()%31);\n        auto\
    \ xy = [&] {\n            const int f = rng()%11;\n            return f == 0 ?\
    \ I(-1'000'000'000) : f == 1 ? I(1'000'000'000) : I(rng()%15)-7;\n        };\n\
    \        for (auto& p : sites) p = {xy(),xy()};\n        for (auto& p : queries)\
    \ p = {xy(),xy()};\n        auto d = manhattan_nearest(sites,queries);\n     \
    \   for (std::size_t i=0;i<queries.size();++i) {\n            if (sites.empty())\
    \ { assert(!d[i]); continue; }\n            std::pair<I,std::size_t> expect{std::numeric_limits<I>::max(),0};\n\
    \            for (std::size_t j=0;j<sites.size();++j) {\n                I dis\
    \ = std::llabs(queries[i].x-sites[j].x)+std::llabs(queries[i].y-sites[j].y);\n\
    \                expect = std::min(expect,std::pair{dis,j});\n            }\n\
    \            assert(d[i] && d[i]->distance==expect.first && d[i]->id==expect.second);\n\
    \        }\n    }\n    std::vector<IntPoint> line, shifted;\n    for (I i=0;i<100'000;++i)\
    \ {\n        line.push_back({2*i,0});\n        shifted.push_back({2*i+1,1});\n\
    \    }\n    auto ans=manhattan_nearest(line,shifted);\n    for (std::size_t i=0;i<ans.size();++i)\n\
    \        assert(ans[i] && ans[i]->id==i && ans[i]->distance==2);\n}\n\nstatic\
    \ void grid_test(std::mt19937& rng) {\n    for (int rep=0;rep<2500;++rep) {\n\
    \        int n=rng()%8,m=rng()%8;\n        std::vector<std::vector<bool>> v(n,std::vector<bool>(m));\n\
    \        const auto density=rng()%9;\n        for (auto& row:v) for (int j=0;j<m;++j)\
    \ row[j]=(rng()%9<density);\n        auto g=grid_euclidean_distance_transform(v);\n\
    \        for (int i=0;i<n;++i) for (int j=0;j<m;++j) {\n            const auto&\
    \ r=g[i][j];\n            std::tuple<I,I,I> best{std::numeric_limits<I>::max(),-1,-1};\n\
    \            for (int x=0;x<n;++x) for (int y=0;y<m;++y) if(v[x][y])\n       \
    \         best=std::min(best,std::tuple<I,I,I>{(i-x)*(i-x)+(j-y)*(j-y),x,y});\n\
    \            if (std::get<1>(best)<0) best={-1,-1,-1};\n            assert((best==std::tuple{r.distance_squared,r.row,r.column}));\n\
    \        }\n        U cnt=0,area=0;\n        for (int top=0;top<n;++top) for (int\
    \ bot=top+1;bot<=n;++bot)\n            for (int l=0;l<m;++l) for (int r=l+1;r<=m;++r)\
    \ {\n                bool yes=true;\n                for (int i=top;i<bot;++i)\
    \ for (int j=l;j<r;++j) yes &= v[i][j];\n                if (yes) { ++cnt; area=std::max(area,U((bot-top)*(r-l)));\
    \ }\n            }\n        const auto s=binary_grid_rectangles(v);\n        assert(s.count==cnt\
    \ && s.max_area==area);\n        assert((s.bottom-s.top)*(s.right-s.left)==area);\n\
    \        for (auto i=s.top;i<s.bottom;++i) for (auto j=s.left;j<s.right;++j) assert(v[i][j]);\n\
    \    }\n    const int n=800,m=1100;\n    std::vector<std::vector<bool>> v(n,std::vector<bool>(m,true));\n\
    \    auto a=binary_grid_rectangles(v);\n    assert(a.count==U(n)*(n+1)/2*(U(m)*(m+1)/2)\
    \ && a.max_area==U(n*m));\n    v.assign(n,std::vector<bool>(m));v[0][0]=true;v[n-1][m-1]=true;\n\
    \    auto d=grid_euclidean_distance_transform(v);\n    for (int i=0;i<n;++i) for\
    \ (int j=0;j<m;++j) {\n        I p = i*i+j*j, q=(n-1-i)*(n-1-i)+(m-1-j)*(m-1-j);\n\
    \        assert(d[i][j].distance_squared==std::min(p,q));\n        assert(d[i][j].row==(p<=q?0:n-1));\n\
    \    }\n    const std::vector<std::vector<bool>> bad={{false},{}};\n    try {\
    \ (void)binary_grid_rectangles(bad); assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n    try { (void)grid_euclidean_distance_transform(bad); assert(false); }\n\
    \    catch (const std::invalid_argument&) {}\n}\n\nint main() {\n    std::mt19937\
    \ rng(8724516);\n    polygon_test(rng);\n    nearest_test(rng);\n    grid_test(rng);\n\
    }\n"
  code: "#include \"../daily/geometry/BinaryGridRectangles.hpp\"\n#include \"../daily/geometry/GridDistanceTransform.hpp\"\
    \n#include \"../daily/geometry/LatticePolygon.hpp\"\n#include \"../daily/geometry/ManhattanNearest.hpp\"\
    \n\n#include <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <cstdlib>\n\
    #include <limits>\n#include <random>\n#include <stdexcept>\n#include <tuple>\n\
    #include <vector>\n\nusing namespace eez::daily;\nusing I = std::int64_t;\nusing\
    \ U = std::uint64_t;\n\nstatic std::vector<IntPoint> box(I l, I b, I r, I t) {\n\
    \    return {{l,b},{r,b},{r,t},{l,t}};\n}\n\nstatic void polygon_test(std::mt19937&\
    \ rng) {\n    for (int rep = 0; rep < 1700; ++rep) {\n        I w = 8+rng()%14,\
    \ h = 8+rng()%14;\n        I notch_w = 1+rng()%(w-1), notch_h = 1+rng()%(h-1);\n\
    \        std::vector<IntPoint> p = {{0,0},{w,0},{w,h-notch_h},{w-notch_w,h-notch_h},\n\
    \                                   {w-notch_w,h},{0,h}};\n        std::vector<std::vector<IntPoint>>\
    \ holes;\n        if (w-notch_w >= 4 && h-notch_h >= 4) holes.push_back(box(1,1,3,3));\n\
    \        if (w-notch_w >= 7 && h-notch_h >= 4 && rng()%2) holes.push_back(box(4,1,6,3));\n\
    \        if (rng()%2) std::reverse(p.begin(), p.end());\n        for (auto& q\
    \ : holes) if (rng()%2) std::reverse(q.begin(), q.end());\n        auto q = lattice_polygon_counts(p,holes);\n\
    \        U in = 0,border = 0;\n        // Closed membership in the axis-aligned\
    \ L region and its rectangular holes.\n        for (I y = 0; y <= h; ++y) for\
    \ (I x = 0; x <= w; ++x) {\n            if (x > w-notch_w && y > h-notch_h) continue;\n\
    \            bool inside_hole = false, on_hole = false;\n            for (const\
    \ auto& g : holes) {\n                I lx=g[0].x, rx=g[2].x, by=g[0].y, ty=g[2].y;\n\
    \                for (auto z : g) {\n                    lx=std::min(lx,z.x);rx=std::max(rx,z.x);\n\
    \                    by=std::min(by,z.y);ty=std::max(ty,z.y);\n              \
    \  }\n                bool closed=lx<=x&&x<=rx&&by<=y&&y<=ty;\n              \
    \  bool open=lx<x&&x<rx&&by<y&&y<ty;\n                inside_hole |= open;\n \
    \               on_hole |= closed&&!open;\n            }\n            if (inside_hole)\
    \ continue;\n            bool on_outer = x==0 || x==w || y==0 || y==h ||\n   \
    \                         (x==w-notch_w&&y>=h-notch_h) ||\n                  \
    \          (y==h-notch_h&&x>=w-notch_w);\n            if (on_outer || on_hole)\
    \ ++border;\n            else ++in;\n        }\n        assert(q.area_twice ==\
    \ U(2*(w*h-notch_w*notch_h))-8*holes.size());\n        assert(q.interior==in &&\
    \ q.boundary==border);\n    }\n    const I lim = 1'000'000'000;\n    auto r =\
    \ lattice_polygon_counts(box(-lim,-lim,lim,lim));\n    assert(r.area_twice==8'000'000'000'000'000'000ULL);\n\
    \    assert(r.boundary==8'000'000'000ULL);\n    assert(r.interior==3'999'999'996'000'000'001ULL);\n\
    \    auto t = lattice_polygon_counts(std::vector<IntPoint>{{0,0},{1,0},{0,1}});\n\
    \    assert(t.area_twice == 1 && t.boundary == 3 && t.interior == 0);\n}\n\nstatic\
    \ void nearest_test(std::mt19937& rng) {\n    for (int rep=0;rep<2400;++rep) {\n\
    \        std::vector<IntPoint> sites(rng()%26), queries(rng()%31);\n        auto\
    \ xy = [&] {\n            const int f = rng()%11;\n            return f == 0 ?\
    \ I(-1'000'000'000) : f == 1 ? I(1'000'000'000) : I(rng()%15)-7;\n        };\n\
    \        for (auto& p : sites) p = {xy(),xy()};\n        for (auto& p : queries)\
    \ p = {xy(),xy()};\n        auto d = manhattan_nearest(sites,queries);\n     \
    \   for (std::size_t i=0;i<queries.size();++i) {\n            if (sites.empty())\
    \ { assert(!d[i]); continue; }\n            std::pair<I,std::size_t> expect{std::numeric_limits<I>::max(),0};\n\
    \            for (std::size_t j=0;j<sites.size();++j) {\n                I dis\
    \ = std::llabs(queries[i].x-sites[j].x)+std::llabs(queries[i].y-sites[j].y);\n\
    \                expect = std::min(expect,std::pair{dis,j});\n            }\n\
    \            assert(d[i] && d[i]->distance==expect.first && d[i]->id==expect.second);\n\
    \        }\n    }\n    std::vector<IntPoint> line, shifted;\n    for (I i=0;i<100'000;++i)\
    \ {\n        line.push_back({2*i,0});\n        shifted.push_back({2*i+1,1});\n\
    \    }\n    auto ans=manhattan_nearest(line,shifted);\n    for (std::size_t i=0;i<ans.size();++i)\n\
    \        assert(ans[i] && ans[i]->id==i && ans[i]->distance==2);\n}\n\nstatic\
    \ void grid_test(std::mt19937& rng) {\n    for (int rep=0;rep<2500;++rep) {\n\
    \        int n=rng()%8,m=rng()%8;\n        std::vector<std::vector<bool>> v(n,std::vector<bool>(m));\n\
    \        const auto density=rng()%9;\n        for (auto& row:v) for (int j=0;j<m;++j)\
    \ row[j]=(rng()%9<density);\n        auto g=grid_euclidean_distance_transform(v);\n\
    \        for (int i=0;i<n;++i) for (int j=0;j<m;++j) {\n            const auto&\
    \ r=g[i][j];\n            std::tuple<I,I,I> best{std::numeric_limits<I>::max(),-1,-1};\n\
    \            for (int x=0;x<n;++x) for (int y=0;y<m;++y) if(v[x][y])\n       \
    \         best=std::min(best,std::tuple<I,I,I>{(i-x)*(i-x)+(j-y)*(j-y),x,y});\n\
    \            if (std::get<1>(best)<0) best={-1,-1,-1};\n            assert((best==std::tuple{r.distance_squared,r.row,r.column}));\n\
    \        }\n        U cnt=0,area=0;\n        for (int top=0;top<n;++top) for (int\
    \ bot=top+1;bot<=n;++bot)\n            for (int l=0;l<m;++l) for (int r=l+1;r<=m;++r)\
    \ {\n                bool yes=true;\n                for (int i=top;i<bot;++i)\
    \ for (int j=l;j<r;++j) yes &= v[i][j];\n                if (yes) { ++cnt; area=std::max(area,U((bot-top)*(r-l)));\
    \ }\n            }\n        const auto s=binary_grid_rectangles(v);\n        assert(s.count==cnt\
    \ && s.max_area==area);\n        assert((s.bottom-s.top)*(s.right-s.left)==area);\n\
    \        for (auto i=s.top;i<s.bottom;++i) for (auto j=s.left;j<s.right;++j) assert(v[i][j]);\n\
    \    }\n    const int n=800,m=1100;\n    std::vector<std::vector<bool>> v(n,std::vector<bool>(m,true));\n\
    \    auto a=binary_grid_rectangles(v);\n    assert(a.count==U(n)*(n+1)/2*(U(m)*(m+1)/2)\
    \ && a.max_area==U(n*m));\n    v.assign(n,std::vector<bool>(m));v[0][0]=true;v[n-1][m-1]=true;\n\
    \    auto d=grid_euclidean_distance_transform(v);\n    for (int i=0;i<n;++i) for\
    \ (int j=0;j<m;++j) {\n        I p = i*i+j*j, q=(n-1-i)*(n-1-i)+(m-1-j)*(m-1-j);\n\
    \        assert(d[i][j].distance_squared==std::min(p,q));\n        assert(d[i][j].row==(p<=q?0:n-1));\n\
    \    }\n    const std::vector<std::vector<bool>> bad={{false},{}};\n    try {\
    \ (void)binary_grid_rectangles(bad); assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n    try { (void)grid_euclidean_distance_transform(bad); assert(false); }\n\
    \    catch (const std::invalid_argument&) {}\n}\n\nint main() {\n    std::mt19937\
    \ rng(8724516);\n    polygon_test(rng);\n    nearest_test(rng);\n    grid_test(rng);\n\
    }\n"
  dependsOn:
  - daily/geometry/BinaryGridRectangles.hpp
  - daily/algorithm/MonotoneNeighbors.hpp
  - daily/geometry/GridDistanceTransform.hpp
  - daily/geometry/LatticePolygon.hpp
  - daily/geometry/SimplePolygon.hpp
  - daily/geometry/IntegerGeometry.hpp
  - daily/geometry/ManhattanNearest.hpp
  isVerificationFile: false
  path: tests/daily_grid_and_lattice.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_grid_and_lattice.cpp
layout: document
redirect_from:
- /library/tests/daily_grid_and_lattice.cpp
- /library/tests/daily_grid_and_lattice.cpp.html
title: tests/daily_grid_and_lattice.cpp
---
