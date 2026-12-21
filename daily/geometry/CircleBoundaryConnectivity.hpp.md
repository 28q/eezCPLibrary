---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_circle_boundary_connectivity.cpp
    title: tests/daily_circle_boundary_connectivity.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/CircleBoundaryConnectivity.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/CircleBoundaryConnectivity.hpp
  bundledCode: "#line 2 \"daily/geometry/CircleBoundaryConnectivity.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/CircleBoundaryConnectivity.hpp.html\n\
    #line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nstruct UnionFind {\n    explicit UnionFind(std::uint32_t\
    \ n) : parent_(checked(n), -1), components_(n) {}\n\n    std::int32_t leader(std::int32_t\
    \ x) noexcept {\n        while (parent_[x] >= 0) {\n            const auto p =\
    \ parent_[x];\n            if (parent_[p] >= 0) parent_[x] = parent_[p];\n   \
    \         x = p;\n        }\n        return x;\n    }\n    bool same(std::int32_t\
    \ x, std::int32_t y) noexcept { return leader(x) == leader(y); }\n    bool merge(std::int32_t\
    \ x, std::int32_t y) noexcept {\n        x = leader(x); y = leader(y);\n     \
    \   if (x == y) return false;\n        if (parent_[x] > parent_[y]) std::swap(x,\
    \ y);\n        parent_[x] += parent_[y];\n        parent_[y] = x;\n        --components_;\n\
    \        return true;\n    }\n    std::int32_t size(std::int32_t x) noexcept {\
    \ return -parent_[leader(x)]; }\n    std::uint32_t component_count() const noexcept\
    \ { return components_; }\n\n    std::vector<std::vector<std::int32_t>> groups()\
    \ {\n        std::vector<std::vector<std::int32_t>> result;\n        result.reserve(components_);\n\
    \        std::vector<std::int32_t> id(parent_.size(), -1);\n        for (std::int32_t\
    \ v = 0; std::size_t(v) < parent_.size(); ++v) {\n            const auto r = leader(v);\n\
    \            if (id[r] < 0) {\n                id[r] = static_cast<std::int32_t>(result.size());\n\
    \                result.emplace_back().reserve(-parent_[r]);\n            }\n\
    \            result[id[r]].push_back(v);\n        }\n        return result;\n\
    \    }\n\nprivate:\n    static std::size_t checked(std::uint32_t n) {\n      \
    \  if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n        \
    \    throw std::length_error(\"UnionFind size\");\n        return n;\n    }\n\
    \    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n};\n\n\
    namespace eez::daily { using ::UnionFind; }\n#line 2 \"daily/geometry/IntegerGeometry.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/IntegerGeometry.hpp.html\n\
    #include <algorithm>\n#include <compare>\n#line 6 \"daily/geometry/IntegerGeometry.hpp\"\
    \n\nnamespace eez::daily {\n\n// Each coordinate must lie in [-10^9, 10^9].\n\
    struct IntPoint {\n    std::int64_t x, y;\n    friend auto operator<=>(const IntPoint&,\
    \ const IntPoint&) = default;\n};\n\nconstexpr std::int64_t cross(IntPoint a,\
    \ IntPoint b, IntPoint c) {\n    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y)\
    \ * (c.x - a.x);\n}\nconstexpr int orientation(IntPoint a, IntPoint b, IntPoint\
    \ c) {\n    auto v = cross(a, b, c);\n    return (v > 0) - (v < 0);\n}\nconstexpr\
    \ bool on_segment(IntPoint a, IntPoint b, IntPoint p) {\n    return cross(a, b,\
    \ p) == 0 && std::min(a, b) <= p && p <= std::max(a, b);\n}\nconstexpr std::int64_t\
    \ squared_distance(IntPoint a, IntPoint b) {\n    auto x = a.x - b.x, y = a.y\
    \ - b.y;\n    return x * x + y * y;\n}\n\nenum class SegmentRelation { disjoint,\
    \ touch, proper_cross, overlap };\nconstexpr SegmentRelation segment_relation(IntPoint\
    \ a, IntPoint b, IntPoint c, IntPoint d) {\n    using R = SegmentRelation;\n \
    \   int x = orientation(a, b, c), y = orientation(a, b, d);\n    int u = orientation(c,\
    \ d, a), v = orientation(c, d, b);\n    if (!(x || y || u || v)) {\n        auto\
    \ lo = std::max(std::min(a, b), std::min(c, d));\n        auto hi = std::min(std::max(a,\
    \ b), std::max(c, d));\n        return hi < lo ? R::disjoint : hi == lo ? R::touch\
    \ : R::overlap;\n    }\n    if (x * y < 0 && u * v < 0) return R::proper_cross;\n\
    \    if (on_segment(a, b, c) || on_segment(a, b, d) ||\n        on_segment(c,\
    \ d, a) || on_segment(c, d, b)) return R::touch;\n    return R::disjoint;\n}\n\
    \n} // namespace eez::daily\n#line 9 \"daily/geometry/CircleBoundaryConnectivity.hpp\"\
    \n#include <numeric>\n#include <optional>\n#include <set>\n#include <span>\n#line\
    \ 16 \"daily/geometry/CircleBoundaryConnectivity.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct IntegerBoundaryCircle { IntPoint center; std::uint32_t radius; };\n\
    \nclass CircleBoundaryConnectivity {\npublic:\n    explicit CircleBoundaryConnectivity(std::span<const\
    \ IntegerBoundaryCircle> circles) {\n        const Id n=circles.size();\n    \
    \    if (n>Id(std::numeric_limits<std::int32_t>::max()))\n            throw std::length_error(\"\
    too many circles for boundary connectivity\");\n        for (const auto c:circles)\
    \ validate(c.center);\n        circles_.assign(circles.begin(),circles.end());\n\
    \        std::vector<Id> order(n);\n        std::iota(order.begin(),order.end(),Id(0));\n\
    \        const auto left=[&](Id i){return circles_[i].center.x-I(circles_[i].radius);};\n\
    \        const auto right=[&](Id i){return circles_[i].center.x+I(circles_[i].radius);};\n\
    \        std::sort(order.begin(),order.end(),[&](Id a,Id b){return left(a)<left(b);});\n\
    \n        std::set<std::pair<I,Id>> active;\n        UnionFind group(static_cast<std::uint32_t>(n));\n\
    \        std::vector<std::vector<Id>> tree(n);\n        for (const auto i:order)\
    \ {\n            while (!active.empty() && active.begin()->first<left(i)) active.erase(active.begin());\n\
    \            for (const auto& e:active) {\n                const auto j=e.second;\n\
    \                if (intersect(circles_[i],circles_[j]) &&\n                 \
    \   group.merge(static_cast<std::int32_t>(i),static_cast<std::int32_t>(j))) {\n\
    \                    tree[i].push_back(j);\n                    tree[j].push_back(i);\n\
    \                }\n            }\n            active.emplace(right(i),i);\n \
    \       }\n\n        parent_.resize(n);\n        depth_.resize(n);\n        component_.assign(n,n);\n\
    \        std::vector<Id> queue;\n        for (Id i=0;i<n;++i) if (component_[i]==n)\
    \ {\n            ++components_;\n            component_[i]=parent_[i]=i;\n   \
    \         queue.clear();\n            queue.push_back(i);\n            for (Id\
    \ k=0;k<queue.size();++k) {\n                const auto v=queue[k];\n        \
    \        for (const auto u:tree[v]) if (component_[u]==n) {\n                \
    \    component_[u]=i;\n                    parent_[u]=v;\n                   \
    \ depth_[u]=depth_[v]+1;\n                    queue.push_back(u);\n          \
    \      }\n            }\n        }\n    }\n\n    std::size_t size() const {return\
    \ circles_.size();}\n    std::size_t component_count() const {return components_;}\n\
    \    std::size_t representative(std::size_t i) const {return component_.at(i);}\n\
    \n    std::optional<std::size_t> containing_circle(IntPoint p) const {\n     \
    \   validate(p);\n        for (Id i=0;i<circles_.size();++i) {\n            const\
    \ U r=circles_[i].radius;\n            if (U(squared_distance(p,circles_[i].center))==r*r)\
    \ return i;\n        }\n        return std::nullopt;\n    }\n\n    bool connected(std::size_t\
    \ i,std::size_t j) const {return representative(i)==representative(j);}\n    bool\
    \ connected(IntPoint a,IntPoint b) const {\n        const auto i=containing_circle(a),j=containing_circle(b);\n\
    \        return i && j && connected(*i,*j);\n    }\n\n    std::optional<std::vector<std::size_t>>\
    \ route(std::size_t i,std::size_t j) const {\n        if (!connected(i,j)) return\
    \ std::nullopt;\n        std::vector<Id> a,b;\n        while (i!=j) {\n      \
    \      if (depth_[i]>=depth_[j]) {a.push_back(i);i=parent_[i];}\n            else\
    \ {b.push_back(j);j=parent_[j];}\n        }\n        a.push_back(i);\n       \
    \ a.insert(a.end(),b.rbegin(),b.rend());\n        return a;\n    }\n    std::optional<std::vector<std::size_t>>\
    \ route(IntPoint a,IntPoint b) const {\n        const auto i=containing_circle(a),j=containing_circle(b);\n\
    \        if (!i || !j) return std::nullopt;\n        return route(*i,*j);\n  \
    \  }\n\nprivate:\n    using Id=std::size_t;\n    using U=std::uint64_t;\n    using\
    \ I=std::int64_t;\n    std::vector<IntegerBoundaryCircle> circles_;\n    std::vector<Id>\
    \ component_,parent_,depth_;\n    Id components_=0;\n\n    static void validate(IntPoint\
    \ p) {\n        constexpr I bound=1000000000;\n        if (p.x < -bound || p.x\
    \ > bound || p.y < -bound || p.y > bound)\n            throw std::invalid_argument(\"\
    circle boundary connectivity coordinate outside [-1e9,1e9]\");\n    }\n    static\
    \ bool intersect(IntegerBoundaryCircle a,IntegerBoundaryCircle b) {\n        const\
    \ U d=squared_distance(a.center,b.center);\n        const U lo=std::max(a.radius,b.radius)-std::min(a.radius,b.radius),hi=U(a.radius)+b.radius;\n\
    \        return lo*lo<=d && (hi>std::numeric_limits<std::uint32_t>::max() || d<=hi*hi);\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/CircleBoundaryConnectivity.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/CircleBoundaryConnectivity.hpp.html\n\
    #include \"../data-structure/UnionFind.hpp\"\n#include \"IntegerGeometry.hpp\"\
    \n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <set>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nstruct IntegerBoundaryCircle { IntPoint center; std::uint32_t radius; };\n\n\
    class CircleBoundaryConnectivity {\npublic:\n    explicit CircleBoundaryConnectivity(std::span<const\
    \ IntegerBoundaryCircle> circles) {\n        const Id n=circles.size();\n    \
    \    if (n>Id(std::numeric_limits<std::int32_t>::max()))\n            throw std::length_error(\"\
    too many circles for boundary connectivity\");\n        for (const auto c:circles)\
    \ validate(c.center);\n        circles_.assign(circles.begin(),circles.end());\n\
    \        std::vector<Id> order(n);\n        std::iota(order.begin(),order.end(),Id(0));\n\
    \        const auto left=[&](Id i){return circles_[i].center.x-I(circles_[i].radius);};\n\
    \        const auto right=[&](Id i){return circles_[i].center.x+I(circles_[i].radius);};\n\
    \        std::sort(order.begin(),order.end(),[&](Id a,Id b){return left(a)<left(b);});\n\
    \n        std::set<std::pair<I,Id>> active;\n        UnionFind group(static_cast<std::uint32_t>(n));\n\
    \        std::vector<std::vector<Id>> tree(n);\n        for (const auto i:order)\
    \ {\n            while (!active.empty() && active.begin()->first<left(i)) active.erase(active.begin());\n\
    \            for (const auto& e:active) {\n                const auto j=e.second;\n\
    \                if (intersect(circles_[i],circles_[j]) &&\n                 \
    \   group.merge(static_cast<std::int32_t>(i),static_cast<std::int32_t>(j))) {\n\
    \                    tree[i].push_back(j);\n                    tree[j].push_back(i);\n\
    \                }\n            }\n            active.emplace(right(i),i);\n \
    \       }\n\n        parent_.resize(n);\n        depth_.resize(n);\n        component_.assign(n,n);\n\
    \        std::vector<Id> queue;\n        for (Id i=0;i<n;++i) if (component_[i]==n)\
    \ {\n            ++components_;\n            component_[i]=parent_[i]=i;\n   \
    \         queue.clear();\n            queue.push_back(i);\n            for (Id\
    \ k=0;k<queue.size();++k) {\n                const auto v=queue[k];\n        \
    \        for (const auto u:tree[v]) if (component_[u]==n) {\n                \
    \    component_[u]=i;\n                    parent_[u]=v;\n                   \
    \ depth_[u]=depth_[v]+1;\n                    queue.push_back(u);\n          \
    \      }\n            }\n        }\n    }\n\n    std::size_t size() const {return\
    \ circles_.size();}\n    std::size_t component_count() const {return components_;}\n\
    \    std::size_t representative(std::size_t i) const {return component_.at(i);}\n\
    \n    std::optional<std::size_t> containing_circle(IntPoint p) const {\n     \
    \   validate(p);\n        for (Id i=0;i<circles_.size();++i) {\n            const\
    \ U r=circles_[i].radius;\n            if (U(squared_distance(p,circles_[i].center))==r*r)\
    \ return i;\n        }\n        return std::nullopt;\n    }\n\n    bool connected(std::size_t\
    \ i,std::size_t j) const {return representative(i)==representative(j);}\n    bool\
    \ connected(IntPoint a,IntPoint b) const {\n        const auto i=containing_circle(a),j=containing_circle(b);\n\
    \        return i && j && connected(*i,*j);\n    }\n\n    std::optional<std::vector<std::size_t>>\
    \ route(std::size_t i,std::size_t j) const {\n        if (!connected(i,j)) return\
    \ std::nullopt;\n        std::vector<Id> a,b;\n        while (i!=j) {\n      \
    \      if (depth_[i]>=depth_[j]) {a.push_back(i);i=parent_[i];}\n            else\
    \ {b.push_back(j);j=parent_[j];}\n        }\n        a.push_back(i);\n       \
    \ a.insert(a.end(),b.rbegin(),b.rend());\n        return a;\n    }\n    std::optional<std::vector<std::size_t>>\
    \ route(IntPoint a,IntPoint b) const {\n        const auto i=containing_circle(a),j=containing_circle(b);\n\
    \        if (!i || !j) return std::nullopt;\n        return route(*i,*j);\n  \
    \  }\n\nprivate:\n    using Id=std::size_t;\n    using U=std::uint64_t;\n    using\
    \ I=std::int64_t;\n    std::vector<IntegerBoundaryCircle> circles_;\n    std::vector<Id>\
    \ component_,parent_,depth_;\n    Id components_=0;\n\n    static void validate(IntPoint\
    \ p) {\n        constexpr I bound=1000000000;\n        if (p.x < -bound || p.x\
    \ > bound || p.y < -bound || p.y > bound)\n            throw std::invalid_argument(\"\
    circle boundary connectivity coordinate outside [-1e9,1e9]\");\n    }\n    static\
    \ bool intersect(IntegerBoundaryCircle a,IntegerBoundaryCircle b) {\n        const\
    \ U d=squared_distance(a.center,b.center);\n        const U lo=std::max(a.radius,b.radius)-std::min(a.radius,b.radius),hi=U(a.radius)+b.radius;\n\
    \        return lo*lo<=d && (hi>std::numeric_limits<std::uint32_t>::max() || d<=hi*hi);\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/data-structure/UnionFind.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: daily/geometry/CircleBoundaryConnectivity.hpp
  requiredBy:
  - tests/daily_circle_boundary_connectivity.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/CircleBoundaryConnectivity.hpp
layout: document
title: "\u6574\u6570\u5186\u5468\u306E\u9023\u7D50\u6210\u5206\u3068\u7D4C\u8DEF"
---

## 問題

整数座標の中心と非負整数半径で与えられる円の集合に対して、円周の和集合の連結成分を求める。
2点間を円周上だけ通って移動できるか判定し、経由する円の一例を求める。

## API

- `eez::daily::CircleBoundaryConnectivity(circles)`：`IntegerBoundaryCircle{center,radius}` の列を渡す。半径は `uint32_t`。半径0は1点、接する円や一致する円はつながる。
- `representative(i)` は同じ成分で最小の円番号、`component_count()` は成分数。`containing_circle(p)` は点が円周上に乗る最小の円番号、なければ `nullopt`。
- `connected(a,b)` と `route(a,b)`：円番号2つ、または `IntPoint` 2点を指定する。経路の連続する円は互いに交わる。経由する円の数は最小化しない。
- 座標は $[-10^9,10^9]$。範囲外は `invalid_argument`、円番号の範囲外は `out_of_range`。

~~~cpp
#include "daily/geometry/CircleBoundaryConnectivity.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const IntegerBoundaryCircle circles[]{ { {0,0},2 }, { {4,0},2 }, { {0,0},1 } };
    const CircleBoundaryConnectivity index(circles);
    assert(index.connected(IntPoint{-2,0},IntPoint{6,0}));
    assert(!index.connected(0,2) && index.route(0,1)->size()==2);
}
~~~

## 計算量

円の $x$ 方向の射影が重なる組だけを調べる。円周の交差は距離の二乗と半径の和・差の二乗で判定し、Union-Find で採用した辺だけを保存する。

円の個数 $N$、射影が重なる組数 $K$ に対して構築時間 $O(N\log N+K\alpha(N))$、領域 $O(N)$。
円番号での判定は $O(1)$、点の円周特定は $O(N)$、経路の復元は出力長に比例する。

## 検証問題

- [AtCoder ABC259 D: Circumferences](https://atcoder.jp/contests/abc259/tasks/abc259_d)
