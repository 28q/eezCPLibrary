---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_point_multiset_congruence.cpp
    title: tests/daily_point_multiset_congruence.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/PointMultisetCongruence.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PointMultisetCongruence.hpp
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
    \        }\n    return std::nullopt;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PointMultisetCongruence.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/PointMultisetCongruence.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <tuple>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n\
    struct PointMultisetCongruence {\n    IntPoint source_anchor,target_anchor,source_axis,target_axis;\n\
    \    bool reflected;\n};\n\ninline std::optional<PointMultisetCongruence> point_multiset_congruence(\n\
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
    \        }\n    return std::nullopt;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/PointMultisetCongruence.hpp
  requiredBy:
  - tests/daily_point_multiset_congruence.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/PointMultisetCongruence.hpp
layout: document
title: "\u70B9\u306E\u591A\u91CD\u96C6\u5408\u306E\u5408\u540C\u5224\u5B9A"
---

## 問題

平面上の2つの整数点列に対して、順序を無視し、回転と平行移動で一致するかを判定する。同座標の点の個数も一致条件に含める。鏡映を許す場合にも対応する。

## API

- `point_multiset_congruence(source,target,allow_reflection=false)`：`IntPoint` の列を2つ渡す。一致しない場合は `nullopt`。同じ長さの場合、絶対値 $10^9$ を超える座標があれば `std::out_of_range`。長さが異なる場合は座標を検査せず `nullopt`。
- 結果の `source_anchor,target_anchor` は写り合う基準点、`source_axis,target_axis` は写り合う同じ長さの非零ベクトル。
- `reflected` が真なら軸と直交する成分の符号を反転する。空同士と1座標しかない場合は軸として $(1,0)$ を返す。

写像を再利用する場合、基準点を $a,b$、軸を $u,v$、$v$ を反時計回りに90度回したベクトルを $v^\perp$ とする。
点 $p$ の像は $b+\big((u\cdot(p-a))v+\varepsilon\det(u,p-a)v^\perp\big)/(u\cdot u)$。
$\varepsilon$ は鏡映なしなら $1$、ありなら $-1$。式の分子まで整数で計算するなら、64ビットを超える中間積に注意する。

~~~cpp
#include "daily/geometry/PointMultisetCongruence.hpp"
#include <cassert>
int main() {
    const eez::daily::IntPoint a[] = { {0,0}, {0,1}, {1,0} };
    const eez::daily::IntPoint b[] = { {2,0}, {3,0}, {3,1} };
    assert(eez::daily::point_multiset_congruence(a,b));
}
~~~

## 計算量

各列の長さ $N$、1列にある異なる点の個数の最大値 $U$ に対し、
時間 $O(N\log N+U^2\log U)$、追加領域 $O(N)$。

最初の点集合の直径を1本選び、もう片方の直径を候補として、各点の内積・外積・多重度の組を照合する。平面の異なる $U$ 点の直径対は[高々 $U$ 組](https://www.renyi.hu/~pach/publications/beginnings020713.pdf)。浮動小数点は使わない。
