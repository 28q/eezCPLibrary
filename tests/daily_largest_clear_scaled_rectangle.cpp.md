---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/LargestClearScaledRectangle.hpp
    title: "\u77E9\u5F62\u969C\u5BB3\u7269\u3092\u907F\u3051\u308B\u56FA\u5B9A\u7E26\
      \u6A2A\u6BD4\u306E\u6700\u5927\u914D\u7F6E"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/LargestClearScaledRectangle.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/LargestClearScaledRectangle.hpp.html\n\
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
    #line 5 \"daily/geometry/LargestClearScaledRectangle.hpp\"\n#include <cstddef>\n\
    #line 7 \"daily/geometry/LargestClearScaledRectangle.hpp\"\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct ClearRectangleBox { IntPoint low,high; };\nstruct LargestClearScaledRectangle\
    \ { std::uint32_t scale; ClearRectangleBox rectangle; };\n\nnamespace clear_rectangle_detail\
    \ {\nusing I=std::int64_t;\nusing Id=std::size_t;\n\ninline void validate(ClearRectangleBox\
    \ b) {\n    constexpr I limit=1000000000;\n    if (b.low.x < -limit || b.high.x\
    \ > limit || b.low.x > b.high.x ||\n        b.low.y < -limit || b.high.y > limit\
    \ || b.low.y > b.high.y)\n        throw std::invalid_argument(\"rectangle placement\
    \ bounds outside coordinate domain\");\n}\n\ninline std::optional<ClearRectangleBox>\n\
    place(ClearRectangleBox box,std::span<const ClearRectangleBox> obstacles,I w,I\
    \ h) {\n    if (w>box.high.x-box.low.x || h>box.high.y-box.low.y) return std::nullopt;\n\
    \    const I x0=box.low.x,x1=box.high.x-w,y0=box.low.y,y1=box.high.y-h;\n    struct\
    \ Event { I x,low,high,delta; };\n    std::vector<Event> events;\n    std::vector<I>\
    \ ys{y0,y1+1};\n    for (const auto a:obstacles) {\n        const I l=std::max(x0,a.low.x-w+1),r=std::min(x1,a.high.x-1);\n\
    \        const I b=std::max(y0,a.low.y-h+1),t=std::min(y1,a.high.y-1);\n     \
    \   if (l>r || b>t) continue;\n        events.push_back({l,b,t+1,1});\n      \
    \  events.push_back({r+1,b,t+1,-1});\n        ys.push_back(b);\n        ys.push_back(t+1);\n\
    \    }\n    const auto rectangle=[&](I x,I y) {return ClearRectangleBox{ {x,y},{x+w,y+h}\
    \ };};\n    if (events.empty()) return rectangle(x0,y0);\n    std::sort(events.begin(),events.end(),[](auto\
    \ a,auto b){return a.x<b.x;});\n    std::sort(ys.begin(),ys.end());\n    ys.erase(std::unique(ys.begin(),ys.end()),ys.end());\n\
    \    const Id n=ys.size()-1;\n    struct Node { I minimum=0,lazy=0; };\n    std::vector<Node>\
    \ tree;\n    if (n>tree.max_size()/4) throw std::length_error(\"rectangle placement\
    \ coverage storage\");\n    tree.resize(4*n);\n    const auto add=[&](auto&& self,Id\
    \ v,Id l,Id r,Id a,Id b,I delta)->void {\n        if (b<=l || r<=a) return;\n\
    \        if (a<=l && r<=b) {\n            tree[v].lazy+=delta;\n            tree[v].minimum+=delta;\n\
    \            return;\n        }\n        const Id m=(l+r)/2;\n        self(self,2*v,l,m,a,b,delta);\n\
    \        self(self,2*v+1,m,r,a,b,delta);\n        tree[v].minimum=tree[v].lazy+std::min(tree[2*v].minimum,tree[2*v+1].minimum);\n\
    \    };\n\n    Id at=0;\n    I x=x0;\n    while (true) {\n        while (at<events.size()\
    \ && events[at].x==x) {\n            const auto e=events[at++];\n            const\
    \ Id a=std::lower_bound(ys.begin(),ys.end(),e.low)-ys.begin();\n            const\
    \ Id b=std::lower_bound(ys.begin(),ys.end(),e.high)-ys.begin();\n            add(add,1,0,n,a,b,e.delta);\n\
    \        }\n        if (!tree[1].minimum) {\n            Id v=1,l=0,r=n;\n   \
    \         while (r-l>1) {\n                const auto m=(l+r)/2;\n           \
    \     if (tree[2*v].minimum<=tree[2*v+1].minimum) {v*=2;r=m;}\n              \
    \  else {v=2*v+1;l=m;}\n            }\n            return rectangle(x,ys[l]);\n\
    \        }\n        if (at==events.size() || events[at].x>x1) break;\n       \
    \ x=events[at].x;\n    }\n    return std::nullopt;\n}\n} // namespace clear_rectangle_detail\n\
    \ninline std::optional<ClearRectangleBox>\nplace_clear_rectangle(ClearRectangleBox\
    \ box,std::span<const ClearRectangleBox> obstacles,\n                      std::uint32_t\
    \ width,std::uint32_t height) {\n    using namespace clear_rectangle_detail;\n\
    \    if (!width || !height) throw std::invalid_argument(\"rectangle placement\
    \ dimensions must be positive\");\n    validate(box);\n    for (const auto a:obstacles)\
    \ validate(a);\n    return place(box,obstacles,width,height);\n}\n\n// The closed\
    \ obstacles must be disjoint from the open interior of the placement.\ninline\
    \ LargestClearScaledRectangle\nlargest_clear_scaled_rectangle(ClearRectangleBox\
    \ box,std::span<const ClearRectangleBox> obstacles,\n                        \
    \       std::uint32_t unit_width=1,std::uint32_t unit_height=1) {\n    using namespace\
    \ clear_rectangle_detail;\n    if (!unit_width || !unit_height) throw std::invalid_argument(\"\
    rectangle aspect dimensions must be positive\");\n    validate(box);\n    for\
    \ (const auto a:obstacles) validate(a);\n    I lo=0,hi=1+std::min((box.high.x-box.low.x)/unit_width,(box.high.y-box.low.y)/unit_height);\n\
    \    ClearRectangleBox witness{box.low,box.low};\n    while (hi-lo>1) {\n    \
    \    const I mid=(hi+lo)/2;\n        if (const auto found=place(box,obstacles,mid*unit_width,mid*unit_height))\
    \ {\n            lo=mid;\n            witness=*found;\n        } else hi=mid;\n\
    \    }\n    return {static_cast<std::uint32_t>(lo),witness};\n}\n\n} // namespace\
    \ eez::daily\n#line 2 \"tests/daily_largest_clear_scaled_rectangle.cpp\"\n#include\
    \ <cassert>\n#include <limits>\n#include <random>\n\nusing namespace eez::daily;\n\
    using I=std::int64_t;\nusing U=std::uint32_t;\nusing Boxes=std::vector<ClearRectangleBox>;\n\
    \nstatic bool clear(ClearRectangleBox box,ClearRectangleBox p,const Boxes& obs)\
    \ {\n    if (p.low.x<box.low.x || p.low.y<box.low.y || p.high.x>box.high.x ||\
    \ p.high.y>box.high.y)\n        return false;\n    if (p.low.x==p.high.x || p.low.y==p.high.y)\
    \ return true;\n    for (const auto a:obs) {\n        const bool x=a.high.x>p.low.x\
    \ && a.low.x<p.high.x;\n        const bool y=a.high.y>p.low.y && a.low.y<p.high.y;\n\
    \        if (x && y) return false;\n    }\n    return true;\n}\n\nstatic bool\
    \ brute(ClearRectangleBox box,const Boxes& obs,I w,I h) {\n    for (auto x=box.low.x;x+w<=box.high.x;++x)\n\
    \        for (auto y=box.low.y;y+h<=box.high.y;++y)\n            if (clear(box,{\
    \ {x,y},{x+w,y+h} },obs)) return true;\n    return false;\n}\n\nstatic void verify(ClearRectangleBox\
    \ box,const Boxes& obs,U w,U h) {\n    U best=0;\n    for (U k=1;I(k)*w<=box.high.x-box.low.x\
    \ && I(k)*h<=box.high.y-box.low.y;++k)\n        if (brute(box,obs,I(k)*w,I(k)*h))\
    \ best=k;\n    const auto got=largest_clear_scaled_rectangle(box,obs,w,h);\n \
    \   assert(got.scale==best && clear(box,got.rectangle,obs));\n    assert(got.rectangle.high.x-got.rectangle.low.x==I(best)*w);\n\
    \    assert(got.rectangle.high.y-got.rectangle.low.y==I(best)*h);\n}\nstatic void\
    \ fixed(ClearRectangleBox box,const Boxes& obs,U w,U h) {\n    const auto got=place_clear_rectangle(box,obs,w,h);\n\
    \    assert(got.has_value()==brute(box,obs,w,h));\n    if (got) {\n        assert(clear(box,*got,obs));\n\
    \        assert(got->high.x-got->low.x==w && got->high.y-got->low.y==h);\n   \
    \ }\n}\n\nint main() {\n    const ClearRectangleBox small{ {0,0},{4,4} };\n  \
    \  verify(small,{{ {2,2},{2,2} }},1,1);\n    verify(small,{{ {2,1},{2,3} }},2,1);\n\
    \    verify(small,{{ {1,2},{3,2} }},1,2);\n    verify(small,{small},1,1);\n  \
    \  verify(small,{{ {-1,0},{0,4} }},1,1);\n    for (unsigned mask=0;mask<(1U<<9);++mask)\
    \ {\n        Boxes obs;\n        for (int i=0;i<9;++i) if ((mask>>i)&1) obs.push_back({\
    \ {i/3+1,i%3+1},{i/3+1,i%3+1} });\n        for (U w=1;w<=4;++w) for (U h=1;h<=4;++h)\
    \ {\n            verify(small,obs,w,h);\n            fixed(small,obs,w,h);\n \
    \       }\n    }\n\n    std::mt19937 rng(72277);\n    for (int i=0;i<17500;++i)\
    \ {\n        const auto r=[&]() {return I(rng()%19)-9;};\n        auto a=r(),b=r(),c=r(),d=r();\n\
    \        const ClearRectangleBox box{ {std::min(a,b),std::min(c,d)},{std::max(a,b),std::max(c,d)}\
    \ };\n        Boxes obs(rng()%14);\n        for (auto& z:obs) {\n            a=r();b=r();c=r();d=r();\n\
    \            if (i%4==0) b=a;\n            if (i%3==0) d=c;\n            z={ {std::min(a,b),std::min(c,d)},{std::max(a,b),std::max(c,d)}\
    \ };\n        }\n        verify(box,obs,1+rng()%8,1+rng()%8);\n        verify(box,obs,1,1);\n\
    \        fixed(box,obs,1+rng()%15,1+rng()%15);\n    }\n    constexpr I v=1000000000;\n\
    \    const ClearRectangleBox wide{ {-v,-v},{v,v} };\n    const auto p=largest_clear_scaled_rectangle(wide,Boxes{{\
    \ {0,0},{0,0} }});\n    assert(p.scale==v);\n    const auto q=largest_clear_scaled_rectangle(wide,Boxes{{\
    \ {-v,-1},{v,-1} }});\n    assert(q.scale==v+1);\n    const auto empty=largest_clear_scaled_rectangle(wide,{});\n\
    \    assert(empty.scale==2*v);\n    assert(!place_clear_rectangle(wide,{},std::numeric_limits<U>::max(),1));\n\
    \    bool threw=false;\n    try { (void)largest_clear_scaled_rectangle(small,{},0,1);\
    \ }\n    catch(const std::invalid_argument&) {threw=true;}\n    assert(threw);\n\
    }\n"
  code: "#include \"../daily/geometry/LargestClearScaledRectangle.hpp\"\n#include\
    \ <cassert>\n#include <limits>\n#include <random>\n\nusing namespace eez::daily;\n\
    using I=std::int64_t;\nusing U=std::uint32_t;\nusing Boxes=std::vector<ClearRectangleBox>;\n\
    \nstatic bool clear(ClearRectangleBox box,ClearRectangleBox p,const Boxes& obs)\
    \ {\n    if (p.low.x<box.low.x || p.low.y<box.low.y || p.high.x>box.high.x ||\
    \ p.high.y>box.high.y)\n        return false;\n    if (p.low.x==p.high.x || p.low.y==p.high.y)\
    \ return true;\n    for (const auto a:obs) {\n        const bool x=a.high.x>p.low.x\
    \ && a.low.x<p.high.x;\n        const bool y=a.high.y>p.low.y && a.low.y<p.high.y;\n\
    \        if (x && y) return false;\n    }\n    return true;\n}\n\nstatic bool\
    \ brute(ClearRectangleBox box,const Boxes& obs,I w,I h) {\n    for (auto x=box.low.x;x+w<=box.high.x;++x)\n\
    \        for (auto y=box.low.y;y+h<=box.high.y;++y)\n            if (clear(box,{\
    \ {x,y},{x+w,y+h} },obs)) return true;\n    return false;\n}\n\nstatic void verify(ClearRectangleBox\
    \ box,const Boxes& obs,U w,U h) {\n    U best=0;\n    for (U k=1;I(k)*w<=box.high.x-box.low.x\
    \ && I(k)*h<=box.high.y-box.low.y;++k)\n        if (brute(box,obs,I(k)*w,I(k)*h))\
    \ best=k;\n    const auto got=largest_clear_scaled_rectangle(box,obs,w,h);\n \
    \   assert(got.scale==best && clear(box,got.rectangle,obs));\n    assert(got.rectangle.high.x-got.rectangle.low.x==I(best)*w);\n\
    \    assert(got.rectangle.high.y-got.rectangle.low.y==I(best)*h);\n}\nstatic void\
    \ fixed(ClearRectangleBox box,const Boxes& obs,U w,U h) {\n    const auto got=place_clear_rectangle(box,obs,w,h);\n\
    \    assert(got.has_value()==brute(box,obs,w,h));\n    if (got) {\n        assert(clear(box,*got,obs));\n\
    \        assert(got->high.x-got->low.x==w && got->high.y-got->low.y==h);\n   \
    \ }\n}\n\nint main() {\n    const ClearRectangleBox small{ {0,0},{4,4} };\n  \
    \  verify(small,{{ {2,2},{2,2} }},1,1);\n    verify(small,{{ {2,1},{2,3} }},2,1);\n\
    \    verify(small,{{ {1,2},{3,2} }},1,2);\n    verify(small,{small},1,1);\n  \
    \  verify(small,{{ {-1,0},{0,4} }},1,1);\n    for (unsigned mask=0;mask<(1U<<9);++mask)\
    \ {\n        Boxes obs;\n        for (int i=0;i<9;++i) if ((mask>>i)&1) obs.push_back({\
    \ {i/3+1,i%3+1},{i/3+1,i%3+1} });\n        for (U w=1;w<=4;++w) for (U h=1;h<=4;++h)\
    \ {\n            verify(small,obs,w,h);\n            fixed(small,obs,w,h);\n \
    \       }\n    }\n\n    std::mt19937 rng(72277);\n    for (int i=0;i<17500;++i)\
    \ {\n        const auto r=[&]() {return I(rng()%19)-9;};\n        auto a=r(),b=r(),c=r(),d=r();\n\
    \        const ClearRectangleBox box{ {std::min(a,b),std::min(c,d)},{std::max(a,b),std::max(c,d)}\
    \ };\n        Boxes obs(rng()%14);\n        for (auto& z:obs) {\n            a=r();b=r();c=r();d=r();\n\
    \            if (i%4==0) b=a;\n            if (i%3==0) d=c;\n            z={ {std::min(a,b),std::min(c,d)},{std::max(a,b),std::max(c,d)}\
    \ };\n        }\n        verify(box,obs,1+rng()%8,1+rng()%8);\n        verify(box,obs,1,1);\n\
    \        fixed(box,obs,1+rng()%15,1+rng()%15);\n    }\n    constexpr I v=1000000000;\n\
    \    const ClearRectangleBox wide{ {-v,-v},{v,v} };\n    const auto p=largest_clear_scaled_rectangle(wide,Boxes{{\
    \ {0,0},{0,0} }});\n    assert(p.scale==v);\n    const auto q=largest_clear_scaled_rectangle(wide,Boxes{{\
    \ {-v,-1},{v,-1} }});\n    assert(q.scale==v+1);\n    const auto empty=largest_clear_scaled_rectangle(wide,{});\n\
    \    assert(empty.scale==2*v);\n    assert(!place_clear_rectangle(wide,{},std::numeric_limits<U>::max(),1));\n\
    \    bool threw=false;\n    try { (void)largest_clear_scaled_rectangle(small,{},0,1);\
    \ }\n    catch(const std::invalid_argument&) {threw=true;}\n    assert(threw);\n\
    }\n"
  dependsOn:
  - daily/geometry/LargestClearScaledRectangle.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: tests/daily_largest_clear_scaled_rectangle.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_largest_clear_scaled_rectangle.cpp
layout: document
redirect_from:
- /library/tests/daily_largest_clear_scaled_rectangle.cpp
- /library/tests/daily_largest_clear_scaled_rectangle.cpp.html
title: tests/daily_largest_clear_scaled_rectangle.cpp
---
