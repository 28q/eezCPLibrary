---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_geometric_search.cpp
    title: tests/daily_geometric_search.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/PointKdTree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PointKdTree.hpp
  bundledCode: "#line 2 \"daily/geometry/PointKdTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PointKdTree.hpp.html\n\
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
    #line 5 \"daily/geometry/PointKdTree.hpp\"\n#include <cstddef>\n#line 7 \"daily/geometry/PointKdTree.hpp\"\
    \n#include <optional>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass PointKdTree\
    \ {\n    struct Entry { IntPoint p; std::size_t id; };\n    struct Box {\n   \
    \     IntPoint lo, hi;\n        bool contains(IntPoint p) const {\n          \
    \  return lo.x<=p.x && p.x<=hi.x && lo.y<=p.y && p.y<=hi.y;\n        }\n     \
    \   bool overlaps(Box b) const {\n            return lo.x<=b.hi.x && b.lo.x<=hi.x\
    \ && lo.y<=b.hi.y && b.lo.y<=hi.y;\n        }\n        std::int64_t distance_squared(IntPoint\
    \ p) const {\n            const auto dx = p.x-std::clamp(p.x,lo.x,hi.x), dy =\
    \ p.y-std::clamp(p.y,lo.y,hi.y);\n            return dx*dx+dy*dy;\n        }\n\
    \        void extend(Box b) {\n            lo={std::min(lo.x,b.lo.x),std::min(lo.y,b.lo.y)};\n\
    \            hi={std::max(hi.x,b.hi.x),std::max(hi.y,b.hi.y)};\n        }\n  \
    \  };\n    std::vector<Entry> entries_;\n    std::vector<Box> boxes_;\n    static\
    \ std::size_t mid(std::size_t l,std::size_t r) { return l+(r-l)/2; }\n\n    void\
    \ build(std::size_t l,std::size_t r,bool axis) {\n        const auto m=mid(l,r);\n\
    \        auto base=entries_.begin();\n        std::nth_element(base+l,base+m,base+r,[&](const\
    \ Entry& a,const Entry& b){\n            auto x=axis?a.p.y:a.p.x, y=axis?b.p.y:b.p.x;\n\
    \            return x!=y?x<y:a.id<b.id;\n        });\n        boxes_[m]={entries_[m].p,entries_[m].p};\n\
    \        if(l<m){build(l,m,!axis);boxes_[m].extend(boxes_[mid(l,m)]);}\n     \
    \   if(m+1<r){build(m+1,r,!axis);boxes_[m].extend(boxes_[mid(m+1,r)]);}\n    }\n\
    \n    template<class Take>\n    void range(Box query,std::size_t l,std::size_t\
    \ r,const Take& take) const {\n        if(l==r) return;\n        const auto m=mid(l,r);\n\
    \        const auto b=boxes_[m];\n        if(!query.overlaps(b))return;\n    \
    \    if(query.contains(b.lo)&&query.contains(b.hi)){take(l,r);return;}\n     \
    \   if(query.contains(entries_[m].p))take(m,m+1);\n        range(query,l,m,take);\n\
    \        range(query,m+1,r,take);\n    }\n    static Box rectangle(IntPoint lo,IntPoint\
    \ hi) {\n        if(lo.x>hi.x||lo.y>hi.y)throw std::invalid_argument(\"inverted\
    \ kd-tree query box\");\n        return {lo,hi};\n    }\n\npublic:\n    struct\
    \ Neighbor { std::size_t id; std::int64_t distance_squared; };\n\n    explicit\
    \ PointKdTree(std::span<const IntPoint> points) : boxes_(points.size()) {\n  \
    \      entries_.reserve(points.size());\n        for(std::size_t i=0;i<points.size();++i)entries_.push_back({points[i],i});\n\
    \        if(!points.empty())build(0,points.size(),false);\n    }\n    std::size_t\
    \ size()const{return entries_.size();}\n\n    std::vector<Neighbor> k_nearest(IntPoint\
    \ p,std::size_t k)const{\n        using Key=std::pair<std::int64_t,std::size_t>;\n\
    \        std::priority_queue<Key> best;\n        k=std::min(k,size());\n     \
    \   if(!k)return {};\n        auto visit=[&](auto&& self,std::size_t l,std::size_t\
    \ r)->void{\n            if(l==r)return;\n            auto m=mid(l,r);\n     \
    \       if(best.size()==k&&boxes_[m].distance_squared(p)>best.top().first)return;\n\
    \            const Key key{squared_distance(entries_[m].p,p),entries_[m].id};\n\
    \            if(best.size()<k)best.push(key);\n            else if(key<best.top()){best.pop();best.push(key);}\n\
    \            if(l<m&&m+1<r&&boxes_[mid(l,m)].distance_squared(p)>boxes_[mid(m+1,r)].distance_squared(p)){\n\
    \                self(self,m+1,r);self(self,l,m);\n            }else{\n      \
    \          self(self,l,m);self(self,m+1,r);\n            }\n        };\n     \
    \   visit(visit,0,size());\n        std::vector<Neighbor> out(k);\n        while(k){auto\
    \ [d,id]=best.top();best.pop();out[--k]={id,d};}\n        return out;\n    }\n\
    \    std::optional<Neighbor> nearest(IntPoint p) const {\n        auto v=k_nearest(p,1);\n\
    \        return v.empty()?std::nullopt:std::optional(v.front());\n    }\n    std::size_t\
    \ count_box(IntPoint lo,IntPoint hi) const {\n        std::size_t count=0;\n \
    \       range(rectangle(lo,hi),0,size(),[&](auto l,auto r){count+=r-l;});\n  \
    \      return count;\n    }\n    std::vector<std::size_t> report_box(IntPoint\
    \ lo,IntPoint hi) const {\n        std::vector<std::size_t> ids;\n        range(rectangle(lo,hi),0,size(),[&](auto\
    \ l,auto r){\n            for(auto i=l;i<r;++i)ids.push_back(entries_[i].id);\n\
    \        });\n        return ids;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/PointKdTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/PointKdTree.hpp.html\n#include\
    \ \"IntegerGeometry.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nclass PointKdTree {\n    struct Entry { IntPoint p; std::size_t id; };\n   \
    \ struct Box {\n        IntPoint lo, hi;\n        bool contains(IntPoint p) const\
    \ {\n            return lo.x<=p.x && p.x<=hi.x && lo.y<=p.y && p.y<=hi.y;\n  \
    \      }\n        bool overlaps(Box b) const {\n            return lo.x<=b.hi.x\
    \ && b.lo.x<=hi.x && lo.y<=b.hi.y && b.lo.y<=hi.y;\n        }\n        std::int64_t\
    \ distance_squared(IntPoint p) const {\n            const auto dx = p.x-std::clamp(p.x,lo.x,hi.x),\
    \ dy = p.y-std::clamp(p.y,lo.y,hi.y);\n            return dx*dx+dy*dy;\n     \
    \   }\n        void extend(Box b) {\n            lo={std::min(lo.x,b.lo.x),std::min(lo.y,b.lo.y)};\n\
    \            hi={std::max(hi.x,b.hi.x),std::max(hi.y,b.hi.y)};\n        }\n  \
    \  };\n    std::vector<Entry> entries_;\n    std::vector<Box> boxes_;\n    static\
    \ std::size_t mid(std::size_t l,std::size_t r) { return l+(r-l)/2; }\n\n    void\
    \ build(std::size_t l,std::size_t r,bool axis) {\n        const auto m=mid(l,r);\n\
    \        auto base=entries_.begin();\n        std::nth_element(base+l,base+m,base+r,[&](const\
    \ Entry& a,const Entry& b){\n            auto x=axis?a.p.y:a.p.x, y=axis?b.p.y:b.p.x;\n\
    \            return x!=y?x<y:a.id<b.id;\n        });\n        boxes_[m]={entries_[m].p,entries_[m].p};\n\
    \        if(l<m){build(l,m,!axis);boxes_[m].extend(boxes_[mid(l,m)]);}\n     \
    \   if(m+1<r){build(m+1,r,!axis);boxes_[m].extend(boxes_[mid(m+1,r)]);}\n    }\n\
    \n    template<class Take>\n    void range(Box query,std::size_t l,std::size_t\
    \ r,const Take& take) const {\n        if(l==r) return;\n        const auto m=mid(l,r);\n\
    \        const auto b=boxes_[m];\n        if(!query.overlaps(b))return;\n    \
    \    if(query.contains(b.lo)&&query.contains(b.hi)){take(l,r);return;}\n     \
    \   if(query.contains(entries_[m].p))take(m,m+1);\n        range(query,l,m,take);\n\
    \        range(query,m+1,r,take);\n    }\n    static Box rectangle(IntPoint lo,IntPoint\
    \ hi) {\n        if(lo.x>hi.x||lo.y>hi.y)throw std::invalid_argument(\"inverted\
    \ kd-tree query box\");\n        return {lo,hi};\n    }\n\npublic:\n    struct\
    \ Neighbor { std::size_t id; std::int64_t distance_squared; };\n\n    explicit\
    \ PointKdTree(std::span<const IntPoint> points) : boxes_(points.size()) {\n  \
    \      entries_.reserve(points.size());\n        for(std::size_t i=0;i<points.size();++i)entries_.push_back({points[i],i});\n\
    \        if(!points.empty())build(0,points.size(),false);\n    }\n    std::size_t\
    \ size()const{return entries_.size();}\n\n    std::vector<Neighbor> k_nearest(IntPoint\
    \ p,std::size_t k)const{\n        using Key=std::pair<std::int64_t,std::size_t>;\n\
    \        std::priority_queue<Key> best;\n        k=std::min(k,size());\n     \
    \   if(!k)return {};\n        auto visit=[&](auto&& self,std::size_t l,std::size_t\
    \ r)->void{\n            if(l==r)return;\n            auto m=mid(l,r);\n     \
    \       if(best.size()==k&&boxes_[m].distance_squared(p)>best.top().first)return;\n\
    \            const Key key{squared_distance(entries_[m].p,p),entries_[m].id};\n\
    \            if(best.size()<k)best.push(key);\n            else if(key<best.top()){best.pop();best.push(key);}\n\
    \            if(l<m&&m+1<r&&boxes_[mid(l,m)].distance_squared(p)>boxes_[mid(m+1,r)].distance_squared(p)){\n\
    \                self(self,m+1,r);self(self,l,m);\n            }else{\n      \
    \          self(self,l,m);self(self,m+1,r);\n            }\n        };\n     \
    \   visit(visit,0,size());\n        std::vector<Neighbor> out(k);\n        while(k){auto\
    \ [d,id]=best.top();best.pop();out[--k]={id,d};}\n        return out;\n    }\n\
    \    std::optional<Neighbor> nearest(IntPoint p) const {\n        auto v=k_nearest(p,1);\n\
    \        return v.empty()?std::nullopt:std::optional(v.front());\n    }\n    std::size_t\
    \ count_box(IntPoint lo,IntPoint hi) const {\n        std::size_t count=0;\n \
    \       range(rectangle(lo,hi),0,size(),[&](auto l,auto r){count+=r-l;});\n  \
    \      return count;\n    }\n    std::vector<std::size_t> report_box(IntPoint\
    \ lo,IntPoint hi) const {\n        std::vector<std::size_t> ids;\n        range(rectangle(lo,hi),0,size(),[&](auto\
    \ l,auto r){\n            for(auto i=l;i<r;++i)ids.push_back(entries_[i].id);\n\
    \        });\n        return ids;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/PointKdTree.hpp
  requiredBy:
  - tests/daily_geometric_search.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/PointKdTree.hpp
layout: document
title: "k-d \u6728\u306B\u3088\u308B\u9759\u7684\u70B9\u96C6\u5408\u306E\u8FD1\u508D\
  \u63A2\u7D22\u30FB\u77E9\u5F62\u691C\u7D22"
---

整数座標の点集合と問い合わせ点、または閉長方形が与えられる。最近点とその入力番号、または長方形に含まれる点を求める。

## API

- `eez::daily::PointKdTree(points)`：`std::span<const IntPoint>` をコピーして平衡 k-d 木を構築する。`size()` は点数。同一座標の点も入力番号別に扱う。
- `nearest(p)`：最近点の元の0始まり番号 `id` と符号付き64ビットの平方距離 `distance_squared`。同距離は小さい入力番号を優先し、空集合なら `std::nullopt`。
- `k_nearest(p,k)`：近い順に最大 $k$ 個。順序は平方距離と入力番号。同距離・同座標も含む。$k=0$ または空集合なら空の結果。
- `count_box(lo,hi)`, `report_box(lo,hi)`：各座標で閉区間 $[lo,hi]$ に入る点の個数、または入力番号の列。列の順序は未規定。どちらかの軸で端点が逆転すると `std::invalid_argument`（空集合でも検査）。

格納点と最近点・$k$ 近傍の照会点は、各座標成分が $[-10^9,10^9]$。範囲外を検査せず、平方距離の算術はこの範囲を前提とする。矩形境界は符号付き64ビット整数の全範囲。
構築は平均 $O(N\log N)$、構造の領域は $O(N)$。近傍・矩形検索は外接箱で枝刈りするが、
最近点と矩形照会は最悪 $O(N)$。$k$ 近傍は返す件数を $K=\min(k,N)>0$ として最悪 $O(N\log K)$（$K=1$ なら $O(N)$）、ヒープに $O(K)$、再帰に $O(\log N)$ 領域。全点を含む矩形では `count_box` は根の点数だけを返し、`report_box` は出力件数分の列挙を行う。
