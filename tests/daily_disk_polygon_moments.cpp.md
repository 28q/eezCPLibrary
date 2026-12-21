---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/ConvexHull.hpp
    title: "\u70B9\u96C6\u5408\u306E\u51F8\u5305"
  - icon: ':warning:'
    path: daily/geometry/DiskPolygonMoments.hpp
    title: "\u5186\u76E4\u3068\u591A\u89D2\u5F62\u306E\u5171\u901A\u90E8\u5206\u306E\
      \u9762\u7A4D\u30FB\u91CD\u5FC3\u30FB\u4E8C\u6B21\u30E2\u30FC\u30E1\u30F3\u30C8"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/PlanarProjection.hpp
    title: "\u76F4\u7DDA\u30FB\u7DDA\u5206\u3078\u306E\u5C04\u5F71\u3068\u8DDD\u96E2"
  - icon: ':warning:'
    path: daily/geometry/PolygonMassProperties.hpp
    title: "\u7A74\u306E\u3042\u308B\u591A\u89D2\u5F62\u306E\u9762\u7A4D\u30FB\u91CD\
      \u5FC3\u30FB\u4E8C\u6B21\u30E2\u30FC\u30E1\u30F3\u30C8"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/DiskPolygonMoments.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/DiskPolygonMoments.hpp.html\n\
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
    }\n\n} // namespace eez::daily::planar\n#line 5 \"daily/geometry/DiskPolygonMoments.hpp\"\
    \n#include <array>\n#include <cmath>\n#include <cstddef>\n#include <numbers>\n\
    #include <optional>\n#include <span>\n#line 12 \"daily/geometry/DiskPolygonMoments.hpp\"\
    \n\nnamespace eez::daily::planar {\n\nstruct DiskPolygonMoments {\n    long double\
    \ area = 0;\n    std::optional<Point> centroid;\n    long double xx = 0, xy =\
    \ 0, yy = 0; // raw area moments about the disk center\n};\n\ninline DiskPolygonMoments\n\
    disk_polygon_moments(std::span<const Point> polygon,Point center,long double radius)\
    \ {\n    const auto valid=[](Point p) {\n        return std::isfinite(p.real())\
    \ && std::isfinite(p.imag()) &&\n               std::abs(p.real())<=1e12L && std::abs(p.imag())<=1e12L;\n\
    \    };\n    if (!valid(center) || !std::isfinite(radius) || radius<0 ||\n   \
    \     (radius>0 && radius<1e-12L) || radius>1e12L)\n        throw std::invalid_argument(\"\
    disk polygon moments: center or radius outside domain\");\n    for (const auto\
    \ p:polygon)\n        if (!valid(p)) throw std::invalid_argument(\"disk polygon\
    \ moments: vertex outside domain\");\n    if (polygon.size()<3 || radius==0) return\
    \ {};\n\n    struct Sum {\n        long double value=0,error=0;\n        void\
    \ add(long double x) {\n            const auto y=value+x;\n            error+=std::abs(value)>=std::abs(x)\
    \ ? (value-y)+x : (x-y)+value;\n            value=y;\n        }\n        long\
    \ double get() const { return value+error; }\n    };\n    std::array<Sum,6> s{};\n\
    \    const auto triangle=[&](Point a,Point b) {\n        const auto x=a.real(),y=a.imag(),u=b.real(),v=b.imag(),w=cross(a,b)/2;\n\
    \        s[0].add(w);\n        s[1].add(w*(x+u)/3);\n        s[2].add(w*(y+v)/3);\n\
    \        s[3].add(w*(x*x+x*u+u*u)/6);\n        s[4].add(w*(2*x*y+x*v+u*y+2*u*v)/12);\n\
    \        s[5].add(w*(y*y+y*v+v*v)/6);\n    };\n    const auto sector=[&](Point\
    \ a,Point b) {\n        a/=std::abs(a); b/=std::abs(b);\n        const auto x=a.real(),y=a.imag(),u=b.real(),v=b.imag();\n\
    \        const auto angle=std::atan2(cross(a,b),dot(a,b)), t=u*v-x*y;\n      \
    \  s[0].add(angle/2);\n        s[1].add((v-y)/3);\n        s[2].add((x-u)/3);\n\
    \        s[3].add((angle+t)/8);\n        s[4].add((v*v-y*y)/8);\n        s[5].add((angle-t)/8);\n\
    \    };\n\n    bool center_inside=false, boundary_inside=false;\n    auto a=(polygon.back()-center)/radius;\n\
    \    for (auto p:polygon) {\n        const auto b=(p-center)/radius;\n       \
    \ const auto ca=cross(a,b);\n        if ((a.imag()>0)!=(b.imag()>0) &&\n     \
    \       (b.imag()>a.imag() ? ca>0 : ca<0)) center_inside=!center_inside;\n   \
    \     const auto delta=b-a;\n        const auto len=std::abs(delta);\n       \
    \ if (len!=0) {\n            const auto u=delta/len;\n            const auto side=cross(u,a);\n\
    \            const auto d=std::abs(side);\n            if (d>=1) sector(a,b);\n\
    \            else {\n                const auto h=std::sqrt((1-d)*(1+d));\n  \
    \              const auto l=dot(a,u),r=dot(b,u);\n                const auto inside_l=std::max(l,-h),inside_r=std::min(r,h);\n\
    \                if (inside_l<inside_r) {\n                    const Point foot{-side*u.imag(),side*u.real()};\n\
    \                    const auto left=l>=-h ? a : foot-h*u;\n                 \
    \   const auto right=r<=h ? b : foot+h*u;\n                    if (l < -h) sector(a,left);\n\
    \                    triangle(left,right);\n                    if (r > h) sector(right,b);\n\
    \                    boundary_inside=true;\n                } else if (std::abs(a)<1\
    \ && std::abs(b)<1) {\n                    triangle(a,b);\n                  \
    \  boundary_inside=true;\n                } else sector(a,b);\n            }\n\
    \        }\n        a=b;\n    }\n\n    constexpr auto pi=std::numbers::pi_v<long\
    \ double>;\n    const auto r2=radius*radius,r4=r2*r2;\n    if (!boundary_inside)\
    \ {\n        if (!center_inside) return {};\n        const auto m=pi*r4/4;\n \
    \       return {pi*r2,center,m,0,m};\n    }\n    const auto oriented_area=s[0].get(),\
    \ area=std::abs(oriented_area);\n    if (area==0) return {};\n    const auto sign=oriented_area>0\
    \ ? 1 : -1;\n    return {area*r2,center+radius*Point{s[1].get()/oriented_area,s[2].get()/oriented_area},\n\
    \            std::max(0.0L,sign*s[3].get()*r4),sign*s[4].get()*r4,\n         \
    \   std::max(0.0L,sign*s[5].get()*r4)};\n}\n\n} // namespace eez::daily::planar\n\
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
    \ // namespace eez::daily\n#line 2 \"daily/geometry/PolygonMassProperties.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonMassProperties.hpp.html\n\
    #line 9 \"daily/geometry/PolygonMassProperties.hpp\"\n\nnamespace eez::daily::planar\
    \ {\n\nstruct PolygonMassProperties {\n    long double area;\n    Point centroid;\n\
    \    long double xx,xy,yy; // centered area integrals of x*x, x*y, y*y\n};\n\n\
    inline PolygonMassProperties polygon_mass_properties(std::span<const Point> outer,\n\
    \    std::span<const std::span<const Point>> holes={}) {\n    auto validate=[](std::span<const\
    \ Point> ring) {\n        if (ring.size()<3) throw std::invalid_argument(\"polygon\
    \ mass ring has fewer than three vertices\");\n        for (auto p:ring)\n   \
    \         if (!std::isfinite(p.real()) || !std::isfinite(p.imag()) ||\n      \
    \          std::abs(p.real())>1e12L || std::abs(p.imag())>1e12L)\n           \
    \     throw std::out_of_range(\"polygon mass coordinate outside range\");\n  \
    \  };\n    validate(outer);\n    for (auto h:holes) validate(h);\n    const Point\
    \ origin=outer.front();\n    struct Sum {\n        long double value=0,error=0;\n\
    \        void add(long double x) {\n            const auto y=value+x;\n      \
    \      error+=std::abs(value)>=std::abs(x)?(value-y)+x:(x-y)+value;\n        \
    \    value=y;\n        }\n        long double total() const { return value+error;\
    \ }\n    };\n    auto integrate=[&](Point shift,bool centered) {\n        std::array<Sum,3>\
    \ total{};\n        Sum area;\n        auto add_ring=[&](std::span<const Point>\
    \ ring,bool hole) {\n            std::array<Sum,3> sums{};\n            Sum a2;\n\
    \            auto a=(ring.back()-origin)-shift;\n            for (auto point:ring)\
    \ {\n                const auto b=(point-origin)-shift;\n                const\
    \ auto x=a.real(),y=a.imag(),u=b.real(),v=b.imag();\n                const auto\
    \ s=cross(a,b);\n                a2.add(s);\n                if (!centered) {\n\
    \                    sums[0].add(s*(x+u));\n                    sums[1].add(s*(y+v));\n\
    \                } else {\n                    sums[0].add(s*(x*x+x*u+u*u));\n\
    \                    sums[1].add(s*(2*x*y+x*v+u*y+2*u*v));\n                 \
    \   sums[2].add(s*(y*y+y*v+v*v));\n                }\n                a=b;\n \
    \           }\n            const auto signed_area=a2.total();\n            if\
    \ (signed_area==0) throw std::invalid_argument(\"polygon mass ring has zero computed\
    \ area\");\n            const int sign=(signed_area>0)!=hole?1:-1;\n         \
    \   area.add(sign*signed_area);\n            for (std::size_t j=0;j<sums.size();++j)\
    \ total[j].add(sign*sums[j].total());\n        };\n        add_ring(outer,false);\n\
    \        for (auto h:holes) add_ring(h,true);\n        return std::array<long\
    \ double,4>{area.total(),total[0].total(),total[1].total(),total[2].total()};\n\
    \    };\n    const auto [a2,mx6,my6,_]=integrate({},false);\n    if (a2<=0) throw\
    \ std::invalid_argument(\"polygon mass has nonpositive computed area\");\n   \
    \ const Point center{mx6/(3*a2),my6/(3*a2)};\n    const auto centered=integrate(center,true);\n\
    \    return {a2/2,origin+center,centered[1]/12,centered[2]/24,centered[3]/12};\n\
    }\n\n} // namespace eez::daily::planar\n#line 4 \"tests/daily_disk_polygon_moments.cpp\"\
    \n#include <cassert>\n#include <random>\n#line 7 \"tests/daily_disk_polygon_moments.cpp\"\
    \n\nusing namespace eez::daily;\nusing namespace eez::daily::planar;\nusing Poly=std::vector<Point>;\n\
    using Moment=std::array<long double,6>;\nconstexpr auto pi=std::numbers::pi_v<long\
    \ double>;\n\nstatic void near(long double a,long double b,long double tol=5e-10L)\
    \ {\n    assert(std::isfinite(a) && std::abs(a-b)<=tol*std::max({1.0L,std::abs(a),std::abs(b)}));\n\
    }\n\n// Integrate horizontal slices with Gaussian quadrature. Split y at polygon\
    \ vertices\n// and at every segment/circle intersection (computed independently\
    \ by a quadratic).\nstatic Moment slices(const Poly& p) {\n    Moment out{};\n\
    \    if (p.size()<3) return out;\n    std::vector<long double> cuts{-1,1};\n \
    \   for (std::size_t i=0,j=p.size()-1;i<p.size();j=i++) {\n        const auto\
    \ a=p[j],b=p[i],u=b-a;\n        if (std::abs(b.imag())<1) cuts.push_back(b.imag());\n\
    \        const auto A=std::norm(u), B=2*dot(a,u), C=std::norm(a)-1, disc=B*B-4*A*C;\n\
    \        if (A!=0 && disc>0) {\n            for (const auto k : {(-B-std::sqrt(disc))/(2*A),(-B+std::sqrt(disc))/(2*A)})\
    \ {\n                if (k>0 && k<1) {\n                    const auto y=(a+k*u).imag();\n\
    \                    if (std::abs(y)<1) cuts.push_back(y);\n                }\n\
    \            }\n        }\n    }\n    std::sort(cuts.begin(),cuts.end());\n  \
    \  constexpr long double node[]{0.18343464249564980494L,0.52553240991632898582L,\n\
    \        0.79666647741362673959L,0.96028985649753623168L};\n    constexpr long\
    \ double weight[]{0.36268378337836198297L,0.31370664587788728734L,\n        0.22238103445337447054L,0.10122853629037625915L};\n\
    \    std::vector<long double> intersections;\n    for (std::size_t c=1;c<cuts.size();++c)\
    \ {\n        const auto start=std::asin(cuts[c-1]),end=std::asin(cuts[c]);\n \
    \       for (int step=0;step<3;++step) {\n            const auto half=(end-start)/6;\n\
    \            const auto mid=start+(2*step+1)*half;\n            for (int i=0;i<4;++i)\
    \ for (int sign:{-1,1}) {\n                const auto t=mid+sign*half*node[i],\
    \ y=std::sin(t), width=std::cos(t);\n                intersections.clear();\n\
    \                for (std::size_t a=0,b=p.size()-1;a<p.size();b=a++) {\n     \
    \               const auto u=p[a],v=p[b];\n                    if ((u.imag()>y)!=(v.imag()>y))\n\
    \                        intersections.push_back(u.real()+(v.real()-u.real())*(y-u.imag())/(v.imag()-u.imag()));\n\
    \                }\n                std::sort(intersections.begin(),intersections.end());\n\
    \                for (std::size_t j=0;j+1<intersections.size();j+=2) {\n     \
    \               const auto l=std::max(-width,intersections[j]),r=std::min(width,intersections[j+1]);\n\
    \                    if (l>=r) continue;\n                    const auto dy=weight[i]*half*width,\
    \ a=r-l, mx=(r*r-l*l)/2, xx=(r*r*r-l*l*l)/3;\n                    const Moment\
    \ values{a,mx,a*y,xx,mx*y,a*y*y};\n                    for (std::size_t k=0;k<out.size();++k)\
    \ out[k]+=dy*values[k];\n                }\n            }\n        }\n    }\n\
    \    return out;\n}\nstatic void verify(const Poly& p) {\n    const auto r=disk_polygon_moments(p,{0,0},1);\n\
    \    const auto want=slices(p);\n    const Point mom=r.centroid ? *r.centroid*r.area\
    \ : Point{};\n    const Moment actual{r.area,mom.real(),mom.imag(),r.xx,r.xy,r.yy};\n\
    \    for (std::size_t k=0;k<actual.size();++k) near(actual[k],want[k]);\n}\n\n\
    int main() {\n    const Poly enclosing{ {-9,-9},{9,-9},{9,9},{-9,9} };\n    const\
    \ auto full=disk_polygon_moments(enclosing,{2,3},2);\n    near(full.area,4*pi);\n\
    \    assert(full.centroid && *full.centroid==Point(2,3));\n    near(full.xx,4*pi);\
    \ near(full.yy,4*pi); near(full.xy,0);\n    const Poly upper{ {-4,0},{4,0},{4,4},{-4,4}\
    \ };\n    const auto half=disk_polygon_moments(upper,{0,0},1);\n    near(half.area,pi/2);\
    \ near(half.xx,pi/8); near(half.yy,pi/8);\n    near(half.centroid->imag(),4/(3*pi));\
    \ near(half.xy,0);\n    const Poly quarter{ {0,0},{4,0},{4,4},{0,4} };\n    const\
    \ auto one=disk_polygon_moments(quarter,{0,0},1);\n    near(one.area,pi/4); near(one.xx,pi/16);\
    \ near(one.yy,pi/16); near(one.xy,1.0L/8);\n    near(one.centroid->real(),4/(3*pi));\
    \ near(one.centroid->imag(),4/(3*pi));\n\n    const Poly inside{ {-0.1L,-0.2L},{0.5L,0.1L},{0.7L,0.4L},{-0.3L,0.6L}\
    \ };\n    const auto m=disk_polygon_moments(inside,{0,0},1);\n    const auto ref=polygon_mass_properties(inside);\n\
    \    near(m.area,ref.area);near(m.centroid->real(),ref.centroid.real());near(m.centroid->imag(),ref.centroid.imag());\n\
    \    near(m.xx,ref.xx+ref.area*ref.centroid.real()*ref.centroid.real());\n   \
    \ near(m.xy,ref.xy+ref.area*ref.centroid.real()*ref.centroid.imag());\n    near(m.yy,ref.yy+ref.area*ref.centroid.imag()*ref.centroid.imag());\n\
    \    const Poly tangent{ {1,-2},{3,-2},{3,2},{1,2} };\n    const auto none=disk_polygon_moments(tangent,{0,0},1);\n\
    \    assert(!none.centroid && none.area==0 && none.xx==0 && none.xy==0 && none.yy==0);\n\
    \    verify(tangent);\n    verify({ {-1.1L,-1.1L},{0.4L,-1.1L},{0.4L,0.2L},{0,0.2L},{0,1.1L},{-1.1L,1.1L}\
    \ });\n    bool caught=false;\n    try { (void)disk_polygon_moments({}, {0,0},-1);\
    \ } catch(const std::invalid_argument&) { caught=true; }\n    assert(caught);\n\
    \n    const Poly concave{ {-2,-2},{2,-2},{2,2},{0.4L,2},{0.4L,-1},{-0.4L,-1},{-0.4L,2},{-2,2}\
    \ };\n    std::mt19937 rng(622702);\n    for (int t=0;t<4100;++t) {\n        Poly\
    \ p;\n        const Point bias{(int(rng()%41)-20)/13.0L,(int(rng()%41)-20)/13.0L};\n\
    \        if (t%3==0) {\n            const auto angle=(rng()%361)*pi/180, scale=(5+rng()%24)/13.0L;\n\
    \            for (auto x:concave) p.push_back(bias+x*std::polar(scale,angle));\n\
    \        } else {\n            std::vector<IntPoint> cloud(2+rng()%19);\n    \
    \        for (auto& q:cloud) q={int(rng()%81)-40,int(rng()%81)-40};\n        \
    \    for (auto v:convex_hull(cloud)) p.push_back(bias+Point(v.x/17.0L,v.y/17.0L));\n\
    \        }\n        if (t%2) std::reverse(p.begin(),p.end());\n        verify(p);\n\
    \    }\n    Poly dense;\n    for (int i=0;i<100000;++i) dense.push_back(std::polar(2.0L,2*pi*i/100000));\n\
    \    const auto all=disk_polygon_moments(dense,{0,0},1);\n    near(all.area,pi);near(all.xx,pi/4);\n\
    }\n"
  code: "#include \"../daily/geometry/DiskPolygonMoments.hpp\"\n#include \"../daily/geometry/ConvexHull.hpp\"\
    \n#include \"../daily/geometry/PolygonMassProperties.hpp\"\n#include <cassert>\n\
    #include <random>\n#include <vector>\n\nusing namespace eez::daily;\nusing namespace\
    \ eez::daily::planar;\nusing Poly=std::vector<Point>;\nusing Moment=std::array<long\
    \ double,6>;\nconstexpr auto pi=std::numbers::pi_v<long double>;\n\nstatic void\
    \ near(long double a,long double b,long double tol=5e-10L) {\n    assert(std::isfinite(a)\
    \ && std::abs(a-b)<=tol*std::max({1.0L,std::abs(a),std::abs(b)}));\n}\n\n// Integrate\
    \ horizontal slices with Gaussian quadrature. Split y at polygon vertices\n//\
    \ and at every segment/circle intersection (computed independently by a quadratic).\n\
    static Moment slices(const Poly& p) {\n    Moment out{};\n    if (p.size()<3)\
    \ return out;\n    std::vector<long double> cuts{-1,1};\n    for (std::size_t\
    \ i=0,j=p.size()-1;i<p.size();j=i++) {\n        const auto a=p[j],b=p[i],u=b-a;\n\
    \        if (std::abs(b.imag())<1) cuts.push_back(b.imag());\n        const auto\
    \ A=std::norm(u), B=2*dot(a,u), C=std::norm(a)-1, disc=B*B-4*A*C;\n        if\
    \ (A!=0 && disc>0) {\n            for (const auto k : {(-B-std::sqrt(disc))/(2*A),(-B+std::sqrt(disc))/(2*A)})\
    \ {\n                if (k>0 && k<1) {\n                    const auto y=(a+k*u).imag();\n\
    \                    if (std::abs(y)<1) cuts.push_back(y);\n                }\n\
    \            }\n        }\n    }\n    std::sort(cuts.begin(),cuts.end());\n  \
    \  constexpr long double node[]{0.18343464249564980494L,0.52553240991632898582L,\n\
    \        0.79666647741362673959L,0.96028985649753623168L};\n    constexpr long\
    \ double weight[]{0.36268378337836198297L,0.31370664587788728734L,\n        0.22238103445337447054L,0.10122853629037625915L};\n\
    \    std::vector<long double> intersections;\n    for (std::size_t c=1;c<cuts.size();++c)\
    \ {\n        const auto start=std::asin(cuts[c-1]),end=std::asin(cuts[c]);\n \
    \       for (int step=0;step<3;++step) {\n            const auto half=(end-start)/6;\n\
    \            const auto mid=start+(2*step+1)*half;\n            for (int i=0;i<4;++i)\
    \ for (int sign:{-1,1}) {\n                const auto t=mid+sign*half*node[i],\
    \ y=std::sin(t), width=std::cos(t);\n                intersections.clear();\n\
    \                for (std::size_t a=0,b=p.size()-1;a<p.size();b=a++) {\n     \
    \               const auto u=p[a],v=p[b];\n                    if ((u.imag()>y)!=(v.imag()>y))\n\
    \                        intersections.push_back(u.real()+(v.real()-u.real())*(y-u.imag())/(v.imag()-u.imag()));\n\
    \                }\n                std::sort(intersections.begin(),intersections.end());\n\
    \                for (std::size_t j=0;j+1<intersections.size();j+=2) {\n     \
    \               const auto l=std::max(-width,intersections[j]),r=std::min(width,intersections[j+1]);\n\
    \                    if (l>=r) continue;\n                    const auto dy=weight[i]*half*width,\
    \ a=r-l, mx=(r*r-l*l)/2, xx=(r*r*r-l*l*l)/3;\n                    const Moment\
    \ values{a,mx,a*y,xx,mx*y,a*y*y};\n                    for (std::size_t k=0;k<out.size();++k)\
    \ out[k]+=dy*values[k];\n                }\n            }\n        }\n    }\n\
    \    return out;\n}\nstatic void verify(const Poly& p) {\n    const auto r=disk_polygon_moments(p,{0,0},1);\n\
    \    const auto want=slices(p);\n    const Point mom=r.centroid ? *r.centroid*r.area\
    \ : Point{};\n    const Moment actual{r.area,mom.real(),mom.imag(),r.xx,r.xy,r.yy};\n\
    \    for (std::size_t k=0;k<actual.size();++k) near(actual[k],want[k]);\n}\n\n\
    int main() {\n    const Poly enclosing{ {-9,-9},{9,-9},{9,9},{-9,9} };\n    const\
    \ auto full=disk_polygon_moments(enclosing,{2,3},2);\n    near(full.area,4*pi);\n\
    \    assert(full.centroid && *full.centroid==Point(2,3));\n    near(full.xx,4*pi);\
    \ near(full.yy,4*pi); near(full.xy,0);\n    const Poly upper{ {-4,0},{4,0},{4,4},{-4,4}\
    \ };\n    const auto half=disk_polygon_moments(upper,{0,0},1);\n    near(half.area,pi/2);\
    \ near(half.xx,pi/8); near(half.yy,pi/8);\n    near(half.centroid->imag(),4/(3*pi));\
    \ near(half.xy,0);\n    const Poly quarter{ {0,0},{4,0},{4,4},{0,4} };\n    const\
    \ auto one=disk_polygon_moments(quarter,{0,0},1);\n    near(one.area,pi/4); near(one.xx,pi/16);\
    \ near(one.yy,pi/16); near(one.xy,1.0L/8);\n    near(one.centroid->real(),4/(3*pi));\
    \ near(one.centroid->imag(),4/(3*pi));\n\n    const Poly inside{ {-0.1L,-0.2L},{0.5L,0.1L},{0.7L,0.4L},{-0.3L,0.6L}\
    \ };\n    const auto m=disk_polygon_moments(inside,{0,0},1);\n    const auto ref=polygon_mass_properties(inside);\n\
    \    near(m.area,ref.area);near(m.centroid->real(),ref.centroid.real());near(m.centroid->imag(),ref.centroid.imag());\n\
    \    near(m.xx,ref.xx+ref.area*ref.centroid.real()*ref.centroid.real());\n   \
    \ near(m.xy,ref.xy+ref.area*ref.centroid.real()*ref.centroid.imag());\n    near(m.yy,ref.yy+ref.area*ref.centroid.imag()*ref.centroid.imag());\n\
    \    const Poly tangent{ {1,-2},{3,-2},{3,2},{1,2} };\n    const auto none=disk_polygon_moments(tangent,{0,0},1);\n\
    \    assert(!none.centroid && none.area==0 && none.xx==0 && none.xy==0 && none.yy==0);\n\
    \    verify(tangent);\n    verify({ {-1.1L,-1.1L},{0.4L,-1.1L},{0.4L,0.2L},{0,0.2L},{0,1.1L},{-1.1L,1.1L}\
    \ });\n    bool caught=false;\n    try { (void)disk_polygon_moments({}, {0,0},-1);\
    \ } catch(const std::invalid_argument&) { caught=true; }\n    assert(caught);\n\
    \n    const Poly concave{ {-2,-2},{2,-2},{2,2},{0.4L,2},{0.4L,-1},{-0.4L,-1},{-0.4L,2},{-2,2}\
    \ };\n    std::mt19937 rng(622702);\n    for (int t=0;t<4100;++t) {\n        Poly\
    \ p;\n        const Point bias{(int(rng()%41)-20)/13.0L,(int(rng()%41)-20)/13.0L};\n\
    \        if (t%3==0) {\n            const auto angle=(rng()%361)*pi/180, scale=(5+rng()%24)/13.0L;\n\
    \            for (auto x:concave) p.push_back(bias+x*std::polar(scale,angle));\n\
    \        } else {\n            std::vector<IntPoint> cloud(2+rng()%19);\n    \
    \        for (auto& q:cloud) q={int(rng()%81)-40,int(rng()%81)-40};\n        \
    \    for (auto v:convex_hull(cloud)) p.push_back(bias+Point(v.x/17.0L,v.y/17.0L));\n\
    \        }\n        if (t%2) std::reverse(p.begin(),p.end());\n        verify(p);\n\
    \    }\n    Poly dense;\n    for (int i=0;i<100000;++i) dense.push_back(std::polar(2.0L,2*pi*i/100000));\n\
    \    const auto all=disk_polygon_moments(dense,{0,0},1);\n    near(all.area,pi);near(all.xx,pi/4);\n\
    }\n"
  dependsOn:
  - daily/geometry/DiskPolygonMoments.hpp
  - daily/geometry/PlanarProjection.hpp
  - daily/geometry/ConvexHull.hpp
  - daily/geometry/IntegerGeometry.hpp
  - daily/geometry/PolygonMassProperties.hpp
  isVerificationFile: false
  path: tests/daily_disk_polygon_moments.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_disk_polygon_moments.cpp
layout: document
redirect_from:
- /library/tests/daily_disk_polygon_moments.cpp
- /library/tests/daily_disk_polygon_moments.cpp.html
title: tests/daily_disk_polygon_moments.cpp
---
