---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/PolygonLatticeRows.hpp
    title: "\u591A\u89D2\u5F62\u306E\u6C34\u5E73\u683C\u5B50\u884C\u3092\u6574\u6570\
      \u533A\u9593\u3067\u53D6\u5F97"
  - icon: ':warning:'
    path: daily/geometry/SimplePolygon.hpp
    title: "\u5358\u7D14\u591A\u89D2\u5F62\u306E\u9762\u7A4D\u3068\u5185\u5916\u5224\
      \u5B9A"
  - icon: ':warning:'
    path: daily/math/RationalCompare.hpp
    title: "\u6709\u7406\u6570\u306E\u53B3\u5BC6\u6BD4\u8F03"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/PolygonLatticeRows.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PolygonLatticeRows.hpp.html\n\
    #line 2 \"daily/math/RationalCompare.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/RationalCompare.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily {\n\n// Compare\
    \ a/b and c/d without forming cross-products. Denominators must be nonzero.\n\
    constexpr int rational_compare(std::int64_t a, std::int64_t b,\n             \
    \                  std::int64_t c, std::int64_t d) {\n    using U = std::uint64_t;\n\
    \    if (!b || !d) throw std::invalid_argument(\"zero rational denominator\");\n\
    \    const auto magnitude = [](std::int64_t x) {\n        const auto y = static_cast<U>(x);\n\
    \        return x < 0 ? U{0} - y : y;\n    };\n    const bool na = a != 0 && ((a\
    \ < 0) != (b < 0));\n    const bool nc = c != 0 && ((c < 0) != (d < 0));\n   \
    \ if (na != nc) return na ? -1 : 1;\n    int sign = na ? -1 : 1;\n    U p = magnitude(a),\
    \ q = magnitude(b), r = magnitude(c), s = magnitude(d);\n    while (true) {\n\
    \        const U i = p / q, j = r / s;\n        if (i != j) return i < j ? -sign\
    \ : sign;\n        const U x = p % q, y = r % s;\n        if (!x || !y) return\
    \ x == y ? 0 : (!x ? -sign : sign);\n        p = q; q = x;\n        r = s; s =\
    \ y;\n        sign = -sign;\n    }\n}\n\n} // namespace eez::daily\n#line 2 \"\
    daily/geometry/IntegerGeometry.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/IntegerGeometry.hpp.html\n\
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
    \n} // namespace eez::daily\n#line 6 \"daily/geometry/PolygonLatticeRows.hpp\"\
    \n#include <cstddef>\n#line 8 \"daily/geometry/PolygonLatticeRows.hpp\"\n#include\
    \ <set>\n#include <span>\n#line 11 \"daily/geometry/PolygonLatticeRows.hpp\"\n\
    #include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct PolygonLatticeRow {\n    std::vector<std::pair<std::int64_t,std::int64_t>>\
    \ intervals; // inclusive\n    std::uint64_t count=0;\n};\n\n// Simple rings with\
    \ pairwise disjoint boundaries; filled by the even-odd rule.\ninline std::vector<PolygonLatticeRow>\n\
    polygon_lattice_rows(std::span<const std::vector<IntPoint>> rings,\n         \
    \            std::span<const std::int64_t> heights) {\n    using I=std::int64_t;\n\
    \    using Id=std::size_t;\n    struct Edge { IntPoint low,high; };\n    struct\
    \ Event { I y; Id edge; bool enter; };\n    std::vector<Edge> edges;\n    std::vector<Event>\
    \ events;\n    std::vector<std::tuple<I,I,I>> horizontal; // y, left, right; also\
    \ singleton vertices\n    for (const auto& ring:rings) {\n        if (ring.size()<3)\
    \ throw std::invalid_argument(\"polygon lattice rows need nondegenerate rings\"\
    );\n        for (const auto p:ring)\n            if (p.x < -1000000000LL || p.x\
    \ > 1000000000LL ||\n                p.y < -1000000000LL || p.y > 1000000000LL)\n\
    \                throw std::invalid_argument(\"polygon lattice rows coordinate\
    \ outside [-1e9,1e9]\");\n        for (Id i=0,j=ring.size()-1;i<ring.size();j=i++)\
    \ {\n            auto a=ring[j],b=ring[i];\n            if (a==b) throw std::invalid_argument(\"\
    polygon lattice rows zero edge\");\n            horizontal.emplace_back(b.y,b.x,b.x);\n\
    \            if (a.y==b.y) horizontal.emplace_back(a.y,std::min(a.x,b.x),std::max(a.x,b.x));\n\
    \            else {\n                if (a.y>b.y) std::swap(a,b);\n          \
    \      const Id e=edges.size();\n                edges.push_back({a,b});\n   \
    \             events.push_back({a.y,e,true});\n                events.push_back({b.y,e,false});\n\
    \            }\n        }\n    }\n    std::sort(horizontal.begin(),horizontal.end());\n\
    \    std::sort(events.begin(),events.end(),[](Event a,Event b){return a.y<b.y;});\n\
    \    std::vector<std::pair<I,Id>> queries;\n    queries.reserve(heights.size());\n\
    \    for (Id i=0;i<heights.size();++i) queries.emplace_back(heights[i],i);\n \
    \   std::sort(queries.begin(),queries.end());\n\n    I sweep=0;\n    const auto\
    \ at=[&](Id i) {\n        const auto [a,b]=edges[i];\n        return std::pair{a.x*(b.y-sweep)+b.x*(sweep-a.y),b.y-a.y};\n\
    \    };\n    auto less=[&](Id i,Id j) {\n        if (i==j) return false;\n   \
    \     const auto a=at(i),b=at(j);\n        const int c=rational_compare(a.first,a.second,b.first,b.second);\n\
    \        if (c) return c<0;\n        const auto x=edges[i],y=edges[j];\n     \
    \   const int slope=rational_compare(x.high.x-x.low.x,a.second,y.high.x-y.low.x,b.second);\n\
    \        return slope ? slope<0 : i<j;\n    };\n    std::set<Id,decltype(less)>\
    \ active(less);\n    std::vector<decltype(active)::iterator> where(edges.size(),active.end());\n\
    \    std::vector<PolygonLatticeRow> out(heights.size());\n    std::vector<std::pair<I,I>>\
    \ inside;\n    Id event=0,wall=0,last=heights.size();\n    for (const auto& [y,id]:queries)\
    \ {\n        if (last!=heights.size() && heights[last]==y) {\n            out[id]=out[last];\n\
    \            continue;\n        }\n        last=id;\n        while (event<events.size()\
    \ && events[event].y<=y) {\n            const auto row=events[event].y;\n    \
    \        Id stop=event;\n            while (stop<events.size() && events[stop].y==row)\
    \ {\n                const auto e=events[stop++];\n                if (!e.enter)\
    \ active.erase(where[e.edge]);\n            }\n            // Nonintersecting\
    \ surviving edges keep their relative order.\n            sweep=row;\n       \
    \     for (;event<stop;++event)\n                if (events[event].enter) where[events[event].edge]=active.insert(events[event].edge).first;\n\
    \        }\n        sweep=y;\n        if (active.size()%2) throw std::invalid_argument(\"\
    invalid polygon lattice row crossings\");\n        inside.clear();\n        for\
    \ (auto it=active.begin();it!=active.end();) {\n            const auto [ln,ld]=at(*it++);\n\
    \            const auto [rn,rd]=at(*it++);\n            const I l=ln/ld+(ln%ld>0),r=rn/rd-(rn%rd<0);\n\
    \            if (l<=r) inside.emplace_back(l,r);\n        }\n\n        while (wall<horizontal.size()\
    \ && std::get<0>(horizontal[wall])<y) ++wall;\n        auto& result=out[id];\n\
    \        const auto append=[&](I a,I b) {\n            auto& v=result.intervals;\n\
    \            if (v.empty() || a>v.back().second+1) v.emplace_back(a,b);\n    \
    \        else v.back().second=std::max(v.back().second,b);\n        };\n     \
    \   for (Id i=0;i<inside.size() ||\n                    (wall<horizontal.size()\
    \ && std::get<0>(horizontal[wall])==y);) {\n            const bool have_wall=wall<horizontal.size()\
    \ && std::get<0>(horizontal[wall])==y;\n            if (!have_wall || (i<inside.size()\
    \ && inside[i].first<=std::get<1>(horizontal[wall]))) {\n                append(inside[i].first,inside[i].second);\n\
    \                ++i;\n            } else {\n                const auto [row,a,b]=horizontal[wall++];\n\
    \                (void)row;\n                append(a,b);\n            }\n   \
    \     }\n        for (const auto& [a,b]:result.intervals) result.count+=static_cast<std::uint64_t>(b-a+1);\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/SimplePolygon.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/SimplePolygon.hpp.html\n\
    #line 6 \"daily/geometry/SimplePolygon.hpp\"\n#include <limits>\n#line 10 \"daily/geometry/SimplePolygon.hpp\"\
    \n\nnamespace eez::daily {\n\ninline std::int64_t signed_area_twice(std::span<const\
    \ IntPoint> p) {\n    std::int64_t sum = 0;\n    for (std::size_t i = 0, j = p.empty()\
    \ ? 0 : p.size() - 1; i < p.size(); j = i++) {\n        const auto a = p[j], b\
    \ = p[i];\n        const auto v = a.x * b.y - a.y * b.x;\n        if ((v > 0 &&\
    \ sum > std::numeric_limits<std::int64_t>::max() - v) ||\n            (v < 0 &&\
    \ sum < std::numeric_limits<std::int64_t>::min() - v))\n            throw std::overflow_error(\"\
    polygon signed area prefix overflows\");\n        sum += v;\n    }\n    return\
    \ sum;\n}\n\nenum class PolygonLocation { outside, boundary, inside };\ninline\
    \ PolygonLocation polygon_location(std::span<const IntPoint> p, IntPoint q) {\n\
    \    bool inside = false;\n    for (std::size_t i = 0, j = p.empty() ? 0 : p.size()\
    \ - 1; i < p.size(); j = i++) {\n        auto a = p[j], b = p[i];\n        if\
    \ (on_segment(a, b, q)) return PolygonLocation::boundary;\n        if (a.y > b.y)\
    \ std::swap(a, b);\n        if (a.y <= q.y && q.y < b.y && cross(a, b, q) > 0)\
    \ inside = !inside;\n    }\n    return inside ? PolygonLocation::inside : PolygonLocation::outside;\n\
    }\n\n} // namespace eez::daily\n#line 3 \"tests/daily_polygon_lattice_rows.cpp\"\
    \n#include <cassert>\n#line 5 \"tests/daily_polygon_lattice_rows.cpp\"\n#include\
    \ <random>\n\nusing namespace eez::daily;\nusing I=std::int64_t;\nusing Id=std::size_t;\n\
    using Ring=std::vector<IntPoint>;\nusing Rings=std::vector<Ring>;\nusing Rows=std::vector<I>;\n\
    \nstatic Ring rect(I l,I b,I r,I t) {return { {l,b},{r,b},{r,t},{l,t} };}\n\n\
    static PolygonLatticeRow brute(const Rings& rings,I y) {\n    PolygonLatticeRow\
    \ got;\n    if (rings.empty()) return got;\n    auto l=std::numeric_limits<I>::max(),r=std::numeric_limits<I>::min();\n\
    \    for (const auto& ring:rings) for (const auto p:ring) {\n        l=std::min(l,p.x);\
    \ r=std::max(r,p.x);\n    }\n    for (I x=l;x<=r;++x) {\n        bool inside=false,boundary=false;\n\
    \        for (const auto& ring:rings) {\n            const auto t=polygon_location(ring,{x,y});\n\
    \            if (t==PolygonLocation::boundary) boundary=true;\n            else\
    \ if (t==PolygonLocation::inside) inside=!inside;\n        }\n        if (inside\
    \ || boundary) {\n            ++got.count;\n            if (!got.intervals.empty()\
    \ && got.intervals.back().second==x-1)\n                got.intervals.back().second=x;\n\
    \            else got.intervals.emplace_back(x,x);\n        }\n    }\n    return\
    \ got;\n}\nstatic void verify(const Rings& rings,const Rows& rows) {\n    const\
    \ auto got=polygon_lattice_rows(rings,rows);\n    assert(got.size()==rows.size());\n\
    \    for (Id i=0;i<rows.size();++i) {\n        const auto expected=brute(rings,rows[i]);\n\
    \        assert(got[i].intervals==expected.intervals && got[i].count==expected.count);\n\
    \    }\n}\n\nint main() {\n    verify({}, {0,5,0,-2});\n    verify({rect(0,0,6,6),rect(1,1,5,5)},\
    \ {2,0,6,7,-1,2,1,5});\n    verify({ {{-5,-5},{6,-3},{-2,5}} }, {-7,-2,-1,0,1,2,3,4,5,6,-5,-1});\n\
    \    verify({rect(-9,-9,9,9), {{-7,-3},{-2,-6},{5,-2},{3,6},{-3,7}} },\n     \
    \      {-9,-8,-6,-5,-3,-2,-1,0,1,2,3,4,5,6,7,9,12});\n    const Ring u{ {0,0},{12,0},{12,12},{8,12},{8,4},{4,4},{4,12},{0,12}\
    \ };\n    verify({u,rect(1,5,3,8),rect(9,5,11,9),rect(5,5,7,10)}, {2,4,5,6,8,9,10,12,99});\n\
    \    constexpr I b=1000000000;\n    const Rows extremes{std::numeric_limits<I>::min(),-b,0,b,std::numeric_limits<I>::max(),0};\n\
    \    const auto wide=polygon_lattice_rows(Rings{rect(-b,-b,b,b)},extremes);\n\
    \    assert(!wide.front().count && !wide[4].count);\n    for (Id i:{1U,2U,3U,5U})\
    \ assert(wide[i].count==2*b+1 && wide[i].intervals.size()==1);\n\n    std::mt19937\
    \ rng(76281);\n    for (int t=0;t<6500;++t) {\n        Rings q;\n        if (t%3==0)\
    \ {\n            for (auto p:Rings{rect(-1,-1,13,13),u,rect(1,5,3,10),rect(9,5,11,10),rect(5,5,7,11)})\n\
    \                if (rng()%4) q.push_back(std::move(p));\n        } else {\n \
    \           Ring p;\n            const auto n=3+int(rng()%8);\n            for\
    \ (int x=0;x<n;++x) p.push_back({x,-2-int(rng()%8)});\n            for (int x=n;x--\
    \ >0;) p.push_back({x,2+int(rng()%8)});\n            q.push_back(std::move(p));\n\
    \            if (n>3 && rng()%2) q.push_back(rect(1,-1,2,1));\n        }\n   \
    \     if (t%4==0) for (auto& p:q) for (auto& a:p) a={a.x-a.y-11,a.x+a.y-5};\n\
    \        for (auto& p:q) {\n            if (rng()%2) std::reverse(p.begin(),p.end());\n\
    \            std::rotate(p.begin(),p.begin()+rng()%p.size(),p.end());\n      \
    \  }\n        std::shuffle(q.begin(),q.end(),rng);\n        Rows rows(rng()%20+1);\n\
    \        for (auto& y:rows) y=int(rng()%43)-21;\n        verify(q,rows);\n   \
    \ }\n\n    Rings nested;\n    for (I i=1;i<=20000;++i) nested.push_back(rect(-i,-i,i,i));\n\
    \    const auto row=polygon_lattice_rows(nested,Rows{0,0,20000,20001});\n    assert(row[0].count==40000\
    \ && row[0].intervals.size()==2 && row[1].intervals==row[0].intervals);\n    assert(row[2].count==40001\
    \ && row[3].count==0);\n}\n"
  code: "#include \"../daily/geometry/PolygonLatticeRows.hpp\"\n#include \"../daily/geometry/SimplePolygon.hpp\"\
    \n#include <cassert>\n#include <limits>\n#include <random>\n\nusing namespace\
    \ eez::daily;\nusing I=std::int64_t;\nusing Id=std::size_t;\nusing Ring=std::vector<IntPoint>;\n\
    using Rings=std::vector<Ring>;\nusing Rows=std::vector<I>;\n\nstatic Ring rect(I\
    \ l,I b,I r,I t) {return { {l,b},{r,b},{r,t},{l,t} };}\n\nstatic PolygonLatticeRow\
    \ brute(const Rings& rings,I y) {\n    PolygonLatticeRow got;\n    if (rings.empty())\
    \ return got;\n    auto l=std::numeric_limits<I>::max(),r=std::numeric_limits<I>::min();\n\
    \    for (const auto& ring:rings) for (const auto p:ring) {\n        l=std::min(l,p.x);\
    \ r=std::max(r,p.x);\n    }\n    for (I x=l;x<=r;++x) {\n        bool inside=false,boundary=false;\n\
    \        for (const auto& ring:rings) {\n            const auto t=polygon_location(ring,{x,y});\n\
    \            if (t==PolygonLocation::boundary) boundary=true;\n            else\
    \ if (t==PolygonLocation::inside) inside=!inside;\n        }\n        if (inside\
    \ || boundary) {\n            ++got.count;\n            if (!got.intervals.empty()\
    \ && got.intervals.back().second==x-1)\n                got.intervals.back().second=x;\n\
    \            else got.intervals.emplace_back(x,x);\n        }\n    }\n    return\
    \ got;\n}\nstatic void verify(const Rings& rings,const Rows& rows) {\n    const\
    \ auto got=polygon_lattice_rows(rings,rows);\n    assert(got.size()==rows.size());\n\
    \    for (Id i=0;i<rows.size();++i) {\n        const auto expected=brute(rings,rows[i]);\n\
    \        assert(got[i].intervals==expected.intervals && got[i].count==expected.count);\n\
    \    }\n}\n\nint main() {\n    verify({}, {0,5,0,-2});\n    verify({rect(0,0,6,6),rect(1,1,5,5)},\
    \ {2,0,6,7,-1,2,1,5});\n    verify({ {{-5,-5},{6,-3},{-2,5}} }, {-7,-2,-1,0,1,2,3,4,5,6,-5,-1});\n\
    \    verify({rect(-9,-9,9,9), {{-7,-3},{-2,-6},{5,-2},{3,6},{-3,7}} },\n     \
    \      {-9,-8,-6,-5,-3,-2,-1,0,1,2,3,4,5,6,7,9,12});\n    const Ring u{ {0,0},{12,0},{12,12},{8,12},{8,4},{4,4},{4,12},{0,12}\
    \ };\n    verify({u,rect(1,5,3,8),rect(9,5,11,9),rect(5,5,7,10)}, {2,4,5,6,8,9,10,12,99});\n\
    \    constexpr I b=1000000000;\n    const Rows extremes{std::numeric_limits<I>::min(),-b,0,b,std::numeric_limits<I>::max(),0};\n\
    \    const auto wide=polygon_lattice_rows(Rings{rect(-b,-b,b,b)},extremes);\n\
    \    assert(!wide.front().count && !wide[4].count);\n    for (Id i:{1U,2U,3U,5U})\
    \ assert(wide[i].count==2*b+1 && wide[i].intervals.size()==1);\n\n    std::mt19937\
    \ rng(76281);\n    for (int t=0;t<6500;++t) {\n        Rings q;\n        if (t%3==0)\
    \ {\n            for (auto p:Rings{rect(-1,-1,13,13),u,rect(1,5,3,10),rect(9,5,11,10),rect(5,5,7,11)})\n\
    \                if (rng()%4) q.push_back(std::move(p));\n        } else {\n \
    \           Ring p;\n            const auto n=3+int(rng()%8);\n            for\
    \ (int x=0;x<n;++x) p.push_back({x,-2-int(rng()%8)});\n            for (int x=n;x--\
    \ >0;) p.push_back({x,2+int(rng()%8)});\n            q.push_back(std::move(p));\n\
    \            if (n>3 && rng()%2) q.push_back(rect(1,-1,2,1));\n        }\n   \
    \     if (t%4==0) for (auto& p:q) for (auto& a:p) a={a.x-a.y-11,a.x+a.y-5};\n\
    \        for (auto& p:q) {\n            if (rng()%2) std::reverse(p.begin(),p.end());\n\
    \            std::rotate(p.begin(),p.begin()+rng()%p.size(),p.end());\n      \
    \  }\n        std::shuffle(q.begin(),q.end(),rng);\n        Rows rows(rng()%20+1);\n\
    \        for (auto& y:rows) y=int(rng()%43)-21;\n        verify(q,rows);\n   \
    \ }\n\n    Rings nested;\n    for (I i=1;i<=20000;++i) nested.push_back(rect(-i,-i,i,i));\n\
    \    const auto row=polygon_lattice_rows(nested,Rows{0,0,20000,20001});\n    assert(row[0].count==40000\
    \ && row[0].intervals.size()==2 && row[1].intervals==row[0].intervals);\n    assert(row[2].count==40001\
    \ && row[3].count==0);\n}\n"
  dependsOn:
  - daily/geometry/PolygonLatticeRows.hpp
  - daily/math/RationalCompare.hpp
  - daily/geometry/IntegerGeometry.hpp
  - daily/geometry/SimplePolygon.hpp
  isVerificationFile: false
  path: tests/daily_polygon_lattice_rows.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_polygon_lattice_rows.cpp
layout: document
redirect_from:
- /library/tests/daily_polygon_lattice_rows.cpp
- /library/tests/daily_polygon_lattice_rows.cpp.html
title: tests/daily_polygon_lattice_rows.cpp
---
