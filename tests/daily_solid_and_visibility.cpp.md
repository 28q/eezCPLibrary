---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':warning:'
    path: daily/geometry/CircleIntersection.hpp
    title: "\u5186\u30FB\u76F4\u7DDA\u304A\u3088\u3073\u4E8C\u5186\u306E\u4EA4\u70B9"
  - icon: ':warning:'
    path: daily/geometry/DiskUnionMeasure.hpp
    title: "\u5186\u677F\u306E\u548C\u96C6\u5408\u306E\u9762\u7A4D\u3068\u5168\u5883\
      \u754C\u9577"
  - icon: ':warning:'
    path: daily/geometry/Geometry3D.hpp
    title: "3\u6B21\u5143\u306E\u5916\u7A4D\u30FB\u4F53\u7A4D\u3068\u5E73\u9762\u306E\
      \u4EA4\u5DEE"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/PolygonVisibilityPath.hpp
    title: "\u5358\u7D14\u591A\u89D2\u5F62\u306E\u5185\u90E8\u3092\u901A\u308B2\u70B9\
      \u9593\u6700\u77ED\u8DEF"
  - icon: ':warning:'
    path: daily/geometry/SimplePolygon.hpp
    title: "\u5358\u7D14\u591A\u89D2\u5F62\u306E\u9762\u7A4D\u3068\u5185\u5916\u5224\
      \u5B9A"
  - icon: ':warning:'
    path: daily/geometry/SphereIntersections.hpp
    title: "\u7403\u9762\u3068\u76F4\u7DDA\u30FB\u5E73\u9762\u30FB\u5225\u306E\u7403\
      \u9762\u306E\u4EA4\u5DEE"
  - icon: ':warning:'
    path: daily/geometry/SphericalPolygonMeasure.hpp
    title: "\u7403\u9762\u591A\u89D2\u5F62\u306E\u7B26\u53F7\u4ED8\u304D\u9762\u7A4D\
      \u3068\u5468\u9577"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/DiskUnionMeasure.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/DiskUnionMeasure.hpp.html\n\
    #line 2 \"daily/geometry/CircleIntersection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/CircleIntersection.hpp.html\n\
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
    }\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/UnionFind.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#line 7 \"daily/data-structure/UnionFind.hpp\"\
    \n#include <utility>\n#include <vector>\n\nstruct UnionFind {\n    explicit UnionFind(std::uint32_t\
    \ n) : parent_(checked(n), -1), components_(n) {}\n\n    std::int32_t leader(std::int32_t\
    \ x) noexcept {\n        while (parent_[x] >= 0) {\n            const auto p =\
    \ parent_[x];\n            if (parent_[p] >= 0) parent_[x] = parent_[p];\n   \
    \         x = p;\n        }\n        return x;\n    }\n    bool same(std::int32_t\
    \ x, std::int32_t y) noexcept { return leader(x) == leader(y); }\n    bool merge(std::int32_t\
    \ x, std::int32_t y) noexcept {\n        x = leader(x); y = leader(y);\n     \
    \   if (x == y) return false;\n        if (parent_[x] > parent_[y]) std::swap(x,\
    \ y);\n        parent_[x] += parent_[y];\n        parent_[y] = x;\n        --components_;\n\
    \        return true;\n    }\n    std::int32_t size(std::int32_t x) noexcept {\
    \ return -parent_[leader(x)]; }\n    std::uint32_t component_count() const noexcept\
    \ { return components_; }\n\n    std::vector<std::vector<std::int32_t>> groups()\
    \ {\n        std::vector<std::vector<std::int32_t>> result;\n        result.reserve(components_);\n\
    \        std::vector<std::int32_t> id(parent_.size(), -1);\n        for (std::int32_t\
    \ v = 0; std::size_t(v) < parent_.size(); ++v) {\n            const auto r = leader(v);\n\
    \            if (id[r] < 0) {\n                id[r] = static_cast<std::int32_t>(result.size());\n\
    \                result.emplace_back().reserve(-parent_[r]);\n            }\n\
    \            result[id[r]].push_back(v);\n        }\n        return result;\n\
    \    }\n\nprivate:\n    static std::size_t checked(std::uint32_t n) {\n      \
    \  if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n        \
    \    throw std::length_error(\"UnionFind size\");\n        return n;\n    }\n\
    \    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n};\n\n\
    namespace eez::daily { using ::UnionFind; }\n#line 10 \"daily/geometry/DiskUnionMeasure.hpp\"\
    \n#include <numbers>\n#include <span>\n#line 15 \"daily/geometry/DiskUnionMeasure.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct DiskUnionMeasure {long double area,perimeter;};\n\
    \ninline DiskUnionMeasure disk_union_measure(std::span<const Circle> circles){\n\
    \    constexpr auto pi=std::numbers::pi_v<long double>;\n    constexpr auto full=2*pi;\n\
    \    std::vector<Circle> d;\n    for(auto c:circles){\n        if(!(std::abs(c.center.x)<=1e12L&&std::abs(c.center.y)<=1e12L&&\n\
    \             0<=c.radius&&c.radius<=1e12L))\n            throw std::invalid_argument(\"\
    invalid disk\");\n        if(c.radius>0)d.push_back(c);\n    }\n    if(d.size()>std::size_t(std::numeric_limits<std::int32_t>::max()))\n\
    \        throw std::length_error(\"too many disks\");\n    UnionFind uf(static_cast<std::uint32_t>(d.size()));\n\
    \    for(std::size_t i=0;i<d.size();++i)for(std::size_t j=0;j<i;++j){\n      \
    \  if(std::hypot(d[i].center.x-d[j].center.x,d[i].center.y-d[j].center.y)\n  \
    \              <d[i].radius+d[j].radius)uf.merge(i,j);\n    }\n    long double\
    \ area=0,area_error=0,perimeter=0,length_error=0;\n    const auto add=[](long\
    \ double increment,long double& sum,long double& error){\n        auto a=increment-error,b=sum+a;\n\
    \        error=(b-sum)-a;sum=b;\n    };\n    std::vector<std::pair<long double,long\
    \ double>> covered;\n    for(std::size_t i=0;i<d.size();++i){\n        const auto\
    \ a=d[i];\n        const auto r=a.radius;\n        const auto origin=d[uf.leader(i)].center;\n\
    \        bool hidden=false;\n        covered.clear();\n        for(std::size_t\
    \ j=0;j<d.size();++j)if(j!=i){\n            const auto b=d[j];\n            auto\
    \ dx=b.center.x-a.center.x,dy=b.center.y-a.center.y;\n            auto s=b.radius,len=std::hypot(dx,dy);\n\
    \            if((r<s&&len<=s-r)||(r==s&&len==0&&j<i)){hidden=true;break;}\n  \
    \          if(len==0||len>=r+s||len<=std::abs(r-s))continue;\n            const\
    \ auto cos_theta=len>=r\n                ? ((r/len)+((len-s)/r)*(1+s/len))/2\n\
    \                : (((r-s)/len)*((r+s)/r)+len/r)/2;\n            auto mid=std::atan2(dy,dx),\
    \ half=std::acos(std::clamp(cos_theta,-1.L,1.L));\n            auto l=mid-half,h=mid+half;\n\
    \            if(l<0){l+=full;h+=full;}\n            if(l>=full){l-=full;h-=full;}\n\
    \            if(h>full){covered.emplace_back(l,full);covered.emplace_back(0,h-full);}\n\
    \            else covered.emplace_back(l,h);\n        }\n        if(hidden)continue;\n\
    \        const auto add_arc=[&](long double l,long double h){\n            if(l>=h)return;\n\
    \            auto delta=h-l,mid=(l+h)/2;\n            auto term=r*r*delta;\n \
    \           if(delta!=full)\n                term+=2*r*std::sin(delta/2)*\n  \
    \                  ((a.center.x-origin.x)*std::cos(mid)+(a.center.y-origin.y)*std::sin(mid));\n\
    \            add(term/2,area,area_error);add(r*delta,perimeter,length_error);\n\
    \        };\n        std::sort(covered.begin(),covered.end());\n        long double\
    \ end=0;\n        for(auto [l,h]:covered){add_arc(end,l);end=std::max(end,h);}\n\
    \        add_arc(end,full);\n    }\n    return {std::max(0.L,area),perimeter};\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/PolygonVisibilityPath.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonVisibilityPath.hpp.html\n\
    #line 2 \"daily/geometry/SimplePolygon.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/SimplePolygon.hpp.html\n\
    #line 2 \"daily/geometry/IntegerGeometry.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/IntegerGeometry.hpp.html\n\
    #line 4 \"daily/geometry/IntegerGeometry.hpp\"\n#include <compare>\n#line 6 \"\
    daily/geometry/IntegerGeometry.hpp\"\n\nnamespace eez::daily {\n\n// Each coordinate\
    \ must lie in [-10^9, 10^9].\nstruct IntPoint {\n    std::int64_t x, y;\n    friend\
    \ auto operator<=>(const IntPoint&, const IntPoint&) = default;\n};\n\nconstexpr\
    \ std::int64_t cross(IntPoint a, IntPoint b, IntPoint c) {\n    return (b.x -\
    \ a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);\n}\nconstexpr int orientation(IntPoint\
    \ a, IntPoint b, IntPoint c) {\n    auto v = cross(a, b, c);\n    return (v >\
    \ 0) - (v < 0);\n}\nconstexpr bool on_segment(IntPoint a, IntPoint b, IntPoint\
    \ p) {\n    return cross(a, b, p) == 0 && std::min(a, b) <= p && p <= std::max(a,\
    \ b);\n}\nconstexpr std::int64_t squared_distance(IntPoint a, IntPoint b) {\n\
    \    auto x = a.x - b.x, y = a.y - b.y;\n    return x * x + y * y;\n}\n\nenum\
    \ class SegmentRelation { disjoint, touch, proper_cross, overlap };\nconstexpr\
    \ SegmentRelation segment_relation(IntPoint a, IntPoint b, IntPoint c, IntPoint\
    \ d) {\n    using R = SegmentRelation;\n    int x = orientation(a, b, c), y =\
    \ orientation(a, b, d);\n    int u = orientation(c, d, a), v = orientation(c,\
    \ d, b);\n    if (!(x || y || u || v)) {\n        auto lo = std::max(std::min(a,\
    \ b), std::min(c, d));\n        auto hi = std::min(std::max(a, b), std::max(c,\
    \ d));\n        return hi < lo ? R::disjoint : hi == lo ? R::touch : R::overlap;\n\
    \    }\n    if (x * y < 0 && u * v < 0) return R::proper_cross;\n    if (on_segment(a,\
    \ b, c) || on_segment(a, b, d) ||\n        on_segment(c, d, a) || on_segment(c,\
    \ d, b)) return R::touch;\n    return R::disjoint;\n}\n\n} // namespace eez::daily\n\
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
    \ : PolygonLocation::outside;\n}\n\n} // namespace eez::daily\n#line 8 \"daily/geometry/PolygonVisibilityPath.hpp\"\
    \n#include <optional>\n#line 12 \"daily/geometry/PolygonVisibilityPath.hpp\"\n\
    \nnamespace eez::daily {\n\nstruct PolygonVisibilityPath {\n    long double length;\n\
    \    std::vector<IntPoint> points;\n};\n\n// Closed simple polygon, including\
    \ travel along its boundary.\ninline std::optional<PolygonVisibilityPath> shortest_path_in_simple_polygon(\n\
    \    std::span<const IntPoint> polygon,IntPoint start,IntPoint goal){\n    auto\
    \ n=polygon.size();\n    if(n<3)throw std::invalid_argument(\"fewer than three\
    \ polygon vertices\");\n    auto area=signed_area_twice(polygon);\n    if(area==0)throw\
    \ std::invalid_argument(\"zero visibility polygon area\");\n    if(polygon_location(polygon,start)==PolygonLocation::outside||\n\
    \       polygon_location(polygon,goal)==PolygonLocation::outside)return std::nullopt;\n\
    \    if(start==goal)return PolygonVisibilityPath{0,{start}};\n    std::vector<IntPoint>\
    \ p(polygon.begin(),polygon.end());\n    if(area<0)std::reverse(p.begin(),p.end());\n\
    \    for(std::size_t i=0;i<n;++i)\n        if(p[i]==p[(i+1)%n])throw std::invalid_argument(\"\
    zero visibility polygon edge\");\n    const auto insert=[&](IntPoint x){\n   \
    \     auto it=std::find(p.begin(),p.end(),x);\n        if(it!=p.end())return static_cast<std::size_t>(it-p.begin());\n\
    \        p.push_back(x);return p.size()-1;\n    };\n    const auto src=insert(start),dst=insert(goal);\n\
    \    const auto wedge=[&](IntPoint prev,IntPoint v,IntPoint next,IntPoint x){\n\
    \        const bool l=cross(prev,v,x)>=0,r=cross(v,next,x)>=0;\n        return\
    \ cross(prev,v,next)<0 ? (l||r) : (l&&r);\n    };\n    const auto visible=[&](IntPoint\
    \ a,IntPoint b){\n        for(std::size_t i=0;i<n;++i){\n            auto u=p[i],v=p[(i+1)%n],w=p[(i+n-1)%n];\n\
    \            if(segment_relation(a,b,u,v)==SegmentRelation::proper_cross)return\
    \ false;\n            if(on_segment(a,b,u)&&(!wedge(w,u,v,a)||!wedge(w,u,v,b)))return\
    \ false;\n            if(a!=u&&a!=v&&on_segment(u,v,a)&&cross(u,v,b)<0)return\
    \ false;\n            if(b!=u&&b!=v&&on_segment(u,v,b)&&cross(u,v,a)<0)return\
    \ false;\n        }\n        return true;\n    };\n    const auto total=p.size();\n\
    \    const auto infinity=std::numeric_limits<long double>::infinity();\n    std::vector<long\
    \ double> d(total,infinity);\n    std::vector<std::size_t> prev(total,total);\n\
    \    std::vector<bool> done(total);\n    d[src]=0;\n    for(std::size_t it=0;it<total;++it){\n\
    \        auto u=total;\n        for(std::size_t j=0;j<total;++j)if(!done[j]&&(u==total||d[j]<d[u]))u=j;\n\
    \        if(u==total||d[u]==infinity||u==dst)break;\n        done[u]=true;\n \
    \       for(std::size_t v=0;v<total;++v)if(!done[v]){\n            auto value=d[u]+std::hypot(static_cast<long\
    \ double>(p[u].x-p[v].x),\n                                      static_cast<long\
    \ double>(p[u].y-p[v].y));\n            if(value<d[v]&&visible(p[u],p[v])){d[v]=value;prev[v]=u;}\n\
    \        }\n    }\n    if(d[dst]==infinity)return std::nullopt;\n    PolygonVisibilityPath\
    \ out{d[dst],{}};\n    for(auto v=dst;v!=total;v=prev[v])out.points.push_back(p[v]);\n\
    \    std::reverse(out.points.begin(),out.points.end());\n    return out;\n}\n\n\
    } // namespace eez::daily\n#line 2 \"daily/geometry/SphereIntersections.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/SphereIntersections.hpp.html\n\
    #line 2 \"daily/geometry/Geometry3D.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/Geometry3D.hpp.html\n\
    #line 6 \"daily/geometry/Geometry3D.hpp\"\n\nnamespace eez::daily::geo3d {\n\n\
    struct Vec {\n    long double x,y,z;\n    friend Vec operator+(Vec a, Vec b) {\
    \ return {a.x+b.x,a.y+b.y,a.z+b.z}; }\n    friend Vec operator-(Vec a, Vec b)\
    \ { return {a.x-b.x,a.y-b.y,a.z-b.z}; }\n    friend Vec operator*(Vec a, long\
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
    #line 8 \"daily/geometry/SphereIntersections.hpp\"\n\nnamespace eez::daily::geo3d\
    \ {\n\nstruct Sphere {Vec center; long double radius;};\nenum class SphereIntersectionKind\
    \ {none,point,two_points,circle,coincident};\nstruct SphereLineIntersection {\n\
    \    SphereIntersectionKind kind;\n    std::array<Vec,2> points{};\n};\nstruct\
    \ SphereCircleIntersection {\n    SphereIntersectionKind kind;\n    Vec center{},\
    \ normal{};\n    long double radius=0;\n};\n\nnamespace sphere_intersections_detail\
    \ {\ninline void check(Sphere s,long double eps){\n    if(!std::isfinite(s.radius)||s.radius<0||!std::isfinite(eps)||eps<0)\n\
    \        throw std::invalid_argument(\"invalid sphere or tolerance\");\n}\ninline\
    \ long double half_chord(long double r,long double d){\n    return std::sqrt(std::max(0.L,(r-d)*(r+d)));\n\
    }\n} // namespace sphere_intersections_detail\n\ninline SphereLineIntersection\
    \ intersect_sphere_line(Sphere s,Line l,long double eps=0){\n    using K=SphereIntersectionKind;\n\
    \    sphere_intersections_detail::check(s,eps);\n    auto u=detail::unit(l.direction),v=s.center-l.point;\n\
    \    auto along=dot(u,v);\n    auto d=norm(v-u*along);\n    auto p=l.point+u*along;\n\
    \    if(d-s.radius>eps)return {K::none};\n    if(std::abs(d-s.radius)<=eps)return\
    \ {K::point,{p,p}};\n    auto step=u*sphere_intersections_detail::half_chord(s.radius,d);\n\
    \    return {K::two_points,{p-step,p+step}};\n}\n\ninline SphereCircleIntersection\
    \ intersect_sphere_plane(Sphere s,Plane p,long double eps=0){\n    using K=SphereIntersectionKind;\n\
    \    sphere_intersections_detail::check(s,eps);\n    auto n=detail::unit(p.normal);\n\
    \    auto offset=dot(n,s.center-p.point), distance=std::abs(offset);\n    if(distance-s.radius>eps)return\
    \ {K::none};\n    auto foot=s.center-n*offset;\n    if(std::abs(distance-s.radius)<=eps)return\
    \ {K::point,foot};\n    return {K::circle,foot,n,sphere_intersections_detail::half_chord(s.radius,distance)};\n\
    }\n\ninline SphereCircleIntersection intersect_spheres(Sphere a,Sphere b,long\
    \ double eps=0){\n    using K=SphereIntersectionKind;\n    sphere_intersections_detail::check(a,eps);sphere_intersections_detail::check(b,eps);\n\
    \    auto v=b.center-a.center;\n    auto d=norm(v),r=a.radius,s=b.radius;\n  \
    \  if(d==0){\n        if(r!=s)return {K::none};\n        if(r==0)return {K::point,a.center};\n\
    \        return {K::coincident};\n    }\n    auto outer=r+s-d,inner=d-std::abs(r-s);\n\
    \    if(outer<-eps||inner<-eps)return {K::none};\n    auto n=v/d;\n    if(outer<=eps||inner<=eps){\n\
    \        auto t=(inner<outer&&s>r)?-r:r;\n        return {K::point,a.center+n*t};\n\
    \    }\n    auto x=((r-s)/d*(r+s)+d)/2;\n    auto diff=std::abs(r-s);\n    auto\
    \ radius=std::sqrt(outer*(r+s+d)*(inner/d)*((d+diff)/d))/2;\n    return {K::circle,a.center+n*x,n,radius};\n\
    }\n\n} // namespace eez::daily::geo3d\n#line 2 \"daily/geometry/SphericalPolygonMeasure.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/SphericalPolygonMeasure.hpp.html\n\
    #line 8 \"daily/geometry/SphericalPolygonMeasure.hpp\"\n\nnamespace eez::daily::spherical\
    \ {\nusing geo3d::Vec;\n\nstruct SphericalPolygonMeasure {long double signed_area_steradians,\
    \ angular_perimeter;};\n\n// Simple minor-arc polygon lying in the open hemisphere\
    \ with given center direction.\ninline SphericalPolygonMeasure spherical_polygon_measure(std::span<const\
    \ Vec> polygon,Vec hemisphere){\n    const auto axis=geo3d::detail::unit(hemisphere);\n\
    \    std::vector<Vec> p;\n    p.reserve(polygon.size());\n    for(auto x:polygon){\n\
    \        x=geo3d::detail::unit(x);\n        if(dot(x,axis)<=0)throw std::invalid_argument(\"\
    vertex outside open hemisphere\");\n        p.push_back(x);\n    }\n    SphericalPolygonMeasure\
    \ out{0,0};\n    if(p.empty())return out;\n    const auto anchor=p.front();\n\
    \    for(std::size_t i=0;i<p.size();++i){\n        auto a=p[i],b=p[(i+1)%p.size()];\n\
    \        auto n=cross(a,b);\n        out.angular_perimeter+=std::atan2(norm(n),dot(a,b));\n\
    \        if(i>0&&i+1<p.size())\n            out.signed_area_steradians+=2*std::atan2(dot(anchor,n),\n\
    \                1+dot(anchor,a)+dot(a,b)+dot(b,anchor));\n    }\n    return out;\n\
    }\n\n} // namespace eez::daily::spherical\n#line 5 \"tests/daily_solid_and_visibility.cpp\"\
    \n\n#line 7 \"tests/daily_solid_and_visibility.cpp\"\n#include <cassert>\n#line\
    \ 11 \"tests/daily_solid_and_visibility.cpp\"\n#include <random>\n#line 13 \"\
    tests/daily_solid_and_visibility.cpp\"\n\nusing namespace eez::daily;\n\nstatic\
    \ bool near(long double a,long double b,long double eps=1e-9L){\n    return std::abs(a-b)<=eps*std::max({1.L,std::abs(a),std::abs(b)});\n\
    }\nstatic constexpr auto pi=std::numbers::pi_v<long double>;\n\nstatic void disks(std::mt19937&\
    \ rng){\n    for(int z=0;z<5800;++z){\n        long double x=(rng()%361)/5.L,r=(1+rng()%64)/4.L,s=(1+rng()%64)/4.L;\n\
    \        long double area=pi*(r*r+s*s),per=2*pi*(r+s);\n        if(x<=std::abs(r-s)){area=pi*std::max(r,s)*std::max(r,s);per=2*pi*std::max(r,s);}\n\
    \        else if(x<r+s){\n            const auto a=std::acos((r*r+x*x-s*s)/(2*r*x)),b=std::acos((s*s+x*x-r*r)/(2*s*x));\n\
    \            area-=r*r*(a-std::sin(2*a)/2)+s*s*(b-std::sin(2*b)/2);\n        \
    \    per-=2*(r*a+s*b);\n        }\n        const auto shift=1e6L;\n        std::vector<Circle>\
    \ c{{{shift,shift-1},r},{{shift+x,shift-1},s}};\n        if(rng()%2)std::reverse(c.begin(),c.end());\n\
    \        auto q=disk_union_measure(c);\n        assert(near(q.area,area)&&near(q.perimeter,per));\n\
    \    }\n    const std::vector<Circle> c{{{-1e9L,0},3},{{1e9L,1e9L},4},{{0,-1e9L},1},{{0,-1e9L},1}};\n\
    \    auto q=disk_union_measure(c);\n    assert(near(q.area,26*pi)&&near(q.perimeter,16*pi));\n\
    \    std::vector<Circle> chain;\n    for(int k=0;k<200;++k)chain.push_back({{10000.L+k,0},0.75L});\n\
    \    q=disk_union_measure(chain);\n    auto a=std::acos(2.L/3),r=0.75L;\n    assert(near(q.area,200*pi*r*r-199*r*r*(2*a-std::sin(2*a))));\n\
    \    assert(near(q.perimeter,200*2*pi*r-199*4*r*a));\n}\n\nstatic void spheres(std::mt19937&\
    \ rng){\n    using namespace geo3d;\n    using Kind=SphereIntersectionKind;\n\
    \    for(int z=0;z<4900;++z){\n        long double r=rng()%41,s=rng()%41,d=rng()%82;\n\
    \        Sphere a{{17,-4,8},r},b{{17+d,-4,8},s};\n        auto out=intersect_spheres(a,b);\n\
    \        if(!d){\n            assert(out.kind==(r!=s?Kind::none:r==0?Kind::point:Kind::coincident));\n\
    \        }else if(d>r+s||d<std::abs(r-s)){\n            assert(out.kind==Kind::none);\n\
    \        }else if(d==r+s||d==std::abs(r-s)){\n            assert(out.kind==Kind::point);\n\
    \            assert(near(norm(out.center-a.center),r)&&near(norm(out.center-b.center),s));\n\
    \        }else {\n            assert(out.kind==Kind::circle&&near(norm(out.normal),1)&&out.radius>0);\n\
    \            Vec q=out.center+Vec{0,out.radius,0};\n            assert(near(norm(q-a.center),r)&&near(norm(q-b.center),s));\n\
    \        }\n        auto offset=static_cast<int>(rng()%101)-50;\n        auto\
    \ plane=intersect_sphere_plane(a,{{0,-4.L+offset,1},{0,19,0}});\n        auto\
    \ line=intersect_sphere_line(a,{{0,-4.L+offset,8},{3,0,0}});\n        if(std::abs(offset)>r)assert(plane.kind==Kind::none&&line.kind==Kind::none);\n\
    \        else if(std::abs(offset)==r)assert(plane.kind==Kind::point&&line.kind==Kind::point);\n\
    \        else{\n            assert(plane.kind==Kind::circle&&line.kind==Kind::two_points);\n\
    \            for(auto p:line.points)assert(near(norm(p-a.center),r)&&p.y==-4+offset&&p.z==8);\n\
    \            assert(near(plane.radius*plane.radius,r*r-offset*offset));\n    \
    \    }\n    }\n    auto near_concentric=intersect_spheres({{0,0,0},1e12L},{{1e-12L,0,0},1e12L});\n\
    \    assert(near_concentric.kind==Kind::circle&&near(near_concentric.radius,1e12L));\n\
    }\n\nstatic bool independent_visibility(const std::vector<IntPoint>& p,IntPoint\
    \ a,IntPoint b){\n    std::vector<IntPoint> critical{a,b},doubled;\n    for(std::size_t\
    \ i=0;i<p.size();++i){\n        auto x=p[i],y=p[(i+1)%p.size()];\n        if(segment_relation(a,b,x,y)==SegmentRelation::proper_cross)return\
    \ false;\n        if(on_segment(a,b,x))critical.push_back(x);\n        doubled.push_back({2*x.x,2*x.y});\n\
    \    }\n    std::sort(critical.begin(),critical.end());\n    for(std::size_t i=1;i<critical.size();++i){\n\
    \        auto x=critical[i-1],y=critical[i];\n        if(polygon_location(doubled,{x.x+y.x,x.y+y.y})==PolygonLocation::outside)return\
    \ false;\n    }\n    return true;\n}\nstatic long double visibility_oracle(const\
    \ std::vector<IntPoint>& p,IntPoint a,IntPoint b){\n    auto q=p;\n    q.push_back(a);q.push_back(b);\n\
    \    auto n=q.size();\n    const auto inf=std::numeric_limits<long double>::infinity();\n\
    \    std::vector<std::vector<long double>> d(n,std::vector<long double>(n,inf));\n\
    \    for(std::size_t i=0;i<n;++i)for(std::size_t j=0;j<=i;++j)if(independent_visibility(p,q[i],q[j])){\n\
    \        auto v=std::hypot(static_cast<long double>(q[i].x-q[j].x),static_cast<long\
    \ double>(q[i].y-q[j].y));\n        d[i][j]=d[j][i]=v;\n    }\n    for(std::size_t\
    \ k=0;k<n;++k)for(std::size_t i=0;i<n;++i)for(std::size_t j=0;j<n;++j)\n     \
    \   d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n    return d[n-2][n-1];\n}\n\n\
    static void paths(std::mt19937& rng){\n    for(int rep=0;rep<3600;++rep){\n  \
    \      int n=2+rng()%8;\n        std::vector<IntPoint> p;\n        for(int i=0;i<n;++i)p.push_back({3*i,-1-int(rng()%8)});\n\
    \        for(int i=n;i--;)p.push_back({3*i,1+int(rng()%8)});\n        if(rng()%2)std::reverse(p.begin(),p.end());\n\
    \        auto sample=[&](){\n            if(rng()%3==0)return p[rng()%p.size()];\n\
    \            while(true){\n                IntPoint q{int(rng()%(3*(n-1)+1)),int(rng()%19)-9};\n\
    \                if(polygon_location(p,q)!=PolygonLocation::outside)return q;\n\
    \            }\n        };\n        auto s=sample(),t=sample();\n        auto\
    \ q=shortest_path_in_simple_polygon(p,s,t);\n        assert(q&&q->points.front()==s&&q->points.back()==t);\n\
    \        assert(near(q->length,visibility_oracle(p,s,t)));\n        for(std::size_t\
    \ i=1;i<q->points.size();++i)\n            assert(independent_visibility(p,q->points[i-1],q->points[i]));\n\
    \    }\n    const std::vector<IntPoint> shape{{0,0},{8,0},{8,2},{2,2},{2,8},{0,8}};\n\
    \    auto q=shortest_path_in_simple_polygon(shape,{7,1},{1,7});\n    assert(q&&q->points.size()==3&&(q->points[1]==IntPoint{2,2})&&near(q->length,2*std::sqrt(26.L)));\n\
    \    assert(!shortest_path_in_simple_polygon(shape,{7,1},{7,7}));\n}\n\nstatic\
    \ void sphere_polygons(std::mt19937& rng){\n    using namespace geo3d;\n    using\
    \ spherical::spherical_polygon_measure;\n    const std::vector<Vec> octant{{1,0,0},{0,1,0},{0,0,1}};\n\
    \    auto basic=spherical_polygon_measure(octant,{1,1,1});\n    assert(near(basic.signed_area_steradians,pi/2)&&near(basic.angular_perimeter,3*pi/2));\n\
    \    for(int z=0;z<3500;++z){\n        int n=3+rng()%30;\n        long double\
    \ latitude=(1+rng()%120)/100.L,r=std::cos(latitude),h=std::sin(latitude);\n  \
    \      std::vector<Vec> p;\n        for(int j=0;j<n;++j){\n            auto angle=2*pi*j/n;\n\
    \            p.push_back({r*std::cos(angle),r*std::sin(angle),h});\n        }\n\
    \        long double ref=-(n-2)*pi,per=0;\n        for(int i=0;i<n;++i){\n   \
    \         auto a=p[(i+n-1)%n],b=p[i],c=p[(i+1)%n];\n            auto u=a-b*dot(a,b),v=c-b*dot(c,b);\n\
    \            ref+=std::atan2(norm(cross(u,v)),dot(u,v));\n            per+=std::atan2(norm(cross(b,c)),dot(b,c));\n\
    \        }\n        for(auto& q:p)q=q*static_cast<long double>(1+rng()%9);\n \
    \       auto q=spherical_polygon_measure(p,{0,0,1});\n        assert(near(q.signed_area_steradians,ref)&&near(q.angular_perimeter,per));\n\
    \        std::reverse(p.begin(),p.end());\n        q=spherical_polygon_measure(p,{0,0,1});\n\
    \        assert(near(q.signed_area_steradians,-ref)&&near(q.angular_perimeter,per));\n\
    \    }\n}\n\nint main(){\n    std::mt19937 rng(316097);\n    disks(rng);spheres(rng);paths(rng);sphere_polygons(rng);\n\
    }\n"
  code: "#include \"../daily/geometry/DiskUnionMeasure.hpp\"\n#include \"../daily/geometry/PolygonVisibilityPath.hpp\"\
    \n#include \"../daily/geometry/SphereIntersections.hpp\"\n#include \"../daily/geometry/SphericalPolygonMeasure.hpp\"\
    \n\n#include <algorithm>\n#include <cassert>\n#include <cmath>\n#include <limits>\n\
    #include <numbers>\n#include <random>\n#include <vector>\n\nusing namespace eez::daily;\n\
    \nstatic bool near(long double a,long double b,long double eps=1e-9L){\n    return\
    \ std::abs(a-b)<=eps*std::max({1.L,std::abs(a),std::abs(b)});\n}\nstatic constexpr\
    \ auto pi=std::numbers::pi_v<long double>;\n\nstatic void disks(std::mt19937&\
    \ rng){\n    for(int z=0;z<5800;++z){\n        long double x=(rng()%361)/5.L,r=(1+rng()%64)/4.L,s=(1+rng()%64)/4.L;\n\
    \        long double area=pi*(r*r+s*s),per=2*pi*(r+s);\n        if(x<=std::abs(r-s)){area=pi*std::max(r,s)*std::max(r,s);per=2*pi*std::max(r,s);}\n\
    \        else if(x<r+s){\n            const auto a=std::acos((r*r+x*x-s*s)/(2*r*x)),b=std::acos((s*s+x*x-r*r)/(2*s*x));\n\
    \            area-=r*r*(a-std::sin(2*a)/2)+s*s*(b-std::sin(2*b)/2);\n        \
    \    per-=2*(r*a+s*b);\n        }\n        const auto shift=1e6L;\n        std::vector<Circle>\
    \ c{{{shift,shift-1},r},{{shift+x,shift-1},s}};\n        if(rng()%2)std::reverse(c.begin(),c.end());\n\
    \        auto q=disk_union_measure(c);\n        assert(near(q.area,area)&&near(q.perimeter,per));\n\
    \    }\n    const std::vector<Circle> c{{{-1e9L,0},3},{{1e9L,1e9L},4},{{0,-1e9L},1},{{0,-1e9L},1}};\n\
    \    auto q=disk_union_measure(c);\n    assert(near(q.area,26*pi)&&near(q.perimeter,16*pi));\n\
    \    std::vector<Circle> chain;\n    for(int k=0;k<200;++k)chain.push_back({{10000.L+k,0},0.75L});\n\
    \    q=disk_union_measure(chain);\n    auto a=std::acos(2.L/3),r=0.75L;\n    assert(near(q.area,200*pi*r*r-199*r*r*(2*a-std::sin(2*a))));\n\
    \    assert(near(q.perimeter,200*2*pi*r-199*4*r*a));\n}\n\nstatic void spheres(std::mt19937&\
    \ rng){\n    using namespace geo3d;\n    using Kind=SphereIntersectionKind;\n\
    \    for(int z=0;z<4900;++z){\n        long double r=rng()%41,s=rng()%41,d=rng()%82;\n\
    \        Sphere a{{17,-4,8},r},b{{17+d,-4,8},s};\n        auto out=intersect_spheres(a,b);\n\
    \        if(!d){\n            assert(out.kind==(r!=s?Kind::none:r==0?Kind::point:Kind::coincident));\n\
    \        }else if(d>r+s||d<std::abs(r-s)){\n            assert(out.kind==Kind::none);\n\
    \        }else if(d==r+s||d==std::abs(r-s)){\n            assert(out.kind==Kind::point);\n\
    \            assert(near(norm(out.center-a.center),r)&&near(norm(out.center-b.center),s));\n\
    \        }else {\n            assert(out.kind==Kind::circle&&near(norm(out.normal),1)&&out.radius>0);\n\
    \            Vec q=out.center+Vec{0,out.radius,0};\n            assert(near(norm(q-a.center),r)&&near(norm(q-b.center),s));\n\
    \        }\n        auto offset=static_cast<int>(rng()%101)-50;\n        auto\
    \ plane=intersect_sphere_plane(a,{{0,-4.L+offset,1},{0,19,0}});\n        auto\
    \ line=intersect_sphere_line(a,{{0,-4.L+offset,8},{3,0,0}});\n        if(std::abs(offset)>r)assert(plane.kind==Kind::none&&line.kind==Kind::none);\n\
    \        else if(std::abs(offset)==r)assert(plane.kind==Kind::point&&line.kind==Kind::point);\n\
    \        else{\n            assert(plane.kind==Kind::circle&&line.kind==Kind::two_points);\n\
    \            for(auto p:line.points)assert(near(norm(p-a.center),r)&&p.y==-4+offset&&p.z==8);\n\
    \            assert(near(plane.radius*plane.radius,r*r-offset*offset));\n    \
    \    }\n    }\n    auto near_concentric=intersect_spheres({{0,0,0},1e12L},{{1e-12L,0,0},1e12L});\n\
    \    assert(near_concentric.kind==Kind::circle&&near(near_concentric.radius,1e12L));\n\
    }\n\nstatic bool independent_visibility(const std::vector<IntPoint>& p,IntPoint\
    \ a,IntPoint b){\n    std::vector<IntPoint> critical{a,b},doubled;\n    for(std::size_t\
    \ i=0;i<p.size();++i){\n        auto x=p[i],y=p[(i+1)%p.size()];\n        if(segment_relation(a,b,x,y)==SegmentRelation::proper_cross)return\
    \ false;\n        if(on_segment(a,b,x))critical.push_back(x);\n        doubled.push_back({2*x.x,2*x.y});\n\
    \    }\n    std::sort(critical.begin(),critical.end());\n    for(std::size_t i=1;i<critical.size();++i){\n\
    \        auto x=critical[i-1],y=critical[i];\n        if(polygon_location(doubled,{x.x+y.x,x.y+y.y})==PolygonLocation::outside)return\
    \ false;\n    }\n    return true;\n}\nstatic long double visibility_oracle(const\
    \ std::vector<IntPoint>& p,IntPoint a,IntPoint b){\n    auto q=p;\n    q.push_back(a);q.push_back(b);\n\
    \    auto n=q.size();\n    const auto inf=std::numeric_limits<long double>::infinity();\n\
    \    std::vector<std::vector<long double>> d(n,std::vector<long double>(n,inf));\n\
    \    for(std::size_t i=0;i<n;++i)for(std::size_t j=0;j<=i;++j)if(independent_visibility(p,q[i],q[j])){\n\
    \        auto v=std::hypot(static_cast<long double>(q[i].x-q[j].x),static_cast<long\
    \ double>(q[i].y-q[j].y));\n        d[i][j]=d[j][i]=v;\n    }\n    for(std::size_t\
    \ k=0;k<n;++k)for(std::size_t i=0;i<n;++i)for(std::size_t j=0;j<n;++j)\n     \
    \   d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n    return d[n-2][n-1];\n}\n\n\
    static void paths(std::mt19937& rng){\n    for(int rep=0;rep<3600;++rep){\n  \
    \      int n=2+rng()%8;\n        std::vector<IntPoint> p;\n        for(int i=0;i<n;++i)p.push_back({3*i,-1-int(rng()%8)});\n\
    \        for(int i=n;i--;)p.push_back({3*i,1+int(rng()%8)});\n        if(rng()%2)std::reverse(p.begin(),p.end());\n\
    \        auto sample=[&](){\n            if(rng()%3==0)return p[rng()%p.size()];\n\
    \            while(true){\n                IntPoint q{int(rng()%(3*(n-1)+1)),int(rng()%19)-9};\n\
    \                if(polygon_location(p,q)!=PolygonLocation::outside)return q;\n\
    \            }\n        };\n        auto s=sample(),t=sample();\n        auto\
    \ q=shortest_path_in_simple_polygon(p,s,t);\n        assert(q&&q->points.front()==s&&q->points.back()==t);\n\
    \        assert(near(q->length,visibility_oracle(p,s,t)));\n        for(std::size_t\
    \ i=1;i<q->points.size();++i)\n            assert(independent_visibility(p,q->points[i-1],q->points[i]));\n\
    \    }\n    const std::vector<IntPoint> shape{{0,0},{8,0},{8,2},{2,2},{2,8},{0,8}};\n\
    \    auto q=shortest_path_in_simple_polygon(shape,{7,1},{1,7});\n    assert(q&&q->points.size()==3&&(q->points[1]==IntPoint{2,2})&&near(q->length,2*std::sqrt(26.L)));\n\
    \    assert(!shortest_path_in_simple_polygon(shape,{7,1},{7,7}));\n}\n\nstatic\
    \ void sphere_polygons(std::mt19937& rng){\n    using namespace geo3d;\n    using\
    \ spherical::spherical_polygon_measure;\n    const std::vector<Vec> octant{{1,0,0},{0,1,0},{0,0,1}};\n\
    \    auto basic=spherical_polygon_measure(octant,{1,1,1});\n    assert(near(basic.signed_area_steradians,pi/2)&&near(basic.angular_perimeter,3*pi/2));\n\
    \    for(int z=0;z<3500;++z){\n        int n=3+rng()%30;\n        long double\
    \ latitude=(1+rng()%120)/100.L,r=std::cos(latitude),h=std::sin(latitude);\n  \
    \      std::vector<Vec> p;\n        for(int j=0;j<n;++j){\n            auto angle=2*pi*j/n;\n\
    \            p.push_back({r*std::cos(angle),r*std::sin(angle),h});\n        }\n\
    \        long double ref=-(n-2)*pi,per=0;\n        for(int i=0;i<n;++i){\n   \
    \         auto a=p[(i+n-1)%n],b=p[i],c=p[(i+1)%n];\n            auto u=a-b*dot(a,b),v=c-b*dot(c,b);\n\
    \            ref+=std::atan2(norm(cross(u,v)),dot(u,v));\n            per+=std::atan2(norm(cross(b,c)),dot(b,c));\n\
    \        }\n        for(auto& q:p)q=q*static_cast<long double>(1+rng()%9);\n \
    \       auto q=spherical_polygon_measure(p,{0,0,1});\n        assert(near(q.signed_area_steradians,ref)&&near(q.angular_perimeter,per));\n\
    \        std::reverse(p.begin(),p.end());\n        q=spherical_polygon_measure(p,{0,0,1});\n\
    \        assert(near(q.signed_area_steradians,-ref)&&near(q.angular_perimeter,per));\n\
    \    }\n}\n\nint main(){\n    std::mt19937 rng(316097);\n    disks(rng);spheres(rng);paths(rng);sphere_polygons(rng);\n\
    }\n"
  dependsOn:
  - daily/geometry/DiskUnionMeasure.hpp
  - daily/geometry/CircleIntersection.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/geometry/PolygonVisibilityPath.hpp
  - daily/geometry/SimplePolygon.hpp
  - daily/geometry/IntegerGeometry.hpp
  - daily/geometry/SphereIntersections.hpp
  - daily/geometry/Geometry3D.hpp
  - daily/geometry/SphericalPolygonMeasure.hpp
  isVerificationFile: false
  path: tests/daily_solid_and_visibility.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_solid_and_visibility.cpp
layout: document
redirect_from:
- /library/tests/daily_solid_and_visibility.cpp
- /library/tests/daily_solid_and_visibility.cpp.html
title: tests/daily_solid_and_visibility.cpp
---
