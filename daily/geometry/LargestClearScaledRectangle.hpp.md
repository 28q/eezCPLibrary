---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_largest_clear_scaled_rectangle.cpp
    title: tests/daily_largest_clear_scaled_rectangle.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/LargestClearScaledRectangle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/LargestClearScaledRectangle.hpp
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
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/LargestClearScaledRectangle.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/LargestClearScaledRectangle.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct ClearRectangleBox { IntPoint low,high;\
    \ };\nstruct LargestClearScaledRectangle { std::uint32_t scale; ClearRectangleBox\
    \ rectangle; };\n\nnamespace clear_rectangle_detail {\nusing I=std::int64_t;\n\
    using Id=std::size_t;\n\ninline void validate(ClearRectangleBox b) {\n    constexpr\
    \ I limit=1000000000;\n    if (b.low.x < -limit || b.high.x > limit || b.low.x\
    \ > b.high.x ||\n        b.low.y < -limit || b.high.y > limit || b.low.y > b.high.y)\n\
    \        throw std::invalid_argument(\"rectangle placement bounds outside coordinate\
    \ domain\");\n}\n\ninline std::optional<ClearRectangleBox>\nplace(ClearRectangleBox\
    \ box,std::span<const ClearRectangleBox> obstacles,I w,I h) {\n    if (w>box.high.x-box.low.x\
    \ || h>box.high.y-box.low.y) return std::nullopt;\n    const I x0=box.low.x,x1=box.high.x-w,y0=box.low.y,y1=box.high.y-h;\n\
    \    struct Event { I x,low,high,delta; };\n    std::vector<Event> events;\n \
    \   std::vector<I> ys{y0,y1+1};\n    for (const auto a:obstacles) {\n        const\
    \ I l=std::max(x0,a.low.x-w+1),r=std::min(x1,a.high.x-1);\n        const I b=std::max(y0,a.low.y-h+1),t=std::min(y1,a.high.y-1);\n\
    \        if (l>r || b>t) continue;\n        events.push_back({l,b,t+1,1});\n \
    \       events.push_back({r+1,b,t+1,-1});\n        ys.push_back(b);\n        ys.push_back(t+1);\n\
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
    \ eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/LargestClearScaledRectangle.hpp
  requiredBy:
  - tests/daily_largest_clear_scaled_rectangle.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/LargestClearScaledRectangle.hpp
layout: document
title: "\u77E9\u5F62\u969C\u5BB3\u7269\u3092\u907F\u3051\u308B\u56FA\u5B9A\u7E26\u6A2A\
  \u6BD4\u306E\u6700\u5927\u914D\u7F6E"
---

## 問題

軸平行な枠と閉矩形の障害物、正の整数の幅・高さ比 $u:v$ に対して、幅 $ku$、高さ $kv$ の矩形を枠内の整数座標に置く。
置く矩形の内部が全障害物と交わらない最大の非負整数 $k$ を求める。境界での接触は許す。

## API

- `eez::daily::largest_clear_scaled_rectangle(box,obstacles,unit_width=1,unit_height=1)`：`ClearRectangleBox{low,high}` の枠と障害物を渡す。返値は最大の `scale` と達成する `rectangle`。正の大きさが置けなければ、大きさ0の枠の左下隅を返す。
- `place_clear_rectangle(box,obstacles,width,height)`：指定した正の整数の幅・高さで配置例を返す。置けなければ `nullopt`。
- 閉じた障害物は重なってもよく、枠の外にあってもよい。幅0・高さ0の障害物は点・線分として扱う。
- 各座標は $[-10^9,10^9]$。幅や高さの引数が0、上下限の逆転、範囲外の座標は `invalid_argument`。

~~~cpp
#include "daily/geometry/LargestClearScaledRectangle.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const ClearRectangleBox obstacles[]{ { {2,2},{2,2} } };
    const auto r=largest_clear_scaled_rectangle({ {0,0},{4,4} },obstacles);
    assert(r.scale==2);
}
~~~

## 計算量

幅・高さを固定すると、各障害物によって置けなくなる左下隅の位置は軸平行矩形になる。
禁止される左下隅の領域を走査し、被覆されない整数点があるか判定する。最大倍率は判定結果を二分探索する。

障害物数 $N\ge2$、倍率の上限 $C$ に対し、1回の配置判定は時間 $O(N\log N)$、領域 $O(N)$。

障害物数 $1$ 以下の判定・領域は定数。最大倍率の探索では配置判定を $O(\log C)$ 回行う（$C\le1$ なら定数回）。
最大倍率を求める時間は $O(N\log N\log C)$。$C\le1$ なら配置判定1回と同じ上界。
