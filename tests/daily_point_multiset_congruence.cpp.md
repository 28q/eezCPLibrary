---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/PointMultisetCongruence.hpp
    title: "\u70B9\u306E\u591A\u91CD\u96C6\u5408\u306E\u5408\u540C\u5224\u5B9A"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/PointMultisetCongruence.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PointMultisetCongruence.hpp.html\n\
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
    #line 5 \"daily/geometry/PointMultisetCongruence.hpp\"\n#include <cstddef>\n#line\
    \ 7 \"daily/geometry/PointMultisetCongruence.hpp\"\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct PointMultisetCongruence {\n   \
    \ IntPoint source_anchor,target_anchor,source_axis,target_axis;\n    bool reflected;\n\
    };\n\ninline std::optional<PointMultisetCongruence> point_multiset_congruence(\n\
    \    std::span<const IntPoint> source,std::span<const IntPoint> target,bool allow_reflection=false)\
    \ {\n    using I=std::int64_t;\n    using Entry=std::pair<IntPoint,std::size_t>;\n\
    \    using Signature=std::vector<std::tuple<I,I,std::size_t>>;\n    auto group=[](std::span<const\
    \ IntPoint> points) {\n        std::vector<IntPoint> sorted(points.begin(),points.end());\n\
    \        for (auto p:sorted) {\n            constexpr I bound=1000000000;\n  \
    \          if (p.x < -bound || p.x > bound || p.y < -bound || p.y > bound)\n \
    \               throw std::out_of_range(\"congruence coordinate out of range\"\
    );\n        }\n        std::sort(sorted.begin(),sorted.end());\n        std::vector<Entry>\
    \ out;\n        for (auto p:sorted) {\n            if (out.empty() || out.back().first!=p)\
    \ out.emplace_back(p,1);\n            else ++out.back().second;\n        }\n \
    \       return out;\n    };\n    if (source.size()!=target.size()) return std::nullopt;\n\
    \    const auto s=group(source),t=group(target);\n    if (s.size()!=t.size())\
    \ return std::nullopt;\n    if (s.empty()) return PointMultisetCongruence{ {0,0},{0,0},{1,0},{1,0},false\
    \ };\n    if (s.size()==1)\n        return PointMultisetCongruence{s[0].first,t[0].first,{1,0},{1,0},false};\n\
    \n    auto diameter=[](const auto& p) {\n        std::tuple<I,std::size_t,std::size_t>\
    \ best{0,0,0};\n        for (std::size_t i=0;i<p.size();++i)\n            for\
    \ (auto j=i+1;j<p.size();++j) {\n                const auto v=squared_distance(p[i].first,p[j].first);\n\
    \                if (v>std::get<0>(best)) best={v,i,j};\n            }\n     \
    \   return best;\n    };\n    const auto [distance,si,sj]=diameter(s);\n    if\
    \ (std::get<0>(diameter(t))!=distance) return std::nullopt;\n\n    auto delta=[](IntPoint\
    \ b,IntPoint a){return IntPoint{b.x-a.x,b.y-a.y};};\n    auto make=[](const auto&\
    \ p,IntPoint a,IntPoint d,Signature& out) {\n        out.clear();\n        for\
    \ (auto [q,multiplicity]:p) {\n            const I x=q.x-a.x,y=q.y-a.y;\n    \
    \        out.emplace_back(d.x*x+d.y*y,d.x*y-d.y*x,multiplicity);\n        }\n\
    \        std::sort(out.begin(),out.end());\n    };\n    const auto a=s[si].first,d=delta(s[sj].first,a);\n\
    \    Signature base,mirror,check;\n    make(s,a,d,base);\n    if (allow_reflection)\
    \ {\n        mirror=base;\n        for (auto& q:mirror) std::get<1>(q)=-std::get<1>(q);\n\
    \        std::sort(mirror.begin(),mirror.end());\n    }\n    check.reserve(t.size());\n\
    \    auto try_axis=[&](IntPoint p,IntPoint q)->std::optional<PointMultisetCongruence>\
    \ {\n        const auto dir=delta(q,p);\n        make(t,p,dir,check);\n      \
    \  if (check==base) return PointMultisetCongruence{a,p,d,dir,false};\n       \
    \ if (allow_reflection && check==mirror) return PointMultisetCongruence{a,p,d,dir,true};\n\
    \        return std::nullopt;\n    };\n    for (std::size_t i=0;i<t.size();++i)\n\
    \        for (auto j=i+1;j<t.size();++j) {\n            const auto p=t[i].first,q=t[j].first;\n\
    \            if (squared_distance(p,q)!=distance) continue;\n            if (auto\
    \ x=try_axis(p,q)) return x;\n            if (auto x=try_axis(q,p)) return x;\n\
    \        }\n    return std::nullopt;\n}\n\n} // namespace eez::daily\n#line 2\
    \ \"tests/daily_point_multiset_congruence.cpp\"\n#include <cassert>\n#include\
    \ <functional>\n#include <random>\nusing namespace eez::daily;\nusing I=std::int64_t;\n\
    using Points=std::vector<IntPoint>;\n\nbool oracle(const Points& a,const Points&\
    \ b,bool reflections) {\n    if (a.size()!=b.size()) return false;\n    std::vector<std::size_t>\
    \ ids(a.size());\n    std::vector<bool> used(a.size());\n    auto dfs=[&](auto&&\
    \ self,std::size_t i)->bool {\n        if (i==a.size()) return true;\n       \
    \ for (std::size_t j=0;j<b.size();++j) if (!used[j]) {\n            bool ok=true;\n\
    \            for (std::size_t k=0;k<i;++k)\n                if (squared_distance(a[i],a[k])!=squared_distance(b[j],b[ids[k]]))\
    \ ok=false;\n            if (!reflections) for (std::size_t k=0;k<i;++k)\n   \
    \             for (auto l=k+1;l<i;++l)\n                    if (orientation(a[k],a[l],a[i])!=orientation(b[ids[k]],b[ids[l]],b[j]))\
    \ ok=false;\n            if (!ok) continue;\n            used[j]=true; ids[i]=j;\n\
    \            if (self(self,i+1)) return true;\n            used[j]=false;\n  \
    \      }\n        return false;\n    };\n    return dfs(dfs,0);\n}\nvoid check(const\
    \ Points& a,const Points& b,bool reflections) {\n    const auto r=point_multiset_congruence(a,b,reflections);\n\
    \    assert(bool(r)==oracle(a,b,reflections));\n    if (!r) return;\n    assert(!r->reflected\
    \ || reflections);\n    auto [p,q,u,v,mirror]=*r;\n    const auto len=u.x*u.x+u.y*u.y;\n\
    \    assert(len && v.x*v.x+v.y*v.y==len);\n    Points got;\n    for (auto x:a)\
    \ {\n        const I px=x.x-p.x,py=x.y-p.y;\n        I dot=px*u.x+py*u.y,cross=py*u.x-px*u.y;\n\
    \        if (mirror) cross=-cross;\n        const auto dx=dot*v.x-cross*v.y,dy=dot*v.y+cross*v.x;\n\
    \        assert(dx%len==0 && dy%len==0);\n        got.push_back({q.x+dx/len,q.y+dy/len});\n\
    \    }\n    auto expected=b;\n    std::sort(got.begin(),got.end()); std::sort(expected.begin(),expected.end());\n\
    \    assert(got==expected);\n}\nint main() {\n    const Points a1={{0,0},{0,1},{1,0}},\
    \ b1={{2,0},{3,0},{3,1}};\n    const Points a2={{1,0},{1,1},{3,0}}, b2={{-1,0},{-1,1},{-3,0}};\n\
    \    const Points a3={{0,0},{2,9},{10,-2},{-6,-7}};\n    const Points a4={{10,5},{-9,3},{1,-5},{-6,-5},{6,9},{-9,0}};\n\
    \    const Points b4={{-7,-10},{-10,-5},{5,4},{9,0},{0,-10},{-10,-2}};\n    assert(point_multiset_congruence(a1,b1)\
    \ && !point_multiset_congruence(a2,b2));\n    assert(point_multiset_congruence(a3,a3)\
    \ && point_multiset_congruence(a4,b4));\n    check(a2,b2,true);\n    std::mt19937\
    \ rng(23401);\n    for (int t=0;t<4500;++t) {\n        Points a(rng()%8),b(a.size());\n\
    \        for (auto& x:a) x={5*(int(rng()%5)-2),5*(int(rng()%5)-2)};\n        if\
    \ (t%3==0) for (auto& x:b) x={int(rng()%11)-5,int(rng()%11)-5};\n        else\
    \ for (std::size_t i=0;i<a.size();++i) {\n            auto x=a[i].x,y=a[i].y;\n\
    \            if (t%3==1) y=-y;\n            b[i]={(3*x-4*y)/5+1,(4*x+3*y)/5-2};\n\
    \        }\n        std::shuffle(a.begin(),a.end(),rng);\n        std::shuffle(b.begin(),b.end(),rng);\n\
    \        check(a,b,false); check(a,b,true);\n    }\n    constexpr I L=1000000000;\n\
    \    const Points extreme={{-L,-L},{-L,L},{L,L},{0,1},{0,1}};\n    auto rot=extreme;\n\
    \    for (auto& p:rot) p={-p.y,p.x};\n    assert(point_multiset_congruence(extreme,rot));\n\
    \    rot.back()={0,0};\n    assert(!point_multiset_congruence(extreme,rot,true));\n\
    \    const Points invalid={{L+1,0}};\n    try { point_multiset_congruence(invalid,invalid);\
    \ assert(false); }\n    catch (const std::out_of_range&) {}\n}\n"
  code: "#include \"../daily/geometry/PointMultisetCongruence.hpp\"\n#include <cassert>\n\
    #include <functional>\n#include <random>\nusing namespace eez::daily;\nusing I=std::int64_t;\n\
    using Points=std::vector<IntPoint>;\n\nbool oracle(const Points& a,const Points&\
    \ b,bool reflections) {\n    if (a.size()!=b.size()) return false;\n    std::vector<std::size_t>\
    \ ids(a.size());\n    std::vector<bool> used(a.size());\n    auto dfs=[&](auto&&\
    \ self,std::size_t i)->bool {\n        if (i==a.size()) return true;\n       \
    \ for (std::size_t j=0;j<b.size();++j) if (!used[j]) {\n            bool ok=true;\n\
    \            for (std::size_t k=0;k<i;++k)\n                if (squared_distance(a[i],a[k])!=squared_distance(b[j],b[ids[k]]))\
    \ ok=false;\n            if (!reflections) for (std::size_t k=0;k<i;++k)\n   \
    \             for (auto l=k+1;l<i;++l)\n                    if (orientation(a[k],a[l],a[i])!=orientation(b[ids[k]],b[ids[l]],b[j]))\
    \ ok=false;\n            if (!ok) continue;\n            used[j]=true; ids[i]=j;\n\
    \            if (self(self,i+1)) return true;\n            used[j]=false;\n  \
    \      }\n        return false;\n    };\n    return dfs(dfs,0);\n}\nvoid check(const\
    \ Points& a,const Points& b,bool reflections) {\n    const auto r=point_multiset_congruence(a,b,reflections);\n\
    \    assert(bool(r)==oracle(a,b,reflections));\n    if (!r) return;\n    assert(!r->reflected\
    \ || reflections);\n    auto [p,q,u,v,mirror]=*r;\n    const auto len=u.x*u.x+u.y*u.y;\n\
    \    assert(len && v.x*v.x+v.y*v.y==len);\n    Points got;\n    for (auto x:a)\
    \ {\n        const I px=x.x-p.x,py=x.y-p.y;\n        I dot=px*u.x+py*u.y,cross=py*u.x-px*u.y;\n\
    \        if (mirror) cross=-cross;\n        const auto dx=dot*v.x-cross*v.y,dy=dot*v.y+cross*v.x;\n\
    \        assert(dx%len==0 && dy%len==0);\n        got.push_back({q.x+dx/len,q.y+dy/len});\n\
    \    }\n    auto expected=b;\n    std::sort(got.begin(),got.end()); std::sort(expected.begin(),expected.end());\n\
    \    assert(got==expected);\n}\nint main() {\n    const Points a1={{0,0},{0,1},{1,0}},\
    \ b1={{2,0},{3,0},{3,1}};\n    const Points a2={{1,0},{1,1},{3,0}}, b2={{-1,0},{-1,1},{-3,0}};\n\
    \    const Points a3={{0,0},{2,9},{10,-2},{-6,-7}};\n    const Points a4={{10,5},{-9,3},{1,-5},{-6,-5},{6,9},{-9,0}};\n\
    \    const Points b4={{-7,-10},{-10,-5},{5,4},{9,0},{0,-10},{-10,-2}};\n    assert(point_multiset_congruence(a1,b1)\
    \ && !point_multiset_congruence(a2,b2));\n    assert(point_multiset_congruence(a3,a3)\
    \ && point_multiset_congruence(a4,b4));\n    check(a2,b2,true);\n    std::mt19937\
    \ rng(23401);\n    for (int t=0;t<4500;++t) {\n        Points a(rng()%8),b(a.size());\n\
    \        for (auto& x:a) x={5*(int(rng()%5)-2),5*(int(rng()%5)-2)};\n        if\
    \ (t%3==0) for (auto& x:b) x={int(rng()%11)-5,int(rng()%11)-5};\n        else\
    \ for (std::size_t i=0;i<a.size();++i) {\n            auto x=a[i].x,y=a[i].y;\n\
    \            if (t%3==1) y=-y;\n            b[i]={(3*x-4*y)/5+1,(4*x+3*y)/5-2};\n\
    \        }\n        std::shuffle(a.begin(),a.end(),rng);\n        std::shuffle(b.begin(),b.end(),rng);\n\
    \        check(a,b,false); check(a,b,true);\n    }\n    constexpr I L=1000000000;\n\
    \    const Points extreme={{-L,-L},{-L,L},{L,L},{0,1},{0,1}};\n    auto rot=extreme;\n\
    \    for (auto& p:rot) p={-p.y,p.x};\n    assert(point_multiset_congruence(extreme,rot));\n\
    \    rot.back()={0,0};\n    assert(!point_multiset_congruence(extreme,rot,true));\n\
    \    const Points invalid={{L+1,0}};\n    try { point_multiset_congruence(invalid,invalid);\
    \ assert(false); }\n    catch (const std::out_of_range&) {}\n}\n"
  dependsOn:
  - daily/geometry/PointMultisetCongruence.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: tests/daily_point_multiset_congruence.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_point_multiset_congruence.cpp
layout: document
redirect_from:
- /library/tests/daily_point_multiset_congruence.cpp
- /library/tests/daily_point_multiset_congruence.cpp.html
title: tests/daily_point_multiset_congruence.cpp
---
