---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/OfflineRaySegmentHits.hpp
    title: "\u540C\u3058\u59CB\u70B9\u304B\u3089\u306E\u534A\u76F4\u7DDA\u304C\u6700\
      \u521D\u306B\u5F53\u305F\u308B\u7DDA\u5206"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/OfflineRaySegmentHits.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/OfflineRaySegmentHits.hpp.html\n\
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
    #line 5 \"daily/geometry/OfflineRaySegmentHits.hpp\"\n#include <cstddef>\n#line\
    \ 7 \"daily/geometry/OfflineRaySegmentHits.hpp\"\n#include <limits>\n#include\
    \ <map>\n#include <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct RayHitSegment\
    \ { IntPoint a,b; };\nstruct FirstRaySegmentHit { std::size_t segment; std::uint64_t\
    \ numerator,denominator; };\n\nnamespace ray_hits_detail {\nusing I=std::int64_t;\n\
    using U=std::uint64_t;\nusing Z=std::size_t;\ninline I turn(IntPoint a,IntPoint\
    \ b) { return a.x*b.y-a.y*b.x; }\ninline bool half(IntPoint p) { return p.y<0\
    \ || (!p.y && p.x<0); }\nstruct Angle {\n    bool operator()(IntPoint a,IntPoint\
    \ b) const {\n        if (half(a)!=half(b)) return half(a)<half(b);\n        return\
    \ turn(a,b)>0;\n    }\n};\ninline std::pair<U,U> product(U a,U b) {\n    constexpr\
    \ U mask=(U{1}<<32)-1;\n    const U x=a&mask,y=a>>32,u=b&mask,v=b>>32;\n    const\
    \ U low=x*u,middle=y*u+(low>>32),tail=x*v+(middle&mask);\n    return {y*v+(middle>>32)+(tail>>32),(tail<<32)|(low&mask)};\n\
    }\ninline bool closer(FirstRaySegmentHit a,FirstRaySegmentHit b) {\n    const\
    \ auto x=product(a.numerator,b.denominator),y=product(b.numerator,a.denominator);\n\
    \    return x!=y?x<y:a.segment<b.segment;\n}\n} // namespace ray_hits_detail\n\
    \ninline std::vector<std::optional<FirstRaySegmentHit>> offline_ray_segment_hits(\n\
    \    IntPoint origin,std::span<const RayHitSegment> segments,std::span<const IntPoint>\
    \ directions) {\n    using namespace ray_hits_detail;\n    const auto q=directions.size();\n\
    \    auto check=[](IntPoint p,I bound) {\n        if (p.x < -bound || p.x > bound\
    \ || p.y < -bound || p.y > bound)\n            throw std::out_of_range(\"ray shooting\
    \ coordinate out of range\");\n    };\n    auto delta=[](IntPoint a,IntPoint b){return\
    \ IntPoint{b.x-a.x,b.y-a.y};};\n    check(origin,1000000000);\n    for (auto d:directions)\
    \ {\n        check(d,2000000000);\n        if (d==IntPoint{}) throw std::invalid_argument(\"\
    zero ray direction\");\n    }\n    struct Arc { IntPoint first,last,edge; U num;\
    \ Z id; };\n    struct Collinear { IntPoint point; I squared; Z id; };\n    std::vector<Arc>\
    \ arcs;\n    std::map<IntPoint,Collinear,Angle> special;\n    constexpr auto none=std::numeric_limits<Z>::max();\n\
    \    Z zero=none;\n    for (Z i=0;i<segments.size();++i) {\n        const auto\
    \ s=segments[i];\n        check(s.a,1000000000); check(s.b,1000000000);\n    \
    \    auto a=delta(origin,s.a),b=delta(origin,s.b);\n        auto w=turn(a,b);\n\
    \        if (!w) {\n            if (on_segment(a,b,{})) {zero=std::min(zero,i);continue;}\n\
    \            auto norm=[](IntPoint p){return p.x*p.x+p.y*p.y;};\n            if\
    \ (norm(b)<norm(a)) a=b;\n            const auto d=norm(a);\n            auto\
    \ [it,inserted]=special.try_emplace(a,Collinear{a,d,i});\n            if (!inserted\
    \ && d<it->second.squared) it->second={a,d,i};\n        } else {\n           \
    \ if (w<0) {std::swap(a,b);w=-w;}\n            arcs.push_back({a,b,delta(a,b),U(w),i});\n\
    \        }\n    }\n    std::vector<std::optional<FirstRaySegmentHit>> result(q);\n\
    \    if (!q) return result;\n    if (zero!=none) {\n        std::fill(result.begin(),result.end(),FirstRaySegmentHit{zero,0,1});\n\
    \        return result;\n    }\n\n    Angle angle;\n    std::vector<Z> order(q),tree;\n\
    \    std::iota(order.begin(),order.end(),Z{0});\n    std::sort(order.begin(),order.end(),[&](Z\
    \ a,Z b){return angle(directions[a],directions[b]);});\n    const Z split=std::partition_point(order.begin(),order.end(),\n\
    \        [&](Z i){return !half(directions[i]);})-order.begin();\n    if (q>tree.max_size()/4)\
    \ throw std::length_error(\"too many ray queries\");\n    tree.assign(4*q,none);\n\
    \    auto hit=[&](Z arc,Z i) {\n        const auto& a=arcs[arc];\n        return\
    \ FirstRaySegmentHit{a.id,a.num,U(turn(directions[order[i]],a.edge))};\n    };\n\
    \    auto insert=[&](auto&& self,Z v,Z l,Z r,Z id)->void {\n        auto& old=tree[v];\n\
    \        if (old==none) {old=id;return;}\n        const auto m=l+(r-l)/2;\n  \
    \      const bool left=closer(hit(id,l),hit(old,l)),center=closer(hit(id,m),hit(old,m));\n\
    \        if (center) std::swap(old,id);\n        if (r-l<=1) return;\n       \
    \ if (left!=center) self(self,2*v,l,m,id);\n        else self(self,2*v+1,m,r,id);\n\
    \    };\n    auto cover=[&](auto&& self,Z v,Z l,Z r,Z a,Z b,Z id)->void {\n  \
    \      if (r<=a || b<=l) return;\n        if (a<=l && r<=b) {insert(insert,v,l,r,id);return;}\n\
    \        const auto m=l+(r-l)/2;\n        self(self,2*v,l,m,a,b,id); self(self,2*v+1,m,r,a,b,id);\n\
    \    };\n    auto add_interval=[&](Z l,Z r,Z id) {\n        const auto b=std::min(split,r),a=std::max(split,l);\n\
    \        if (l<b) cover(cover,1,0,q,l,b,id);\n        if (a<r) cover(cover,1,0,q,a,r,id);\n\
    \    };\n    for (Z j=0;j<arcs.size();++j) {\n        const auto [a,b,d,num,id]=arcs[j];\n\
    \        const Z l=std::lower_bound(order.begin(),order.end(),a,\n           \
    \ [&](Z i,IntPoint p){return angle(directions[i],p);})-order.begin();\n      \
    \  const Z r=std::upper_bound(order.begin(),order.end(),b,\n            [&](IntPoint\
    \ p,Z i){return angle(p,directions[i]);})-order.begin();\n        if (angle(b,a))\
    \ {add_interval(l,q,j);add_interval(0,r,j);}\n        else add_interval(l,r,j);\n\
    \    }\n    auto magnitude=[](I x){return U(x<0?-x:x);};\n    for (Z i=0;i<q;++i)\
    \ {\n        auto& out=result[order[i]];\n        for (Z l=0,r=q,v=1;;) {\n  \
    \          if (tree[v]!=none) {\n                const auto answer=hit(tree[v],i);\n\
    \                if (!out || closer(answer,*out)) out=answer;\n            }\n\
    \            if (r-l==1) break;\n            const auto m=l+(r-l)/2;\n       \
    \     if (i<m) {v*=2;r=m;}\n            else {v=v*2+1;l=m;}\n        }\n     \
    \   const auto d=directions[order[i]];\n        if (const auto it=special.find(d);it!=special.end())\
    \ {\n            const auto c=it->second;\n            const FirstRaySegmentHit\
    \ answer{c.id,\n                magnitude(d.x?c.point.x:c.point.y),magnitude(d.x?d.x:d.y)};\n\
    \            if (!out || closer(answer,*out)) out=answer;\n        }\n       \
    \ if (out) {\n            const auto g=std::gcd(out->numerator,out->denominator);\n\
    \            out->numerator/=g; out->denominator/=g;\n        }\n    }\n    return\
    \ result;\n}\n\n} // namespace eez::daily\n#line 2 \"tests/daily_offline_ray_segment_hits.cpp\"\
    \n#include <cassert>\n#include <cstdlib>\n#include <random>\nusing namespace eez::daily;\n\
    using I=std::int64_t;\nusing U=std::uint64_t;\nusing Z=std::size_t;\nstd::optional<FirstRaySegmentHit>\
    \ oracle(IntPoint o,std::span<const RayHitSegment> s,IntPoint d) {\n    std::optional<FirstRaySegmentHit>\
    \ best;\n    for (Z j=0;j<s.size();++j) {\n        auto [a,b]=s[j];\n        I\
    \ x=a.x-o.x,y=a.y-o.y,u=b.x-a.x,v=b.y-a.y;\n        I den=d.x*v-d.y*u,num=x*v-y*u,w=x*d.y-y*d.x;\n\
    \        if (den<0) {den=-den;num=-num;w=-w;}\n        if (den) {\n          \
    \  if (num<0 || w<0 || w>den) continue;\n        } else {\n            if (w ||\
    \ num) continue;\n            // In the oracle choose a coordinate on the ray\
    \ and intersect scalar intervals.\n            const auto step=d.x?d.x:d.y;\n\
    \            I p=d.x?x:y,q=p+(d.x?u:v);\n            if (step<0) {p=-p;q=-q;}\n\
    \            if (std::max(p,q)<0) continue;\n            num=std::max(I(0),std::min(p,q));\
    \ den=std::abs(step);\n        }\n        const auto g=std::gcd(num,den);\n  \
    \      FirstRaySegmentHit r{j,U(num/g),U(den/g)};\n        if (!best || r.numerator*best->denominator<best->numerator*r.denominator)\n\
    \            best=r;\n    }\n    return best;\n}\nint main() {\n    std::mt19937\
    \ rng(8603);\n    auto point=[&](){return IntPoint{int(rng()%25)-12,int(rng()%25)-12};};\n\
    \    for (int t=0;t<7600;++t) {\n        auto o=point();\n        std::vector<RayHitSegment>\
    \ s(rng()%25);\n        std::vector<IntPoint> rays(rng()%85);\n        for (auto&\
    \ d:rays) {do{d=point();}while(d==IntPoint{});}\n        for (auto& e:s) e={point(),point()};\n\
    \        if (t%4==0 && !s.empty()) s[0]={ {o.x+1,o.y+1},{o.x+5,o.y+5} };\n   \
    \     if (t%5==0 && s.size()>1) s.back()=s.front();\n        if (t%7==0 && !rays.empty())\
    \ rays[0]={7,7};\n        const auto got=offline_ray_segment_hits(o,s,rays);\n\
    \        for (Z i=0;i<rays.size();++i) {\n            const auto expect=oracle(o,s,rays[i]);\n\
    \            assert(bool(got[i])==bool(expect));\n            if (expect) assert(got[i]->segment==expect->segment\
    \ &&\n                got[i]->numerator==expect->numerator && got[i]->denominator==expect->denominator);\n\
    \        }\n    }\n    constexpr I b=1000000000;\n    const RayHitSegment wide[]={{{b,-b},{b,b}},{{b-1,-b},{b-1,b}}};\n\
    \    const IntPoint rays[]={{2*b,0},{0,2*b},{-2*b,0}};\n    const auto exact=offline_ray_segment_hits({-b,0},wide,rays);\n\
    \    assert(exact[0] && exact[0]->segment==1 && exact[0]->numerator==2*b-1 &&\
    \ exact[0]->denominator==2*b);\n    assert(!exact[1] && !exact[2]);\n    std::vector<RayHitSegment>\
    \ walls;\n    for (int i=1;i<=1600;++i) walls.push_back({{i,-i},{i,i}});\n   \
    \ std::vector<IntPoint> queries(110000);\n    for (int i=0;i<110000;++i) queries[i]={i+1,-i};\n\
    \    const auto result=offline_ray_segment_hits({0,0},walls,queries);\n    for\
    \ (Z i=0;i<result.size();++i)\n        assert(result[i] && result[i]->segment==0\
    \ && result[i]->numerator==1 && result[i]->denominator==i+1);\n}\n"
  code: "#include \"../daily/geometry/OfflineRaySegmentHits.hpp\"\n#include <cassert>\n\
    #include <cstdlib>\n#include <random>\nusing namespace eez::daily;\nusing I=std::int64_t;\n\
    using U=std::uint64_t;\nusing Z=std::size_t;\nstd::optional<FirstRaySegmentHit>\
    \ oracle(IntPoint o,std::span<const RayHitSegment> s,IntPoint d) {\n    std::optional<FirstRaySegmentHit>\
    \ best;\n    for (Z j=0;j<s.size();++j) {\n        auto [a,b]=s[j];\n        I\
    \ x=a.x-o.x,y=a.y-o.y,u=b.x-a.x,v=b.y-a.y;\n        I den=d.x*v-d.y*u,num=x*v-y*u,w=x*d.y-y*d.x;\n\
    \        if (den<0) {den=-den;num=-num;w=-w;}\n        if (den) {\n          \
    \  if (num<0 || w<0 || w>den) continue;\n        } else {\n            if (w ||\
    \ num) continue;\n            // In the oracle choose a coordinate on the ray\
    \ and intersect scalar intervals.\n            const auto step=d.x?d.x:d.y;\n\
    \            I p=d.x?x:y,q=p+(d.x?u:v);\n            if (step<0) {p=-p;q=-q;}\n\
    \            if (std::max(p,q)<0) continue;\n            num=std::max(I(0),std::min(p,q));\
    \ den=std::abs(step);\n        }\n        const auto g=std::gcd(num,den);\n  \
    \      FirstRaySegmentHit r{j,U(num/g),U(den/g)};\n        if (!best || r.numerator*best->denominator<best->numerator*r.denominator)\n\
    \            best=r;\n    }\n    return best;\n}\nint main() {\n    std::mt19937\
    \ rng(8603);\n    auto point=[&](){return IntPoint{int(rng()%25)-12,int(rng()%25)-12};};\n\
    \    for (int t=0;t<7600;++t) {\n        auto o=point();\n        std::vector<RayHitSegment>\
    \ s(rng()%25);\n        std::vector<IntPoint> rays(rng()%85);\n        for (auto&\
    \ d:rays) {do{d=point();}while(d==IntPoint{});}\n        for (auto& e:s) e={point(),point()};\n\
    \        if (t%4==0 && !s.empty()) s[0]={ {o.x+1,o.y+1},{o.x+5,o.y+5} };\n   \
    \     if (t%5==0 && s.size()>1) s.back()=s.front();\n        if (t%7==0 && !rays.empty())\
    \ rays[0]={7,7};\n        const auto got=offline_ray_segment_hits(o,s,rays);\n\
    \        for (Z i=0;i<rays.size();++i) {\n            const auto expect=oracle(o,s,rays[i]);\n\
    \            assert(bool(got[i])==bool(expect));\n            if (expect) assert(got[i]->segment==expect->segment\
    \ &&\n                got[i]->numerator==expect->numerator && got[i]->denominator==expect->denominator);\n\
    \        }\n    }\n    constexpr I b=1000000000;\n    const RayHitSegment wide[]={{{b,-b},{b,b}},{{b-1,-b},{b-1,b}}};\n\
    \    const IntPoint rays[]={{2*b,0},{0,2*b},{-2*b,0}};\n    const auto exact=offline_ray_segment_hits({-b,0},wide,rays);\n\
    \    assert(exact[0] && exact[0]->segment==1 && exact[0]->numerator==2*b-1 &&\
    \ exact[0]->denominator==2*b);\n    assert(!exact[1] && !exact[2]);\n    std::vector<RayHitSegment>\
    \ walls;\n    for (int i=1;i<=1600;++i) walls.push_back({{i,-i},{i,i}});\n   \
    \ std::vector<IntPoint> queries(110000);\n    for (int i=0;i<110000;++i) queries[i]={i+1,-i};\n\
    \    const auto result=offline_ray_segment_hits({0,0},walls,queries);\n    for\
    \ (Z i=0;i<result.size();++i)\n        assert(result[i] && result[i]->segment==0\
    \ && result[i]->numerator==1 && result[i]->denominator==i+1);\n}\n"
  dependsOn:
  - daily/geometry/OfflineRaySegmentHits.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: tests/daily_offline_ray_segment_hits.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_offline_ray_segment_hits.cpp
layout: document
redirect_from:
- /library/tests/daily_offline_ray_segment_hits.cpp
- /library/tests/daily_offline_ray_segment_hits.cpp.html
title: tests/daily_offline_ray_segment_hits.cpp
---
