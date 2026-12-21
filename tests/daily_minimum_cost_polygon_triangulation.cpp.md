---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/ConvexHull.hpp
    title: "\u70B9\u96C6\u5408\u306E\u51F8\u5305"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/MinimumCostPolygonTriangulation.hpp
    title: "\u5BFE\u89D2\u7DDA\u306E\u8CBB\u7528\u3068\u7981\u6B62\u6761\u4EF6\u304C\
      \u3042\u308B\u6700\u9069\u4E09\u89D2\u5F62\u5206\u5272"
  - icon: ':warning:'
    path: daily/geometry/PolygonSimplicity.hpp
    title: "\u591A\u89D2\u5F62\u306E\u5358\u7D14\u6027\u5224\u5B9A\u3068\u4EA4\u5DEE\
      \u8FBA"
  - icon: ':warning:'
    path: daily/geometry/SimplePolygon.hpp
    title: "\u5358\u7D14\u591A\u89D2\u5F62\u306E\u9762\u7A4D\u3068\u5185\u5916\u5224\
      \u5B9A"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/MinimumCostPolygonTriangulation.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/geometry/MinimumCostPolygonTriangulation.hpp.html\n\
    #line 2 \"daily/geometry/PolygonSimplicity.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonSimplicity.hpp.html\n\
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
    #line 4 \"daily/geometry/PolygonSimplicity.hpp\"\n#include <cstddef>\n#include\
    \ <span>\n\nnamespace eez::daily {\n\nenum class PolygonSimplicityKind { simple,\
    \ too_few_vertices, zero_edge, edge_conflict };\nstruct PolygonSimplicityResult\
    \ {\n    PolygonSimplicityKind kind;\n    std::size_t first=0, second=0;\n};\n\
    \n// No repeated closing vertex. Edge i runs from i to (i+1) mod N.\ninline PolygonSimplicityResult\
    \ polygon_simplicity(std::span<const IntPoint> p) {\n    using K=PolygonSimplicityKind;\n\
    \    const auto n=p.size();\n    if(n<3)return {K::too_few_vertices};\n    for(std::size_t\
    \ i=0;i<n;++i)\n        if(p[i]==p[(i+1)%n])return {K::zero_edge,i,i};\n    for(std::size_t\
    \ i=0;i<n;++i)for(std::size_t j=i+1;j<n;++j){\n        const bool adjacent=j==i+1\
    \ || (i==0 && j==n-1);\n        const auto hit=segment_relation(p[i],p[(i+1)%n],p[j],p[(j+1)%n]);\n\
    \        if (adjacent ? hit!=SegmentRelation::touch : hit!=SegmentRelation::disjoint)\n\
    \            return {K::edge_conflict,i,j};\n    }\n    return {K::simple};\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/SimplePolygon.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/SimplePolygon.hpp.html\n\
    #line 6 \"daily/geometry/SimplePolygon.hpp\"\n#include <limits>\n#line 8 \"daily/geometry/SimplePolygon.hpp\"\
    \n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\n\ninline\
    \ std::int64_t signed_area_twice(std::span<const IntPoint> p) {\n    std::int64_t\
    \ sum = 0;\n    for (std::size_t i = 0, j = p.empty() ? 0 : p.size() - 1; i <\
    \ p.size(); j = i++) {\n        const auto a = p[j], b = p[i];\n        const\
    \ auto v = a.x * b.y - a.y * b.x;\n        if ((v > 0 && sum > std::numeric_limits<std::int64_t>::max()\
    \ - v) ||\n            (v < 0 && sum < std::numeric_limits<std::int64_t>::min()\
    \ - v))\n            throw std::overflow_error(\"polygon signed area prefix overflows\"\
    );\n        sum += v;\n    }\n    return sum;\n}\n\nenum class PolygonLocation\
    \ { outside, boundary, inside };\ninline PolygonLocation polygon_location(std::span<const\
    \ IntPoint> p, IntPoint q) {\n    bool inside = false;\n    for (std::size_t i\
    \ = 0, j = p.empty() ? 0 : p.size() - 1; i < p.size(); j = i++) {\n        auto\
    \ a = p[j], b = p[i];\n        if (on_segment(a, b, q)) return PolygonLocation::boundary;\n\
    \        if (a.y > b.y) std::swap(a, b);\n        if (a.y <= q.y && q.y < b.y\
    \ && cross(a, b, q) > 0) inside = !inside;\n    }\n    return inside ? PolygonLocation::inside\
    \ : PolygonLocation::outside;\n}\n\n} // namespace eez::daily\n#line 6 \"daily/geometry/MinimumCostPolygonTriangulation.hpp\"\
    \n#include <array>\n#line 10 \"daily/geometry/MinimumCostPolygonTriangulation.hpp\"\
    \n#include <optional>\n#line 14 \"daily/geometry/MinimumCostPolygonTriangulation.hpp\"\
    \n#include <vector>\n\nnamespace eez::daily {\n\nstruct MinimumCostPolygonTriangulation\
    \ {\n    std::int64_t cost;\n    std::vector<std::array<std::size_t,3>> triangles;\n\
    \    std::vector<std::pair<std::size_t,std::size_t>> diagonals;\n};\n\n// cost(i,j)\
    \ gives the cost of a valid interior diagonal, or nullopt to forbid it.\ntemplate<class\
    \ Cost>\nstd::optional<MinimumCostPolygonTriangulation>\nminimum_cost_polygon_triangulation(std::span<const\
    \ IntPoint> p,Cost cost) {\n    using Id=std::size_t;\n    using I=std::int64_t;\n\
    \    constexpr I inf=std::numeric_limits<I>::max(),limit=1000000000000LL;\n  \
    \  const Id n=p.size();\n    if (n>9000000) throw std::length_error(\"weighted\
    \ polygon triangulation length limit\");\n    for (const auto a:p) {\n       \
    \ constexpr I bound=500000000;\n        if (a.x < -bound || a.x > bound || a.y\
    \ < -bound || a.y > bound)\n            throw std::invalid_argument(\"weighted\
    \ polygon triangulation coordinate outside [-5e8,5e8]\");\n    }\n    if (polygon_simplicity(p).kind!=PolygonSimplicityKind::simple)\n\
    \        throw std::invalid_argument(\"weighted polygon triangulation needs a\
    \ simple polygon\");\n    const Id corner=static_cast<Id>(std::min_element(p.begin(),p.end())-p.begin());\n\
    \    const bool ccw=cross(p[corner ? corner-1 : n-1],p[corner],p[(corner+1)%n])>0;\n\
    \n    std::vector<IntPoint> scaled;\n    scaled.reserve(n);\n    for (const auto\
    \ a:p) scaled.push_back({2*a.x,2*a.y});\n    const auto valid=[&](Id i,Id j) {\n\
    \        for (Id k=0;k<n;++k) {\n            const Id l=(k+1)%n;\n           \
    \ const auto x=segment_relation(p[i],p[j],p[k],p[l]);\n            if (x==SegmentRelation::disjoint)\
    \ continue;\n            if (x==SegmentRelation::touch && (i==k || i==l || j==k\
    \ || j==l)) continue;\n            return false;\n        }\n        return polygon_location(scaled,{p[i].x+p[j].x,p[i].y+p[j].y})==PolygonLocation::inside;\n\
    \    };\n\n    std::vector<I> weights,dp;\n    std::vector<std::uint32_t> split;\n\
    \    if (n>dp.max_size()/n || n>split.max_size()/n)\n        throw std::length_error(\"\
    weighted polygon triangulation table too large\");\n    const auto id=[&](Id i,Id\
    \ j) {return i*n+j;};\n    weights.resize(n*n,inf);\n    dp.resize(n*n,inf);\n\
    \    split.resize(n*n);\n    for (Id i=0;i<n;++i) for (Id j=i+1;j<n;++j) {\n \
    \       if (j==i+1 || (i==0 && j==n-1)) weights[id(i,j)]=0;\n        else if (valid(i,j))\
    \ {\n            const std::optional<I> w=cost(i,j);\n            if (!w) continue;\n\
    \            if (*w < -limit || *w > limit)\n                throw std::invalid_argument(\"\
    weighted polygon triangulation cost outside [-1e12,1e12]\");\n            weights[id(i,j)]=*w;\n\
    \        }\n    }\n    for (Id i=0;i+1<n;++i) dp[id(i,i+1)]=0;\n    for (Id len=2;len<n;++len)\
    \ for (Id l=0;l+len<n;++l) {\n        const Id r=l+len,at=id(l,r);\n        if\
    \ (weights[at]==inf) continue;\n        for (Id k=l+1;k<r;++k) {\n           \
    \ const I a=dp[id(l,k)],b=dp[id(k,r)];\n            if (a==inf || b==inf) continue;\n\
    \            const auto z=cross(p[l],p[k],p[r]);\n            if (ccw ? z<=0 :\
    \ z>=0) continue;\n            const I v=a+b+weights[at];\n            if (v<dp[at])\
    \ {\n                dp[at]=v;\n                split[at]=static_cast<std::uint32_t>(k);\n\
    \            }\n        }\n    }\n    if (dp[id(0,n-1)]==inf) return std::nullopt;\n\
    \    MinimumCostPolygonTriangulation out{dp[id(0,n-1)],{},{}};\n    std::vector<std::pair<Id,Id>>\
    \ stack{ {0,n-1} };\n    while (!stack.empty()) {\n        const auto [l,r]=stack.back();\n\
    \        stack.pop_back();\n        if (r==l+1) continue;\n        const Id k=split[id(l,r)];\n\
    \        if (!(l==0 && r==n-1)) out.diagonals.emplace_back(l,r);\n        out.triangles.push_back(ccw\
    \ ? std::array{l,k,r} : std::array{l,r,k});\n        stack.emplace_back(l,k);\n\
    \        stack.emplace_back(k,r);\n    }\n    return out;\n}\n\n} // namespace\
    \ eez::daily\n#line 2 \"daily/geometry/ConvexHull.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ConvexHull.hpp.html\n\
    #line 7 \"daily/geometry/ConvexHull.hpp\"\n\nnamespace eez::daily {\n\n// Counterclockwise\
    \ from the lexicographic minimum, without a repeated endpoint.\ninline std::vector<IntPoint>\
    \ convex_hull(std::vector<IntPoint> p, bool keep_collinear = false) {\n    std::sort(p.begin(),\
    \ p.end());\n    p.erase(std::unique(p.begin(), p.end()), p.end());\n    if (p.size()\
    \ < 3) return p;\n    if (keep_collinear &&\n        std::all_of(p.begin(), p.end(),\
    \ [&](IntPoint x) { return cross(p.front(), p.back(), x) == 0; }))\n        return\
    \ p;\n    std::vector<IntPoint> h;\n    auto add = [&](IntPoint x, std::size_t\
    \ start) {\n        while (h.size() >= start + 2) {\n            auto z = cross(h[h.size()\
    \ - 2], h.back(), x);\n            if (z > 0 || (keep_collinear && z == 0)) break;\n\
    \            h.pop_back();\n        }\n        h.push_back(x);\n    };\n    for\
    \ (auto x : p) add(x, 0);\n    const auto start = h.size() - 1;\n    for (std::size_t\
    \ i = p.size() - 1; i > 0; --i) add(p[i - 1], start);\n    h.pop_back();\n   \
    \ return h;\n}\n\n} // namespace eez::daily\n#line 3 \"tests/daily_minimum_cost_polygon_triangulation.cpp\"\
    \n#include <bit>\n#include <cassert>\n#include <functional>\n#include <random>\n\
    \nusing namespace eez::daily;\nusing I=std::int64_t;\nusing Id=std::size_t;\n\
    using Polygon=std::vector<IntPoint>;\nusing Opt=std::optional<I>;\nusing Costs=std::vector<std::vector<Opt>>;\n\
    \nstatic I area2(const Polygon& p) {\n    I sum=0;\n    for (Id i=0;i<p.size();++i)\
    \ {\n        const auto a=p[i],b=p[(i+1)%p.size()];\n        sum+=a.x*b.y-a.y*b.x;\n\
    \    }\n    return sum;\n}\n\nstatic bool edge(Id a,Id b,Id n) {return (a+1)%n==b\
    \ || (b+1)%n==a;}\n\nstatic Opt brute(const Polygon& p,const Costs& w) {\n   \
    \ const Id n=p.size();\n    const unsigned all=(1U<<n)-1;\n    const bool ccw=area2(p)>0;\n\
    \    const auto left=[&](IntPoint a,IntPoint b,IntPoint c) {\n        const auto\
    \ v=cross(a,b,c);\n        return ccw ? v : -v;\n    };\n    std::vector<Opt>\
    \ memo(all+1);\n    std::vector<bool> computed(all+1);\n    const auto visit=[&](auto&&\
    \ self,unsigned mask)->Opt {\n        if (computed[mask]) return memo[mask];\n\
    \        computed[mask]=true;\n        std::vector<Id> ring;\n        for (Id\
    \ i=0;i<n;++i) if ((mask>>i)&1U) ring.push_back(i);\n        const Id k=ring.size();\n\
    \        auto& best=memo[mask];\n        if (k==3) {\n            if (left(p[ring[0]],p[ring[1]],p[ring[2]])>0)\
    \ best=0;\n            return best;\n        }\n        for (Id j=0;j<k;++j) {\n\
    \            const auto a=ring[(j+k-1)%k],b=ring[j],c=ring[(j+1)%k];\n       \
    \     if (left(p[a],p[b],p[c])<=0) continue;\n            if (std::any_of(ring.begin(),ring.end(),[&](Id\
    \ x) {\n                return x!=a && x!=b && x!=c && left(p[a],p[b],p[x])>=0\
    \ &&\n                    left(p[b],p[c],p[x])>=0 && left(p[c],p[a],p[x])>=0;\n\
    \            })) continue;\n            const Opt d=edge(a,c,n) ? Opt(0) : w[std::min(a,c)][std::max(a,c)];\n\
    \            if (!d) continue;\n            const auto z=self(self,mask^(1U<<b));\n\
    \            if (z && (!best || *z+*d<*best)) best=*z+*d;\n        }\n       \
    \ return best;\n    };\n    return visit(visit,all);\n}\n\nstatic void verify(const\
    \ Polygon& p,const Costs& w) {\n    const auto n=p.size();\n    const auto got=minimum_cost_polygon_triangulation(p,[&](Id\
    \ i,Id j) {\n        assert(i<j && !edge(i,j,n));return w[i][j];\n    });\n  \
    \  const auto want=brute(p,w);\n    assert(got.has_value()==want.has_value());\n\
    \    if (!got) return;\n    assert(got->cost==*want && got->triangles.size()==n-2\
    \ && got->diagonals.size()==n-3);\n    std::vector<std::vector<unsigned>> used(n,std::vector<unsigned>(n));\n\
    \    I area=0,cost=0;\n    for (const auto t:got->triangles) {\n        for (const\
    \ auto i:t) assert(i<n);\n        const auto v=cross(p[t[0]],p[t[1]],p[t[2]]);\n\
    \        assert(v>0);\n        area+=v;\n        for (unsigned i=0;i<3;++i) {\n\
    \            const auto a=t[i],b=t[(i+1)%3];\n            ++used[std::min(a,b)][std::max(a,b)];\n\
    \        }\n    }\n    assert(area==std::abs(area2(p)));\n    for (const auto&\
    \ [a,b]:got->diagonals) {\n        assert(a<b && b<n && !edge(a,b,n) && used[a][b]==2\
    \ && w[a][b]);\n        cost+=*w[a][b];\n        used[a][b]=0;\n    }\n    assert(cost==got->cost);\n\
    \    for (Id i=0;i<n;++i) for (Id j=i+1;j<n;++j) assert(used[i][j]==unsigned(edge(i,j,n)));\n\
    }\n\nstatic Costs costs(Id n,std::mt19937& rng,bool all) {\n    Costs w(n,std::vector<Opt>(n));\n\
    \    for (Id i=0;i<n;++i) for (Id j=i+1;j<n;++j)\n        if (all || rng()%4!=0)\
    \ w[i][j]=(I(rng()%21)-10)*100000000000LL;\n    return w;\n}\n\nint main() {\n\
    \    std::mt19937 rng(70277);\n    const Polygon square{{0,0},{4,0},{4,4},{0,4}};\n\
    \    verify(square,costs(4,rng,true));\n    verify(square,Costs(4,std::vector<Opt>(4)));\n\
    \    const Polygon weak{{-3,-3},{0,-3},{3,-3},{3,3},{0,3},{-3,3}};\n    verify(weak,costs(weak.size(),rng,true));\n\
    \    const Polygon concave{{0,0},{12,0},{12,12},{8,12},{8,4},{4,4},{4,12},{0,12}};\n\
    \    verify(concave,costs(concave.size(),rng,true));\n    const Polygon wide{{-500000000,-500000000},{500000000,-500000000},\n\
    \        {500000000,500000000},{-500000000,500000000}};\n    verify(wide,costs(wide.size(),rng,true));\n\
    \    bool threw=false;\n    try { (void)minimum_cost_polygon_triangulation(Polygon{{0,0},{3,3},{0,3},{3,0}},\n\
    \            [](Id,Id){return 0;}); }\n    catch(const std::invalid_argument&)\
    \ {threw=true;}\n    assert(threw);\n\n    for (int t=0;t<5400;++t) {\n      \
    \  Polygon p;\n        if (t%3) {\n            const int m=2+rng()%4;\n      \
    \      for (int x=0;x<m;++x) p.push_back({x,-1-I(rng()%8)});\n            for\
    \ (int x=m;x-- >0;) p.push_back({x,1+I(rng()%8)});\n        } else {\n       \
    \     p.resize(5+rng()%8);\n            for (auto& z:p) z={int(rng()%21)-10,int(rng()%21)-10};\n\
    \            p=convex_hull(p);\n            if (p.size()<3) continue;\n      \
    \  }\n        if (t%2) std::reverse(p.begin(),p.end());\n        std::rotate(p.begin(),p.begin()+rng()%p.size(),p.end());\n\
    \        verify(p,costs(p.size(),rng,t%7==0));\n    }\n}\n"
  code: "#include \"../daily/geometry/MinimumCostPolygonTriangulation.hpp\"\n#include\
    \ \"../daily/geometry/ConvexHull.hpp\"\n#include <bit>\n#include <cassert>\n#include\
    \ <functional>\n#include <random>\n\nusing namespace eez::daily;\nusing I=std::int64_t;\n\
    using Id=std::size_t;\nusing Polygon=std::vector<IntPoint>;\nusing Opt=std::optional<I>;\n\
    using Costs=std::vector<std::vector<Opt>>;\n\nstatic I area2(const Polygon& p)\
    \ {\n    I sum=0;\n    for (Id i=0;i<p.size();++i) {\n        const auto a=p[i],b=p[(i+1)%p.size()];\n\
    \        sum+=a.x*b.y-a.y*b.x;\n    }\n    return sum;\n}\n\nstatic bool edge(Id\
    \ a,Id b,Id n) {return (a+1)%n==b || (b+1)%n==a;}\n\nstatic Opt brute(const Polygon&\
    \ p,const Costs& w) {\n    const Id n=p.size();\n    const unsigned all=(1U<<n)-1;\n\
    \    const bool ccw=area2(p)>0;\n    const auto left=[&](IntPoint a,IntPoint b,IntPoint\
    \ c) {\n        const auto v=cross(a,b,c);\n        return ccw ? v : -v;\n   \
    \ };\n    std::vector<Opt> memo(all+1);\n    std::vector<bool> computed(all+1);\n\
    \    const auto visit=[&](auto&& self,unsigned mask)->Opt {\n        if (computed[mask])\
    \ return memo[mask];\n        computed[mask]=true;\n        std::vector<Id> ring;\n\
    \        for (Id i=0;i<n;++i) if ((mask>>i)&1U) ring.push_back(i);\n        const\
    \ Id k=ring.size();\n        auto& best=memo[mask];\n        if (k==3) {\n   \
    \         if (left(p[ring[0]],p[ring[1]],p[ring[2]])>0) best=0;\n            return\
    \ best;\n        }\n        for (Id j=0;j<k;++j) {\n            const auto a=ring[(j+k-1)%k],b=ring[j],c=ring[(j+1)%k];\n\
    \            if (left(p[a],p[b],p[c])<=0) continue;\n            if (std::any_of(ring.begin(),ring.end(),[&](Id\
    \ x) {\n                return x!=a && x!=b && x!=c && left(p[a],p[b],p[x])>=0\
    \ &&\n                    left(p[b],p[c],p[x])>=0 && left(p[c],p[a],p[x])>=0;\n\
    \            })) continue;\n            const Opt d=edge(a,c,n) ? Opt(0) : w[std::min(a,c)][std::max(a,c)];\n\
    \            if (!d) continue;\n            const auto z=self(self,mask^(1U<<b));\n\
    \            if (z && (!best || *z+*d<*best)) best=*z+*d;\n        }\n       \
    \ return best;\n    };\n    return visit(visit,all);\n}\n\nstatic void verify(const\
    \ Polygon& p,const Costs& w) {\n    const auto n=p.size();\n    const auto got=minimum_cost_polygon_triangulation(p,[&](Id\
    \ i,Id j) {\n        assert(i<j && !edge(i,j,n));return w[i][j];\n    });\n  \
    \  const auto want=brute(p,w);\n    assert(got.has_value()==want.has_value());\n\
    \    if (!got) return;\n    assert(got->cost==*want && got->triangles.size()==n-2\
    \ && got->diagonals.size()==n-3);\n    std::vector<std::vector<unsigned>> used(n,std::vector<unsigned>(n));\n\
    \    I area=0,cost=0;\n    for (const auto t:got->triangles) {\n        for (const\
    \ auto i:t) assert(i<n);\n        const auto v=cross(p[t[0]],p[t[1]],p[t[2]]);\n\
    \        assert(v>0);\n        area+=v;\n        for (unsigned i=0;i<3;++i) {\n\
    \            const auto a=t[i],b=t[(i+1)%3];\n            ++used[std::min(a,b)][std::max(a,b)];\n\
    \        }\n    }\n    assert(area==std::abs(area2(p)));\n    for (const auto&\
    \ [a,b]:got->diagonals) {\n        assert(a<b && b<n && !edge(a,b,n) && used[a][b]==2\
    \ && w[a][b]);\n        cost+=*w[a][b];\n        used[a][b]=0;\n    }\n    assert(cost==got->cost);\n\
    \    for (Id i=0;i<n;++i) for (Id j=i+1;j<n;++j) assert(used[i][j]==unsigned(edge(i,j,n)));\n\
    }\n\nstatic Costs costs(Id n,std::mt19937& rng,bool all) {\n    Costs w(n,std::vector<Opt>(n));\n\
    \    for (Id i=0;i<n;++i) for (Id j=i+1;j<n;++j)\n        if (all || rng()%4!=0)\
    \ w[i][j]=(I(rng()%21)-10)*100000000000LL;\n    return w;\n}\n\nint main() {\n\
    \    std::mt19937 rng(70277);\n    const Polygon square{{0,0},{4,0},{4,4},{0,4}};\n\
    \    verify(square,costs(4,rng,true));\n    verify(square,Costs(4,std::vector<Opt>(4)));\n\
    \    const Polygon weak{{-3,-3},{0,-3},{3,-3},{3,3},{0,3},{-3,3}};\n    verify(weak,costs(weak.size(),rng,true));\n\
    \    const Polygon concave{{0,0},{12,0},{12,12},{8,12},{8,4},{4,4},{4,12},{0,12}};\n\
    \    verify(concave,costs(concave.size(),rng,true));\n    const Polygon wide{{-500000000,-500000000},{500000000,-500000000},\n\
    \        {500000000,500000000},{-500000000,500000000}};\n    verify(wide,costs(wide.size(),rng,true));\n\
    \    bool threw=false;\n    try { (void)minimum_cost_polygon_triangulation(Polygon{{0,0},{3,3},{0,3},{3,0}},\n\
    \            [](Id,Id){return 0;}); }\n    catch(const std::invalid_argument&)\
    \ {threw=true;}\n    assert(threw);\n\n    for (int t=0;t<5400;++t) {\n      \
    \  Polygon p;\n        if (t%3) {\n            const int m=2+rng()%4;\n      \
    \      for (int x=0;x<m;++x) p.push_back({x,-1-I(rng()%8)});\n            for\
    \ (int x=m;x-- >0;) p.push_back({x,1+I(rng()%8)});\n        } else {\n       \
    \     p.resize(5+rng()%8);\n            for (auto& z:p) z={int(rng()%21)-10,int(rng()%21)-10};\n\
    \            p=convex_hull(p);\n            if (p.size()<3) continue;\n      \
    \  }\n        if (t%2) std::reverse(p.begin(),p.end());\n        std::rotate(p.begin(),p.begin()+rng()%p.size(),p.end());\n\
    \        verify(p,costs(p.size(),rng,t%7==0));\n    }\n}\n"
  dependsOn:
  - daily/geometry/MinimumCostPolygonTriangulation.hpp
  - daily/geometry/PolygonSimplicity.hpp
  - daily/geometry/IntegerGeometry.hpp
  - daily/geometry/SimplePolygon.hpp
  - daily/geometry/ConvexHull.hpp
  isVerificationFile: false
  path: tests/daily_minimum_cost_polygon_triangulation.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_minimum_cost_polygon_triangulation.cpp
layout: document
redirect_from:
- /library/tests/daily_minimum_cost_polygon_triangulation.cpp
- /library/tests/daily_minimum_cost_polygon_triangulation.cpp.html
title: tests/daily_minimum_cost_polygon_triangulation.cpp
---
