---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_largest_empty_rectangle.cpp
    title: tests/daily_largest_empty_rectangle.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/LargestEmptyRectangle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/LargestEmptyRectangle.hpp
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
    \    }\n    return best;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/LargestEmptyRectangle.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/LargestEmptyRectangle.hpp.html\n\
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
    \    }\n    return best;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/geometry/LargestEmptyRectangle.hpp
  requiredBy:
  - tests/daily_largest_empty_rectangle.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/LargestEmptyRectangle.hpp
layout: document
title: "\u758E\u306A\u70B9\u96C6\u5408\u3092\u907F\u3051\u308B\u6700\u5927\u306E\u7A7A\
  \u9577\u65B9\u5F62"
---

## 問題

軸平行の枠と、その中の整数点が与えられる。点を厳密な内部に含まない、枠内の軸平行長方形の最大面積を求める。点が辺や頂点にあってもよい。

## API

- `largest_empty_rectangle(box,points)`：枠は `EmptyRectangleBox{xl,xr,yl,yr}`、点は `EmptyRectanglePoint{x,y}`。最大面積 `area` と最適な枠 `box` を返す。
- 座標は符号付き64ビット全域。入力枠の面積は符号なし64ビットに収まること。逆転した枠、枠外の点、面積の上限超過は例外。
- 点の重複可。幅または高さが0の枠では面積0を返す。同値の候補が複数ならどれか1つを返す。

~~~cpp
#include "daily/geometry/LargestEmptyRectangle.hpp"
#include <cassert>
int main() {
    const eez::daily::EmptyRectanglePoint points[] = { {2,2} };
    const auto r=eez::daily::largest_empty_rectangle({0,4,0,4},points);
    assert(r.area==8);
}
~~~

## 計算量

入力点数を $N$、枠の厳密な内部にある点数を $I$（重複も数える）とする。
$U$ は、内部点の座標と枠の両端からなる異なる座標数を各軸で数えたときの小さい方。
$I=0$ なら、全入力点の検査だけで枠そのものを返す（時間 $O(N)$、追加領域 $O(1)$。空入力は定数）。
$I>0$ のときは時間 $O(N+UI\log(I+1))$、追加領域 $O(I)$。

最適な長方形の辺は、枠またはいずれかの点に接するまで広げられる。一方の軸で左右の辺を走査し、その間にある点の他方の座標を管理して最大の空き区間を求める。
