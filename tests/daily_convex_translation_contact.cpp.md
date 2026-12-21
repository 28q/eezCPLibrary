---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/ConvexHull.hpp
    title: "\u70B9\u96C6\u5408\u306E\u51F8\u5305"
  - icon: ':warning:'
    path: daily/geometry/ConvexMinkowski.hpp
    title: "\u51F8\u591A\u89D2\u5F62\u306E\u30DF\u30F3\u30B3\u30D5\u30B9\u30AD\u30FC\
      \u548C"
  - icon: ':warning:'
    path: daily/geometry/ConvexTranslationContact.hpp
    title: "\u51F8\u56F3\u5F62\u304C\u63A5\u89E6\u3059\u308B\u6700\u77ED\u306E\u5E73\
      \u884C\u79FB\u52D5"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/PlanarProjection.hpp
    title: "\u76F4\u7DDA\u30FB\u7DDA\u5206\u3078\u306E\u5C04\u5F71\u3068\u8DDD\u96E2"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/ConvexTranslationContact.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexTranslationContact.hpp.html\n\
    #line 2 \"daily/geometry/ConvexHull.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexHull.hpp.html\n\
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
    #line 5 \"daily/geometry/ConvexHull.hpp\"\n#include <cstddef>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Counterclockwise from the lexicographic minimum,\
    \ without a repeated endpoint.\ninline std::vector<IntPoint> convex_hull(std::vector<IntPoint>\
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
    #line 6 \"daily/geometry/ConvexMinkowski.hpp\"\n#include <span>\n#include <stdexcept>\n\
    #include <tuple>\n#line 10 \"daily/geometry/ConvexMinkowski.hpp\"\n\nnamespace\
    \ eez::daily {\n\n// Each operand is a point, segment, or strictly convex CCW\
    \ polygon. Coordinates in \xB15e8.\ninline std::vector<IntPoint> convex_minkowski_sum(\n\
    \    std::span<const IntPoint> a, std::span<const IntPoint> b) {\n    if (a.empty()\
    \ || b.empty()) return {};\n    const auto xy_add = [](IntPoint p, IntPoint q)\
    \ { return IntPoint{p.x+q.x,p.y+q.y}; };\n    const auto start = [](std::span<const\
    \ IntPoint> p) -> std::size_t {\n        for (auto q : p)\n            if (q.x\
    \ < -500'000'000 || q.x > 500'000'000 ||\n                q.y < -500'000'000 ||\
    \ q.y > 500'000'000)\n                throw std::out_of_range(\"Minkowski coordinate\"\
    );\n        if (p.size() == 2 && p[0] == p[1]) throw std::invalid_argument(\"\
    zero Minkowski segment\");\n        if (p.size() > 2) {\n            for (std::size_t\
    \ i = 0; i < p.size(); ++i)\n                if (cross(p[i],p[(i+1)%p.size()],p[(i+2)%p.size()])\
    \ <= 0)\n                    throw std::invalid_argument(\"Minkowski polygon must\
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
    \ r;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/PlanarProjection.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/PlanarProjection.hpp.html\n\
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
    \ eez::daily::planar\n#line 6 \"daily/geometry/ConvexTranslationContact.hpp\"\n\
    #include <cmath>\n#line 9 \"daily/geometry/ConvexTranslationContact.hpp\"\n#include\
    \ <optional>\n#line 12 \"daily/geometry/ConvexTranslationContact.hpp\"\n#include\
    \ <utility>\n#line 14 \"daily/geometry/ConvexTranslationContact.hpp\"\n\nnamespace\
    \ eez::daily {\n\nclass ConvexTranslationContact {\npublic:\n    enum class Status\
    \ { separated, contact, overlap };\n    struct Boundary {\n        Status status;\n\
    \        planar::Point translation,displacement;\n        long double distance;\n\
    \    };\nprivate:\n    std::vector<IntPoint> obstacle_;\n\n    static void validate(IntPoint\
    \ p,std::int64_t bound) {\n        if (p.x < -bound || p.x > bound || p.y < -bound\
    \ || p.y > bound)\n            throw std::out_of_range(\"convex contact coordinate\
    \ out of range\");\n    }\n    static planar::Point real(IntPoint p) {\n     \
    \   return {static_cast<long double>(p.x),static_cast<long double>(p.y)};\n  \
    \  }\npublic:\n    ConvexTranslationContact(std::span<const IntPoint> a,std::span<const\
    \ IntPoint> b) {\n        std::vector<IntPoint> p(a.begin(),a.end()),q(b.begin(),b.end());\n\
    \        for (auto x:p) validate(x,500000000);\n        for (auto& x:q) { validate(x,500000000);\
    \ x={-x.x,-x.y}; }\n        obstacle_=convex_minkowski_sum(convex_hull(std::move(p)),convex_hull(std::move(q)));\n\
    \    }\n    std::span<const IntPoint> collision_region() const { return obstacle_;\
    \ }\n\n    Status locate(IntPoint translation) const {\n        validate(translation,1000000000);\n\
    \        const auto n=obstacle_.size();\n        if (!n) return Status::separated;\n\
    \        const auto a=obstacle_[0];\n        if (n==1) return a==translation?Status::contact:Status::separated;\n\
    \        const auto b=obstacle_[1];\n        if (n==2) return on_segment(a,b,translation)?Status::contact:Status::separated;\n\
    \        const auto z=obstacle_.back();\n        const auto first=cross(a,b,translation),last=cross(a,z,translation);\n\
    \        if (first<0 || last>0) return Status::separated;\n        if (!first)\
    \ return on_segment(a,b,translation)?Status::contact:Status::separated;\n    \
    \    if (!last) return on_segment(a,z,translation)?Status::contact:Status::separated;\n\
    \        std::size_t l=1,r=n-1;\n        while (r-l>1) {\n            const auto\
    \ m=l+(r-l)/2;\n            if (cross(a,obstacle_[m],translation)>=0) l=m;\n \
    \           else r=m;\n        }\n        const auto side=cross(obstacle_[l],obstacle_[r],translation);\n\
    \        if (side<0) return Status::separated;\n        return side?Status::overlap:Status::contact;\n\
    \    }\n\n    std::optional<Boundary> nearest_boundary(IntPoint translation) const\
    \ {\n        const auto status=locate(translation);\n        if (obstacle_.empty())\
    \ return std::nullopt;\n        const auto p=real(translation);\n        if (status==Status::contact)\
    \ return Boundary{status,p,{0,0},0};\n        auto best=real(obstacle_[0]);\n\
    \        auto norm2=[](planar::Point q){return planar::dot(q,q);};\n        auto\
    \ distance2=norm2(best-p);\n        const auto n=obstacle_.size(),edges=n<=2?n-1:n;\n\
    \        for (std::size_t i=0;i<edges;++i) {\n            const auto a=real(obstacle_[i]),b=real(obstacle_[(i+1)%n]);\n\
    \            const auto q=planar::project_segment(p,a,b);\n            const auto\
    \ d=norm2(q-p);\n            if (d<distance2) { distance2=d; best=q; }\n     \
    \   }\n        return Boundary{status,best,best-p,std::sqrt(distance2)};\n   \
    \ }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_convex_translation_contact.cpp\"\
    \n#include <cassert>\n#include <random>\nusing namespace eez::daily;\nusing C=ConvexTranslationContact;\n\
    using S=C::Status;\nS oracle_status(const std::vector<IntPoint>& o,IntPoint t)\
    \ {\n    if (o.empty()) return S::separated;\n    if (o.size()==1) return o[0]==t?S::contact:S::separated;\n\
    \    if (o.size()==2) return on_segment(o[0],o[1],t)?S::contact:S::separated;\n\
    \    bool boundary=false;\n    for (std::size_t i=0;i<o.size();++i) {\n      \
    \  const auto a=orientation(o[i],o[(i+1)%o.size()],t);\n        if (a<0) return\
    \ S::separated;\n        boundary|=!a;\n    }\n    return boundary?S::contact:S::overlap;\n\
    }\nlong double dseg(IntPoint p,IntPoint a,IntPoint b) {\n    const long double\
    \ dx=b.x-a.x,dy=b.y-a.y,x=p.x-a.x,y=p.y-a.y;\n    const auto den=dx*dx+dy*dy;\n\
    \    const auto z=den?std::clamp((x*dx+y*dy)/den,0.0L,1.0L):0.L;\n    return std::hypot(x-z*dx,y-z*dy);\n\
    }\nvoid check(const C& c,const std::vector<IntPoint>& o,IntPoint t) {\n    auto\
    \ status=oracle_status(o,t);\n    assert(c.locate(t)==status);\n    const auto\
    \ r=c.nearest_boundary(t);\n    if (o.empty()) { assert(!r); return; }\n    assert(r\
    \ && r->status==status);\n    auto best=dseg(t,o[0],o.back());\n    for (std::size_t\
    \ i=1;i<o.size();++i) best=std::min(best,dseg(t,o[i-1],o[i]));\n    assert(std::abs(r->distance-best)<=1e-12L*(1+best));\n\
    \    assert(std::abs(std::hypot(r->displacement.real(),r->displacement.imag())-best)<=1e-12L*(1+best));\n\
    \    assert(std::abs(r->translation.real()-r->displacement.real()-t.x)<1e-12L);\n\
    \    assert(std::abs(r->translation.imag()-r->displacement.imag()-t.y)<1e-12L);\n\
    }\nint main() {\n    std::mt19937 rng(53118);\n    for (int t=0;t<3100;++t) {\n\
    \        std::vector<IntPoint> a(rng()%13),b(rng()%13),p;\n        for (auto&\
    \ x:a) x={int(rng()%33)-16,int(rng()%33)-16};\n        for (auto& x:b) x={int(rng()%33)-16,int(rng()%33)-16};\n\
    \        for (auto x:a) for (auto y:b) p.push_back({x.x-y.x,x.y-y.y});\n     \
    \   const C index(a,b);\n        const auto oracle=convex_hull(p);\n        for\
    \ (int i=0;i<36;++i) {\n            IntPoint q{int(rng()%83)-41,int(rng()%83)-41};\n\
    \            if (i%3==0 && !p.empty()) q=p[rng()%p.size()];\n            check(index,oracle,q);\n\
    \        }\n    }\n    const std::vector<IntPoint> a={{-500000000,-500000000},{500000000,-500000000},\n\
    \        {500000000,500000000},{-500000000,500000000}};\n    const C c(a,a);\n\
    \    assert(c.locate({1000000000,-1000000000})==S::contact);\n    assert(c.locate({1000000000,0})==S::contact);\n\
    \    assert(c.locate({999999999,0})==S::overlap);\n    assert(c.nearest_boundary({999999999,0})->distance==1);\n\
    \    const IntPoint x[]={{0,0},{1,0}},y[]={{0,0},{0,1}};\n    const C degenerate(x,y);\n\
    \    assert(degenerate.locate({0,0})==S::contact);\n    assert(degenerate.locate({1,0})==S::contact);\n\
    \    assert(degenerate.locate({2,0})==S::separated);\n}\n"
  code: "#include \"../daily/geometry/ConvexTranslationContact.hpp\"\n#include <cassert>\n\
    #include <random>\nusing namespace eez::daily;\nusing C=ConvexTranslationContact;\n\
    using S=C::Status;\nS oracle_status(const std::vector<IntPoint>& o,IntPoint t)\
    \ {\n    if (o.empty()) return S::separated;\n    if (o.size()==1) return o[0]==t?S::contact:S::separated;\n\
    \    if (o.size()==2) return on_segment(o[0],o[1],t)?S::contact:S::separated;\n\
    \    bool boundary=false;\n    for (std::size_t i=0;i<o.size();++i) {\n      \
    \  const auto a=orientation(o[i],o[(i+1)%o.size()],t);\n        if (a<0) return\
    \ S::separated;\n        boundary|=!a;\n    }\n    return boundary?S::contact:S::overlap;\n\
    }\nlong double dseg(IntPoint p,IntPoint a,IntPoint b) {\n    const long double\
    \ dx=b.x-a.x,dy=b.y-a.y,x=p.x-a.x,y=p.y-a.y;\n    const auto den=dx*dx+dy*dy;\n\
    \    const auto z=den?std::clamp((x*dx+y*dy)/den,0.0L,1.0L):0.L;\n    return std::hypot(x-z*dx,y-z*dy);\n\
    }\nvoid check(const C& c,const std::vector<IntPoint>& o,IntPoint t) {\n    auto\
    \ status=oracle_status(o,t);\n    assert(c.locate(t)==status);\n    const auto\
    \ r=c.nearest_boundary(t);\n    if (o.empty()) { assert(!r); return; }\n    assert(r\
    \ && r->status==status);\n    auto best=dseg(t,o[0],o.back());\n    for (std::size_t\
    \ i=1;i<o.size();++i) best=std::min(best,dseg(t,o[i-1],o[i]));\n    assert(std::abs(r->distance-best)<=1e-12L*(1+best));\n\
    \    assert(std::abs(std::hypot(r->displacement.real(),r->displacement.imag())-best)<=1e-12L*(1+best));\n\
    \    assert(std::abs(r->translation.real()-r->displacement.real()-t.x)<1e-12L);\n\
    \    assert(std::abs(r->translation.imag()-r->displacement.imag()-t.y)<1e-12L);\n\
    }\nint main() {\n    std::mt19937 rng(53118);\n    for (int t=0;t<3100;++t) {\n\
    \        std::vector<IntPoint> a(rng()%13),b(rng()%13),p;\n        for (auto&\
    \ x:a) x={int(rng()%33)-16,int(rng()%33)-16};\n        for (auto& x:b) x={int(rng()%33)-16,int(rng()%33)-16};\n\
    \        for (auto x:a) for (auto y:b) p.push_back({x.x-y.x,x.y-y.y});\n     \
    \   const C index(a,b);\n        const auto oracle=convex_hull(p);\n        for\
    \ (int i=0;i<36;++i) {\n            IntPoint q{int(rng()%83)-41,int(rng()%83)-41};\n\
    \            if (i%3==0 && !p.empty()) q=p[rng()%p.size()];\n            check(index,oracle,q);\n\
    \        }\n    }\n    const std::vector<IntPoint> a={{-500000000,-500000000},{500000000,-500000000},\n\
    \        {500000000,500000000},{-500000000,500000000}};\n    const C c(a,a);\n\
    \    assert(c.locate({1000000000,-1000000000})==S::contact);\n    assert(c.locate({1000000000,0})==S::contact);\n\
    \    assert(c.locate({999999999,0})==S::overlap);\n    assert(c.nearest_boundary({999999999,0})->distance==1);\n\
    \    const IntPoint x[]={{0,0},{1,0}},y[]={{0,0},{0,1}};\n    const C degenerate(x,y);\n\
    \    assert(degenerate.locate({0,0})==S::contact);\n    assert(degenerate.locate({1,0})==S::contact);\n\
    \    assert(degenerate.locate({2,0})==S::separated);\n}\n"
  dependsOn:
  - daily/geometry/ConvexTranslationContact.hpp
  - daily/geometry/ConvexHull.hpp
  - daily/geometry/IntegerGeometry.hpp
  - daily/geometry/ConvexMinkowski.hpp
  - daily/geometry/PlanarProjection.hpp
  isVerificationFile: false
  path: tests/daily_convex_translation_contact.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_convex_translation_contact.cpp
layout: document
redirect_from:
- /library/tests/daily_convex_translation_contact.cpp
- /library/tests/daily_convex_translation_contact.cpp.html
title: tests/daily_convex_translation_contact.cpp
---
