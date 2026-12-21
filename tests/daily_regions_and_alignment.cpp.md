---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/HalfPlanePolygon.hpp
    title: "\u6574\u6570\u534A\u5E73\u9762\u3068\u7BB1\u306E\u5171\u901A\u90E8\u5206\
      \u306E\u9802\u70B9\u5217"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/LargestInscribedDisk.hpp
    title: "\u5358\u7D14\u591A\u89D2\u5F62\u5185\u306B\u53CE\u307E\u308B\u6700\u5927\
      \u5186\u677F\u306E\u8FD1\u4F3C"
  - icon: ':warning:'
    path: daily/geometry/MonotonePolygonIndex.hpp
    title: "x\u5358\u8ABF\u306A\u51F9\u591A\u89D2\u5F62\u306E\u70B9\u5305\u542B\u3092\
      \u4E8C\u5206\u63A2\u7D22"
  - icon: ':warning:'
    path: daily/geometry/PlanarProjection.hpp
    title: "\u76F4\u7DDA\u30FB\u7DDA\u5206\u3078\u306E\u5C04\u5F71\u3068\u8DDD\u96E2"
  - icon: ':warning:'
    path: daily/geometry/PlanarRigidAlignment.hpp
    title: "\u5BFE\u5FDC\u70B9\u306E\u5E73\u9762\u525B\u4F53\u5909\u63DB\u3092\u6700\
      \u5C0F\u4E8C\u4E57\u3067\u63A8\u5B9A"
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
  bundledCode: "#line 2 \"daily/geometry/HalfPlanePolygon.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/HalfPlanePolygon.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <deque>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct HalfPlaneBound {std::int64_t a,b,c;}; // ax+by <= c\nstruct HalfPlaneBox\
    \ {std::int64_t xl,xr,yl,yr;};\nstruct HalfPlaneVertex {\n    std::int64_t x,y,denominator;\n\
    \    friend bool operator==(const HalfPlaneVertex&,const HalfPlaneVertex&)=default;\n\
    };\n\n// Exact intersection of closed half-planes clipped to a box. Lower dimensions\
    \ return empty.\ninline std::vector<HalfPlaneVertex> half_plane_polygon(\n   \
    \ HalfPlaneBox box,std::span<const HalfPlaneBound> inequalities){\n    using I=std::int64_t;\n\
    \    const auto valid=[](I x){return -1'000'000<=x&&x<=1'000'000;};\n    if(!valid(box.xl)||!valid(box.xr)||!valid(box.yl)||!valid(box.yr)||\n\
    \       box.xl>=box.xr||box.yl>=box.yr)throw std::invalid_argument(\"invalid half-plane\
    \ box\");\n    std::vector<HalfPlaneBound> h{{1,0,box.xr},{-1,0,-box.xl},{0,1,box.yr},{0,-1,-box.yl}};\n\
    \    for(auto v:inequalities){\n        if(!valid(v.a)||!valid(v.b)||!valid(v.c)||(!v.a&&!v.b))\n\
    \            throw std::invalid_argument(\"invalid half-plane\");\n        h.push_back(v);\n\
    \    }\n    const auto half=[](HalfPlaneBound v){return v.b<0||(!v.b&&v.a<0);};\n\
    \    const auto det=[](HalfPlaneBound x,HalfPlaneBound y){return x.a*y.b-x.b*y.a;};\n\
    \    std::sort(h.begin(),h.end(),[&](auto x,auto y){\n        if(half(x)!=half(y))return\
    \ half(x)<half(y);\n        auto d=det(x,y);\n        if(d)return d>0;\n     \
    \   return x.c*std::gcd(y.a,y.b)<y.c*std::gcd(x.a,x.b);\n    });\n    const auto\
    \ intersection=[&](HalfPlaneBound x,HalfPlaneBound y){\n        auto d=det(x,y),a=x.c*y.b-x.b*y.c,b=x.a*y.c-x.c*y.a;\n\
    \        if(d<0){d=-d;a=-a;b=-b;}\n        return HalfPlaneVertex{a,b,d};\n  \
    \  };\n    const auto outside=[&](HalfPlaneBound a,HalfPlaneBound b,HalfPlaneBound\
    \ c){\n        auto p=intersection(a,b);\n        return c.a*p.x+c.b*p.y>c.c*p.denominator;\n\
    \    };\n    std::deque<HalfPlaneBound> q;\n    bool have_prev=false;\n    HalfPlaneBound\
    \ prev{};\n    for(auto a:h){\n        if(have_prev&&half(prev)==half(a)&&det(prev,a)==0)continue;\n\
    \        prev=a;have_prev=true;\n        while(q.size()>1&&outside(q[q.size()-2],q.back(),a))q.pop_back();\n\
    \        while(q.size()>1&&outside(q[0],q[1],a))q.pop_front();\n        if(!q.empty()&&det(q.back(),a)==0)return\
    \ {};\n        q.push_back(a);\n    }\n    while(q.size()>2&&outside(q[q.size()-2],q.back(),q.front()))q.pop_back();\n\
    \    while(q.size()>2&&outside(q[0],q[1],q.back()))q.pop_front();\n    if(q.size()<3||det(q.back(),q.front())==0)return\
    \ {};\n    std::vector<HalfPlaneVertex> p;\n    for(std::size_t i=0;i<q.size();++i){\n\
    \        auto a=intersection(q[i],q[(i+1)%q.size()]);\n        auto g=std::gcd(std::gcd(a.x,a.y),a.denominator);\n\
    \        a.x/=g;a.y/=g;a.denominator/=g;\n        if(p.empty()||p.back()!=a)p.push_back(a);\n\
    \    }\n    if(p.size()>1&&p.front()==p.back())p.pop_back();\n    if(p.size()<3)return\
    \ {};\n    return p;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/LargestInscribedDisk.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/LargestInscribedDisk.hpp.html\n\
    #line 2 \"daily/geometry/PlanarProjection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PlanarProjection.hpp.html\n\
    #line 4 \"daily/geometry/PlanarProjection.hpp\"\n#include <complex>\n#line 6 \"\
    daily/geometry/PlanarProjection.hpp\"\n\nnamespace eez::daily::planar {\n\nusing\
    \ Point = std::complex<long double>;\ninline long double dot(Point a, Point b)\
    \ {\n    return a.real() * b.real() + a.imag() * b.imag();\n}\ninline long double\
    \ cross(Point a, Point b) {\n    return a.real() * b.imag() - a.imag() * b.real();\n\
    }\ninline Point unit_vector(Point a) {\n    auto len = std::abs(a);\n    if (len\
    \ == 0) throw std::invalid_argument(\"zero planar direction\");\n    return a\
    \ / len;\n}\ninline Point project_line(Point p, Point a, Point b) {\n    const\
    \ auto u = unit_vector(b - a);\n    return a + dot(p - a, u) * u;\n}\ninline Point\
    \ project_segment(Point p, Point a, Point b) {\n    const auto d = b - a;\n  \
    \  const auto len = std::abs(d);\n    if (len == 0) return a;\n    const auto\
    \ u = d / len;\n    const auto t = dot(p - a, u);\n    return t <= 0 ? a : t >=\
    \ len ? b : a + t * u;\n}\ninline Point reflect_line(Point p, Point a, Point b)\
    \ {\n    auto foot = project_line(p, a, b);\n    return foot + (foot - p);\n}\n\
    inline long double distance_line(Point p, Point a, Point b) {\n    return std::abs(cross(unit_vector(b\
    \ - a), p - a));\n}\ninline long double distance_segment(Point p, Point a, Point\
    \ b) {\n    return std::abs(p - project_segment(p, a, b));\n}\n\n} // namespace\
    \ eez::daily::planar\n#line 5 \"daily/geometry/LargestInscribedDisk.hpp\"\n#include\
    \ <cmath>\n#include <cstddef>\n#line 8 \"daily/geometry/LargestInscribedDisk.hpp\"\
    \n#include <queue>\n#line 11 \"daily/geometry/LargestInscribedDisk.hpp\"\n\nnamespace\
    \ eez::daily::planar {\n\nstruct InscribedDiskEstimate {\n    Point center;\n\
    \    long double radius,upper_estimate;\n    std::size_t evaluated_cells;\n  \
    \  bool converged;\n};\n\ninline InscribedDiskEstimate largest_inscribed_disk(std::span<const\
    \ Point> polygon,\n    long double radius_gap,std::size_t max_cells=100'000){\n\
    \    if(polygon.size()<3||!std::isfinite(radius_gap)||radius_gap<=0||!max_cells)\n\
    \        throw std::invalid_argument(\"invalid inscribed disk arguments\");\n\
    \    long double minx=1e12L,miny=1e12L,maxx=-1e12L,maxy=-1e12L;\n    for(auto\
    \ p:polygon){\n        auto x=p.real(),y=p.imag();\n        if(!(std::abs(x)<=1e12L&&std::abs(y)<=1e12L))throw\
    \ std::invalid_argument(\"invalid polygon vertex\");\n        minx=std::min(minx,x);maxx=std::max(maxx,x);\n\
    \        miny=std::min(miny,y);maxy=std::max(maxy,y);\n    }\n    if(minx==maxx||miny==maxy)throw\
    \ std::invalid_argument(\"degenerate inscribed polygon\");\n    const auto signed_distance=[&](Point\
    \ p){\n        long double d=4e12L;bool inside=false;\n        auto a=polygon.back();\n\
    \        for(auto b:polygon){\n            d=std::min(d,distance_segment(p,a,b));\n\
    \            auto u=a,v=b;\n            if(u.imag()>v.imag())std::swap(u,v);\n\
    \            if(u.imag()<=p.imag()&&p.imag()<v.imag()&&cross(v-u,p-u)>0)inside=!inside;\n\
    \            a=b;\n        }\n        return inside?d:-d;\n    };\n    struct\
    \ Cell{long double l,r,b,t,upper;};\n    std::priority_queue<Cell,std::vector<Cell>,decltype([](Cell\
    \ a,Cell b){return a.upper<b.upper;})> q;\n    InscribedDiskEstimate out{polygon.front(),0,0,0,false};\n\
    \    const auto eval=[&](long double l,long double r,long double b,long double\
    \ t){\n        auto x=std::midpoint(l,r),y=std::midpoint(b,t);\n        const\
    \ Point p(x,y);\n        const auto d=signed_distance(p);\n        if(d>out.radius){out.radius=d;out.center=p;}\n\
    \        // Distances to both edges protect the bound if midpoint rounds to one\
    \ side.\n        const auto dx=std::max(x-l,r-x),dy=std::max(y-b,t-y);\n     \
    \   ++out.evaluated_cells;\n        q.push({l,r,b,t,d+std::hypot(dx,dy)});\n \
    \   };\n    eval(minx,maxx,miny,maxy);\n    while(!q.empty()&&q.top().upper-out.radius>radius_gap&&max_cells-out.evaluated_cells>=2){\n\
    \        auto top=q.top();\n        auto [l,r,b,t,u]=top;\n        (void)u;\n\
    \        auto x=std::midpoint(l,r),y=std::midpoint(b,t);\n        const bool can_x=l<x&&x<r,can_y=b<y&&y<t;\n\
    \        if(!can_x&&!can_y)break;\n        q.pop();\n        if(can_x&&(!can_y||r-l>=t-b)){eval(l,x,b,t);eval(x,r,b,t);}\n\
    \        else{eval(l,r,b,y);eval(l,r,y,t);}\n    }\n    out.upper_estimate=q.empty()?out.radius:std::max(out.radius,q.top().upper);\n\
    \    out.converged=out.upper_estimate-out.radius<=radius_gap;\n    return out;\n\
    }\n\n} // namespace eez::daily::planar\n#line 2 \"daily/geometry/MonotonePolygonIndex.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/MonotonePolygonIndex.hpp.html\n\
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
    #line 6 \"daily/geometry/SimplePolygon.hpp\"\n#include <limits>\n#line 9 \"daily/geometry/SimplePolygon.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\n\ninline std::int64_t signed_area_twice(std::span<const\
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
    }\n\n} // namespace eez::daily\n#line 9 \"daily/geometry/MonotonePolygonIndex.hpp\"\
    \n\nnamespace eez::daily {\n\nclass MonotonePolygonIndex {\n    std::vector<IntPoint>\
    \ lower_,upper_;\n\n    static int relative(const std::vector<IntPoint>& chain,IntPoint\
    \ q){\n        const auto it=std::lower_bound(chain.begin(),chain.end(),q.x,[](IntPoint\
    \ p,auto x){return p.x<x;});\n        if(it->x==q.x){\n            auto last=std::upper_bound(it,chain.end(),q.x,[](auto\
    \ x,IntPoint p){return x<p.x;})-1;\n            if(q.y<std::min(it->y,last->y))return\
    \ -1;\n            if(q.y>std::max(it->y,last->y))return 1;\n            return\
    \ 0;\n        }\n        return orientation(*(it-1),*it,q);\n    }\npublic:\n\
    \    // Simple x-monotone polygon, with vertical edges allowed on either chain.\n\
    \    explicit MonotonePolygonIndex(std::span<const IntPoint> polygon){\n     \
    \   auto n=polygon.size();\n        if(n<3)throw std::invalid_argument(\"too few\
    \ monotone polygon vertices\");\n        auto area=signed_area_twice(polygon);\n\
    \        if(area==0)throw std::invalid_argument(\"zero monotone polygon area\"\
    );\n        const auto l=static_cast<std::size_t>(std::min_element(polygon.begin(),polygon.end())-polygon.begin());\n\
    \        auto r=l;\n        for(std::size_t i=0;i<n;++i)\n            if(polygon[i].x>polygon[r].x||(polygon[i].x==polygon[r].x&&polygon[i].y<polygon[r].y))r=i;\n\
    \        const auto build=[&](std::vector<IntPoint>& a,bool forward){\n      \
    \      auto i=l;\n            a.push_back(polygon[i]);\n            while(i!=r){\n\
    \                i=forward?(i+1)%n:i?i-1:n-1;\n                if(a.back().x>polygon[i].x||a.back()==polygon[i])\n\
    \                    throw std::invalid_argument(\"polygon chains must advance\
    \ in x\");\n                a.push_back(polygon[i]);\n            }\n        };\n\
    \        build(lower_,area>0);build(upper_,area<0);\n    }\n    PolygonLocation\
    \ locate(IntPoint q)const{\n        if(q.x<lower_.front().x||q.x>lower_.back().x)return\
    \ PolygonLocation::outside;\n        auto l=relative(lower_,q),u=relative(upper_,q);\n\
    \        if(l<0||u>0)return PolygonLocation::outside;\n        if(l==0||u==0)return\
    \ PolygonLocation::boundary;\n        return PolygonLocation::inside;\n    }\n\
    };\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/PlanarRigidAlignment.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/PlanarRigidAlignment.hpp.html\n\
    #line 9 \"daily/geometry/PlanarRigidAlignment.hpp\"\n\nnamespace eez::daily::planar\
    \ {\n\nstruct PlanarAlignmentPair {Point source,target;long double weight=1;};\n\
    struct PlanarRigidTransform {\n    Point unit_rotation, translation;\n    bool\
    \ reflected;\n    long double weighted_squared_error;\n    Point apply(Point p)const{return\
    \ unit_rotation*(reflected?std::conj(p):p)+translation;}\n};\n\ninline PlanarRigidTransform\
    \ planar_rigid_alignment(std::span<const PlanarAlignmentPair> pairs,\n       \
    \                                            bool allow_reflection=false){\n \
    \   long double total=0;\n    Point p{},q{},anchor_p{},anchor_q{};\n    for(const\
    \ auto& [a,b,w]:pairs){\n        const auto valid=[](Point x){return std::abs(x.real())<=1e12L&&std::abs(x.imag())<=1e12L;};\n\
    \        if(!valid(a)||!valid(b)||!(0<=w&&w<=1e12L))throw std::invalid_argument(\"\
    invalid alignment data\");\n        if(w==0)continue;\n        if(total==0){anchor_p=a;anchor_q=b;}\n\
    \        total+=w;\n        p+=(a-anchor_p)*w;q+=(b-anchor_q)*w;\n    }\n    if(total==0)return\
    \ {{1,0},{},false,0};\n    p/=total;q/=total;\n    Point direct{},mirror{};\n\
    \    for(const auto& [a,b,w]:pairs){\n        const auto x=(a-anchor_p)-p,y=(b-anchor_q)-q;\n\
    \        direct+=y*std::conj(x)*w;\n        if(allow_reflection)mirror+=y*x*w;\n\
    \    }\n    bool reflected=allow_reflection&&std::abs(mirror)>std::abs(direct);\n\
    \    const auto h=reflected?mirror:direct;\n    const auto r=h==Point{}?Point(1,0):h/std::abs(h);\n\
    \    const auto orient=[&](Point x){return reflected?std::conj(x):x;};\n    auto\
    \ t=(anchor_q+q)-r*orient(anchor_p+p);\n    long double err=0;\n    for(const\
    \ auto& [a,b,w]:pairs)\n        err+=w*std::norm(r*orient((a-anchor_p)-p)-((b-anchor_q)-q));\n\
    \    return {r,t,reflected,err};\n}\n\n} // namespace eez::daily::planar\n#line\
    \ 5 \"tests/daily_regions_and_alignment.cpp\"\n\n#line 7 \"tests/daily_regions_and_alignment.cpp\"\
    \n#include <cassert>\n#line 10 \"tests/daily_regions_and_alignment.cpp\"\n#include\
    \ <numbers>\n#line 12 \"tests/daily_regions_and_alignment.cpp\"\n#include <random>\n\
    #include <tuple>\n#line 15 \"tests/daily_regions_and_alignment.cpp\"\n\nusing\
    \ namespace eez::daily;\nusing namespace eez::daily::planar;\nusing I=std::int64_t;\n\
    \nstatic bool near(long double x,long double y,long double eps=1e-10L){\n    return\
    \ std::abs(x-y)<=eps*std::max({1.L,std::abs(x),std::abs(y)});\n}\n\nstatic std::vector<std::tuple<I,I,I>>\
    \ half_oracle(const std::vector<HalfPlaneBound>& raw,HalfPlaneBox box){\n    auto\
    \ h=raw;\n    h.insert(h.end(),{{1,0,box.xr},{-1,0,-box.xl},{0,1,box.yr},{0,-1,-box.yl}});\n\
    \    std::vector<std::tuple<I,I,I>> out;\n    for(std::size_t i=0;i<h.size();++i)for(std::size_t\
    \ j=0;j<i;++j){\n        auto [a,b,c]=h[i];auto [d,e,f]=h[j];\n        auto den=a*e-b*d,x=c*e-b*f,y=a*f-c*d;\n\
    \        if(!den)continue;\n        if(den<0){den=-den;x=-x;y=-y;}\n        bool\
    \ ok=true;\n        for(auto [a,b,c]:h)ok&=a*x+b*y<=c*den;\n        if(ok){auto\
    \ g=std::gcd(std::gcd(x,y),den);out.emplace_back(x/g,y/g,den/g);}\n    }\n   \
    \ std::sort(out.begin(),out.end());\n    out.erase(std::unique(out.begin(),out.end()),out.end());\n\
    \    if(out.size()<3)return {};\n    auto [x,y,d]=out[0];auto [u,v,e]=out[1];\n\
    \    bool interior=false;\n    for(auto [a,b,c]:out)interior|=(x*e-u*d)*(y*c-b*d)!=(y*e-v*d)*(x*c-a*d);\n\
    \    if(!interior)return {};\n    return out;\n}\n\nstatic void halfplanes(std::mt19937&\
    \ rng){\n    const HalfPlaneBox box{-16,16,-17,17};\n    for(int z=0;z<24'000;++z){\n\
    \        std::vector<HalfPlaneBound> p;\n        auto n=rng()%21;\n        while(p.size()<n){\n\
    \            int a=int(rng()%11)-5,b=int(rng()%11)-5,c=int(rng()%81)-40;\n   \
    \         if(!a&&!b)continue;\n            if(z%5==0)c=std::abs(c);\n        \
    \    if(z%9==0)c=c%5+2;\n            p.push_back({a,b,c});\n            if(rng()%11==0){p.push_back({2*a,2*b,2*c});}\n\
    \        }\n        auto q=half_plane_polygon(box,p);\n        std::vector<std::tuple<I,I,I>>\
    \ actual;\n        for(auto a:q)actual.emplace_back(a.x,a.y,a.denominator);\n\
    \        std::sort(actual.begin(),actual.end());\n        assert(half_oracle(p,box)==actual);\n\
    \    }\n    constexpr I b=1'000'000;\n    const HalfPlaneBox wide{-b,b,-b,b};\n\
    \    std::vector<HalfPlaneBound> h{{b,b-1,b},{-b,-b+1,-b}};\n    assert(half_plane_polygon(wide,h).empty());\n\
    \    h.pop_back();\n    auto q=half_plane_polygon(wide,h);\n    assert(q.size()>=3);\n\
    \    for(auto v:q)assert(b*v.x+(b-1)*v.y<=b*v.denominator);\n}\n\nstatic void\
    \ monotone(std::mt19937& rng){\n    for(int z=0;z<3400;++z){\n        int n=2+rng()%16;\n\
    \        std::vector<IntPoint> p;\n        int y=-2-int(rng()%10);\n        p.push_back({0,y});\n\
    \        for(int i=1;i<n;++i){\n            p.push_back({i,y});\n            if(i+1==n)break;\n\
    \            int next=-2-int(rng()%10);\n            if(y!=next){p.push_back({i,next});y=next;}\n\
    \        }\n        y=2+int(rng()%10);\n        p.push_back({n-1,y});\n      \
    \  for(int i=n-1;i-->0;){\n            p.push_back({i,y});\n            if(i==0)break;\n\
    \            int next=2+int(rng()%10);\n            if(y!=next){p.push_back({i,next});y=next;}\n\
    \        }\n        std::rotate(p.begin(),p.begin()+rng()%p.size(),p.end());\n\
    \        if(rng()%2)std::reverse(p.begin(),p.end());\n        MonotonePolygonIndex\
    \ index(p);\n        for(int x=-1;x<=n;++x)for(int y=-13;y<=13;++y)\n        \
    \    assert(index.locate({x,y})==polygon_location(p,{x,y}));\n        for(auto&\
    \ q:p){q.x*=2;q.y*=2;}\n        MonotonePolygonIndex doubled(p);\n        for(int\
    \ i=-1;i<=n*2;++i){\n            IntPoint q{i,int(rng()%71)-35};\n           \
    \ assert(doubled.locate(q)==polygon_location(p,q));\n        }\n    }\n}\n\nstatic\
    \ long double sampled_error(const std::vector<PlanarAlignmentPair>& p,Point r,bool\
    \ flip){\n    long double w=0;Point shift{};\n    for(auto [a,b,x]:p){shift+=(b-r*(flip?std::conj(a):a))*x;w+=x;}\n\
    \    if(w==0)return 0;\n    shift/=w;\n    long double f=0;\n    for(auto [a,b,x]:p)f+=x*std::norm(b-(r*(flip?std::conj(a):a)+shift));\n\
    \    return f;\n}\nstatic void alignment(std::mt19937& rng){\n    constexpr auto\
    \ pi=std::numbers::pi_v<long double>;\n    for(int rep=0;rep<4400;++rep){\n  \
    \      auto ang=2*pi*(rng()%2048)/2048;\n        Point r(std::cos(ang),std::sin(ang)),t(int(rng()%200)-100,int(rng()%200)-100);\n\
    \        bool flip=rng()%2;\n        std::vector<PlanarAlignmentPair> pairs(3+rng()%20);\n\
    \        for(auto& q:pairs){\n            Point a(int(rng()%201)-100,int(rng()%201)-100);\n\
    \            q={a,r*(flip?std::conj(a):a)+t,1.L+rng()%8};\n        }\n       \
    \ auto got=planar_rigid_alignment(pairs,true);\n        assert(got.weighted_squared_error<1e-14L);\n\
    \        for(auto [a,b,w]:pairs){(void)w;assert(std::abs(got.apply(a)-b)<1e-9L);}\n\
    \        if(rep%10)continue;\n        for(auto& q:pairs)q.target+=Point(int(rng()%17)-8,int(rng()%17)-8);\n\
    \        got=planar_rigid_alignment(pairs,true);\n        long double error=0;\n\
    \        for(auto [a,b,w]:pairs)error+=w*std::norm(got.apply(a)-b);\n        assert(near(error,got.weighted_squared_error));\n\
    \        for(int i=0;i<128;++i){\n            auto x=2*pi*i/128;\n           \
    \ auto u=Point(std::cos(x),std::sin(x));\n            for(bool f:{false,true})assert(error<=sampled_error(pairs,u,f)+1e-8L);\n\
    \        }\n    }\n    const std::vector<PlanarAlignmentPair> a{{{1e10L,1e10L},{1,0},0},{{1,2},{3,4},0}};\n\
    \    assert(planar_rigid_alignment(a).apply({4,5})==Point(4,5));\n}\n\nstatic\
    \ void inscribed(std::mt19937& rng){\n    for(int z=0;z<220;++z){\n        long\
    \ double a=2+rng()%31,b=2+rng()%32;\n        long double dx=int(rng()%101)-50,dy=int(rng()%101)-50;\n\
    \        auto angle=(rng()%3072)/512.L;\n        Point r(std::cos(angle),std::sin(angle)),t(dx,dy);\n\
    \        std::vector<Point> p{{0,0},{a,0},{a,b},{0,b}};\n        for(auto& q:p)q=q*r+t;\n\
    \        if(rng()%2)std::reverse(p.begin(),p.end());\n        auto got=largest_inscribed_disk(p,1e-2L,250000);\n\
    \        auto ref=std::min(a,b)/2;\n        assert(got.converged&&got.radius<=ref+1e-8L&&ref<=got.upper_estimate+1e-8L);\n\
    \        assert(ref-got.radius<=1.001e-2L);\n    }\n    const std::vector<Point>\
    \ shape{{0,0},{10,0},{10,2},{2,2},{2,10},{0,10}};\n    auto got=largest_inscribed_disk(shape,1e-7L);\n\
    \    const auto ref=2*(2-std::sqrt(2.L));\n    assert(got.converged&&got.radius<=ref+1e-8L&&ref<=got.upper_estimate+1e-8L);\n\
    \    auto coarse=largest_inscribed_disk(shape,1e-8L,1);\n    assert(!coarse.converged&&coarse.evaluated_cells==1&&coarse.radius<=ref&&ref<=coarse.upper_estimate);\n\
    }\nint main(){\n    std::mt19937 rng(836215);\n    halfplanes(rng);monotone(rng);alignment(rng);inscribed(rng);\n\
    }\n"
  code: "#include \"../daily/geometry/HalfPlanePolygon.hpp\"\n#include \"../daily/geometry/LargestInscribedDisk.hpp\"\
    \n#include \"../daily/geometry/MonotonePolygonIndex.hpp\"\n#include \"../daily/geometry/PlanarRigidAlignment.hpp\"\
    \n\n#include <algorithm>\n#include <cassert>\n#include <cmath>\n#include <cstdint>\n\
    #include <numbers>\n#include <numeric>\n#include <random>\n#include <tuple>\n\
    #include <vector>\n\nusing namespace eez::daily;\nusing namespace eez::daily::planar;\n\
    using I=std::int64_t;\n\nstatic bool near(long double x,long double y,long double\
    \ eps=1e-10L){\n    return std::abs(x-y)<=eps*std::max({1.L,std::abs(x),std::abs(y)});\n\
    }\n\nstatic std::vector<std::tuple<I,I,I>> half_oracle(const std::vector<HalfPlaneBound>&\
    \ raw,HalfPlaneBox box){\n    auto h=raw;\n    h.insert(h.end(),{{1,0,box.xr},{-1,0,-box.xl},{0,1,box.yr},{0,-1,-box.yl}});\n\
    \    std::vector<std::tuple<I,I,I>> out;\n    for(std::size_t i=0;i<h.size();++i)for(std::size_t\
    \ j=0;j<i;++j){\n        auto [a,b,c]=h[i];auto [d,e,f]=h[j];\n        auto den=a*e-b*d,x=c*e-b*f,y=a*f-c*d;\n\
    \        if(!den)continue;\n        if(den<0){den=-den;x=-x;y=-y;}\n        bool\
    \ ok=true;\n        for(auto [a,b,c]:h)ok&=a*x+b*y<=c*den;\n        if(ok){auto\
    \ g=std::gcd(std::gcd(x,y),den);out.emplace_back(x/g,y/g,den/g);}\n    }\n   \
    \ std::sort(out.begin(),out.end());\n    out.erase(std::unique(out.begin(),out.end()),out.end());\n\
    \    if(out.size()<3)return {};\n    auto [x,y,d]=out[0];auto [u,v,e]=out[1];\n\
    \    bool interior=false;\n    for(auto [a,b,c]:out)interior|=(x*e-u*d)*(y*c-b*d)!=(y*e-v*d)*(x*c-a*d);\n\
    \    if(!interior)return {};\n    return out;\n}\n\nstatic void halfplanes(std::mt19937&\
    \ rng){\n    const HalfPlaneBox box{-16,16,-17,17};\n    for(int z=0;z<24'000;++z){\n\
    \        std::vector<HalfPlaneBound> p;\n        auto n=rng()%21;\n        while(p.size()<n){\n\
    \            int a=int(rng()%11)-5,b=int(rng()%11)-5,c=int(rng()%81)-40;\n   \
    \         if(!a&&!b)continue;\n            if(z%5==0)c=std::abs(c);\n        \
    \    if(z%9==0)c=c%5+2;\n            p.push_back({a,b,c});\n            if(rng()%11==0){p.push_back({2*a,2*b,2*c});}\n\
    \        }\n        auto q=half_plane_polygon(box,p);\n        std::vector<std::tuple<I,I,I>>\
    \ actual;\n        for(auto a:q)actual.emplace_back(a.x,a.y,a.denominator);\n\
    \        std::sort(actual.begin(),actual.end());\n        assert(half_oracle(p,box)==actual);\n\
    \    }\n    constexpr I b=1'000'000;\n    const HalfPlaneBox wide{-b,b,-b,b};\n\
    \    std::vector<HalfPlaneBound> h{{b,b-1,b},{-b,-b+1,-b}};\n    assert(half_plane_polygon(wide,h).empty());\n\
    \    h.pop_back();\n    auto q=half_plane_polygon(wide,h);\n    assert(q.size()>=3);\n\
    \    for(auto v:q)assert(b*v.x+(b-1)*v.y<=b*v.denominator);\n}\n\nstatic void\
    \ monotone(std::mt19937& rng){\n    for(int z=0;z<3400;++z){\n        int n=2+rng()%16;\n\
    \        std::vector<IntPoint> p;\n        int y=-2-int(rng()%10);\n        p.push_back({0,y});\n\
    \        for(int i=1;i<n;++i){\n            p.push_back({i,y});\n            if(i+1==n)break;\n\
    \            int next=-2-int(rng()%10);\n            if(y!=next){p.push_back({i,next});y=next;}\n\
    \        }\n        y=2+int(rng()%10);\n        p.push_back({n-1,y});\n      \
    \  for(int i=n-1;i-->0;){\n            p.push_back({i,y});\n            if(i==0)break;\n\
    \            int next=2+int(rng()%10);\n            if(y!=next){p.push_back({i,next});y=next;}\n\
    \        }\n        std::rotate(p.begin(),p.begin()+rng()%p.size(),p.end());\n\
    \        if(rng()%2)std::reverse(p.begin(),p.end());\n        MonotonePolygonIndex\
    \ index(p);\n        for(int x=-1;x<=n;++x)for(int y=-13;y<=13;++y)\n        \
    \    assert(index.locate({x,y})==polygon_location(p,{x,y}));\n        for(auto&\
    \ q:p){q.x*=2;q.y*=2;}\n        MonotonePolygonIndex doubled(p);\n        for(int\
    \ i=-1;i<=n*2;++i){\n            IntPoint q{i,int(rng()%71)-35};\n           \
    \ assert(doubled.locate(q)==polygon_location(p,q));\n        }\n    }\n}\n\nstatic\
    \ long double sampled_error(const std::vector<PlanarAlignmentPair>& p,Point r,bool\
    \ flip){\n    long double w=0;Point shift{};\n    for(auto [a,b,x]:p){shift+=(b-r*(flip?std::conj(a):a))*x;w+=x;}\n\
    \    if(w==0)return 0;\n    shift/=w;\n    long double f=0;\n    for(auto [a,b,x]:p)f+=x*std::norm(b-(r*(flip?std::conj(a):a)+shift));\n\
    \    return f;\n}\nstatic void alignment(std::mt19937& rng){\n    constexpr auto\
    \ pi=std::numbers::pi_v<long double>;\n    for(int rep=0;rep<4400;++rep){\n  \
    \      auto ang=2*pi*(rng()%2048)/2048;\n        Point r(std::cos(ang),std::sin(ang)),t(int(rng()%200)-100,int(rng()%200)-100);\n\
    \        bool flip=rng()%2;\n        std::vector<PlanarAlignmentPair> pairs(3+rng()%20);\n\
    \        for(auto& q:pairs){\n            Point a(int(rng()%201)-100,int(rng()%201)-100);\n\
    \            q={a,r*(flip?std::conj(a):a)+t,1.L+rng()%8};\n        }\n       \
    \ auto got=planar_rigid_alignment(pairs,true);\n        assert(got.weighted_squared_error<1e-14L);\n\
    \        for(auto [a,b,w]:pairs){(void)w;assert(std::abs(got.apply(a)-b)<1e-9L);}\n\
    \        if(rep%10)continue;\n        for(auto& q:pairs)q.target+=Point(int(rng()%17)-8,int(rng()%17)-8);\n\
    \        got=planar_rigid_alignment(pairs,true);\n        long double error=0;\n\
    \        for(auto [a,b,w]:pairs)error+=w*std::norm(got.apply(a)-b);\n        assert(near(error,got.weighted_squared_error));\n\
    \        for(int i=0;i<128;++i){\n            auto x=2*pi*i/128;\n           \
    \ auto u=Point(std::cos(x),std::sin(x));\n            for(bool f:{false,true})assert(error<=sampled_error(pairs,u,f)+1e-8L);\n\
    \        }\n    }\n    const std::vector<PlanarAlignmentPair> a{{{1e10L,1e10L},{1,0},0},{{1,2},{3,4},0}};\n\
    \    assert(planar_rigid_alignment(a).apply({4,5})==Point(4,5));\n}\n\nstatic\
    \ void inscribed(std::mt19937& rng){\n    for(int z=0;z<220;++z){\n        long\
    \ double a=2+rng()%31,b=2+rng()%32;\n        long double dx=int(rng()%101)-50,dy=int(rng()%101)-50;\n\
    \        auto angle=(rng()%3072)/512.L;\n        Point r(std::cos(angle),std::sin(angle)),t(dx,dy);\n\
    \        std::vector<Point> p{{0,0},{a,0},{a,b},{0,b}};\n        for(auto& q:p)q=q*r+t;\n\
    \        if(rng()%2)std::reverse(p.begin(),p.end());\n        auto got=largest_inscribed_disk(p,1e-2L,250000);\n\
    \        auto ref=std::min(a,b)/2;\n        assert(got.converged&&got.radius<=ref+1e-8L&&ref<=got.upper_estimate+1e-8L);\n\
    \        assert(ref-got.radius<=1.001e-2L);\n    }\n    const std::vector<Point>\
    \ shape{{0,0},{10,0},{10,2},{2,2},{2,10},{0,10}};\n    auto got=largest_inscribed_disk(shape,1e-7L);\n\
    \    const auto ref=2*(2-std::sqrt(2.L));\n    assert(got.converged&&got.radius<=ref+1e-8L&&ref<=got.upper_estimate+1e-8L);\n\
    \    auto coarse=largest_inscribed_disk(shape,1e-8L,1);\n    assert(!coarse.converged&&coarse.evaluated_cells==1&&coarse.radius<=ref&&ref<=coarse.upper_estimate);\n\
    }\nint main(){\n    std::mt19937 rng(836215);\n    halfplanes(rng);monotone(rng);alignment(rng);inscribed(rng);\n\
    }\n"
  dependsOn:
  - daily/geometry/HalfPlanePolygon.hpp
  - daily/geometry/LargestInscribedDisk.hpp
  - daily/geometry/PlanarProjection.hpp
  - daily/geometry/MonotonePolygonIndex.hpp
  - daily/geometry/SimplePolygon.hpp
  - daily/geometry/IntegerGeometry.hpp
  - daily/geometry/PlanarRigidAlignment.hpp
  isVerificationFile: false
  path: tests/daily_regions_and_alignment.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_regions_and_alignment.cpp
layout: document
redirect_from:
- /library/tests/daily_regions_and_alignment.cpp
- /library/tests/daily_regions_and_alignment.cpp.html
title: tests/daily_regions_and_alignment.cpp
---
