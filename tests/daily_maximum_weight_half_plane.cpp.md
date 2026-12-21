---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/MaximumWeightHalfPlane.hpp
    title: "\u91CD\u307F\u4ED8\u304D\u70B9\u96C6\u5408\u3092\u8986\u3046\u6700\u5927\
      \u548C\u534A\u5E73\u9762"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/MaximumWeightHalfPlane.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/MaximumWeightHalfPlane.hpp.html\n\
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
    #line 5 \"daily/geometry/MaximumWeightHalfPlane.hpp\"\n#include <cstddef>\n#line\
    \ 7 \"daily/geometry/MaximumWeightHalfPlane.hpp\"\n#include <limits>\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nstruct HalfPlaneWeightPoint { IntPoint point; std::int64_t weight;\
    \ };\nenum class HalfPlaneEmptyPolicy { require_point, allow_empty };\n\nstruct\
    \ MaximumWeightHalfPlane {\n    std::int64_t sum;\n    IntPoint pivot,direction;\n\
    \    bool after; // rotate the directed line infinitesimally counterclockwise\
    \ if true\n\n    // Only for coordinates in the same documented range and a returned\
    \ witness.\n    bool contains(IntPoint p) const {\n        if (p==pivot) return\
    \ true;\n        const auto x=p.x-pivot.x,y=p.y-pivot.y;\n        const auto d=direction.x*y-direction.y*x;\n\
    \        if (d) return d>0;\n        return !after || direction.x*x+direction.y*y<0;\n\
    \    }\n};\n\ninline std::optional<MaximumWeightHalfPlane> maximum_weight_half_plane(\n\
    \    std::span<const HalfPlaneWeightPoint> input,\n    HalfPlaneEmptyPolicy policy=HalfPlaneEmptyPolicy::require_point)\
    \ {\n    using I=std::int64_t;\n    using U=std::uint64_t;\n    constexpr I bound=1000000000;\n\
    \    constexpr U max=std::numeric_limits<I>::max();\n    U pos=0,neg=0;\n    std::vector<HalfPlaneWeightPoint>\
    \ points(input.begin(),input.end());\n    for (auto [p,w]:points) {\n        if\
    \ (p.x < -bound || p.x > bound || p.y < -bound || p.y > bound)\n            throw\
    \ std::out_of_range(\"half-plane coordinate out of range\");\n        if (w>=0)\
    \ {\n            if (U(w)>max-pos) throw std::overflow_error(\"half-plane positive\
    \ weight sum\");\n            pos+=U(w);\n        } else {\n            const\
    \ U magnitude=0-U(w);\n            if (magnitude>max+1-neg) throw std::overflow_error(\"\
    half-plane negative weight sum\");\n            neg+=magnitude;\n        }\n \
    \   }\n    std::sort(points.begin(),points.end(),[](auto a,auto b){return a.point<b.point;});\n\
    \    std::size_t n=0;\n    for (const auto p:points) {\n        if (n && points[n-1].point==p.point)\
    \ points[n-1].weight+=p.weight;\n        else points[n++]=p;\n    }\n    points.resize(n);\n\
    \    if (!n) return std::nullopt;\n\n    auto cross=[](IntPoint a,IntPoint b){return\
    \ a.x*b.y-a.y*b.x;};\n    auto dot=[](IntPoint a,IntPoint b){return a.x*b.x+a.y*b.y;};\n\
    \    auto half=[](IntPoint a){return a.y<0 || (a.y==0 && a.x<0);};\n    struct\
    \ Event { IntPoint ray; I enter,leave; };\n    std::vector<Event> events;\n  \
    \  if (n-1>events.max_size()/2) throw std::length_error(\"too many half-plane\
    \ events\");\n    events.reserve(2*(n-1));\n    std::optional<MaximumWeightHalfPlane>\
    \ best;\n    auto consider=[&](I sum,IntPoint p,IntPoint direction,bool after)\
    \ {\n        if (!best || sum>best->sum) best=MaximumWeightHalfPlane{sum,p,direction,after};\n\
    \    };\n    for (auto pivot:points) {\n        events.clear();\n        for (auto\
    \ [p,w]:points) if (p!=pivot.point) {\n            const IntPoint d{p.x-pivot.point.x,p.y-pivot.point.y};\n\
    \            events.push_back({d,0,w});\n            events.push_back({{-d.x,-d.y},w,0});\n\
    \        }\n        if (events.empty()) {\n            consider(pivot.weight,pivot.point,{1,0},false);\n\
    \            continue;\n        }\n        std::sort(events.begin(),events.end(),[&](Event\
    \ a,Event b) {\n            if (half(a.ray)!=half(b.ray)) return half(a.ray)<half(b.ray);\n\
    \            return cross(a.ray,b.ray)>0;\n        });\n        const auto first=events[0].ray;\n\
    \        I before=pivot.weight;\n        for (auto [p,w]:points) if (p!=pivot.point)\
    \ {\n            const IntPoint d{p.x-pivot.point.x,p.y-pivot.point.y};\n    \
    \        const auto a=cross(first,d);\n            if (a>0 || (a==0 && dot(first,d)>0))\
    \ before+=w;\n        }\n        for (std::size_t l=0;l<events.size();) {\n  \
    \          const auto d=events[l].ray;\n            std::size_t r=l;\n       \
    \     I enter=0,leave=0;\n            do {\n                enter+=events[r].enter;\n\
    \                leave+=events[r].leave;\n                ++r;\n            }\
    \ while (r<events.size() && half(d)==half(events[r].ray) && cross(d,events[r].ray)==0);\n\
    \            const I on=before+enter;\n            consider(on,pivot.point,d,false);\n\
    \            before=on-leave;\n            consider(before,pivot.point,d,true);\n\
    \            l=r;\n        }\n    }\n    if (policy==HalfPlaneEmptyPolicy::allow_empty\
    \ && best->sum<0) return std::nullopt;\n    return best;\n}\n\n} // namespace\
    \ eez::daily\n#line 2 \"tests/daily_maximum_weight_half_plane.cpp\"\n#include\
    \ <cassert>\n#include <numeric>\n#include <random>\n#line 6 \"tests/daily_maximum_weight_half_plane.cpp\"\
    \nusing namespace eez::daily;\nusing I=std::int64_t;\n\nvoid check(const std::vector<HalfPlaneWeightPoint>&\
    \ p,const std::vector<IntPoint>& directions) {\n    const auto a=maximum_weight_half_plane(p),b=maximum_weight_half_plane(p,HalfPlaneEmptyPolicy::allow_empty);\n\
    \    if (p.empty()) { assert(!a && !b); return; }\n    auto best=std::numeric_limits<I>::min();\n\
    \    for (auto q:p) for (auto d:directions) {\n        I sum=0;\n        for (auto\
    \ z:p) if (d.x*(z.point.y-q.point.y)>=d.y*(z.point.x-q.point.x)) sum+=z.weight;\n\
    \        best=std::max(best,sum);\n    }\n    assert(a && a->sum==best && bool(b)==(best>=0));\n\
    \    if (b) assert(b->sum==best);\n    I total=0;\n    bool has=false;\n    for\
    \ (auto z:p) {\n        // 1/1000 CCW rotation by tan(angle) in the small-grid\
    \ test domain.\n        const auto d=a->direction;\n        const I x=z.point.x-a->pivot.x,y=z.point.y-a->pivot.y;\n\
    \        const I dx=1000*d.x-(a->after?d.y:0),dy=1000*d.y+(a->after?d.x:0);\n\
    \        const bool in=dx*y>=dy*x;\n        assert(a->contains(z.point)==in);\n\
    \        if (in) { total+=z.weight; has=true; }\n    }\n    assert(total==best\
    \ && has);\n}\nint main() {\n    std::vector<IntPoint> dirs;\n    for (int x=-12;x<=12;++x)\
    \ for (int y=-12;y<=12;++y)\n        if (std::gcd(x,y)==1) dirs.push_back({x,y});\n\
    \    std::mt19937 rng(4791);\n    for (int t=0;t<1700;++t) {\n        std::vector<HalfPlaneWeightPoint>\
    \ p(rng()%15);\n        for (auto& a:p) a={ {int(rng()%7)-3,int(rng()%7)-3},int(rng()%21)-10\
    \ };\n        check(p,dirs);\n    }\n    const std::vector<HalfPlaneWeightPoint>\
    \ opposite={{{0,0},6},{{1,0},-8},\n        {{-1,0},-8},{{0,1},7},{{0,-1},-8},{{2,0},4}};\n\
    \    check(opposite,dirs);\n    constexpr I c=1000000000,lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \    const HalfPlaneWeightPoint extreme[] = { {{-c,-c},lo},{{-c,c},0},{{c,-c},0},{{c,c},hi}\
    \ };\n    const auto high=maximum_weight_half_plane(extreme);\n    assert(high\
    \ && high->sum==hi && high->contains({c,c}) && !high->contains({-c,-c}));\n  \
    \  const HalfPlaneWeightPoint low[] = { {{0,0},lo} };\n    assert(maximum_weight_half_plane(low)->sum==lo);\n\
    \    assert(!maximum_weight_half_plane(low,HalfPlaneEmptyPolicy::allow_empty));\n\
    \    const HalfPlaneWeightPoint over[] = { {{0,0},lo},{{1,0},-1} };\n    try {\
    \ maximum_weight_half_plane(over); assert(false); } catch (const std::overflow_error&)\
    \ {}\n    std::vector<HalfPlaneWeightPoint> big;\n    for (int i=0;i<1500;++i)\
    \ big.push_back({ {i,i*i},1 });\n    assert(maximum_weight_half_plane(big)->sum==1500);\n\
    }\n"
  code: "#include \"../daily/geometry/MaximumWeightHalfPlane.hpp\"\n#include <cassert>\n\
    #include <numeric>\n#include <random>\n#include <vector>\nusing namespace eez::daily;\n\
    using I=std::int64_t;\n\nvoid check(const std::vector<HalfPlaneWeightPoint>& p,const\
    \ std::vector<IntPoint>& directions) {\n    const auto a=maximum_weight_half_plane(p),b=maximum_weight_half_plane(p,HalfPlaneEmptyPolicy::allow_empty);\n\
    \    if (p.empty()) { assert(!a && !b); return; }\n    auto best=std::numeric_limits<I>::min();\n\
    \    for (auto q:p) for (auto d:directions) {\n        I sum=0;\n        for (auto\
    \ z:p) if (d.x*(z.point.y-q.point.y)>=d.y*(z.point.x-q.point.x)) sum+=z.weight;\n\
    \        best=std::max(best,sum);\n    }\n    assert(a && a->sum==best && bool(b)==(best>=0));\n\
    \    if (b) assert(b->sum==best);\n    I total=0;\n    bool has=false;\n    for\
    \ (auto z:p) {\n        // 1/1000 CCW rotation by tan(angle) in the small-grid\
    \ test domain.\n        const auto d=a->direction;\n        const I x=z.point.x-a->pivot.x,y=z.point.y-a->pivot.y;\n\
    \        const I dx=1000*d.x-(a->after?d.y:0),dy=1000*d.y+(a->after?d.x:0);\n\
    \        const bool in=dx*y>=dy*x;\n        assert(a->contains(z.point)==in);\n\
    \        if (in) { total+=z.weight; has=true; }\n    }\n    assert(total==best\
    \ && has);\n}\nint main() {\n    std::vector<IntPoint> dirs;\n    for (int x=-12;x<=12;++x)\
    \ for (int y=-12;y<=12;++y)\n        if (std::gcd(x,y)==1) dirs.push_back({x,y});\n\
    \    std::mt19937 rng(4791);\n    for (int t=0;t<1700;++t) {\n        std::vector<HalfPlaneWeightPoint>\
    \ p(rng()%15);\n        for (auto& a:p) a={ {int(rng()%7)-3,int(rng()%7)-3},int(rng()%21)-10\
    \ };\n        check(p,dirs);\n    }\n    const std::vector<HalfPlaneWeightPoint>\
    \ opposite={{{0,0},6},{{1,0},-8},\n        {{-1,0},-8},{{0,1},7},{{0,-1},-8},{{2,0},4}};\n\
    \    check(opposite,dirs);\n    constexpr I c=1000000000,lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \    const HalfPlaneWeightPoint extreme[] = { {{-c,-c},lo},{{-c,c},0},{{c,-c},0},{{c,c},hi}\
    \ };\n    const auto high=maximum_weight_half_plane(extreme);\n    assert(high\
    \ && high->sum==hi && high->contains({c,c}) && !high->contains({-c,-c}));\n  \
    \  const HalfPlaneWeightPoint low[] = { {{0,0},lo} };\n    assert(maximum_weight_half_plane(low)->sum==lo);\n\
    \    assert(!maximum_weight_half_plane(low,HalfPlaneEmptyPolicy::allow_empty));\n\
    \    const HalfPlaneWeightPoint over[] = { {{0,0},lo},{{1,0},-1} };\n    try {\
    \ maximum_weight_half_plane(over); assert(false); } catch (const std::overflow_error&)\
    \ {}\n    std::vector<HalfPlaneWeightPoint> big;\n    for (int i=0;i<1500;++i)\
    \ big.push_back({ {i,i*i},1 });\n    assert(maximum_weight_half_plane(big)->sum==1500);\n\
    }\n"
  dependsOn:
  - daily/geometry/MaximumWeightHalfPlane.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: tests/daily_maximum_weight_half_plane.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_maximum_weight_half_plane.cpp
layout: document
redirect_from:
- /library/tests/daily_maximum_weight_half_plane.cpp
- /library/tests/daily_maximum_weight_half_plane.cpp.html
title: tests/daily_maximum_weight_half_plane.cpp
---
