---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':warning:'
    path: daily/geometry/CircleBoundaryConnectivity.hpp
    title: "\u6574\u6570\u5186\u5468\u306E\u9023\u7D50\u6210\u5206\u3068\u7D4C\u8DEF"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_circle_boundary_connectivity.cpp\"\
    \n#include <cassert>\n#include <cmath>\n#include <random>\n\nusing namespace eez::daily;\n\
    using Id=std::size_t;\nusing Circles=std::vector<IntegerBoundaryCircle>;\n\nstatic\
    \ long double dist(IntPoint a,IntPoint b) {\n    return std::hypot(static_cast<long\
    \ double>(a.x-b.x),static_cast<long double>(a.y-b.y));\n}\nstatic bool hit(IntegerBoundaryCircle\
    \ a,IntegerBoundaryCircle b) {\n    const auto d=dist(a.center,b.center);\n  \
    \  const auto x=static_cast<long double>(a.radius),y=static_cast<long double>(b.radius);\n\
    \    return std::abs(x-y)<=d+1e-10L && d<=x+y+1e-10L;\n}\nstatic bool on(IntegerBoundaryCircle\
    \ a,IntPoint p) {\n    return std::abs(dist(a.center,p)-a.radius)<1e-10L;\n}\n\
    \nstatic void verify(const Circles& p,std::mt19937& rng) {\n    const CircleBoundaryConnectivity\
    \ index(p);\n    const auto n=p.size();\n    assert(index.size()==n);\n    std::vector<Id>\
    \ group(n,n);\n    Id components=0;\n    for (Id i=0;i<n;++i) if (group[i]==n)\
    \ {\n        ++components;\n        group[i]=i;\n        std::vector<Id> q{i};\n\
    \        for (Id j=0;j<q.size();++j)\n            for (Id k=0;k<n;++k) if (group[k]==n\
    \ && hit(p[q[j]],p[k])) {\n                group[k]=i;\n                q.push_back(k);\n\
    \            }\n    }\n    assert(index.component_count()==components);\n    for\
    \ (Id i=0;i<n;++i) {\n        assert(index.representative(i)==group[i]);\n   \
    \     for (Id j=0;j<n;++j) {\n            const bool conn=group[i]==group[j];\n\
    \            assert(index.connected(i,j)==conn);\n            const auto path=index.route(i,j);\n\
    \            assert(path.has_value()==conn);\n            if (path) {\n      \
    \          assert(path->front()==i && path->back()==j);\n                std::vector<bool>\
    \ seen(n);\n                for (const auto k:*path) {assert(k<n && !seen[k]);seen[k]=true;}\n\
    \                for (Id k=1;k<path->size();++k) assert(hit(p[(*path)[k-1]],p[(*path)[k]]));\n\
    \            }\n        }\n    }\n    const auto endpoint=[&]() -> IntPoint {\n\
    \        if (!p.empty() && rng()%2) {\n            const auto c=p[rng()%n];\n\
    \            return {c.center.x+(std::int64_t)c.radius,c.center.y};\n        }\n\
    \        return {int(rng()%31)-15,int(rng()%31)-15};\n    };\n    for (int t=0;t<6;++t)\
    \ {\n        const auto a=endpoint(),b=endpoint();\n        Id ia=0,ib=0;\n  \
    \      while (ia<n && !on(p[ia],a)) ++ia;\n        while (ib<n && !on(p[ib],b))\
    \ ++ib;\n        assert(index.containing_circle(a)==(ia==n ? std::nullopt : std::optional(ia)));\n\
    \        const bool conn=ia<n && ib<n && group[ia]==group[ib];\n        assert(index.connected(a,b)==conn);\n\
    \        const auto path=index.route(a,b);\n        assert(path.has_value()==conn);\n\
    \        if (path) assert(path->front()==ia && path->back()==ib);\n    }\n}\n\n\
    int main() {\n    const CircleBoundaryConnectivity sample1(Circles{{ {0,0},2 },{\
    \ {2,0},2 },{ {2,3},1 },{ {-3,3},3 }});\n    assert(sample1.connected(IntPoint{0,-2},IntPoint{3,3}));\n\
    \    const CircleBoundaryConnectivity sample2(Circles{{ {0,0},1 },{ {0,0},2 },{\
    \ {0,0},3 }});\n    assert(!sample2.connected(IntPoint{0,1},IntPoint{0,3}));\n\
    \    constexpr auto max=std::numeric_limits<std::uint32_t>::max();\n    const\
    \ CircleBoundaryConnectivity wide(Circles{\n        { {-1000000000,-1000000000},max\
    \ },{ {1000000000,1000000000},max },{ {0,0},0 }\n    });\n    assert(wide.connected(0,1)\
    \ && !wide.connected(0,2) && wide.component_count()==2);\n    const CircleBoundaryConnectivity\
    \ exact(Circles{{ {-1000000000,0},2000000000 },{ {1000000000,0},0 }});\n    assert(exact.connected(0,1)\
    \ && exact.containing_circle({1000000000,0})==0);\n\n    std::mt19937 rng(74259);\n\
    \    verify({},rng);\n    verify({ { {0,0},0 },{ {1,0},1 },{ {0,0},0 },{ {0,0},1\
    \ } },rng);\n    for (int t=0;t<14200;++t) {\n        Circles p(rng()%24);\n \
    \       for (auto& c:p) c={ {int(rng()%45)-22,int(rng()%45)-22},static_cast<std::uint32_t>(rng()%20)\
    \ };\n        verify(p,rng);\n    }\n    Circles sparse;\n    for (int i=0;i<100000;++i)\
    \ sparse.push_back({ {i*100,-1},2 });\n    const CircleBoundaryConnectivity index(sparse);\n\
    \    assert(index.component_count()==sparse.size() && !index.connected(0,sparse.size()-1));\n\
    }\n"
  code: "#include \"../daily/geometry/CircleBoundaryConnectivity.hpp\"\n#include <cassert>\n\
    #include <cmath>\n#include <random>\n\nusing namespace eez::daily;\nusing Id=std::size_t;\n\
    using Circles=std::vector<IntegerBoundaryCircle>;\n\nstatic long double dist(IntPoint\
    \ a,IntPoint b) {\n    return std::hypot(static_cast<long double>(a.x-b.x),static_cast<long\
    \ double>(a.y-b.y));\n}\nstatic bool hit(IntegerBoundaryCircle a,IntegerBoundaryCircle\
    \ b) {\n    const auto d=dist(a.center,b.center);\n    const auto x=static_cast<long\
    \ double>(a.radius),y=static_cast<long double>(b.radius);\n    return std::abs(x-y)<=d+1e-10L\
    \ && d<=x+y+1e-10L;\n}\nstatic bool on(IntegerBoundaryCircle a,IntPoint p) {\n\
    \    return std::abs(dist(a.center,p)-a.radius)<1e-10L;\n}\n\nstatic void verify(const\
    \ Circles& p,std::mt19937& rng) {\n    const CircleBoundaryConnectivity index(p);\n\
    \    const auto n=p.size();\n    assert(index.size()==n);\n    std::vector<Id>\
    \ group(n,n);\n    Id components=0;\n    for (Id i=0;i<n;++i) if (group[i]==n)\
    \ {\n        ++components;\n        group[i]=i;\n        std::vector<Id> q{i};\n\
    \        for (Id j=0;j<q.size();++j)\n            for (Id k=0;k<n;++k) if (group[k]==n\
    \ && hit(p[q[j]],p[k])) {\n                group[k]=i;\n                q.push_back(k);\n\
    \            }\n    }\n    assert(index.component_count()==components);\n    for\
    \ (Id i=0;i<n;++i) {\n        assert(index.representative(i)==group[i]);\n   \
    \     for (Id j=0;j<n;++j) {\n            const bool conn=group[i]==group[j];\n\
    \            assert(index.connected(i,j)==conn);\n            const auto path=index.route(i,j);\n\
    \            assert(path.has_value()==conn);\n            if (path) {\n      \
    \          assert(path->front()==i && path->back()==j);\n                std::vector<bool>\
    \ seen(n);\n                for (const auto k:*path) {assert(k<n && !seen[k]);seen[k]=true;}\n\
    \                for (Id k=1;k<path->size();++k) assert(hit(p[(*path)[k-1]],p[(*path)[k]]));\n\
    \            }\n        }\n    }\n    const auto endpoint=[&]() -> IntPoint {\n\
    \        if (!p.empty() && rng()%2) {\n            const auto c=p[rng()%n];\n\
    \            return {c.center.x+(std::int64_t)c.radius,c.center.y};\n        }\n\
    \        return {int(rng()%31)-15,int(rng()%31)-15};\n    };\n    for (int t=0;t<6;++t)\
    \ {\n        const auto a=endpoint(),b=endpoint();\n        Id ia=0,ib=0;\n  \
    \      while (ia<n && !on(p[ia],a)) ++ia;\n        while (ib<n && !on(p[ib],b))\
    \ ++ib;\n        assert(index.containing_circle(a)==(ia==n ? std::nullopt : std::optional(ia)));\n\
    \        const bool conn=ia<n && ib<n && group[ia]==group[ib];\n        assert(index.connected(a,b)==conn);\n\
    \        const auto path=index.route(a,b);\n        assert(path.has_value()==conn);\n\
    \        if (path) assert(path->front()==ia && path->back()==ib);\n    }\n}\n\n\
    int main() {\n    const CircleBoundaryConnectivity sample1(Circles{{ {0,0},2 },{\
    \ {2,0},2 },{ {2,3},1 },{ {-3,3},3 }});\n    assert(sample1.connected(IntPoint{0,-2},IntPoint{3,3}));\n\
    \    const CircleBoundaryConnectivity sample2(Circles{{ {0,0},1 },{ {0,0},2 },{\
    \ {0,0},3 }});\n    assert(!sample2.connected(IntPoint{0,1},IntPoint{0,3}));\n\
    \    constexpr auto max=std::numeric_limits<std::uint32_t>::max();\n    const\
    \ CircleBoundaryConnectivity wide(Circles{\n        { {-1000000000,-1000000000},max\
    \ },{ {1000000000,1000000000},max },{ {0,0},0 }\n    });\n    assert(wide.connected(0,1)\
    \ && !wide.connected(0,2) && wide.component_count()==2);\n    const CircleBoundaryConnectivity\
    \ exact(Circles{{ {-1000000000,0},2000000000 },{ {1000000000,0},0 }});\n    assert(exact.connected(0,1)\
    \ && exact.containing_circle({1000000000,0})==0);\n\n    std::mt19937 rng(74259);\n\
    \    verify({},rng);\n    verify({ { {0,0},0 },{ {1,0},1 },{ {0,0},0 },{ {0,0},1\
    \ } },rng);\n    for (int t=0;t<14200;++t) {\n        Circles p(rng()%24);\n \
    \       for (auto& c:p) c={ {int(rng()%45)-22,int(rng()%45)-22},static_cast<std::uint32_t>(rng()%20)\
    \ };\n        verify(p,rng);\n    }\n    Circles sparse;\n    for (int i=0;i<100000;++i)\
    \ sparse.push_back({ {i*100,-1},2 });\n    const CircleBoundaryConnectivity index(sparse);\n\
    \    assert(index.component_count()==sparse.size() && !index.connected(0,sparse.size()-1));\n\
    }\n"
  dependsOn:
  - daily/geometry/CircleBoundaryConnectivity.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: tests/daily_circle_boundary_connectivity.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_circle_boundary_connectivity.cpp
layout: document
redirect_from:
- /library/tests/daily_circle_boundary_connectivity.cpp
- /library/tests/daily_circle_boundary_connectivity.cpp.html
title: tests/daily_circle_boundary_connectivity.cpp
---
