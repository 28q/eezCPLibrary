---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/ConvexEnclosingStrip.hpp
    title: "\u51F8\u591A\u89D2\u5F62\u3092\u631F\u3080\u6700\u5C0F\u5E45\u306E\u5E73\
      \u884C\u5E2F"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/ConvexHull.hpp
    title: "\u70B9\u96C6\u5408\u306E\u51F8\u5305"
  - icon: ':warning:'
    path: daily/geometry/Geometry3D.hpp
    title: "3\u6B21\u5143\u306E\u5916\u7A4D\u30FB\u4F53\u7A4D\u3068\u5E73\u9762\u306E\
      \u4EA4\u5DEE"
  - icon: ':warning:'
    path: daily/geometry/GridMetricDiameter.hpp
    title: "\u30DE\u30F3\u30CF\u30C3\u30BF\u30F3\u30FB\u30C1\u30A7\u30D3\u30B7\u30A7\
      \u30D5\u8DDD\u96E2\u306E\u76F4\u5F84"
  - icon: ':warning:'
    path: daily/geometry/GridNeighborhood.hpp
    title: "\u52D5\u7684\u70B9\u96C6\u5408\u306E\u8FD1\u508D\u5217\u6319"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/SegmentBoxClip.hpp
    title: "\u76F4\u7DDA\u30FB\u534A\u76F4\u7DDA\u30FB\u7DDA\u5206\u306E\u9577\u65B9\
      \u5F62\u5185\u533A\u9593"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/ConvexEnclosingStrip.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexEnclosingStrip.hpp.html\n\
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
    #line 4 \"daily/geometry/ConvexEnclosingStrip.hpp\"\n#include <cmath>\n#include\
    \ <cstddef>\n#include <limits>\n#include <optional>\n#include <span>\n\nnamespace\
    \ eez::daily {\n\nstruct ConvexEnclosingStrip {\n    std::size_t edge_start, opposite;\n\
    \    long double width;\n};\n\n// Strict CCW convex vertices, without a repeated\
    \ endpoint.\ninline std::optional<ConvexEnclosingStrip> minimum_convex_strip(std::span<const\
    \ IntPoint> p) {\n    const auto n = p.size();\n    if (n == 0) return std::nullopt;\n\
    \    if (n < 3) return ConvexEnclosingStrip{0,n-1,0};\n    ConvexEnclosingStrip\
    \ best{0,0,std::numeric_limits<long double>::infinity()};\n    for (std::size_t\
    \ i = 0, j = 1; i < n; ++i) {\n        const auto k = (i + 1) % n;\n        auto\
    \ area = [&](std::size_t m) { return cross(p[i],p[k],p[m]); };\n        while\
    \ (area((j + 1) % n) > area(j)) j = (j + 1) % n;\n        const auto width = area(j)\
    \ / std::sqrt(static_cast<long double>(squared_distance(p[i],p[k])));\n      \
    \  if (width < best.width) best = {i,j,width};\n    }\n    return best;\n}\n\n\
    } // namespace eez::daily\n#line 2 \"daily/geometry/ConvexHull.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexHull.hpp.html\n\
    #line 6 \"daily/geometry/ConvexHull.hpp\"\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Counterclockwise from the lexicographic minimum, without a repeated\
    \ endpoint.\ninline std::vector<IntPoint> convex_hull(std::vector<IntPoint> p,\
    \ bool keep_collinear = false) {\n    std::sort(p.begin(), p.end());\n    p.erase(std::unique(p.begin(),\
    \ p.end()), p.end());\n    if (p.size() < 3) return p;\n    if (keep_collinear\
    \ &&\n        std::all_of(p.begin(), p.end(), [&](IntPoint x) { return cross(p.front(),\
    \ p.back(), x) == 0; }))\n        return p;\n    std::vector<IntPoint> h;\n  \
    \  auto add = [&](IntPoint x, std::size_t start) {\n        while (h.size() >=\
    \ start + 2) {\n            auto z = cross(h[h.size() - 2], h.back(), x);\n  \
    \          if (z > 0 || (keep_collinear && z == 0)) break;\n            h.pop_back();\n\
    \        }\n        h.push_back(x);\n    };\n    for (auto x : p) add(x, 0);\n\
    \    const auto start = h.size() - 1;\n    for (std::size_t i = p.size() - 1;\
    \ i > 0; --i) add(p[i - 1], start);\n    h.pop_back();\n    return h;\n}\n\n}\
    \ // namespace eez::daily\n#line 2 \"daily/geometry/Geometry3D.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/Geometry3D.hpp.html\n\
    #line 5 \"daily/geometry/Geometry3D.hpp\"\n#include <stdexcept>\n\nnamespace eez::daily::geo3d\
    \ {\n\nstruct Vec {\n    long double x,y,z;\n    friend Vec operator+(Vec a, Vec\
    \ b) { return {a.x+b.x,a.y+b.y,a.z+b.z}; }\n    friend Vec operator-(Vec a, Vec\
    \ b) { return {a.x-b.x,a.y-b.y,a.z-b.z}; }\n    friend Vec operator*(Vec a, long\
    \ double k) { return {a.x*k,a.y*k,a.z*k}; }\n    friend Vec operator/(Vec a, long\
    \ double k) { return {a.x/k,a.y/k,a.z/k}; }\n};\ninline long double dot(Vec a,\
    \ Vec b) { return a.x*b.x+a.y*b.y+a.z*b.z; }\ninline Vec cross(Vec a, Vec b) {\
    \ return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x}; }\ninline long double\
    \ norm(Vec a) { return std::hypot(a.x,a.y,a.z); }\ninline long double volume_six(Vec\
    \ a, Vec b, Vec c, Vec d) { return dot(cross(b-a,c-a),d-a); }\n\nstruct Plane\
    \ { Vec point, normal; };\nstruct Line { Vec point, direction; };\nenum class\
    \ Hit { none, unique, contained };\nstruct LinePlaneHit { Hit kind; Vec point;\
    \ long double parameter; };\nstruct PlanePlaneHit { Hit kind; Line line; };\n\
    inline constexpr long double axis_eps = 64 * std::numeric_limits<long double>::epsilon();\n\
    \nnamespace detail {\ninline Vec unit(Vec v) {\n    const auto d = norm(v);\n\
    \    if (d == 0 || !std::isfinite(d)) throw std::invalid_argument(\"invalid 3D\
    \ direction\");\n    return v / d;\n}\ninline void tolerances(long double linear,\
    \ long double angular) {\n    if (!std::isfinite(linear) || linear < 0 || !std::isfinite(angular)\
    \ || angular < 0 || angular >= 1)\n        throw std::invalid_argument(\"invalid\
    \ geometry tolerance\");\n}\n} // namespace detail\n\ninline LinePlaneHit intersect_line_plane(Line\
    \ l, Plane p, long double distance_eps = 0,\n                                \
    \         long double angular_eps = axis_eps) {\n    detail::tolerances(distance_eps,\
    \ angular_eps);\n    auto n = detail::unit(p.normal), d = detail::unit(l.direction);\n\
    \    const auto offset = dot(n,p.point-l.point), speed = dot(n,d);\n    if (std::abs(speed)\
    \ <= angular_eps)\n        return {std::abs(offset) <= distance_eps ? Hit::contained\
    \ : Hit::none,{},0};\n    const auto len = offset / speed;\n    return {Hit::unique,l.point+d*len,len/norm(l.direction)};\n\
    }\n\ninline LinePlaneHit intersect_segment_plane(Vec a, Vec b, Plane p, long double\
    \ distance_eps = 0) {\n    detail::tolerances(distance_eps,0);\n    auto n = detail::unit(p.normal);\n\
    \    const auto x = dot(n,a-p.point), y = dot(n,b-p.point);\n    const bool on_a\
    \ = std::abs(x) <= distance_eps, on_b = std::abs(y) <= distance_eps;\n    if (on_a\
    \ && on_b) {\n        if (norm(b-a) != 0) return {Hit::contained,{},0};\n    \
    \    return {Hit::unique,a,0};\n    }\n    if (on_a) return {Hit::unique,a,0};\n\
    \    if (on_b) return {Hit::unique,b,1};\n    if ((x < 0) == (y < 0)) return {Hit::none,{},0};\n\
    \    const auto t = x / (x - y);\n    return {Hit::unique,a+(b-a)*t,t};\n}\n\n\
    inline PlanePlaneHit intersect_planes(Plane a, Plane b, long double distance_eps\
    \ = 0,\n                                     long double angular_eps = axis_eps)\
    \ {\n    detail::tolerances(distance_eps,angular_eps);\n    auto n = detail::unit(a.normal),\
    \ m = detail::unit(b.normal), d = cross(n,m);\n    const auto len = norm(d), off\
    \ = dot(m,b.point-a.point);\n    if (len <= angular_eps)\n        return {std::abs(off)\
    \ <= distance_eps ? Hit::contained : Hit::none,{}};\n    d = d / len;\n    return\
    \ {Hit::unique,{a.point+cross(d,n)*(off/len),d}};\n}\n\n} // namespace eez::daily::geo3d\n\
    #line 2 \"daily/geometry/GridMetricDiameter.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/GridMetricDiameter.hpp.html\n\
    #line 5 \"daily/geometry/GridMetricDiameter.hpp\"\n#include <array>\n#line 10\
    \ \"daily/geometry/GridMetricDiameter.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\n\nenum class GridMetric { manhattan, chebyshev };\nstruct GridMetricDiameter\
    \ {\n    std::size_t first, second;\n    std::int64_t distance;\n};\n\ninline\
    \ std::optional<GridMetricDiameter> grid_metric_diameter(\n        std::span<const\
    \ IntPoint> p, GridMetric metric = GridMetric::manhattan) {\n    if (p.empty())\
    \ return std::nullopt;\n    if (p.size() == 1) return GridMetricDiameter{0,0,0};\n\
    \    auto key = [&](IntPoint a) -> std::array<std::int64_t,2> {\n        if (metric\
    \ == GridMetric::manhattan) return {a.x + a.y, a.x - a.y};\n        return {a.x,\
    \ a.y};\n    };\n    std::array<std::size_t,2> lo{}, hi{};\n    auto lower = key(p.front()),\
    \ upper = lower;\n    for (std::size_t i = 1; i < p.size(); ++i) {\n        auto\
    \ x = key(p[i]);\n        for (int j = 0; j < 2; ++j) {\n            if (x[j]\
    \ < lower[j]) { lower[j] = x[j]; lo[j] = i; }\n            if (x[j] > upper[j])\
    \ { upper[j] = x[j]; hi[j] = i; }\n        }\n    }\n    GridMetricDiameter best{0,1,0};\n\
    \    for (int j = 0; j < 2; ++j) {\n        const auto d = upper[j] - lower[j];\n\
    \        const auto [a,b] = std::minmax(lo[j], hi[j]);\n        if (d > best.distance\
    \ || (d > 0 && d == best.distance &&\n            std::pair{a,b} < std::pair{best.first,best.second}))\
    \ best = {a,b,d};\n    }\n    return best;\n}\n\n} // namespace eez::daily\n#line\
    \ 2 \"daily/geometry/GridNeighborhood.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/GridNeighborhood.hpp.html\n\
    #line 7 \"daily/geometry/GridNeighborhood.hpp\"\n#include <unordered_map>\n#line\
    \ 9 \"daily/geometry/GridNeighborhood.hpp\"\n\nnamespace eez::daily {\n\n// Dynamic\
    \ radius reporting. Query radius must be at most the fixed cell width.\nclass\
    \ GridNeighborhood {\npublic:\n    using Id = std::uint64_t;\nprivate:\n    struct\
    \ Hash {\n        std::size_t operator()(IntPoint p) const noexcept {\n      \
    \      auto x = (std::uint64_t(std::uint32_t(p.x)) << 32) | std::uint32_t(p.y);\n\
    \            x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;\n            x = (x\
    \ ^ (x >> 27)) * 0x94d049bb133111ebULL;\n            return static_cast<std::size_t>(x\
    \ ^ (x >> 31));\n        }\n    };\n    struct Entry { Id id; IntPoint p; };\n\
    \    struct Location { IntPoint bucket; std::size_t slot; };\n    std::int64_t\
    \ w_;\n    std::unordered_map<IntPoint,std::vector<Entry>,Hash> cells_;\n    std::unordered_map<Id,Location>\
    \ where_;\n\n    IntPoint cell(IntPoint p) const {\n        auto div = [&](std::int64_t\
    \ x) { return x/w_ - (x%w_ < 0); };\n        return {div(p.x),div(p.y)};\n   \
    \ }\n    static void check(IntPoint p) {\n        if (p.x < -1000000000LL || p.x\
    \ > 1000000000LL ||\n            p.y < -1000000000LL || p.y > 1000000000LL)\n\
    \            throw std::out_of_range(\"grid point outside coordinate range\");\n\
    \    }\npublic:\n    explicit GridNeighborhood(std::int64_t width) : w_(width)\
    \ {\n        if (width <= 0 || width > 2000000000LL) throw std::invalid_argument(\"\
    invalid grid cell width\");\n    }\n    std::size_t size() const { return where_.size();\
    \ }\n    bool insert(Id id, IntPoint p) {\n        check(p);\n        if (where_.contains(id))\
    \ return false;\n        auto c = cell(p);\n        auto it = cells_.try_emplace(c).first;\n\
    \        auto& bucket = it->second;\n        try {\n            bucket.push_back({id,p});\n\
    \            try { where_.emplace(id,Location{c,bucket.size()-1}); }\n       \
    \     catch (...) { bucket.pop_back(); throw; }\n        } catch (...) {\n   \
    \         if (bucket.empty()) cells_.erase(it);\n            throw;\n        }\n\
    \        return true;\n    }\n    bool erase(Id id) {\n        auto pos = where_.find(id);\n\
    \        if (pos == where_.end()) return false;\n        const auto [c,i] = pos->second;\n\
    \        auto b = cells_.find(c);\n        auto& bucket = b->second;\n       \
    \ if (i+1 < bucket.size()) {\n            bucket[i] = bucket.back();\n       \
    \     where_.find(bucket[i].id)->second.slot = i;\n        }\n        bucket.pop_back();\n\
    \        if (bucket.empty()) cells_.erase(b);\n        where_.erase(pos);\n  \
    \      return true;\n    }\n    std::vector<Id> within_radius(IntPoint p, std::int64_t\
    \ radius) const {\n        check(p);\n        if (radius < 0 || radius > w_) throw\
    \ std::invalid_argument(\"invalid grid query radius\");\n        auto lo = cell({p.x-radius,p.y-radius}),\
    \ hi = cell({p.x+radius,p.y+radius});\n        const auto r2 = radius*radius;\n\
    \        std::vector<Id> out;\n        for (auto x=lo.x; x<=hi.x; ++x) for (auto\
    \ y=lo.y; y<=hi.y; ++y) {\n            auto it = cells_.find({x,y});\n       \
    \     if (it == cells_.end()) continue;\n            for (const auto& [id,q]:it->second)\n\
    \                if (squared_distance(p,q)<=r2) out.push_back(id);\n        }\n\
    \        return out;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/SegmentBoxClip.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/SegmentBoxClip.hpp.html\n\
    #line 7 \"daily/geometry/SegmentBoxClip.hpp\"\n\nnamespace eez::daily {\n\nstruct\
    \ AxisBox { IntPoint lo, hi; };\nenum class LinearDomain { line, ray, segment\
    \ };\nstruct ClipParameter {\n    std::int64_t numerator, denominator; // denominator\
    \ > 0\n    friend constexpr bool operator<(ClipParameter a, ClipParameter b) {\n\
    \        return a.numerator * b.denominator < b.numerator * a.denominator;\n \
    \   }\n};\nstruct BoxClipInterval {\n    std::optional<ClipParameter> lo, hi;\
    \ // Missing bound means infinity.\n};\n\ninline std::optional<BoxClipInterval>\
    \ clip_to_box(IntPoint a, IntPoint b, AxisBox box,\n                         \
    \                        LinearDomain domain = LinearDomain::segment) {\n    if\
    \ (box.lo.x > box.hi.x || box.lo.y > box.hi.y) throw std::invalid_argument(\"\
    inverted axis box\");\n    BoxClipInterval out;\n    if (domain != LinearDomain::line)\
    \ out.lo = ClipParameter{0,1};\n    if (domain == LinearDomain::segment) out.hi\
    \ = ClipParameter{1,1};\n    auto axis = [&](std::int64_t p, std::int64_t q, std::int64_t\
    \ l, std::int64_t r) {\n        const auto d = q - p;\n        if (d == 0) return\
    \ l <= p && p <= r;\n        auto lo = d > 0 ? ClipParameter{l-p,d} : ClipParameter{p-r,-d};\n\
    \        auto hi = d > 0 ? ClipParameter{r-p,d} : ClipParameter{p-l,-d};\n   \
    \     if (!out.lo || *out.lo < lo) out.lo = lo;\n        if (!out.hi || hi < *out.hi)\
    \ out.hi = hi;\n        return !(*out.hi < *out.lo);\n    };\n    if (!axis(a.x,b.x,box.lo.x,box.hi.x)\
    \ || !axis(a.y,b.y,box.lo.y,box.hi.y)) return std::nullopt;\n    return out;\n\
    }\n\n} // namespace eez::daily\n#line 8 \"tests/daily_geometry_metrics.cpp\"\n\
    #include <cassert>\n#line 11 \"tests/daily_geometry_metrics.cpp\"\n#include <map>\n\
    #include <random>\n#include <tuple>\n\nusing namespace eez::daily;\n\nint main()\
    \ {\n    std::mt19937 rng(5493156);\n    auto rnd = [&](int n){return static_cast<int>(rng()%n);};\n\
    \    auto point = [&]() -> IntPoint {return {rnd(39)-19,rnd(39)-19};};\n    for\
    \ (int rep=0; rep<3500; ++rep) {\n        std::vector<IntPoint> p(rnd(45));\n\
    \        for(auto& a:p) a=point();\n        if(rep%5==0) for(auto& a:p) a.y=5-3*a.x;\n\
    \        for(auto metric:{GridMetric::manhattan,GridMetric::chebyshev}) {\n  \
    \          auto d=grid_metric_diameter(p,metric);\n            assert(bool(d)==!p.empty());\n\
    \            if(!d)continue;\n            if(p.size()==1){assert(d->first==0&&d->second==0&&d->distance==0);continue;}\n\
    \            std::tuple<long long,int,int> best{1,-1,-1};\n            for(int\
    \ i=0;i<int(p.size());++i) for(int j=i+1;j<int(p.size());++j) {\n            \
    \    auto x=std::abs(p[i].x-p[j].x),y=std::abs(p[i].y-p[j].y);\n             \
    \   auto z=metric==GridMetric::manhattan?x+y:std::max(x,y);\n                best=std::min(best,std::tuple{-static_cast<long\
    \ long>(z),i,j});\n            }\n            assert((best==std::tuple{-static_cast<long\
    \ long>(d->distance),int(d->first),int(d->second)}));\n        }\n        auto\
    \ hull=convex_hull(p);\n        auto w=minimum_convex_strip(hull);\n        assert(bool(w)==!hull.empty());\n\
    \        if(!w)continue;\n        if(hull.size()<3){assert(w->width==0);continue;}\n\
    \        long double expected=std::numeric_limits<long double>::infinity();\n\
    \        for(std::size_t i=0;i<hull.size();++i){\n            auto a=hull[i],\
    \ b=hull[(i+1)%hull.size()];\n            long double len=std::hypot(static_cast<long\
    \ double>(b.x-a.x),static_cast<long double>(b.y-a.y));\n            long double\
    \ hi=0;\n            for(auto q:p) hi=std::max(hi,static_cast<long double>((q.y-a.y)*(b.x-a.x)-(q.x-a.x)*(b.y-a.y))/len);\n\
    \            expected=std::min(hi,expected);\n        }\n        const auto i=w->edge_start;\n\
    \        auto a=hull[i], b=hull[(i+1)%hull.size()], c=hull[w->opposite];\n   \
    \     assert(std::abs(w->width-expected)<1e-12L);\n        assert(std::abs(w->width-cross(a,b,c)/std::hypot(static_cast<long\
    \ double>(b.x-a.x),static_cast<long double>(b.y-a.y)))<1e-12L);\n    }\n    for(int\
    \ rep=0;rep<4500;++rep) {\n        auto a=point(), b=point(), l=point(), h=point();\n\
    \        AxisBox box{{std::min(l.x,h.x),std::min(l.y,h.y)},{std::max(l.x,h.x),std::max(l.y,h.y)}};\n\
    \        for(auto domain:{LinearDomain::line,LinearDomain::ray,LinearDomain::segment})\
    \ {\n            auto got=clip_to_box(a,b,box,domain);\n            auto inside=[&](ClipParameter\
    \ f){\n                auto x=a.x*f.denominator+(b.x-a.x)*f.numerator, y=a.y*f.denominator+(b.y-a.y)*f.numerator;\n\
    \                return box.lo.x*f.denominator<=x && x<=box.hi.x*f.denominator\
    \ &&\n                       box.lo.y*f.denominator<=y && y<=box.hi.y*f.denominator;\n\
    \            };\n            if(a==b) {\n                assert(bool(got)==inside({0,1}));\n\
    \                if(got){assert(bool(got->lo)==(domain!=LinearDomain::line));assert(bool(got->hi)==(domain==LinearDomain::segment));}\n\
    \                continue;\n            }\n            std::vector<ClipParameter>\
    \ valid;\n            auto take=[&](ClipParameter f){\n                if(f.denominator==0)return;\n\
    \                if(f.denominator<0){f.numerator=-f.numerator;f.denominator=-f.denominator;}\n\
    \                if(domain!=LinearDomain::line&&f.numerator<0)return;\n      \
    \          if(domain==LinearDomain::segment&&f.numerator>f.denominator)return;\n\
    \                if(inside(f))valid.push_back(f);\n            };\n          \
    \  take({0,1}); take({1,1});\n            for(auto x:{box.lo.x,box.hi.x})take({x-a.x,b.x-a.x});\n\
    \            for(auto y:{box.lo.y,box.hi.y})take({y-a.y,b.y-a.y});\n         \
    \   assert(bool(got)==!valid.empty());\n            if(got) {\n              \
    \  auto lo=*std::min_element(valid.begin(),valid.end()),hi=*std::max_element(valid.begin(),valid.end());\n\
    \                auto equal=[](auto x,auto y){return x.numerator*y.denominator==y.numerator*x.denominator;};\n\
    \                assert(got->lo&&got->hi&&equal(*got->lo,lo)&&equal(*got->hi,hi));\n\
    \            }\n        }\n    }\n    using namespace eez::daily::geo3d;\n   \
    \ assert(volume_six({0,0,0},{1,0,0},{0,1,0},{0,0,1})==1);\n    assert(intersect_planes({{1,2,3},{0,0,2}},{{9,7,3},{0,0,-1}}).kind==Hit::contained);\n\
    \    assert(intersect_planes({{1,2,3},{0,0,2}},{{9,7,4},{0,0,-1}}).kind==Hit::none);\n\
    \    assert(intersect_segment_plane({1,2,3},{1,2,3},{{0,0,3},{0,0,1}}).kind==Hit::unique);\n\
    \    assert(intersect_segment_plane({1,2,3},{2,2,3},{{0,0,3},{0,0,1}}).kind==Hit::contained);\n\
    \    auto vec=[&]()->Vec{return {static_cast<long double>(rnd(17)-8),static_cast<long\
    \ double>(rnd(17)-8),static_cast<long double>(rnd(17)-8)};};\n    for(int rep=0;rep<5000;++rep)\
    \ {\n        auto a=vec(),b=vec(),n=vec(),m=vec();\n        if(norm(n)==0||norm(m)==0)\
    \ continue;\n        auto l=intersect_planes({a,n},{b,m},1e-14L);\n        if(norm(cross(n,m))==0)\
    \ {\n            assert(l.kind==(dot(m,b-a)==0?Hit::contained:Hit::none));\n \
    \       } else {\n            assert(l.kind==Hit::unique);\n            assert(std::abs(dot(n,l.line.point-a))<1e-10L&&std::abs(dot(m,l.line.point-b))<1e-10L);\n\
    \            assert(std::abs(dot(n,l.line.direction))<1e-12L&&std::abs(dot(m,l.line.direction))<1e-12L);\n\
    \        }\n        auto h=intersect_line_plane({a,m},{b,n},1e-14L);\n       \
    \ if(dot(n,m)==0) assert(h.kind==(dot(n,b-a)==0?Hit::contained:Hit::none));\n\
    \        else {\n            assert(h.kind==Hit::unique);\n            assert(std::abs(dot(n,h.point-b))<1e-10L);\n\
    \            assert(norm(a+m*h.parameter-h.point)<1e-10L);\n        }\n    }\n\
    \    for(int width:{1,2,5,11,39,2000000000}) {\n        GridNeighborhood g(width);\n\
    \        std::map<std::uint64_t,IntPoint> p;\n        for(int rep=0;rep<5000;++rep)\
    \ {\n            auto id=static_cast<std::uint64_t>(rnd(80));\n            auto\
    \ q=point();\n            if(rep%13==0)q={-1000000000,1000000000};\n         \
    \   switch(rnd(3)) {\n              case 0: assert(g.insert(id,q)==p.emplace(id,q).second);\
    \ break;\n              case 1: assert(g.erase(id)==bool(p.erase(id))); break;\n\
    \              default:{\n                auto r=width==2000000000 ? 2000000000LL\
    \ : rnd(width+1);\n                auto got=g.within_radius(q,r);\n          \
    \      std::sort(got.begin(),got.end());\n                std::vector<std::uint64_t>\
    \ expected;\n                for(auto [i,a]:p){\n                    auto dx=a.x-q.x,dy=a.y-q.y;\n\
    \                    if(dx*dx+dy*dy<=r*r)expected.push_back(i);\n            \
    \    }\n                assert(got==expected);\n              }\n            }\n\
    \            assert(g.size()==p.size());\n        }\n    }\n}\n"
  code: "#include \"../daily/geometry/ConvexEnclosingStrip.hpp\"\n#include \"../daily/geometry/ConvexHull.hpp\"\
    \n#include \"../daily/geometry/Geometry3D.hpp\"\n#include \"../daily/geometry/GridMetricDiameter.hpp\"\
    \n#include \"../daily/geometry/GridNeighborhood.hpp\"\n#include \"../daily/geometry/SegmentBoxClip.hpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <cmath>\n#include <limits>\n\
    #include <map>\n#include <random>\n#include <tuple>\n\nusing namespace eez::daily;\n\
    \nint main() {\n    std::mt19937 rng(5493156);\n    auto rnd = [&](int n){return\
    \ static_cast<int>(rng()%n);};\n    auto point = [&]() -> IntPoint {return {rnd(39)-19,rnd(39)-19};};\n\
    \    for (int rep=0; rep<3500; ++rep) {\n        std::vector<IntPoint> p(rnd(45));\n\
    \        for(auto& a:p) a=point();\n        if(rep%5==0) for(auto& a:p) a.y=5-3*a.x;\n\
    \        for(auto metric:{GridMetric::manhattan,GridMetric::chebyshev}) {\n  \
    \          auto d=grid_metric_diameter(p,metric);\n            assert(bool(d)==!p.empty());\n\
    \            if(!d)continue;\n            if(p.size()==1){assert(d->first==0&&d->second==0&&d->distance==0);continue;}\n\
    \            std::tuple<long long,int,int> best{1,-1,-1};\n            for(int\
    \ i=0;i<int(p.size());++i) for(int j=i+1;j<int(p.size());++j) {\n            \
    \    auto x=std::abs(p[i].x-p[j].x),y=std::abs(p[i].y-p[j].y);\n             \
    \   auto z=metric==GridMetric::manhattan?x+y:std::max(x,y);\n                best=std::min(best,std::tuple{-static_cast<long\
    \ long>(z),i,j});\n            }\n            assert((best==std::tuple{-static_cast<long\
    \ long>(d->distance),int(d->first),int(d->second)}));\n        }\n        auto\
    \ hull=convex_hull(p);\n        auto w=minimum_convex_strip(hull);\n        assert(bool(w)==!hull.empty());\n\
    \        if(!w)continue;\n        if(hull.size()<3){assert(w->width==0);continue;}\n\
    \        long double expected=std::numeric_limits<long double>::infinity();\n\
    \        for(std::size_t i=0;i<hull.size();++i){\n            auto a=hull[i],\
    \ b=hull[(i+1)%hull.size()];\n            long double len=std::hypot(static_cast<long\
    \ double>(b.x-a.x),static_cast<long double>(b.y-a.y));\n            long double\
    \ hi=0;\n            for(auto q:p) hi=std::max(hi,static_cast<long double>((q.y-a.y)*(b.x-a.x)-(q.x-a.x)*(b.y-a.y))/len);\n\
    \            expected=std::min(hi,expected);\n        }\n        const auto i=w->edge_start;\n\
    \        auto a=hull[i], b=hull[(i+1)%hull.size()], c=hull[w->opposite];\n   \
    \     assert(std::abs(w->width-expected)<1e-12L);\n        assert(std::abs(w->width-cross(a,b,c)/std::hypot(static_cast<long\
    \ double>(b.x-a.x),static_cast<long double>(b.y-a.y)))<1e-12L);\n    }\n    for(int\
    \ rep=0;rep<4500;++rep) {\n        auto a=point(), b=point(), l=point(), h=point();\n\
    \        AxisBox box{{std::min(l.x,h.x),std::min(l.y,h.y)},{std::max(l.x,h.x),std::max(l.y,h.y)}};\n\
    \        for(auto domain:{LinearDomain::line,LinearDomain::ray,LinearDomain::segment})\
    \ {\n            auto got=clip_to_box(a,b,box,domain);\n            auto inside=[&](ClipParameter\
    \ f){\n                auto x=a.x*f.denominator+(b.x-a.x)*f.numerator, y=a.y*f.denominator+(b.y-a.y)*f.numerator;\n\
    \                return box.lo.x*f.denominator<=x && x<=box.hi.x*f.denominator\
    \ &&\n                       box.lo.y*f.denominator<=y && y<=box.hi.y*f.denominator;\n\
    \            };\n            if(a==b) {\n                assert(bool(got)==inside({0,1}));\n\
    \                if(got){assert(bool(got->lo)==(domain!=LinearDomain::line));assert(bool(got->hi)==(domain==LinearDomain::segment));}\n\
    \                continue;\n            }\n            std::vector<ClipParameter>\
    \ valid;\n            auto take=[&](ClipParameter f){\n                if(f.denominator==0)return;\n\
    \                if(f.denominator<0){f.numerator=-f.numerator;f.denominator=-f.denominator;}\n\
    \                if(domain!=LinearDomain::line&&f.numerator<0)return;\n      \
    \          if(domain==LinearDomain::segment&&f.numerator>f.denominator)return;\n\
    \                if(inside(f))valid.push_back(f);\n            };\n          \
    \  take({0,1}); take({1,1});\n            for(auto x:{box.lo.x,box.hi.x})take({x-a.x,b.x-a.x});\n\
    \            for(auto y:{box.lo.y,box.hi.y})take({y-a.y,b.y-a.y});\n         \
    \   assert(bool(got)==!valid.empty());\n            if(got) {\n              \
    \  auto lo=*std::min_element(valid.begin(),valid.end()),hi=*std::max_element(valid.begin(),valid.end());\n\
    \                auto equal=[](auto x,auto y){return x.numerator*y.denominator==y.numerator*x.denominator;};\n\
    \                assert(got->lo&&got->hi&&equal(*got->lo,lo)&&equal(*got->hi,hi));\n\
    \            }\n        }\n    }\n    using namespace eez::daily::geo3d;\n   \
    \ assert(volume_six({0,0,0},{1,0,0},{0,1,0},{0,0,1})==1);\n    assert(intersect_planes({{1,2,3},{0,0,2}},{{9,7,3},{0,0,-1}}).kind==Hit::contained);\n\
    \    assert(intersect_planes({{1,2,3},{0,0,2}},{{9,7,4},{0,0,-1}}).kind==Hit::none);\n\
    \    assert(intersect_segment_plane({1,2,3},{1,2,3},{{0,0,3},{0,0,1}}).kind==Hit::unique);\n\
    \    assert(intersect_segment_plane({1,2,3},{2,2,3},{{0,0,3},{0,0,1}}).kind==Hit::contained);\n\
    \    auto vec=[&]()->Vec{return {static_cast<long double>(rnd(17)-8),static_cast<long\
    \ double>(rnd(17)-8),static_cast<long double>(rnd(17)-8)};};\n    for(int rep=0;rep<5000;++rep)\
    \ {\n        auto a=vec(),b=vec(),n=vec(),m=vec();\n        if(norm(n)==0||norm(m)==0)\
    \ continue;\n        auto l=intersect_planes({a,n},{b,m},1e-14L);\n        if(norm(cross(n,m))==0)\
    \ {\n            assert(l.kind==(dot(m,b-a)==0?Hit::contained:Hit::none));\n \
    \       } else {\n            assert(l.kind==Hit::unique);\n            assert(std::abs(dot(n,l.line.point-a))<1e-10L&&std::abs(dot(m,l.line.point-b))<1e-10L);\n\
    \            assert(std::abs(dot(n,l.line.direction))<1e-12L&&std::abs(dot(m,l.line.direction))<1e-12L);\n\
    \        }\n        auto h=intersect_line_plane({a,m},{b,n},1e-14L);\n       \
    \ if(dot(n,m)==0) assert(h.kind==(dot(n,b-a)==0?Hit::contained:Hit::none));\n\
    \        else {\n            assert(h.kind==Hit::unique);\n            assert(std::abs(dot(n,h.point-b))<1e-10L);\n\
    \            assert(norm(a+m*h.parameter-h.point)<1e-10L);\n        }\n    }\n\
    \    for(int width:{1,2,5,11,39,2000000000}) {\n        GridNeighborhood g(width);\n\
    \        std::map<std::uint64_t,IntPoint> p;\n        for(int rep=0;rep<5000;++rep)\
    \ {\n            auto id=static_cast<std::uint64_t>(rnd(80));\n            auto\
    \ q=point();\n            if(rep%13==0)q={-1000000000,1000000000};\n         \
    \   switch(rnd(3)) {\n              case 0: assert(g.insert(id,q)==p.emplace(id,q).second);\
    \ break;\n              case 1: assert(g.erase(id)==bool(p.erase(id))); break;\n\
    \              default:{\n                auto r=width==2000000000 ? 2000000000LL\
    \ : rnd(width+1);\n                auto got=g.within_radius(q,r);\n          \
    \      std::sort(got.begin(),got.end());\n                std::vector<std::uint64_t>\
    \ expected;\n                for(auto [i,a]:p){\n                    auto dx=a.x-q.x,dy=a.y-q.y;\n\
    \                    if(dx*dx+dy*dy<=r*r)expected.push_back(i);\n            \
    \    }\n                assert(got==expected);\n              }\n            }\n\
    \            assert(g.size()==p.size());\n        }\n    }\n}\n"
  dependsOn:
  - daily/geometry/ConvexEnclosingStrip.hpp
  - daily/geometry/IntegerGeometry.hpp
  - daily/geometry/ConvexHull.hpp
  - daily/geometry/Geometry3D.hpp
  - daily/geometry/GridMetricDiameter.hpp
  - daily/geometry/GridNeighborhood.hpp
  - daily/geometry/SegmentBoxClip.hpp
  isVerificationFile: false
  path: tests/daily_geometry_metrics.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_geometry_metrics.cpp
layout: document
redirect_from:
- /library/tests/daily_geometry_metrics.cpp
- /library/tests/daily_geometry_metrics.cpp.html
title: tests/daily_geometry_metrics.cpp
---
