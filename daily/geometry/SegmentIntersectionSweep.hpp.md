---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_sweep_and_contours.cpp
    title: tests/daily_sweep_and_contours.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/SegmentIntersectionSweep.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/SegmentIntersectionSweep.hpp
  bundledCode: "#line 2 \"daily/geometry/SegmentIntersectionSweep.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/SegmentIntersectionSweep.hpp.html\n\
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
    #line 5 \"daily/geometry/SegmentIntersectionSweep.hpp\"\n#include <cstddef>\n\
    #line 7 \"daily/geometry/SegmentIntersectionSweep.hpp\"\n#include <iterator>\n\
    #include <optional>\n#include <set>\n#include <span>\n#include <stdexcept>\n#include\
    \ <tuple>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n\
    struct IntSegment { IntPoint a,b; };\n\n// Returns any intersecting pair of closed\
    \ segments, including touching or coincident ones.\ninline std::optional<std::pair<std::size_t,std::size_t>>\n\
    any_segment_intersection(std::span<const IntSegment> segments) {\n    using I=std::int64_t;\n\
    \    using Id=std::size_t;\n    struct Event { I x,y; int kind; Id id; };\n  \
    \  std::vector<IntSegment> s(segments.begin(),segments.end());\n    std::vector<Event>\
    \ events;\n    for(Id i=0;i<s.size();++i){\n        auto& [a,b]=s[i];\n      \
    \  for(auto p:{a,b}) if(p.x<-1'000'000||p.x>1'000'000||p.y<-1'000'000||p.y>1'000'000)\n\
    \            throw std::out_of_range(\"segment sweep coordinate\");\n        if(b<a)std::swap(a,b);\n\
    \        if(a.x==b.x)events.push_back({a.x,a.y,1,i});\n        else{\n       \
    \     events.push_back({a.x,a.y,0,i});\n            events.push_back({b.x,b.y,2,i});\n\
    \        }\n    }\n    std::sort(events.begin(),events.end(),[](auto a,auto b){\n\
    \        return std::tie(a.x,a.kind,a.y,a.id)<std::tie(b.x,b.kind,b.y,b.id);\n\
    \    });\n    I x=0;\n    struct Order {\n        using is_transparent=void;\n\
    \        struct Height { I y; };\n        const std::vector<IntSegment>& s;\n\
    \        const I& x;\n        std::pair<I,I> rational_y(Id i)const{\n        \
    \    auto [a,b]=s[i];\n            return {a.y*(b.x-x)+b.y*(x-a.x),b.x-a.x};\n\
    \        }\n        bool operator()(Id i,Id j)const{\n            auto [a,b]=rational_y(i);\n\
    \            auto [c,d]=rational_y(j);\n            if(a*d!=c*b)return a*d<c*b;\n\
    \            return i<j;\n        }\n        bool operator()(Id i,Height h)const{\n\
    \            auto [a,b]=rational_y(i);return a<h.y*b;\n        }\n        bool\
    \ operator()(Height h,Id i)const{\n            auto [a,b]=rational_y(i);return\
    \ h.y*b<=a;\n        }\n    };\n    std::set<Id,Order> active(Order{s,x});\n \
    \   const auto hit=[&](Id a,Id b){\n        return segment_relation(s[a].a,s[a].b,s[b].a,s[b].b)!=SegmentRelation::disjoint;\n\
    \    };\n    const auto answer=[](Id a,Id b){return std::pair{std::min(a,b),std::max(a,b)};};\n\
    \    // If the relative order of active segments changed, a neighboring pair would\n\
    \    // have intersected and already been found at its insertion or neighbor join.\n\
    \    for(Id i=0;i<events.size();){\n        x=events[i].x;\n        std::optional<Id>\
    \ vertical;\n        do{\n            auto e=events[i++];\n            if(e.kind==0){\n\
    \                auto it=active.insert(e.id).first;\n                auto next=std::next(it);\n\
    \                if(next!=active.end()&&hit(*it,*next))return answer(*it,*next);\n\
    \                if(it!=active.begin()&&hit(*it,*std::prev(it)))return answer(*it,*std::prev(it));\n\
    \            }else if(e.kind==2){\n                auto it=active.find(e.id);\n\
    \                auto next=std::next(it);\n                if(it!=active.begin()&&next!=active.end()&&hit(*std::prev(it),*next))\n\
    \                    return answer(*std::prev(it),*next);\n                active.erase(it);\n\
    \            }else{\n                if(vertical&&s[*vertical].b.y>=s[e.id].a.y)return\
    \ answer(*vertical,e.id);\n                vertical=e.id;\n                auto\
    \ it=active.lower_bound(Order::Height{s[e.id].a.y});\n                if(it!=active.end()&&hit(*it,e.id))return\
    \ answer(*it,e.id);\n            }\n        }while(i<events.size()&&events[i].x==x);\n\
    \    }\n    return std::nullopt;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/SegmentIntersectionSweep.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/SegmentIntersectionSweep.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <iterator>\n#include <optional>\n#include <set>\n#include\
    \ <span>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct IntSegment { IntPoint a,b; };\n\
    \n// Returns any intersecting pair of closed segments, including touching or coincident\
    \ ones.\ninline std::optional<std::pair<std::size_t,std::size_t>>\nany_segment_intersection(std::span<const\
    \ IntSegment> segments) {\n    using I=std::int64_t;\n    using Id=std::size_t;\n\
    \    struct Event { I x,y; int kind; Id id; };\n    std::vector<IntSegment> s(segments.begin(),segments.end());\n\
    \    std::vector<Event> events;\n    for(Id i=0;i<s.size();++i){\n        auto&\
    \ [a,b]=s[i];\n        for(auto p:{a,b}) if(p.x<-1'000'000||p.x>1'000'000||p.y<-1'000'000||p.y>1'000'000)\n\
    \            throw std::out_of_range(\"segment sweep coordinate\");\n        if(b<a)std::swap(a,b);\n\
    \        if(a.x==b.x)events.push_back({a.x,a.y,1,i});\n        else{\n       \
    \     events.push_back({a.x,a.y,0,i});\n            events.push_back({b.x,b.y,2,i});\n\
    \        }\n    }\n    std::sort(events.begin(),events.end(),[](auto a,auto b){\n\
    \        return std::tie(a.x,a.kind,a.y,a.id)<std::tie(b.x,b.kind,b.y,b.id);\n\
    \    });\n    I x=0;\n    struct Order {\n        using is_transparent=void;\n\
    \        struct Height { I y; };\n        const std::vector<IntSegment>& s;\n\
    \        const I& x;\n        std::pair<I,I> rational_y(Id i)const{\n        \
    \    auto [a,b]=s[i];\n            return {a.y*(b.x-x)+b.y*(x-a.x),b.x-a.x};\n\
    \        }\n        bool operator()(Id i,Id j)const{\n            auto [a,b]=rational_y(i);\n\
    \            auto [c,d]=rational_y(j);\n            if(a*d!=c*b)return a*d<c*b;\n\
    \            return i<j;\n        }\n        bool operator()(Id i,Height h)const{\n\
    \            auto [a,b]=rational_y(i);return a<h.y*b;\n        }\n        bool\
    \ operator()(Height h,Id i)const{\n            auto [a,b]=rational_y(i);return\
    \ h.y*b<=a;\n        }\n    };\n    std::set<Id,Order> active(Order{s,x});\n \
    \   const auto hit=[&](Id a,Id b){\n        return segment_relation(s[a].a,s[a].b,s[b].a,s[b].b)!=SegmentRelation::disjoint;\n\
    \    };\n    const auto answer=[](Id a,Id b){return std::pair{std::min(a,b),std::max(a,b)};};\n\
    \    // If the relative order of active segments changed, a neighboring pair would\n\
    \    // have intersected and already been found at its insertion or neighbor join.\n\
    \    for(Id i=0;i<events.size();){\n        x=events[i].x;\n        std::optional<Id>\
    \ vertical;\n        do{\n            auto e=events[i++];\n            if(e.kind==0){\n\
    \                auto it=active.insert(e.id).first;\n                auto next=std::next(it);\n\
    \                if(next!=active.end()&&hit(*it,*next))return answer(*it,*next);\n\
    \                if(it!=active.begin()&&hit(*it,*std::prev(it)))return answer(*it,*std::prev(it));\n\
    \            }else if(e.kind==2){\n                auto it=active.find(e.id);\n\
    \                auto next=std::next(it);\n                if(it!=active.begin()&&next!=active.end()&&hit(*std::prev(it),*next))\n\
    \                    return answer(*std::prev(it),*next);\n                active.erase(it);\n\
    \            }else{\n                if(vertical&&s[*vertical].b.y>=s[e.id].a.y)return\
    \ answer(*vertical,e.id);\n                vertical=e.id;\n                auto\
    \ it=active.lower_bound(Order::Height{s[e.id].a.y});\n                if(it!=active.end()&&hit(*it,e.id))return\
    \ answer(*it,e.id);\n            }\n        }while(i<events.size()&&events[i].x==x);\n\
    \    }\n    return std::nullopt;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/SegmentIntersectionSweep.hpp
  requiredBy:
  - tests/daily_sweep_and_contours.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/SegmentIntersectionSweep.hpp
layout: document
title: "\u7DDA\u5206\u96C6\u5408\u304B\u3089\u4EA4\u5DEE\u3059\u308B1\u7D44\u3092\u6C42\
  \u3081\u308B\u8D70\u67FB\u7DDA"
---

整数座標の閉線分集合に対して、交点を持つ2本が存在するかを判定し、その1組を求める。

## API

- `any_segment_intersection(segments)`：交差するいずれか1組の 0-indexed 入力添字を、ペア内では昇順に返す。辞書順最小の組とは限らない。未発見なら `std::nullopt`。
- `IntSegment{a,b}` の端点の順序は任意。点に退化した線分、垂直線分、同一座標での接触や重なりも含む。

端点座標は $[-10^6,10^6]$。範囲外があれば `std::out_of_range`。分数の高さを64ビット整数で厳密に比較する。
走査線上の隣接候補と垂直線分の交差を検査する。時間 $O(N\log N)$（$N\ge2$、それ未満は定数時間）、領域 $O(N)$。
全交点を列挙するものではない。

## 適用例

「障害物を線分で表したとき、互いに交差または接触する2本があるかを調べる」。
