---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/LargestEmptyRectangle.hpp
    title: "\u758E\u306A\u70B9\u96C6\u5408\u3092\u907F\u3051\u308B\u6700\u5927\u306E\
      \u7A7A\u9577\u65B9\u5F62"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/LargestEmptyRectangle.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/LargestEmptyRectangle.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <iterator>\n\
    #include <limits>\n#include <set>\n#include <span>\n#include <stdexcept>\n#include\
    \ <tuple>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n\
    struct EmptyRectanglePoint { std::int64_t x,y; };\nstruct EmptyRectangleBox {\
    \ std::int64_t xl,xr,yl,yr; };\nstruct LargestEmptyRectangle { EmptyRectangleBox\
    \ box; std::uint64_t area; };\n\ninline LargestEmptyRectangle largest_empty_rectangle(\n\
    \    EmptyRectangleBox box,std::span<const EmptyRectanglePoint> points) {\n  \
    \  using I=std::int64_t;\n    using U=std::uint64_t;\n    auto gap=[](I hi,I lo){return\
    \ U(hi)-U(lo);};\n    if (box.xl>box.xr || box.yl>box.yr) throw std::invalid_argument(\"\
    inverted empty-rectangle box\");\n    const auto width=gap(box.xr,box.xl),height=gap(box.yr,box.yl);\n\
    \    if (height && width>std::numeric_limits<U>::max()/height)\n        throw\
    \ std::overflow_error(\"empty-rectangle bounding area exceeds uint64\");\n   \
    \ std::vector<EmptyRectanglePoint> interior;\n    std::vector<I> xs{box.xl,box.xr},ys{box.yl,box.yr};\n\
    \    for (auto [x,y]:points) {\n        if (x<box.xl || x>box.xr || y<box.yl ||\
    \ y>box.yr)\n            throw std::invalid_argument(\"empty-rectangle point outside\
    \ box\");\n        if (x==box.xl || x==box.xr || y==box.yl || y==box.yr) continue;\n\
    \        interior.push_back({x,y}); xs.push_back(x); ys.push_back(y);\n    }\n\
    \    if (interior.empty()) return {box,width*height};\n    auto sort_unique=[](std::vector<I>&\
    \ v) {\n        std::sort(v.begin(),v.end());\n        v.erase(std::unique(v.begin(),v.end()),v.end());\n\
    \    };\n    sort_unique(xs); sort_unique(ys);\n    const bool transpose=xs.size()>ys.size();\n\
    \    if (transpose) {\n        std::swap(xs,ys);\n        std::swap(box.xl,box.yl);\
    \ std::swap(box.xr,box.yr);\n        for (auto& p:interior) std::swap(p.x,p.y);\n\
    \    }\n\n    std::vector<std::vector<I>> by_x(xs.size());\n    for (auto p:interior)\
    \ {\n        const auto x=std::lower_bound(xs.begin(),xs.end(),p.x)-xs.begin();\n\
    \        by_x[x].push_back(p.y);\n    }\n    using Gap=std::tuple<U,I,I>;\n  \
    \  auto segment=[&](I l,I r){return Gap{gap(r,l),l,r};};\n    LargestEmptyRectangle\
    \ best{ {box.xl,box.xl,box.yl,box.yr},0 };\n    for (std::size_t i=0;i+1<xs.size();++i)\
    \ {\n        std::set<I> cuts{box.yl,box.yr};\n        std::set<Gap> gaps{segment(box.yl,box.yr)};\n\
    \        for (auto j=i+1;j<xs.size();++j) {\n            if (j!=i+1) for (auto\
    \ y:by_x[j-1]) {\n                const auto [it,inserted]=cuts.insert(y);\n \
    \               if (!inserted) continue;\n                const auto lo=*std::prev(it),hi=*std::next(it);\n\
    \                gaps.erase(segment(lo,hi));\n                gaps.insert(segment(lo,y));\
    \ gaps.insert(segment(y,hi));\n            }\n            const auto [h,low,high]=*gaps.rbegin();\n\
    \            const auto area=h*gap(xs[j],xs[i]);\n            if (area>best.area)\
    \ best={{xs[i],xs[j],low,high},area};\n        }\n    }\n    if (transpose) {\n\
    \        std::swap(best.box.xl,best.box.yl);\n        std::swap(best.box.xr,best.box.yr);\n\
    \    }\n    return best;\n}\n\n} // namespace eez::daily\n#line 2 \"tests/daily_largest_empty_rectangle.cpp\"\
    \n#include <cassert>\n#include <random>\nusing namespace eez::daily;\nusing I=std::int64_t;\n\
    using U=std::uint64_t;\n\nbool empty(EmptyRectangleBox a,std::span<const EmptyRectanglePoint>\
    \ p) {\n    for (auto [x,y]:p) if (a.xl<x && x<a.xr && a.yl<y && y<a.yr) return\
    \ false;\n    return true;\n}\nvoid check(EmptyRectangleBox box,const std::vector<EmptyRectanglePoint>&\
    \ p) {\n    U best=0;\n    for (I l=box.xl;l<=box.xr;++l) for (I r=l;r<=box.xr;++r)\n\
    \        for (I b=box.yl;b<=box.yr;++b) for (I t=b;t<=box.yr;++t)\n          \
    \  if (empty({l,r,b,t},p)) best=std::max(best,U((r-l)*(t-b)));\n    const auto\
    \ sol=largest_empty_rectangle(box,p);\n    const auto [l,r,b,t]=sol.box;\n   \
    \ assert(sol.area==best && U((r-l)*(t-b))==best && empty(sol.box,p));\n    assert(box.xl<=l\
    \ && l<=r && r<=box.xr && box.yl<=b && b<=t && t<=box.yr);\n}\nint main() {\n\
    \    for (unsigned mask=0;mask<(1U<<9);++mask) {\n        std::vector<EmptyRectanglePoint>\
    \ p;\n        for (int k=0;k<9;++k) if ((mask>>k)&1U) p.push_back({k/3+1,k%3+1});\n\
    \        check({0,4,0,4},p);\n    }\n    std::mt19937 rng(8997);\n    for (int\
    \ i=0;i<3300;++i) {\n        const int w=rng()%10,h=rng()%10;\n        std::vector<EmptyRectanglePoint>\
    \ p(rng()%22);\n        for (auto& v:p) v={int(rng()%(w+1))-3,int(rng()%(h+1))-4};\n\
    \        check({-3,w-3,-4,h-4},p);\n    }\n    constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \    const EmptyRectanglePoint boundary[]={{0,1},{hi,0},{lo,1}};\n    assert(largest_empty_rectangle({lo,hi,0,1},boundary).area==std::numeric_limits<U>::max());\n\
    \    try { largest_empty_rectangle({lo,hi,0,2},boundary); assert(false); }\n \
    \   catch (const std::overflow_error&) {}\n    try { largest_empty_rectangle({lo,-1,0,1},boundary);\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n    std::vector<EmptyRectanglePoint>\
    \ big(100000);\n    for (int i=0;i<100000;++i) big[i]={i+1,10};\n    assert(largest_empty_rectangle({0,100001,0,20},big).area==1000010);\n\
    }\n"
  code: "#include \"../daily/geometry/LargestEmptyRectangle.hpp\"\n#include <cassert>\n\
    #include <random>\nusing namespace eez::daily;\nusing I=std::int64_t;\nusing U=std::uint64_t;\n\
    \nbool empty(EmptyRectangleBox a,std::span<const EmptyRectanglePoint> p) {\n \
    \   for (auto [x,y]:p) if (a.xl<x && x<a.xr && a.yl<y && y<a.yr) return false;\n\
    \    return true;\n}\nvoid check(EmptyRectangleBox box,const std::vector<EmptyRectanglePoint>&\
    \ p) {\n    U best=0;\n    for (I l=box.xl;l<=box.xr;++l) for (I r=l;r<=box.xr;++r)\n\
    \        for (I b=box.yl;b<=box.yr;++b) for (I t=b;t<=box.yr;++t)\n          \
    \  if (empty({l,r,b,t},p)) best=std::max(best,U((r-l)*(t-b)));\n    const auto\
    \ sol=largest_empty_rectangle(box,p);\n    const auto [l,r,b,t]=sol.box;\n   \
    \ assert(sol.area==best && U((r-l)*(t-b))==best && empty(sol.box,p));\n    assert(box.xl<=l\
    \ && l<=r && r<=box.xr && box.yl<=b && b<=t && t<=box.yr);\n}\nint main() {\n\
    \    for (unsigned mask=0;mask<(1U<<9);++mask) {\n        std::vector<EmptyRectanglePoint>\
    \ p;\n        for (int k=0;k<9;++k) if ((mask>>k)&1U) p.push_back({k/3+1,k%3+1});\n\
    \        check({0,4,0,4},p);\n    }\n    std::mt19937 rng(8997);\n    for (int\
    \ i=0;i<3300;++i) {\n        const int w=rng()%10,h=rng()%10;\n        std::vector<EmptyRectanglePoint>\
    \ p(rng()%22);\n        for (auto& v:p) v={int(rng()%(w+1))-3,int(rng()%(h+1))-4};\n\
    \        check({-3,w-3,-4,h-4},p);\n    }\n    constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \    const EmptyRectanglePoint boundary[]={{0,1},{hi,0},{lo,1}};\n    assert(largest_empty_rectangle({lo,hi,0,1},boundary).area==std::numeric_limits<U>::max());\n\
    \    try { largest_empty_rectangle({lo,hi,0,2},boundary); assert(false); }\n \
    \   catch (const std::overflow_error&) {}\n    try { largest_empty_rectangle({lo,-1,0,1},boundary);\
    \ assert(false); }\n    catch (const std::invalid_argument&) {}\n    std::vector<EmptyRectanglePoint>\
    \ big(100000);\n    for (int i=0;i<100000;++i) big[i]={i+1,10};\n    assert(largest_empty_rectangle({0,100001,0,20},big).area==1000010);\n\
    }\n"
  dependsOn:
  - daily/geometry/LargestEmptyRectangle.hpp
  isVerificationFile: false
  path: tests/daily_largest_empty_rectangle.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_largest_empty_rectangle.cpp
layout: document
redirect_from:
- /library/tests/daily_largest_empty_rectangle.cpp
- /library/tests/daily_largest_empty_rectangle.cpp.html
title: tests/daily_largest_empty_rectangle.cpp
---
