---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/CircleIntersection.hpp
    title: "\u5186\u30FB\u76F4\u7DDA\u304A\u3088\u3073\u4E8C\u5186\u306E\u4EA4\u70B9"
  - icon: ':warning:'
    path: daily/geometry/FixedRadiusDisk.hpp
    title: "\u56FA\u5B9A\u534A\u5F84\u306E\u5186\u677F\u306B\u5165\u308B\u70B9\u306E\
      \u6700\u5927\u500B\u6570"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/PointKdTree.hpp
    title: "k-d \u6728\u306B\u3088\u308B\u9759\u7684\u70B9\u96C6\u5408\u306E\u8FD1\
      \u508D\u63A2\u7D22\u30FB\u77E9\u5F62\u691C\u7D22"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/FixedRadiusDisk.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/FixedRadiusDisk.hpp.html\n\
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
    }\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/IntegerGeometry.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/IntegerGeometry.hpp.html\n\
    #line 4 \"daily/geometry/IntegerGeometry.hpp\"\n#include <compare>\n#include <cstdint>\n\
    \nnamespace eez::daily {\n\n// Each coordinate must lie in [-10^9, 10^9].\nstruct\
    \ IntPoint {\n    std::int64_t x, y;\n    friend auto operator<=>(const IntPoint&,\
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
    \n} // namespace eez::daily\n#line 7 \"daily/geometry/FixedRadiusDisk.hpp\"\n\
    #include <cstddef>\n#line 9 \"daily/geometry/FixedRadiusDisk.hpp\"\n#include <numbers>\n\
    #include <optional>\n#include <span>\n#line 13 \"daily/geometry/FixedRadiusDisk.hpp\"\
    \n#include <vector>\n\nnamespace eez::daily {\n\nstruct FixedRadiusDisk { RealPoint\
    \ center; std::size_t covered; };\n\ninline std::optional<FixedRadiusDisk> max_fixed_radius_disk(std::span<const\
    \ IntPoint> p,\n                                                           long\
    \ double radius) {\n    if(radius<0 || !std::isfinite(radius))throw std::invalid_argument(\"\
    invalid fixed disk radius\");\n    if(p.empty())return std::nullopt;\n    auto\
    \ real=[](IntPoint q){return RealPoint{static_cast<long double>(q.x),static_cast<long\
    \ double>(q.y)};};\n    constexpr long double eps=64*std::numeric_limits<long\
    \ double>::epsilon();\n    constexpr auto tau=2*std::numbers::pi_v<long double>;\n\
    \    if(radius>=3e9L)return FixedRadiusDisk{real(p.front()),p.size()};\n    const\
    \ auto diam=2*radius;\n    struct Event {long double angle;bool enter;};\n   \
    \ std::vector<Event> events;\n    FixedRadiusDisk best{real(p.front()),0};\n \
    \   for(auto a:p){\n        events.clear();\n        std::size_t votes=0;\n  \
    \      for(auto b:p){\n            if(a==b){++votes;continue;}\n            const\
    \ auto d=std::sqrt(static_cast<long double>(squared_distance(a,b)));\n       \
    \     if(d-diam>eps*d)continue;\n            // The center must have angular difference\
    \ at most half from a->b.\n            const auto gap=std::max(0.L,diam-d);\n\
    \            const auto half=std::atan2(std::sqrt(gap*(diam+d)),d)+eps;\n    \
    \        auto l=std::atan2(static_cast<long double>(b.y-a.y),static_cast<long\
    \ double>(b.x-a.x))-half;\n            if(l<0)l+=tau;\n            const auto\
    \ r=l+2*half;\n            events.push_back({l,true});events.push_back({r,false});\n\
    \            events.push_back({l+tau,true});events.push_back({r+tau,false});\n\
    \        }\n        if(votes>best.covered)best={real(a),votes};\n        std::sort(events.begin(),events.end(),[](auto\
    \ a,auto b){\n            return a.angle!=b.angle ? a.angle<b.angle : a.enter>b.enter;\n\
    \        });\n        for(auto [angle,enter]:events){\n            if(!enter){--votes;continue;}\n\
    \            if(++votes>best.covered){\n                best={{a.x+radius*std::cos(angle),a.y+radius*std::sin(angle)},votes};\n\
    \            }\n        }\n    }\n    // Recount the reported witness, allowing\
    \ roundoff after translating the center.\n    const auto scale=std::max({1.L,radius,std::abs(best.center.x),std::abs(best.center.y)});\n\
    \    best.covered=0;\n    for(auto q:p)\n        if(std::hypot(q.x-best.center.x,q.y-best.center.y)<=radius+4*eps*scale)++best.covered;\n\
    \    return best;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/PointKdTree.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/PointKdTree.hpp.html\n\
    #line 8 \"daily/geometry/PointKdTree.hpp\"\n#include <queue>\n#line 11 \"daily/geometry/PointKdTree.hpp\"\
    \n#include <utility>\n#line 13 \"daily/geometry/PointKdTree.hpp\"\n\nnamespace\
    \ eez::daily {\n\nclass PointKdTree {\n    struct Entry { IntPoint p; std::size_t\
    \ id; };\n    struct Box {\n        IntPoint lo, hi;\n        bool contains(IntPoint\
    \ p) const {\n            return lo.x<=p.x && p.x<=hi.x && lo.y<=p.y && p.y<=hi.y;\n\
    \        }\n        bool overlaps(Box b) const {\n            return lo.x<=b.hi.x\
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
    \        });\n        return ids;\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 4 \"tests/daily_geometric_search.cpp\"\n#include <cassert>\n#line 8 \"tests/daily_geometric_search.cpp\"\
    \n#include <random>\n#line 10 \"tests/daily_geometric_search.cpp\"\n\nusing namespace\
    \ eez::daily;\n\nint main(){\n    std::mt19937 rng(381923);\n    auto rnd=[&](int\
    \ n){return static_cast<int>(rng()%n);};\n    auto coord=[&]()->std::int64_t {\n\
    \        if(rnd(5)==0) return rnd(2)?1000000000LL:-1000000000LL;\n        return\
    \ rnd(23)-11;\n    };\n    auto point=[&]()->IntPoint{return {coord(),coord()};};\n\
    \    for(int rep=0;rep<1600;++rep){\n        std::vector<IntPoint> p(rnd(62));\n\
    \        for(auto& q:p)q=point();\n        if(rep%13==0)for(auto& q:p)q={0,0};\n\
    \        PointKdTree kd(p);\n        assert(kd.size()==p.size());\n        for(int\
    \ q=0;q<20;++q){\n            const auto a=point();\n            std::vector<std::pair<std::int64_t,std::size_t>>\
    \ distances;\n            for(std::size_t i=0;i<p.size();++i){\n             \
    \   auto x=p[i].x-a.x,y=p[i].y-a.y;\n                distances.emplace_back(x*x+y*y,i);\n\
    \            }\n            std::sort(distances.begin(),distances.end());\n  \
    \          std::size_t k=rnd(70);\n            auto got=kd.k_nearest(a,k);\n \
    \           assert(got.size()==std::min(k,p.size()));\n            for(std::size_t\
    \ i=0;i<got.size();++i)\n                assert(got[i].distance_squared==distances[i].first&&got[i].id==distances[i].second);\n\
    \            auto d=kd.nearest(a);\n            assert(bool(d)==!p.empty());\n\
    \            if(d)assert(d->id==distances[0].second&&d->distance_squared==distances[0].first);\n\
    \            auto b=point();\n            auto lo=IntPoint{std::min(a.x,b.x),std::min(a.y,b.y)};\n\
    \            auto hi=IntPoint{std::max(a.x,b.x),std::max(a.y,b.y)};\n        \
    \    std::vector<std::size_t> expected;\n            for(std::size_t i=0;i<p.size();++i)\n\
    \                if(lo.x<=p[i].x&&p[i].x<=hi.x&&lo.y<=p[i].y&&p[i].y<=hi.y)expected.push_back(i);\n\
    \            auto ids=kd.report_box(lo,hi);\n            std::sort(ids.begin(),ids.end());\n\
    \            assert(ids==expected&&kd.count_box(lo,hi)==expected.size());\n  \
    \      }\n    }\n    constexpr std::int64_t offset=999999980;\n    for(int rep=0;rep<3100;++rep){\n\
    \        std::vector<IntPoint> p(rnd(20));\n        for(auto& x:p)x={rnd(28)-14,rnd(28)-14};\n\
    \        auto r=rnd(21)/2.L;\n        if(rep%5==0)for(auto& x:p)x={x.x+offset,x.y-offset};\n\
    \        auto g=max_fixed_radius_disk(p,r);\n        assert(bool(g)==!p.empty());\n\
    \        if(!g)continue;\n        auto count=[&](RealPoint c){\n            std::size_t\
    \ n=0;\n            for(auto q:p)if(std::hypot(q.x-c.x,q.y-c.y)<=r+1e-6L)++n;\n\
    \            return n;\n        };\n        std::size_t expected=0;\n        for(auto\
    \ a:p){\n            const auto x=static_cast<long double>(a.x),y=static_cast<long\
    \ double>(a.y);\n            expected=std::max(expected,count({x,y}));\n     \
    \       for(auto b:p){\n                auto dx=b.x-a.x,dy=b.y-a.y,d2=dx*dx+dy*dy;\n\
    \                if(d2==0||d2>4*r*r)continue;\n                const auto t=std::sqrt(std::max(0.L,r*r/d2-0.25L));\n\
    \                const auto p0=x+dx/2.L, p1=y+dy/2.L;\n                expected=std::max({expected,count({p0-dy*t,p1+dx*t}),count({p0+dy*t,p1-dx*t})});\n\
    \            }\n        }\n        assert(g->covered==expected&&count(g->center)==expected);\n\
    \    }\n    std::vector<IntPoint> adversarial{{-1000000000,-1000000000},{1000000000,1000000000},{0,0},{0,0}};\n\
    \    assert(max_fixed_radius_disk(adversarial,0)->covered==2);\n    assert(max_fixed_radius_disk(adversarial,3000000000.L)->covered==4);\n\
    \    std::vector<IntPoint> tangent{{-5,0},{5,0},{0,-5},{0,5},{0,0}};\n    assert(max_fixed_radius_disk(tangent,5)->covered==5);\n\
    }\n"
  code: "#include \"../daily/geometry/FixedRadiusDisk.hpp\"\n#include \"../daily/geometry/PointKdTree.hpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <cmath>\n#include <cstddef>\n\
    #include <cstdint>\n#include <random>\n#include <vector>\n\nusing namespace eez::daily;\n\
    \nint main(){\n    std::mt19937 rng(381923);\n    auto rnd=[&](int n){return static_cast<int>(rng()%n);};\n\
    \    auto coord=[&]()->std::int64_t {\n        if(rnd(5)==0) return rnd(2)?1000000000LL:-1000000000LL;\n\
    \        return rnd(23)-11;\n    };\n    auto point=[&]()->IntPoint{return {coord(),coord()};};\n\
    \    for(int rep=0;rep<1600;++rep){\n        std::vector<IntPoint> p(rnd(62));\n\
    \        for(auto& q:p)q=point();\n        if(rep%13==0)for(auto& q:p)q={0,0};\n\
    \        PointKdTree kd(p);\n        assert(kd.size()==p.size());\n        for(int\
    \ q=0;q<20;++q){\n            const auto a=point();\n            std::vector<std::pair<std::int64_t,std::size_t>>\
    \ distances;\n            for(std::size_t i=0;i<p.size();++i){\n             \
    \   auto x=p[i].x-a.x,y=p[i].y-a.y;\n                distances.emplace_back(x*x+y*y,i);\n\
    \            }\n            std::sort(distances.begin(),distances.end());\n  \
    \          std::size_t k=rnd(70);\n            auto got=kd.k_nearest(a,k);\n \
    \           assert(got.size()==std::min(k,p.size()));\n            for(std::size_t\
    \ i=0;i<got.size();++i)\n                assert(got[i].distance_squared==distances[i].first&&got[i].id==distances[i].second);\n\
    \            auto d=kd.nearest(a);\n            assert(bool(d)==!p.empty());\n\
    \            if(d)assert(d->id==distances[0].second&&d->distance_squared==distances[0].first);\n\
    \            auto b=point();\n            auto lo=IntPoint{std::min(a.x,b.x),std::min(a.y,b.y)};\n\
    \            auto hi=IntPoint{std::max(a.x,b.x),std::max(a.y,b.y)};\n        \
    \    std::vector<std::size_t> expected;\n            for(std::size_t i=0;i<p.size();++i)\n\
    \                if(lo.x<=p[i].x&&p[i].x<=hi.x&&lo.y<=p[i].y&&p[i].y<=hi.y)expected.push_back(i);\n\
    \            auto ids=kd.report_box(lo,hi);\n            std::sort(ids.begin(),ids.end());\n\
    \            assert(ids==expected&&kd.count_box(lo,hi)==expected.size());\n  \
    \      }\n    }\n    constexpr std::int64_t offset=999999980;\n    for(int rep=0;rep<3100;++rep){\n\
    \        std::vector<IntPoint> p(rnd(20));\n        for(auto& x:p)x={rnd(28)-14,rnd(28)-14};\n\
    \        auto r=rnd(21)/2.L;\n        if(rep%5==0)for(auto& x:p)x={x.x+offset,x.y-offset};\n\
    \        auto g=max_fixed_radius_disk(p,r);\n        assert(bool(g)==!p.empty());\n\
    \        if(!g)continue;\n        auto count=[&](RealPoint c){\n            std::size_t\
    \ n=0;\n            for(auto q:p)if(std::hypot(q.x-c.x,q.y-c.y)<=r+1e-6L)++n;\n\
    \            return n;\n        };\n        std::size_t expected=0;\n        for(auto\
    \ a:p){\n            const auto x=static_cast<long double>(a.x),y=static_cast<long\
    \ double>(a.y);\n            expected=std::max(expected,count({x,y}));\n     \
    \       for(auto b:p){\n                auto dx=b.x-a.x,dy=b.y-a.y,d2=dx*dx+dy*dy;\n\
    \                if(d2==0||d2>4*r*r)continue;\n                const auto t=std::sqrt(std::max(0.L,r*r/d2-0.25L));\n\
    \                const auto p0=x+dx/2.L, p1=y+dy/2.L;\n                expected=std::max({expected,count({p0-dy*t,p1+dx*t}),count({p0+dy*t,p1-dx*t})});\n\
    \            }\n        }\n        assert(g->covered==expected&&count(g->center)==expected);\n\
    \    }\n    std::vector<IntPoint> adversarial{{-1000000000,-1000000000},{1000000000,1000000000},{0,0},{0,0}};\n\
    \    assert(max_fixed_radius_disk(adversarial,0)->covered==2);\n    assert(max_fixed_radius_disk(adversarial,3000000000.L)->covered==4);\n\
    \    std::vector<IntPoint> tangent{{-5,0},{5,0},{0,-5},{0,5},{0,0}};\n    assert(max_fixed_radius_disk(tangent,5)->covered==5);\n\
    }\n"
  dependsOn:
  - daily/geometry/FixedRadiusDisk.hpp
  - daily/geometry/CircleIntersection.hpp
  - daily/geometry/IntegerGeometry.hpp
  - daily/geometry/PointKdTree.hpp
  isVerificationFile: false
  path: tests/daily_geometric_search.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_geometric_search.cpp
layout: document
redirect_from:
- /library/tests/daily_geometric_search.cpp
- /library/tests/daily_geometric_search.cpp.html
title: tests/daily_geometric_search.cpp
---
