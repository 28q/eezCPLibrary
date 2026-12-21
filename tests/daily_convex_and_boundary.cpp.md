---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/CirclePolygonArea.hpp
    title: "\u5186\u677F\u3068\u5358\u7D14\u591A\u89D2\u5F62\u306E\u5171\u901A\u9762\
      \u7A4D"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/ConvexHull.hpp
    title: "\u70B9\u96C6\u5408\u306E\u51F8\u5305"
  - icon: ':warning:'
    path: daily/geometry/ConvexMinkowski.hpp
    title: "\u51F8\u591A\u89D2\u5F62\u306E\u30DF\u30F3\u30B3\u30D5\u30B9\u30AD\u30FC\
      \u548C"
  - icon: ':warning:'
    path: daily/geometry/Geometry3D.hpp
    title: "3\u6B21\u5143\u306E\u5916\u7A4D\u30FB\u4F53\u7A4D\u3068\u5E73\u9762\u306E\
      \u4EA4\u5DEE"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/PlanarProjection.hpp
    title: "\u76F4\u7DDA\u30FB\u7DDA\u5206\u3078\u306E\u5C04\u5F71\u3068\u8DDD\u96E2"
  - icon: ':warning:'
    path: daily/geometry/PolygonBoundaryIndex.hpp
    title: "\u591A\u89D2\u5F62\u306E\u5468\u9577\u30FB\u5F27\u9577\u5EA7\u6A19\u30FB\
      \u5883\u754C\u6700\u8FD1\u70B9"
  - icon: ':warning:'
    path: daily/geometry/SphericalArcs.hpp
    title: "\u7403\u9762\u8DDD\u96E2\u30FB\u77ED\u3044\u5927\u5186\u5F27\u306E\u88DC\
      \u9593\u3068\u4EA4\u5DEE"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/CirclePolygonArea.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/CirclePolygonArea.hpp.html\n\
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
    }\n\n} // namespace eez::daily::planar\n#line 5 \"daily/geometry/CirclePolygonArea.hpp\"\
    \n#include <array>\n#include <cmath>\n#include <cstddef>\n#include <numbers>\n\
    #include <span>\n#line 11 \"daily/geometry/CirclePolygonArea.hpp\"\n\nnamespace\
    \ eez::daily::planar {\n\n// Polygon in cyclic order, either orientation. Returns\
    \ a nonnegative area.\ninline long double circle_polygon_area(\n    std::span<const\
    \ Point> polygon, Point center, long double radius) {\n    if (!std::isfinite(radius)\
    \ || radius < 0) throw std::invalid_argument(\"invalid disk radius\");\n    if\
    \ (polygon.size()<3 || radius==0) return 0;\n    long double sum=0, compensation=0;\n\
    \    auto a=polygon.back()-center;\n    for (auto p:polygon) {\n        auto b=p-center,\
    \ delta=b-a;\n        const auto len=std::abs(delta);\n        if (len!=0) {\n\
    \            auto u=delta/len;\n            const auto along=dot(a,u), away=std::abs(cross(a,u));\n\
    \            std::array<long double,4> cuts{0,len,0,0};\n            std::size_t\
    \ n=2;\n            if (away<radius) {\n                const auto h=std::sqrt((radius-away)*(radius+away));\n\
    \                for (auto x:{-along-h,-along+h}) if (0<x && x<len) cuts[n++]=x;\n\
    \                // At most two interior chord crossings, already sorted by parameter.\n\
    \                if (n==3) std::swap(cuts[1],cuts[2]);\n                if (n==4)\
    \ {std::swap(cuts[1],cuts[2]);std::swap(cuts[2],cuts[3]);}\n            }\n  \
    \          for (std::size_t i=1;i<n;++i) {\n                const auto l=cuts[i-1],\
    \ r=cuts[i];\n                const auto x=l==0?a:a+u*l, y=r==len?b:a+u*r;\n \
    \               auto z=away<radius && std::abs(a+u*((l+r)/2))<radius\n       \
    \             ? cross(x,y) : radius*radius*std::atan2(cross(x,y),dot(x,y));\n\
    \                auto next=sum+(z-compensation);\n                compensation=(next-sum)-(z-compensation);\n\
    \                sum=next;\n            }\n        }\n        a=b;\n    }\n  \
    \  return std::min(std::abs(sum)/2,std::numbers::pi_v<long double>*radius*radius);\n\
    }\n\n} // namespace eez::daily::planar\n#line 2 \"daily/geometry/ConvexHull.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexHull.hpp.html\n#line\
    \ 2 \"daily/geometry/IntegerGeometry.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/IntegerGeometry.hpp.html\n\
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
    \n} // namespace eez::daily\n#line 6 \"daily/geometry/ConvexHull.hpp\"\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\n// Counterclockwise from the lexicographic\
    \ minimum, without a repeated endpoint.\ninline std::vector<IntPoint> convex_hull(std::vector<IntPoint>\
    \ p, bool keep_collinear = false) {\n    std::sort(p.begin(), p.end());\n    p.erase(std::unique(p.begin(),\
    \ p.end()), p.end());\n    if (p.size() < 3) return p;\n    if (keep_collinear\
    \ &&\n        std::all_of(p.begin(), p.end(), [&](IntPoint x) { return cross(p.front(),\
    \ p.back(), x) == 0; }))\n        return p;\n    std::vector<IntPoint> h;\n  \
    \  auto add = [&](IntPoint x, std::size_t start) {\n        while (h.size() >=\
    \ start + 2) {\n            auto z = cross(h[h.size() - 2], h.back(), x);\n  \
    \          if (z > 0 || (keep_collinear && z == 0)) break;\n            h.pop_back();\n\
    \        }\n        h.push_back(x);\n    };\n    for (auto x : p) add(x, 0);\n\
    \    const auto start = h.size() - 1;\n    for (std::size_t i = p.size() - 1;\
    \ i > 0; --i) add(p[i - 1], start);\n    h.pop_back();\n    return h;\n}\n\n}\
    \ // namespace eez::daily\n#line 2 \"daily/geometry/ConvexMinkowski.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/geometry/ConvexMinkowski.hpp.html\n\
    #line 8 \"daily/geometry/ConvexMinkowski.hpp\"\n#include <tuple>\n#line 10 \"\
    daily/geometry/ConvexMinkowski.hpp\"\n\nnamespace eez::daily {\n\n// Each operand\
    \ is a point, segment, or strictly convex CCW polygon. Coordinates in \xB15e8.\n\
    inline std::vector<IntPoint> convex_minkowski_sum(\n    std::span<const IntPoint>\
    \ a, std::span<const IntPoint> b) {\n    if (a.empty() || b.empty()) return {};\n\
    \    const auto xy_add = [](IntPoint p, IntPoint q) { return IntPoint{p.x+q.x,p.y+q.y};\
    \ };\n    const auto start = [](std::span<const IntPoint> p) -> std::size_t {\n\
    \        for (auto q : p)\n            if (q.x < -500'000'000 || q.x > 500'000'000\
    \ ||\n                q.y < -500'000'000 || q.y > 500'000'000)\n             \
    \   throw std::out_of_range(\"Minkowski coordinate\");\n        if (p.size() ==\
    \ 2 && p[0] == p[1]) throw std::invalid_argument(\"zero Minkowski segment\");\n\
    \        if (p.size() > 2) {\n            for (std::size_t i = 0; i < p.size();\
    \ ++i)\n                if (cross(p[i],p[(i+1)%p.size()],p[(i+2)%p.size()]) <=\
    \ 0)\n                    throw std::invalid_argument(\"Minkowski polygon must\
    \ be strict CCW\");\n        }\n        return std::min_element(p.begin(),p.end(),[](auto\
    \ x,auto y) {\n            return std::tie(x.y,x.x)<std::tie(y.y,y.x);\n     \
    \   }) - p.begin();\n    };\n    const auto ai=start(a), bi=start(b);\n    const\
    \ auto na=a.size()==1?0:a.size(), nb=b.size()==1?0:b.size();\n    const auto edge\
    \ = [](std::span<const IntPoint> p, std::size_t i) {\n        auto q=p[i%p.size()],\
    \ r=p[(i+1)%p.size()];\n        return IntPoint{r.x-q.x,r.y-q.y};\n    };\n  \
    \  const auto half = [](IntPoint v) { return v.y < 0 || (v.y == 0 && v.x < 0);\
    \ };\n    const auto turn = [&](IntPoint u,IntPoint v) {\n        if (half(u)!=half(v))\
    \ return half(u)?-1:1;\n        return orientation({},u,v);\n    };\n    std::vector<IntPoint>\
    \ r{xy_add(a[ai],b[bi])};\n    for (std::size_t i=0,j=0;i<na||j<nb;) {\n     \
    \   const auto u=i<na?edge(a,ai+i):IntPoint{};\n        const auto v=j<nb?edge(b,bi+j):IntPoint{};\n\
    \        const int t=i==na?-1:j==nb?1:turn(u,v);\n        IntPoint d{};\n    \
    \    if (t>=0) {d=xy_add(d,u);++i;}\n        if (t<=0) {d=xy_add(d,v);++j;}\n\
    \        if (i<na || j<nb) r.push_back(xy_add(r.back(),d));\n    }\n    return\
    \ r;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/PolygonBoundaryIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonBoundaryIndex.hpp.html\n\
    #line 7 \"daily/geometry/PolygonBoundaryIndex.hpp\"\n#include <optional>\n#line\
    \ 11 \"daily/geometry/PolygonBoundaryIndex.hpp\"\n\nnamespace eez::daily::planar\
    \ {\n\nstruct BoundaryPosition {\n    Point point;\n    std::size_t edge;\n  \
    \  long double offset, distance;\n};\n\nclass PolygonBoundaryIndex {\n    std::vector<Point>\
    \ p_;\n    std::vector<long double> pref_{0};\n\npublic:\n    explicit PolygonBoundaryIndex(std::span<const\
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
    \        return best;\n    }\n};\n\n} // namespace eez::daily::planar\n#line 2\
    \ \"daily/geometry/SphericalArcs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/SphericalArcs.hpp.html\n\
    #line 2 \"daily/geometry/Geometry3D.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/Geometry3D.hpp.html\n\
    #line 4 \"daily/geometry/Geometry3D.hpp\"\n#include <limits>\n#line 6 \"daily/geometry/Geometry3D.hpp\"\
    \n\nnamespace eez::daily::geo3d {\n\nstruct Vec {\n    long double x,y,z;\n  \
    \  friend Vec operator+(Vec a, Vec b) { return {a.x+b.x,a.y+b.y,a.z+b.z}; }\n\
    \    friend Vec operator-(Vec a, Vec b) { return {a.x-b.x,a.y-b.y,a.z-b.z}; }\n\
    \    friend Vec operator*(Vec a, long double k) { return {a.x*k,a.y*k,a.z*k};\
    \ }\n    friend Vec operator/(Vec a, long double k) { return {a.x/k,a.y/k,a.z/k};\
    \ }\n};\ninline long double dot(Vec a, Vec b) { return a.x*b.x+a.y*b.y+a.z*b.z;\
    \ }\ninline Vec cross(Vec a, Vec b) { return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};\
    \ }\ninline long double norm(Vec a) { return std::hypot(a.x,a.y,a.z); }\ninline\
    \ long double volume_six(Vec a, Vec b, Vec c, Vec d) { return dot(cross(b-a,c-a),d-a);\
    \ }\n\nstruct Plane { Vec point, normal; };\nstruct Line { Vec point, direction;\
    \ };\nenum class Hit { none, unique, contained };\nstruct LinePlaneHit { Hit kind;\
    \ Vec point; long double parameter; };\nstruct PlanePlaneHit { Hit kind; Line\
    \ line; };\ninline constexpr long double axis_eps = 64 * std::numeric_limits<long\
    \ double>::epsilon();\n\nnamespace detail {\ninline Vec unit(Vec v) {\n    const\
    \ auto d = norm(v);\n    if (d == 0 || !std::isfinite(d)) throw std::invalid_argument(\"\
    invalid 3D direction\");\n    return v / d;\n}\ninline void tolerances(long double\
    \ linear, long double angular) {\n    if (!std::isfinite(linear) || linear < 0\
    \ || !std::isfinite(angular) || angular < 0 || angular >= 1)\n        throw std::invalid_argument(\"\
    invalid geometry tolerance\");\n}\n} // namespace detail\n\ninline LinePlaneHit\
    \ intersect_line_plane(Line l, Plane p, long double distance_eps = 0,\n      \
    \                                   long double angular_eps = axis_eps) {\n  \
    \  detail::tolerances(distance_eps, angular_eps);\n    auto n = detail::unit(p.normal),\
    \ d = detail::unit(l.direction);\n    const auto offset = dot(n,p.point-l.point),\
    \ speed = dot(n,d);\n    if (std::abs(speed) <= angular_eps)\n        return {std::abs(offset)\
    \ <= distance_eps ? Hit::contained : Hit::none,{},0};\n    const auto len = offset\
    \ / speed;\n    return {Hit::unique,l.point+d*len,len/norm(l.direction)};\n}\n\
    \ninline LinePlaneHit intersect_segment_plane(Vec a, Vec b, Plane p, long double\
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
    #line 8 \"daily/geometry/SphericalArcs.hpp\"\n\nnamespace eez::daily::spherical\
    \ {\nusing geo3d::Vec;\n\ninline Vec from_latitude_longitude(long double lat,long\
    \ double lon) {\n    auto c=std::cos(lat);\n    return {c*std::cos(lon),c*std::sin(lon),std::sin(lat)};\n\
    }\ninline long double angular_distance(Vec a,Vec b) {\n    auto u=geo3d::detail::unit(a),\
    \ v=geo3d::detail::unit(b);\n    return std::atan2(norm(cross(u,v)),dot(u,v));\n\
    }\n\nnamespace detail {\nstruct Arc {Vec a,b,n; long double length;};\ninline\
    \ Arc minor(Vec a,Vec b,long double eps) {\n    a=geo3d::detail::unit(a);\n  \
    \  b=geo3d::detail::unit(b);\n    auto n=cross(a,b);\n    auto len=norm(n);\n\
    \    auto theta=std::atan2(len,dot(a,b));\n    if (theta>=std::numbers::pi_v<long\
    \ double>-eps)\n        throw std::invalid_argument(\"antipodal minor arc is not\
    \ unique\");\n    if (theta<=eps) return {a,a,{},0};\n    return {a,b,n/len,theta};\n\
    }\ninline void check_eps(long double eps) {\n    if (!std::isfinite(eps) || eps<geo3d::axis_eps\
    \ || eps>=0.01L)\n        throw std::invalid_argument(\"invalid spherical tolerance\"\
    );\n}\ninline bool contains(Arc a,Vec x,long double eps) {\n    if (a.length==0)\
    \ return dot(a.a,x)>0 && norm(cross(a.a,x))<=eps;\n    if (std::abs(dot(a.n,x))>eps)\
    \ return false;\n    auto s=std::atan2(dot(a.n,cross(a.a,x)),dot(a.a,x));\n  \
    \  return s>=-eps && s<=a.length+eps;\n}\n} // namespace detail\n\ninline Vec\
    \ interpolate_minor_arc(Vec a,Vec b,long double t,long double eps=geo3d::axis_eps)\
    \ {\n    detail::check_eps(eps);\n    if (!std::isfinite(t)||t<0||t>1) throw std::invalid_argument(\"\
    invalid arc fraction\");\n    auto p=detail::minor(a,b,eps);\n    if (t==0 ||\
    \ p.length==0) return p.a;\n    if (t==1) return p.b;\n    auto ang=p.length*t;\n\
    \    return geo3d::detail::unit(p.a*std::cos(ang)+cross(p.n,p.a)*std::sin(ang));\n\
    }\n\n// Empty, a unique crossing, or endpoints of a positive-length coincident\
    \ overlap.\ninline std::vector<Vec> intersect_minor_arcs(\n    Vec a,Vec b,Vec\
    \ c,Vec d,long double eps=geo3d::axis_eps) {\n    detail::check_eps(eps);\n  \
    \  auto u=detail::minor(a,b,eps), v=detail::minor(c,d,eps);\n    if (u.length==0)\
    \ return detail::contains(v,u.a,eps)?std::vector<Vec>{u.a}:std::vector<Vec>{};\n\
    \    if (v.length==0) return detail::contains(u,v.a,eps)?std::vector<Vec>{v.a}:std::vector<Vec>{};\n\
    \    auto x=cross(u.n,v.n);\n    auto len=norm(x);\n    std::vector<Vec> out;\n\
    \    if (len>eps) {\n        x=x/len;\n        // Exact minor arcs cannot both\
    \ contain antipodal candidates.\n        for (auto p:{x,x*(-1)})\n           \
    \ if (detail::contains(u,p,eps)&&detail::contains(v,p,eps)) return {p};\n    }\
    \ else {\n        for (auto p:{u.a,u.b,v.a,v.b}) {\n            if (!detail::contains(u,p,eps)||!detail::contains(v,p,eps))\
    \ continue;\n            bool repeat=false;\n            for (auto q:out) repeat|=dot(p,q)>0\
    \ && norm(cross(p,q))<=eps;\n            if (!repeat) out.push_back(p);\n    \
    \    }\n        if (out.size()>1) {\n            const auto signed_angle=[&](Vec\
    \ p) {\n                return std::atan2(dot(u.n,cross(u.a,p)),dot(u.a,p));\n\
    \            };\n            auto from=out.front(), to=from;\n            for\
    \ (auto p:out) {\n                if (signed_angle(p)<signed_angle(from)) from=p;\n\
    \                if (signed_angle(p)>signed_angle(to)) to=p;\n            }\n\
    \            return {from,to};\n        }\n    }\n    return out;\n}\n\n} // namespace\
    \ eez::daily::spherical\n#line 6 \"tests/daily_convex_and_boundary.cpp\"\n\n#line\
    \ 9 \"tests/daily_convex_and_boundary.cpp\"\n#include <cassert>\n#line 12 \"tests/daily_convex_and_boundary.cpp\"\
    \n#include <random>\n#line 15 \"tests/daily_convex_and_boundary.cpp\"\n\nusing\
    \ eez::daily::IntPoint;\nusing eez::daily::planar::Point;\nusing eez::daily::geo3d::Vec;\n\
    \nstatic bool close(long double x,long double y,long double eps=2e-10L) {\n  \
    \  return std::abs(x-y)<=eps*std::max({1.L,std::abs(x),std::abs(y)});\n}\n\nstatic\
    \ void minkowski(std::mt19937& rng) {\n    using namespace eez::daily;\n    for(int\
    \ rep=0;rep<5200;++rep) {\n        auto sample=[&] {\n            std::vector<IntPoint>\
    \ p(rng()%16);\n            for(auto& q:p) q={int(rng()%41)-20,int(rng()%41)-20};\n\
    \            auto h=convex_hull(p);\n            if (!h.empty()) std::rotate(h.begin(),h.begin()+rng()%h.size(),h.end());\n\
    \            return h;\n        };\n        auto a=sample(), b=sample();\n   \
    \     std::vector<IntPoint> q;\n        for(auto u:a) for(auto v:b) q.push_back({u.x+v.x,u.y+v.y});\n\
    \        auto h=convex_hull(q);\n        if (!h.empty()) std::rotate(h.begin(),std::min_element(h.begin(),h.end(),[](auto\
    \ x,auto y) {\n            return std::tie(x.y,x.x)<std::tie(y.y,y.x);\n     \
    \   }),h.end());\n        assert(convex_minkowski_sum(a,b)==h);\n    }\n    const\
    \ long long l=500'000'000;\n    const std::vector<IntPoint> a={{-l,-l},{l,-l},{l,l},{-l,l}};\n\
    \    auto r=convex_minkowski_sum(a,a);\n    assert(r.size()==4 && r[0].x==-2*l\
    \ && r[0].y==-2*l && r[2].x==2*l && r[2].y==2*l);\n}\n\nstatic long double rectangle_disk(long\
    \ double l,long double r,long double b,long double t,\n                      \
    \            long double radius) {\n    l=std::max(l,-radius);r=std::min(r,radius);\n\
    \    if(l>=r || radius==0) return 0;\n    std::vector<long double> cut{l,r};\n\
    \    for(auto y:{b,t}) if(std::abs(y)<radius) {\n        auto x=std::sqrt(radius*radius-y*y);\n\
    \        for(auto s:{-x,x}) if(l<s&&s<r) cut.push_back(s);\n    }\n    std::sort(cut.begin(),cut.end());\n\
    \    const auto ray_area=[&](long double x) {\n        return (x*std::sqrt(std::max(0.L,radius*radius-x*x))+\n\
    \                radius*radius*std::asin(std::clamp(x/radius,-1.L,1.L)))/2;\n\
    \    };\n    long double area=0;\n    for(std::size_t i=1;i<cut.size();++i) {\n\
    \        auto a=cut[i-1], z=cut[i], m=(a+z)/2;\n        auto h=std::sqrt(std::max(0.L,radius*radius-m*m));\n\
    \        if (std::min(t,h)<=std::max(b,-h)) continue;\n        const auto integral=ray_area(z)-ray_area(a);\n\
    \        area+=(t<h?t*(z-a):integral)-(b>-h?b*(z-a):-integral);\n    }\n    return\
    \ area;\n}\n\nstatic void disk(std::mt19937& rng) {\n    using eez::daily::planar::circle_polygon_area;\n\
    \    for (int z=0;z<6300;++z) {\n        int x=int(rng()%101)-50, y=int(rng()%101)-50;\n\
    \        int w=2+rng()%45,h=2+rng()%45, cx=x+1+rng()%(w-1), cy=y+1+rng()%(h-1);\n\
    \        long double r=(rng()%90)/2.L;\n        std::vector<Point> p{Point(x,y),Point(x+w,y),Point(x+w,cy),Point(cx,cy),Point(cx,y+h),Point(x,y+h)};\n\
    \        if (rng()%2) std::reverse(p.begin(),p.end());\n        auto ref=rectangle_disk(x,x+w,y,y+h,r)-rectangle_disk(cx,x+w,cy,y+h,r);\n\
    \        Point shift{1e9L,-1e9L};\n        for(auto& v:p) v+=shift;\n        assert(close(circle_polygon_area(p,shift,r),ref));\n\
    \    }\n    using std::numbers::pi_v;\n    const std::vector<Point> big{{-100,-100},{100,-100},{100,100},{-100,100}};\n\
    \    assert(close(circle_polygon_area(big,{},3),9*pi_v<long double>));\n    const\
    \ std::vector<Point> right{{0,-100},{100,-100},{100,100},{0,100}};\n    assert(close(circle_polygon_area(right,{},3),4.5L*pi_v<long\
    \ double>));\n    assert(close(circle_polygon_area(right,{200,0},3),0));\n   \
    \ const std::vector<Point> tangent{{-33,-8},{-3,-8},{-3,-3},{-14,-3},{-14,8},{-33,8}};\n\
    \    assert(close(circle_polygon_area(tangent,{},33),\n        rectangle_disk(-33,-3,-8,8,33)-rectangle_disk(-14,-3,-3,8,33)));\n\
    }\n\nstatic void boundary(std::mt19937& rng) {\n    using eez::daily::planar::PolygonBoundaryIndex;\n\
    \    for (int z=0;z<3200;++z) {\n        int w=1+rng()%55,h=1+rng()%51;\n    \
    \    std::vector<Point> p{Point(0,0),Point(w,0),Point(w,h),Point(0,h)};\n    \
    \    PolygonBoundaryIndex index(p);\n        int s=int(rng()%10001)-5000;\n  \
    \      int per=2*(w+h), t=(s%per+per)%per;\n        Point ref=t<=w?Point(t,0):t<=w+h?Point(w,t-w):\n\
    \                  t<=2*w+h?Point(2*w+h-t,h):Point(0,per-t);\n        assert(close(index.perimeter(),per)\
    \ && close(std::abs(index.at(s)-ref),0));\n        int x=int(rng()%161)-80, y=int(rng()%161)-80;\n\
    \        auto c=index.closest(Point(x,y));\n        std::array<Point,4> feet{Point(std::clamp(x,0,w),0),Point(w,std::clamp(y,0,h)),\n\
    \                                 Point(std::clamp(x,0,w),h),Point(0,std::clamp(y,0,h))};\n\
    \        std::size_t k=0;\n        for(std::size_t i=1;i<4;++i) if(std::abs(feet[i]-Point(x,y))<std::abs(feet[k]-Point(x,y)))\
    \ k=i;\n        assert(c&&c->edge==k&&close(std::abs(c->point-feet[k]),0));\n\
    \        assert(close(std::abs(index.at(c->offset)-c->point),0));\n    }\n   \
    \ PolygonBoundaryIndex empty({});\n    assert(!empty.closest({}));\n    PolygonBoundaryIndex\
    \ s(std::vector<Point>{{1,1},{4,5}});\n    assert(close(s.perimeter(),10));\n\
    \    assert(close(std::abs(s.at(2.5L)-s.at(7.5L)),0));\n}\n\nstatic void arcs(std::mt19937&\
    \ rng) {\n    using namespace eez::daily::spherical;\n    constexpr auto pi=std::numbers::pi_v<long\
    \ double>;\n    const auto equator=[](long double a) {return from_latitude_longitude(0,a);};\n\
    \    const auto eps=1e-12L;\n    for(int z=0;z<5000;++z) {\n        long double\
    \ a=(int(rng()%601)-300)/100.L,b=a+(1+rng()%250)/100.L;\n        long double c=(int(rng()%601)-300)/100.L,d=c+(1+rng()%250)/100.L;\n\
    \        std::vector<long double> expected;\n        for(auto shift:{-2*pi,0.L,2*pi})\
    \ {\n            auto l=std::max(a,c+shift), r=std::min(b,d+shift);\n        \
    \    if(l>r+eps) continue;\n            expected.push_back(l);\n            if(l+eps<r)\
    \ expected.push_back(r);\n        }\n        if(rng()%2) std::swap(a,b);\n   \
    \     if(rng()%2) std::swap(c,d);\n        auto got=intersect_minor_arcs(equator(a),equator(b),equator(c),equator(d),eps);\n\
    \        assert(got.size()==expected.size());\n        for(auto x:expected) {\n\
    \            bool ok=false;\n            for(auto q:got) ok|=angular_distance(q,equator(x))<eps*2;\n\
    \            assert(ok);\n        }\n        auto t=(rng()%1001)/1000.L;\n   \
    \     auto p=interpolate_minor_arc(equator(a),equator(b),t,eps);\n        assert(angular_distance(p,equator(a+(b-a)*t))<eps);\n\
    \    }\n    for(int i=0;i<2300;++i) {\n        long double lon=(int(rng()%601)-300)/100.L;\n\
    \        long double a=(1+rng()%120)/100.L,b=(1+rng()%120)/100.L;\n        auto\
    \ one=intersect_minor_arcs(equator(lon-a),equator(lon+b),\n            from_latitude_longitude(-a,lon),from_latitude_longitude(b,lon),eps);\n\
    \        assert(one.size()==1 && angular_distance(one[0],equator(lon))<eps);\n\
    \        auto same=intersect_minor_arcs(equator(lon),equator(lon),\n         \
    \   from_latitude_longitude(-a,lon),from_latitude_longitude(b,lon),eps);\n   \
    \     assert(same.size()==1 && angular_distance(same[0],equator(lon))<eps);\n\
    \    }\n    try {(void)interpolate_minor_arc(Vec{1,0,0},Vec{-1,0,0},0.5L);assert(false);}\n\
    \    catch(const std::invalid_argument&) {}\n}\n\nint main() {\n    std::mt19937\
    \ rng(63853);\n    minkowski(rng);disk(rng);boundary(rng);arcs(rng);\n}\n"
  code: "#include \"../daily/geometry/CirclePolygonArea.hpp\"\n#include \"../daily/geometry/ConvexHull.hpp\"\
    \n#include \"../daily/geometry/ConvexMinkowski.hpp\"\n#include \"../daily/geometry/PolygonBoundaryIndex.hpp\"\
    \n#include \"../daily/geometry/SphericalArcs.hpp\"\n\n#include <algorithm>\n#include\
    \ <array>\n#include <cassert>\n#include <cmath>\n#include <numbers>\n#include\
    \ <random>\n#include <tuple>\n#include <vector>\n\nusing eez::daily::IntPoint;\n\
    using eez::daily::planar::Point;\nusing eez::daily::geo3d::Vec;\n\nstatic bool\
    \ close(long double x,long double y,long double eps=2e-10L) {\n    return std::abs(x-y)<=eps*std::max({1.L,std::abs(x),std::abs(y)});\n\
    }\n\nstatic void minkowski(std::mt19937& rng) {\n    using namespace eez::daily;\n\
    \    for(int rep=0;rep<5200;++rep) {\n        auto sample=[&] {\n            std::vector<IntPoint>\
    \ p(rng()%16);\n            for(auto& q:p) q={int(rng()%41)-20,int(rng()%41)-20};\n\
    \            auto h=convex_hull(p);\n            if (!h.empty()) std::rotate(h.begin(),h.begin()+rng()%h.size(),h.end());\n\
    \            return h;\n        };\n        auto a=sample(), b=sample();\n   \
    \     std::vector<IntPoint> q;\n        for(auto u:a) for(auto v:b) q.push_back({u.x+v.x,u.y+v.y});\n\
    \        auto h=convex_hull(q);\n        if (!h.empty()) std::rotate(h.begin(),std::min_element(h.begin(),h.end(),[](auto\
    \ x,auto y) {\n            return std::tie(x.y,x.x)<std::tie(y.y,y.x);\n     \
    \   }),h.end());\n        assert(convex_minkowski_sum(a,b)==h);\n    }\n    const\
    \ long long l=500'000'000;\n    const std::vector<IntPoint> a={{-l,-l},{l,-l},{l,l},{-l,l}};\n\
    \    auto r=convex_minkowski_sum(a,a);\n    assert(r.size()==4 && r[0].x==-2*l\
    \ && r[0].y==-2*l && r[2].x==2*l && r[2].y==2*l);\n}\n\nstatic long double rectangle_disk(long\
    \ double l,long double r,long double b,long double t,\n                      \
    \            long double radius) {\n    l=std::max(l,-radius);r=std::min(r,radius);\n\
    \    if(l>=r || radius==0) return 0;\n    std::vector<long double> cut{l,r};\n\
    \    for(auto y:{b,t}) if(std::abs(y)<radius) {\n        auto x=std::sqrt(radius*radius-y*y);\n\
    \        for(auto s:{-x,x}) if(l<s&&s<r) cut.push_back(s);\n    }\n    std::sort(cut.begin(),cut.end());\n\
    \    const auto ray_area=[&](long double x) {\n        return (x*std::sqrt(std::max(0.L,radius*radius-x*x))+\n\
    \                radius*radius*std::asin(std::clamp(x/radius,-1.L,1.L)))/2;\n\
    \    };\n    long double area=0;\n    for(std::size_t i=1;i<cut.size();++i) {\n\
    \        auto a=cut[i-1], z=cut[i], m=(a+z)/2;\n        auto h=std::sqrt(std::max(0.L,radius*radius-m*m));\n\
    \        if (std::min(t,h)<=std::max(b,-h)) continue;\n        const auto integral=ray_area(z)-ray_area(a);\n\
    \        area+=(t<h?t*(z-a):integral)-(b>-h?b*(z-a):-integral);\n    }\n    return\
    \ area;\n}\n\nstatic void disk(std::mt19937& rng) {\n    using eez::daily::planar::circle_polygon_area;\n\
    \    for (int z=0;z<6300;++z) {\n        int x=int(rng()%101)-50, y=int(rng()%101)-50;\n\
    \        int w=2+rng()%45,h=2+rng()%45, cx=x+1+rng()%(w-1), cy=y+1+rng()%(h-1);\n\
    \        long double r=(rng()%90)/2.L;\n        std::vector<Point> p{Point(x,y),Point(x+w,y),Point(x+w,cy),Point(cx,cy),Point(cx,y+h),Point(x,y+h)};\n\
    \        if (rng()%2) std::reverse(p.begin(),p.end());\n        auto ref=rectangle_disk(x,x+w,y,y+h,r)-rectangle_disk(cx,x+w,cy,y+h,r);\n\
    \        Point shift{1e9L,-1e9L};\n        for(auto& v:p) v+=shift;\n        assert(close(circle_polygon_area(p,shift,r),ref));\n\
    \    }\n    using std::numbers::pi_v;\n    const std::vector<Point> big{{-100,-100},{100,-100},{100,100},{-100,100}};\n\
    \    assert(close(circle_polygon_area(big,{},3),9*pi_v<long double>));\n    const\
    \ std::vector<Point> right{{0,-100},{100,-100},{100,100},{0,100}};\n    assert(close(circle_polygon_area(right,{},3),4.5L*pi_v<long\
    \ double>));\n    assert(close(circle_polygon_area(right,{200,0},3),0));\n   \
    \ const std::vector<Point> tangent{{-33,-8},{-3,-8},{-3,-3},{-14,-3},{-14,8},{-33,8}};\n\
    \    assert(close(circle_polygon_area(tangent,{},33),\n        rectangle_disk(-33,-3,-8,8,33)-rectangle_disk(-14,-3,-3,8,33)));\n\
    }\n\nstatic void boundary(std::mt19937& rng) {\n    using eez::daily::planar::PolygonBoundaryIndex;\n\
    \    for (int z=0;z<3200;++z) {\n        int w=1+rng()%55,h=1+rng()%51;\n    \
    \    std::vector<Point> p{Point(0,0),Point(w,0),Point(w,h),Point(0,h)};\n    \
    \    PolygonBoundaryIndex index(p);\n        int s=int(rng()%10001)-5000;\n  \
    \      int per=2*(w+h), t=(s%per+per)%per;\n        Point ref=t<=w?Point(t,0):t<=w+h?Point(w,t-w):\n\
    \                  t<=2*w+h?Point(2*w+h-t,h):Point(0,per-t);\n        assert(close(index.perimeter(),per)\
    \ && close(std::abs(index.at(s)-ref),0));\n        int x=int(rng()%161)-80, y=int(rng()%161)-80;\n\
    \        auto c=index.closest(Point(x,y));\n        std::array<Point,4> feet{Point(std::clamp(x,0,w),0),Point(w,std::clamp(y,0,h)),\n\
    \                                 Point(std::clamp(x,0,w),h),Point(0,std::clamp(y,0,h))};\n\
    \        std::size_t k=0;\n        for(std::size_t i=1;i<4;++i) if(std::abs(feet[i]-Point(x,y))<std::abs(feet[k]-Point(x,y)))\
    \ k=i;\n        assert(c&&c->edge==k&&close(std::abs(c->point-feet[k]),0));\n\
    \        assert(close(std::abs(index.at(c->offset)-c->point),0));\n    }\n   \
    \ PolygonBoundaryIndex empty({});\n    assert(!empty.closest({}));\n    PolygonBoundaryIndex\
    \ s(std::vector<Point>{{1,1},{4,5}});\n    assert(close(s.perimeter(),10));\n\
    \    assert(close(std::abs(s.at(2.5L)-s.at(7.5L)),0));\n}\n\nstatic void arcs(std::mt19937&\
    \ rng) {\n    using namespace eez::daily::spherical;\n    constexpr auto pi=std::numbers::pi_v<long\
    \ double>;\n    const auto equator=[](long double a) {return from_latitude_longitude(0,a);};\n\
    \    const auto eps=1e-12L;\n    for(int z=0;z<5000;++z) {\n        long double\
    \ a=(int(rng()%601)-300)/100.L,b=a+(1+rng()%250)/100.L;\n        long double c=(int(rng()%601)-300)/100.L,d=c+(1+rng()%250)/100.L;\n\
    \        std::vector<long double> expected;\n        for(auto shift:{-2*pi,0.L,2*pi})\
    \ {\n            auto l=std::max(a,c+shift), r=std::min(b,d+shift);\n        \
    \    if(l>r+eps) continue;\n            expected.push_back(l);\n            if(l+eps<r)\
    \ expected.push_back(r);\n        }\n        if(rng()%2) std::swap(a,b);\n   \
    \     if(rng()%2) std::swap(c,d);\n        auto got=intersect_minor_arcs(equator(a),equator(b),equator(c),equator(d),eps);\n\
    \        assert(got.size()==expected.size());\n        for(auto x:expected) {\n\
    \            bool ok=false;\n            for(auto q:got) ok|=angular_distance(q,equator(x))<eps*2;\n\
    \            assert(ok);\n        }\n        auto t=(rng()%1001)/1000.L;\n   \
    \     auto p=interpolate_minor_arc(equator(a),equator(b),t,eps);\n        assert(angular_distance(p,equator(a+(b-a)*t))<eps);\n\
    \    }\n    for(int i=0;i<2300;++i) {\n        long double lon=(int(rng()%601)-300)/100.L;\n\
    \        long double a=(1+rng()%120)/100.L,b=(1+rng()%120)/100.L;\n        auto\
    \ one=intersect_minor_arcs(equator(lon-a),equator(lon+b),\n            from_latitude_longitude(-a,lon),from_latitude_longitude(b,lon),eps);\n\
    \        assert(one.size()==1 && angular_distance(one[0],equator(lon))<eps);\n\
    \        auto same=intersect_minor_arcs(equator(lon),equator(lon),\n         \
    \   from_latitude_longitude(-a,lon),from_latitude_longitude(b,lon),eps);\n   \
    \     assert(same.size()==1 && angular_distance(same[0],equator(lon))<eps);\n\
    \    }\n    try {(void)interpolate_minor_arc(Vec{1,0,0},Vec{-1,0,0},0.5L);assert(false);}\n\
    \    catch(const std::invalid_argument&) {}\n}\n\nint main() {\n    std::mt19937\
    \ rng(63853);\n    minkowski(rng);disk(rng);boundary(rng);arcs(rng);\n}\n"
  dependsOn:
  - daily/geometry/CirclePolygonArea.hpp
  - daily/geometry/PlanarProjection.hpp
  - daily/geometry/ConvexHull.hpp
  - daily/geometry/IntegerGeometry.hpp
  - daily/geometry/ConvexMinkowski.hpp
  - daily/geometry/PolygonBoundaryIndex.hpp
  - daily/geometry/SphericalArcs.hpp
  - daily/geometry/Geometry3D.hpp
  isVerificationFile: false
  path: tests/daily_convex_and_boundary.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_convex_and_boundary.cpp
layout: document
redirect_from:
- /library/tests/daily_convex_and_boundary.cpp
- /library/tests/daily_convex_and_boundary.cpp.html
title: tests/daily_convex_and_boundary.cpp
---
