---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/ColoredNearestNeighbors.hpp
    title: "\u8272\u3092\u9664\u5916\u3059\u308B\u6700\u8FD1\u70B9\u3068\u7570\u8272\
      \u6700\u8FD1\u70B9\u5BFE"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/ColoredNearestNeighbors.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ColoredNearestNeighbors.hpp.html\n\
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
    #line 5 \"daily/geometry/ColoredNearestNeighbors.hpp\"\n#include <cstddef>\n#line\
    \ 7 \"daily/geometry/ColoredNearestNeighbors.hpp\"\n#include <limits>\n#include\
    \ <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <tuple>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n\
    class ColoredNearestNeighbors {\npublic:\n    using Color=std::int64_t;\n    struct\
    \ Site { IntPoint point; Color color; };\n    struct Neighbor { std::size_t id;\
    \ std::int64_t squared_distance; };\n    struct Pair { std::size_t first,second;\
    \ std::int64_t squared_distance; };\n\nprivate:\n    using Z=std::size_t;\n  \
    \  using I=std::int64_t;\n    using Score=std::pair<I,Z>;\n    struct Node {\n\
    \        IntPoint lo,hi;\n        Z min_id;\n        bool uniform;\n    };\n \
    \   std::vector<Site> sites_;\n    std::vector<Z> order_;\n    std::vector<Node>\
    \ boxes_;\n\n    static void check(IntPoint p) {\n        constexpr I bound=1000000000;\n\
    \        if (p.x < -bound || p.x > bound || p.y < -bound || p.y > bound)\n   \
    \         throw std::out_of_range(\"colored nearest coordinate out of range\"\
    );\n    }\n    static Z mid(Z l,Z r) { return l+(r-l)/2; }\n    Score lower(Z\
    \ m,IntPoint p) const {\n        const auto b=boxes_[m];\n        const IntPoint\
    \ q{std::clamp(p.x,b.lo.x,b.hi.x),std::clamp(p.y,b.lo.y,b.hi.y)};\n        return\
    \ {squared_distance(p,q),b.min_id};\n    }\n    void build(Z l,Z r,bool y) {\n\
    \        const auto m=mid(l,r);\n        std::nth_element(order_.begin()+l,order_.begin()+m,order_.begin()+r,[&](Z\
    \ a,Z b) {\n            const auto x=y?sites_[a].point.y:sites_[a].point.x;\n\
    \            const auto w=y?sites_[b].point.y:sites_[b].point.x;\n           \
    \ return std::pair{x,a}<std::pair{w,b};\n        });\n        const auto id=order_[m];\n\
    \        const auto [p,c]=sites_[id];\n        auto& node=boxes_[m];\n       \
    \ node={p,p,id,true};\n        auto child=[&](Z a,Z b) {\n            if (a==b)\
    \ return;\n            build(a,b,!y);\n            const auto q=mid(a,b);\n  \
    \          const auto x=boxes_[q];\n            node.lo={std::min(node.lo.x,x.lo.x),std::min(node.lo.y,x.lo.y)};\n\
    \            node.hi={std::max(node.hi.x,x.hi.x),std::max(node.hi.y,x.hi.y)};\n\
    \            node.min_id=std::min(node.min_id,x.min_id);\n            node.uniform=node.uniform\
    \ && x.uniform && c==sites_[order_[q]].color;\n        };\n        child(l,m);\
    \ child(m+1,r);\n    }\n    void nearby(Z l,Z r,IntPoint p,Color excluded,std::optional<Score>&\
    \ best) const {\n        if (l==r) return;\n        const auto m=mid(l,r),id=order_[m];\n\
    \        const auto s=sites_[id];\n        if ((boxes_[m].uniform && s.color==excluded)\
    \ || (best && lower(m,p)>=*best)) return;\n        if (s.color!=excluded) {\n\
    \            const Score k{squared_distance(p,s.point),id};\n            if (!best\
    \ || k<*best) best=k;\n        }\n        if (l<m && m+1<r && lower(mid(m+1,r),p)<lower(mid(l,m),p))\
    \ {\n            nearby(m+1,r,p,excluded,best); nearby(l,m,p,excluded,best);\n\
    \        } else {\n            nearby(l,m,p,excluded,best); nearby(m+1,r,p,excluded,best);\n\
    \        }\n    }\n\npublic:\n    explicit ColoredNearestNeighbors(std::span<const\
    \ Site> sites)\n        : sites_(sites.begin(),sites.end()),order_(sites.size()),boxes_(sites.size())\
    \ {\n        for (auto s:sites_) check(s.point);\n        std::iota(order_.begin(),order_.end(),Z{0});\n\
    \        if (!sites_.empty()) build(0,sites_.size(),false);\n    }\n    std::optional<Neighbor>\
    \ nearest_other(IntPoint p,Color excluded) const {\n        check(p);\n      \
    \  std::optional<Score> best;\n        nearby(0,sites_.size(),p,excluded,best);\n\
    \        if (!best) return std::nullopt;\n        return Neighbor{best->second,best->first};\n\
    \    }\n    std::optional<Neighbor> nearest_other(Z id) const {\n        const\
    \ auto s=sites_.at(id);\n        return nearest_other(s.point,s.color);\n    }\n\
    \    std::optional<Pair> closest_pair() const {\n        std::optional<std::tuple<I,Z,Z>>\
    \ best;\n        for (Z i=0;i<sites_.size();++i) if (auto p=nearest_other(i))\
    \ {\n            const auto k=std::tuple{p->squared_distance,std::min(i,p->id),std::max(i,p->id)};\n\
    \            if (!best || k<*best) best=k;\n            if (std::get<0>(*best)==0)\
    \ break; // The first endpoint of a zero pair has been reached.\n        }\n \
    \       if (!best) return std::nullopt;\n        const auto [d,i,j]=*best;\n \
    \       return Pair{i,j,d};\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"\
    tests/daily_colored_nearest_neighbors.cpp\"\n#include <cassert>\n#include <random>\n\
    using namespace eez::daily;\nusing C=ColoredNearestNeighbors;\nusing I=std::int64_t;\n\
    using Z=std::size_t;\nI sq(IntPoint a,IntPoint b) {\n    const auto x=a.x-b.x,y=a.y-b.y;\n\
    \    return x*x+y*y;\n}\nvoid check(const C& index,std::span<const C::Site> p,IntPoint\
    \ q,I excluded) {\n    std::optional<std::pair<I,Z>> best;\n    for (Z i=0;i<p.size();++i)\
    \ if (p[i].color!=excluded) {\n        auto score=std::pair{sq(p[i].point,q),i};\n\
    \        if (!best || score<*best) best=score;\n    }\n    const auto got=index.nearest_other(q,excluded);\n\
    \    assert(bool(got)==bool(best));\n    if (best) assert(got->squared_distance==best->first\
    \ && got->id==best->second);\n}\nint main() {\n    std::mt19937 rng(9633);\n \
    \   for (int t=0;t<4400;++t) {\n        std::vector<C::Site> sites(rng()%50);\n\
    \        auto xy=[&](){return IntPoint{int(rng()%15)-7,int(rng()%15)-7};};\n \
    \       for (auto& s:sites) s={xy(),int(rng()%6)-3};\n        const C index(sites);\n\
    \        std::optional<std::tuple<I,Z,Z>> best;\n        for (Z i=0;i<sites.size();++i)\
    \ {\n            check(index,sites,sites[i].point,sites[i].color);\n         \
    \   check(index,sites,xy(),int(rng()%8)-4);\n            for (auto j=i+1;j<sites.size();++j)\
    \ if (sites[i].color!=sites[j].color) {\n                auto key=std::tuple{sq(sites[i].point,sites[j].point),i,j};\n\
    \                if (!best || key<*best) best=key;\n            }\n        }\n\
    \        const auto got=index.closest_pair();\n        assert(bool(got)==bool(best));\n\
    \        if (best) assert((std::tuple{got->squared_distance,got->first,got->second}==*best));\n\
    \    }\n    constexpr I c=1000000000;\n    const I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \    const C::Site wide[]={{{-c,-c},lo},{{c,c},hi}};\n    assert(C(wide).nearest_other(0)->squared_distance==8*c*c);\n\
    \    const C::Site tied[]={{{0,0},0},{{-1,0},1},{{1,0},2},{{1,0},1},{{0,0},3}};\n\
    \    const C tie(tied);\n    const auto g=tie.closest_pair();\n    assert(g &&\
    \ g->first==0 && g->second==4 && g->squared_distance==0);\n    assert(tie.nearest_other({0,0},0)->id==4);\n\
    \    assert(tie.nearest_other({0,1},3)->id==0);\n    std::vector<C::Site> big(200000);\n\
    \    for (int i=0;i<200000;++i) big[i]={{i,0},7};\n    const C same(big);\n  \
    \  assert(!same.closest_pair() && !same.nearest_other({0,0},7));\n    big.back().color=8;\n\
    \    const C two(big);\n    const auto r=two.closest_pair();\n    assert(r &&\
    \ r->first==199998 && r->second==199999 && r->squared_distance==1);\n}\n"
  code: "#include \"../daily/geometry/ColoredNearestNeighbors.hpp\"\n#include <cassert>\n\
    #include <random>\nusing namespace eez::daily;\nusing C=ColoredNearestNeighbors;\n\
    using I=std::int64_t;\nusing Z=std::size_t;\nI sq(IntPoint a,IntPoint b) {\n \
    \   const auto x=a.x-b.x,y=a.y-b.y;\n    return x*x+y*y;\n}\nvoid check(const\
    \ C& index,std::span<const C::Site> p,IntPoint q,I excluded) {\n    std::optional<std::pair<I,Z>>\
    \ best;\n    for (Z i=0;i<p.size();++i) if (p[i].color!=excluded) {\n        auto\
    \ score=std::pair{sq(p[i].point,q),i};\n        if (!best || score<*best) best=score;\n\
    \    }\n    const auto got=index.nearest_other(q,excluded);\n    assert(bool(got)==bool(best));\n\
    \    if (best) assert(got->squared_distance==best->first && got->id==best->second);\n\
    }\nint main() {\n    std::mt19937 rng(9633);\n    for (int t=0;t<4400;++t) {\n\
    \        std::vector<C::Site> sites(rng()%50);\n        auto xy=[&](){return IntPoint{int(rng()%15)-7,int(rng()%15)-7};};\n\
    \        for (auto& s:sites) s={xy(),int(rng()%6)-3};\n        const C index(sites);\n\
    \        std::optional<std::tuple<I,Z,Z>> best;\n        for (Z i=0;i<sites.size();++i)\
    \ {\n            check(index,sites,sites[i].point,sites[i].color);\n         \
    \   check(index,sites,xy(),int(rng()%8)-4);\n            for (auto j=i+1;j<sites.size();++j)\
    \ if (sites[i].color!=sites[j].color) {\n                auto key=std::tuple{sq(sites[i].point,sites[j].point),i,j};\n\
    \                if (!best || key<*best) best=key;\n            }\n        }\n\
    \        const auto got=index.closest_pair();\n        assert(bool(got)==bool(best));\n\
    \        if (best) assert((std::tuple{got->squared_distance,got->first,got->second}==*best));\n\
    \    }\n    constexpr I c=1000000000;\n    const I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \    const C::Site wide[]={{{-c,-c},lo},{{c,c},hi}};\n    assert(C(wide).nearest_other(0)->squared_distance==8*c*c);\n\
    \    const C::Site tied[]={{{0,0},0},{{-1,0},1},{{1,0},2},{{1,0},1},{{0,0},3}};\n\
    \    const C tie(tied);\n    const auto g=tie.closest_pair();\n    assert(g &&\
    \ g->first==0 && g->second==4 && g->squared_distance==0);\n    assert(tie.nearest_other({0,0},0)->id==4);\n\
    \    assert(tie.nearest_other({0,1},3)->id==0);\n    std::vector<C::Site> big(200000);\n\
    \    for (int i=0;i<200000;++i) big[i]={{i,0},7};\n    const C same(big);\n  \
    \  assert(!same.closest_pair() && !same.nearest_other({0,0},7));\n    big.back().color=8;\n\
    \    const C two(big);\n    const auto r=two.closest_pair();\n    assert(r &&\
    \ r->first==199998 && r->second==199999 && r->squared_distance==1);\n}\n"
  dependsOn:
  - daily/geometry/ColoredNearestNeighbors.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: tests/daily_colored_nearest_neighbors.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_colored_nearest_neighbors.cpp
layout: document
redirect_from:
- /library/tests/daily_colored_nearest_neighbors.cpp
- /library/tests/daily_colored_nearest_neighbors.cpp.html
title: tests/daily_colored_nearest_neighbors.cpp
---
