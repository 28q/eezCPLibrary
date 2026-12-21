---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':warning:'
    path: daily/geometry/CircleIntersection.hpp
    title: "\u5186\u30FB\u76F4\u7DDA\u304A\u3088\u3073\u4E8C\u5186\u306E\u4EA4\u70B9"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_solid_and_visibility.cpp
    title: tests/daily_solid_and_visibility.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/geometry/DiskUnionMeasure.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/DiskUnionMeasure.hpp
  bundledCode: "#line 2 \"daily/geometry/DiskUnionMeasure.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/DiskUnionMeasure.hpp.html\n\
    #line 2 \"daily/geometry/CircleIntersection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/CircleIntersection.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cmath>\n#include <limits>\n\
    #include <stdexcept>\n\nnamespace eez::daily {\n\nstruct RealPoint { long double\
    \ x, y; };\nstruct Circle { RealPoint center; long double radius; };\nenum class\
    \ IntersectionCount { none, one, two, coincident };\nstruct CircleIntersection\
    \ {\n    IntersectionCount count;\n    std::array<RealPoint, 2> points{};\n};\n\
    \nnamespace circle_intersection_detail {\ninline CircleIntersection chord(RealPoint\
    \ p, RealPoint normal, long double half, bool tangent) {\n    if (tangent) return\
    \ {IntersectionCount::one, {p, p}};\n    return {IntersectionCount::two, {{{p.x\
    \ - half * normal.x, p.y - half * normal.y},\n                               \
    \       {p.x + half * normal.x, p.y + half * normal.y}}}};\n}\ninline void validate(Circle\
    \ c, long double eps) {\n    if (!std::isfinite(c.radius) || c.radius < 0 || !std::isfinite(eps)\
    \ || eps < 0)\n        throw std::invalid_argument(\"invalid radius or epsilon\"\
    );\n}\n}\n\ninline constexpr long double circle_intersection_epsilon =\n    64\
    \ * std::numeric_limits<long double>::epsilon();\n\n// Intersection with the infinite\
    \ line through distinct points a and b.\ninline CircleIntersection intersect_circle_line(Circle\
    \ c, RealPoint a, RealPoint b,\n                                             \
    \   long double eps = circle_intersection_epsilon) {\n    using namespace circle_intersection_detail;\n\
    \    validate(c, eps);\n    auto dx = b.x - a.x, dy = b.y - a.y, len = std::hypot(dx,\
    \ dy);\n    if (len == 0) throw std::invalid_argument(\"line needs distinct points\"\
    );\n    RealPoint d{dx / len, dy / len};\n    const auto v = (c.center.x - a.x)\
    \ * d.y - (c.center.y - a.y) * d.x;\n    auto h = std::abs(v), r = c.radius, tol\
    \ = eps * std::max(h, r);\n    if (h - r > tol) return {IntersectionCount::none};\n\
    \    RealPoint foot{c.center.x - v * d.y, c.center.y + v * d.x};\n    const bool\
    \ tangent = std::abs(h - r) <= tol;\n    return chord(foot, d, tangent ? 0 : std::sqrt((r\
    \ - h) * (r + h)), tangent);\n}\n\ninline CircleIntersection intersect_circles(Circle\
    \ a, Circle b,\n                                           long double eps = circle_intersection_epsilon)\
    \ {\n    using namespace circle_intersection_detail;\n    validate(a, eps); validate(b,\
    \ eps);\n    auto dx = b.center.x - a.center.x, dy = b.center.y - a.center.y;\n\
    \    auto d = std::hypot(dx, dy), r = a.radius, s = b.radius;\n    if (d == 0)\
    \ {\n        if (r != s) return {IntersectionCount::none};\n        if (r == 0)\
    \ return {IntersectionCount::one, {a.center, a.center}};\n        return {IntersectionCount::coincident};\n\
    \    }\n    const auto sum = r + s, diff = std::abs(r - s);\n    const auto outer_tol\
    \ = eps * std::max(d, sum), inner_tol = eps * std::max(d, diff);\n    const auto\
    \ outer = sum - d, inner = d - diff;\n    if (outer < -outer_tol || inner < -inner_tol)\
    \ return {IntersectionCount::none};\n    const auto x = ((r - s) / d * (r + s)\
    \ + d) / 2;\n    RealPoint v{dx / d, dy / d}, mid{a.center.x + x * v.x, a.center.y\
    \ + x * v.y};\n    const bool tangent = outer <= outer_tol || inner <= inner_tol;\n\
    \    // Factorization avoids subtracting nearly equal squares close to tangency.\n\
    \    auto half = tangent ? 0 : std::sqrt((outer * (sum + d)) * ((inner / d) *\
    \ ((d + diff) / d))) / 2;\n    return chord(mid, {-v.y, v.x}, half, tangent);\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/data-structure/UnionFind.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#line 7 \"daily/data-structure/UnionFind.hpp\"\
    \n#include <utility>\n#include <vector>\n\nstruct UnionFind {\n    explicit UnionFind(std::uint32_t\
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
    namespace eez::daily { using ::UnionFind; }\n#line 10 \"daily/geometry/DiskUnionMeasure.hpp\"\
    \n#include <numbers>\n#include <span>\n#line 15 \"daily/geometry/DiskUnionMeasure.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct DiskUnionMeasure {long double area,perimeter;};\n\
    \ninline DiskUnionMeasure disk_union_measure(std::span<const Circle> circles){\n\
    \    constexpr auto pi=std::numbers::pi_v<long double>;\n    constexpr auto full=2*pi;\n\
    \    std::vector<Circle> d;\n    for(auto c:circles){\n        if(!(std::abs(c.center.x)<=1e12L&&std::abs(c.center.y)<=1e12L&&\n\
    \             0<=c.radius&&c.radius<=1e12L))\n            throw std::invalid_argument(\"\
    invalid disk\");\n        if(c.radius>0)d.push_back(c);\n    }\n    if(d.size()>std::size_t(std::numeric_limits<std::int32_t>::max()))\n\
    \        throw std::length_error(\"too many disks\");\n    UnionFind uf(static_cast<std::uint32_t>(d.size()));\n\
    \    for(std::size_t i=0;i<d.size();++i)for(std::size_t j=0;j<i;++j){\n      \
    \  if(std::hypot(d[i].center.x-d[j].center.x,d[i].center.y-d[j].center.y)\n  \
    \              <d[i].radius+d[j].radius)uf.merge(i,j);\n    }\n    long double\
    \ area=0,area_error=0,perimeter=0,length_error=0;\n    const auto add=[](long\
    \ double increment,long double& sum,long double& error){\n        auto a=increment-error,b=sum+a;\n\
    \        error=(b-sum)-a;sum=b;\n    };\n    std::vector<std::pair<long double,long\
    \ double>> covered;\n    for(std::size_t i=0;i<d.size();++i){\n        const auto\
    \ a=d[i];\n        const auto r=a.radius;\n        const auto origin=d[uf.leader(i)].center;\n\
    \        bool hidden=false;\n        covered.clear();\n        for(std::size_t\
    \ j=0;j<d.size();++j)if(j!=i){\n            const auto b=d[j];\n            auto\
    \ dx=b.center.x-a.center.x,dy=b.center.y-a.center.y;\n            auto s=b.radius,len=std::hypot(dx,dy);\n\
    \            if((r<s&&len<=s-r)||(r==s&&len==0&&j<i)){hidden=true;break;}\n  \
    \          if(len==0||len>=r+s||len<=std::abs(r-s))continue;\n            const\
    \ auto cos_theta=len>=r\n                ? ((r/len)+((len-s)/r)*(1+s/len))/2\n\
    \                : (((r-s)/len)*((r+s)/r)+len/r)/2;\n            auto mid=std::atan2(dy,dx),\
    \ half=std::acos(std::clamp(cos_theta,-1.L,1.L));\n            auto l=mid-half,h=mid+half;\n\
    \            if(l<0){l+=full;h+=full;}\n            if(l>=full){l-=full;h-=full;}\n\
    \            if(h>full){covered.emplace_back(l,full);covered.emplace_back(0,h-full);}\n\
    \            else covered.emplace_back(l,h);\n        }\n        if(hidden)continue;\n\
    \        const auto add_arc=[&](long double l,long double h){\n            if(l>=h)return;\n\
    \            auto delta=h-l,mid=(l+h)/2;\n            auto term=r*r*delta;\n \
    \           if(delta!=full)\n                term+=2*r*std::sin(delta/2)*\n  \
    \                  ((a.center.x-origin.x)*std::cos(mid)+(a.center.y-origin.y)*std::sin(mid));\n\
    \            add(term/2,area,area_error);add(r*delta,perimeter,length_error);\n\
    \        };\n        std::sort(covered.begin(),covered.end());\n        long double\
    \ end=0;\n        for(auto [l,h]:covered){add_arc(end,l);end=std::max(end,h);}\n\
    \        add_arc(end,full);\n    }\n    return {std::max(0.L,area),perimeter};\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/DiskUnionMeasure.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/DiskUnionMeasure.hpp.html\n\
    #include \"CircleIntersection.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <numbers>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct DiskUnionMeasure\
    \ {long double area,perimeter;};\n\ninline DiskUnionMeasure disk_union_measure(std::span<const\
    \ Circle> circles){\n    constexpr auto pi=std::numbers::pi_v<long double>;\n\
    \    constexpr auto full=2*pi;\n    std::vector<Circle> d;\n    for(auto c:circles){\n\
    \        if(!(std::abs(c.center.x)<=1e12L&&std::abs(c.center.y)<=1e12L&&\n   \
    \          0<=c.radius&&c.radius<=1e12L))\n            throw std::invalid_argument(\"\
    invalid disk\");\n        if(c.radius>0)d.push_back(c);\n    }\n    if(d.size()>std::size_t(std::numeric_limits<std::int32_t>::max()))\n\
    \        throw std::length_error(\"too many disks\");\n    UnionFind uf(static_cast<std::uint32_t>(d.size()));\n\
    \    for(std::size_t i=0;i<d.size();++i)for(std::size_t j=0;j<i;++j){\n      \
    \  if(std::hypot(d[i].center.x-d[j].center.x,d[i].center.y-d[j].center.y)\n  \
    \              <d[i].radius+d[j].radius)uf.merge(i,j);\n    }\n    long double\
    \ area=0,area_error=0,perimeter=0,length_error=0;\n    const auto add=[](long\
    \ double increment,long double& sum,long double& error){\n        auto a=increment-error,b=sum+a;\n\
    \        error=(b-sum)-a;sum=b;\n    };\n    std::vector<std::pair<long double,long\
    \ double>> covered;\n    for(std::size_t i=0;i<d.size();++i){\n        const auto\
    \ a=d[i];\n        const auto r=a.radius;\n        const auto origin=d[uf.leader(i)].center;\n\
    \        bool hidden=false;\n        covered.clear();\n        for(std::size_t\
    \ j=0;j<d.size();++j)if(j!=i){\n            const auto b=d[j];\n            auto\
    \ dx=b.center.x-a.center.x,dy=b.center.y-a.center.y;\n            auto s=b.radius,len=std::hypot(dx,dy);\n\
    \            if((r<s&&len<=s-r)||(r==s&&len==0&&j<i)){hidden=true;break;}\n  \
    \          if(len==0||len>=r+s||len<=std::abs(r-s))continue;\n            const\
    \ auto cos_theta=len>=r\n                ? ((r/len)+((len-s)/r)*(1+s/len))/2\n\
    \                : (((r-s)/len)*((r+s)/r)+len/r)/2;\n            auto mid=std::atan2(dy,dx),\
    \ half=std::acos(std::clamp(cos_theta,-1.L,1.L));\n            auto l=mid-half,h=mid+half;\n\
    \            if(l<0){l+=full;h+=full;}\n            if(l>=full){l-=full;h-=full;}\n\
    \            if(h>full){covered.emplace_back(l,full);covered.emplace_back(0,h-full);}\n\
    \            else covered.emplace_back(l,h);\n        }\n        if(hidden)continue;\n\
    \        const auto add_arc=[&](long double l,long double h){\n            if(l>=h)return;\n\
    \            auto delta=h-l,mid=(l+h)/2;\n            auto term=r*r*delta;\n \
    \           if(delta!=full)\n                term+=2*r*std::sin(delta/2)*\n  \
    \                  ((a.center.x-origin.x)*std::cos(mid)+(a.center.y-origin.y)*std::sin(mid));\n\
    \            add(term/2,area,area_error);add(r*delta,perimeter,length_error);\n\
    \        };\n        std::sort(covered.begin(),covered.end());\n        long double\
    \ end=0;\n        for(auto [l,h]:covered){add_arc(end,l);end=std::max(end,h);}\n\
    \        add_arc(end,full);\n    }\n    return {std::max(0.L,area),perimeter};\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/geometry/CircleIntersection.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/geometry/DiskUnionMeasure.hpp
  requiredBy:
  - tests/daily_solid_and_visibility.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/geometry/DiskUnionMeasure.hpp
layout: document
title: "\u5186\u677F\u306E\u548C\u96C6\u5408\u306E\u9762\u7A4D\u3068\u5168\u5883\u754C\
  \u9577"
---

複数の円板に対して、少なくとも1枚の円板に覆われる領域の面積と境界長を求める。

## API

- `eez::daily::disk_union_measure(circles)`：`std::span<const Circle>` を受け取り、面積 `area` と全境界長 `perimeter` を `long double` で返す。境界長は外周と穴の境界を含む。
- `Circle{center,radius}` は `CircleIntersection.hpp` の型。中心の各座標成分は絶対値 $10^{12}$ 以下、半径は $[0,10^{12}]$。非有限値や範囲違反は `std::invalid_argument`。半径0でも入力を検査した後で無視し、正半径の入力がなければ面積・境界長とも0。同一の円板も一枚分だけを計上する。

各円周から他円板が覆う弧を除き、残る弧の Green の公式への寄与を集計する。
入力円板数 $N$ の検査に $O(N)$、正半径の円板数 $P\ge2$ で残りは $O(P^2\log P)$ 時間と $O(P)$ 領域。正半径の入力が符号付き32ビットの最大値を超えると `std::length_error`。ほぼ接する円板や極端な半径差では、丸めにより境界の分類や値がずれることがある。

## 適用例

「複数の基地局の円形サービス範囲を合わせた面積と、空白地帯も含む境界の長さを求める」。
