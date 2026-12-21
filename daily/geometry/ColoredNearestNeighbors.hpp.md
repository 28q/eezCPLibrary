---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_colored_nearest_neighbors.cpp
    title: tests/daily_colored_nearest_neighbors.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/ColoredNearestNeighbors.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ColoredNearestNeighbors.hpp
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
    \       return Pair{i,j,d};\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/ColoredNearestNeighbors.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/ColoredNearestNeighbors.hpp.html\n\
    #include \"IntegerGeometry.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <numeric>\n#include <optional>\n#include\
    \ <span>\n#include <stdexcept>\n#include <tuple>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nclass ColoredNearestNeighbors {\npublic:\n\
    \    using Color=std::int64_t;\n    struct Site { IntPoint point; Color color;\
    \ };\n    struct Neighbor { std::size_t id; std::int64_t squared_distance; };\n\
    \    struct Pair { std::size_t first,second; std::int64_t squared_distance; };\n\
    \nprivate:\n    using Z=std::size_t;\n    using I=std::int64_t;\n    using Score=std::pair<I,Z>;\n\
    \    struct Node {\n        IntPoint lo,hi;\n        Z min_id;\n        bool uniform;\n\
    \    };\n    std::vector<Site> sites_;\n    std::vector<Z> order_;\n    std::vector<Node>\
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
    \       return Pair{i,j,d};\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/ColoredNearestNeighbors.hpp
  requiredBy:
  - tests/daily_colored_nearest_neighbors.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/ColoredNearestNeighbors.hpp
layout: document
title: "\u8272\u3092\u9664\u5916\u3059\u308B\u6700\u8FD1\u70B9\u3068\u7570\u8272\u6700\
  \u8FD1\u70B9\u5BFE"
---

## 問題

色ラベル付きの固定点集合に対して、指定色を除いた最近点を求める。また、色が異なる入力点の組のうち最も近い組を求める。

## API

- `ColoredNearestNeighbors(sites)`：`Site{point,color}` の列。座標の絶対値は $10^9$ 以下。色は任意の符号付き64ビット整数で、同じ座標の点も別々に数える。
- `nearest_other(point,excluded)`：指定色を除いた最近点。 `nearest_other(id)` は入力点の位置と色を使用する。どちらも `Neighbor{id,squared_distance}` を返す。
  IDは0始まり。範囲外のIDや点の座標は `std::out_of_range`。座標制約は登録点だけでなく照会点にも適用。
- `closest_pair()`：色の異なる入力点対と平方距離。距離が同じ場合は最近点では入力番号、点対では昇順にした入力番号の組が辞書順最小のものを返す。
- 条件を満たす点や組がなければ `nullopt`。距離計算は整数で、結果はユークリッド距離の2乗を表す `int64_t`。異色で同座標の点対は距離0になる。

~~~cpp
#include "daily/geometry/ColoredNearestNeighbors.hpp"
#include <cassert>
int main() {
    using C=eez::daily::ColoredNearestNeighbors;
    const C::Site sites[] = { { {0,0},1}, { {0,0},1}, { {1,0},2} };
    const C index(sites);
    const auto r=index.closest_pair();
    assert(r && r->first==0 && r->second==2 && r->squared_distance==1);
}
~~~

## 計算量

点数 $N$ に対し構築は平均 $O(N\log N)$、領域 $O(N)$。最近点探索は最悪 $O(N)$、全体の異色最近点対は最悪 $O(N^2)$。

平衡 k-d 木を作り、指定色しかない部分木と、外接矩形からの最短距離が十分大きい部分木を省く。訪問点数は点の分布と色分けに依存する。
