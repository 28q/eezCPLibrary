---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/GridRegionBoundary.hpp
    title: "\u4E8C\u5024\u683C\u5B50\u306E\u9818\u57DF\u5883\u754C\u9589\u8DEF\u30FB\
      \u7A74\u30FB\u659C\u3081\u63A5\u89E6"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/PlanarProjection.hpp
    title: "\u76F4\u7DDA\u30FB\u7DDA\u5206\u3078\u306E\u5C04\u5F71\u3068\u8DDD\u96E2"
  - icon: ':warning:'
    path: daily/geometry/PolygonLineSection.hpp
    title: "\u5358\u7D14\u591A\u89D2\u5F62\u3092\u76F4\u7DDA\u3067\u5207\u3063\u305F\
      \u533A\u9593\u5217"
  - icon: ':warning:'
    path: daily/geometry/SegmentIntersectionSweep.hpp
    title: "\u7DDA\u5206\u96C6\u5408\u304B\u3089\u4EA4\u5DEE\u3059\u308B1\u7D44\u3092\
      \u6C42\u3081\u308B\u8D70\u67FB\u7DDA"
  - icon: ':warning:'
    path: daily/geometry/SquareCount2D.hpp
    title: "\u70B9\u96C6\u5408\u304B\u3089\u4F5C\u308B\u5168\u65B9\u5411\u306E\u6B63\
      \u65B9\u5F62\u306E\u500B\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/GridRegionBoundary.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/GridRegionBoundary.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nusing GridCorner=std::pair<std::size_t,std::size_t>;\
    \ // (row,column), row grows with y\n\n// Contours oriented with occupied cells\
    \ on the left. At diagonal contacts use 4-connectivity.\ninline std::vector<std::vector<GridCorner>>\n\
    grid_region_boundary(const std::vector<std::vector<bool>>& occupied){\n    const\
    \ auto h=occupied.size(), w=occupied.empty()?0:occupied.front().size();\n    constexpr\
    \ auto limit=std::numeric_limits<std::size_t>::max();\n    if(w==limit||h==limit||h+1>limit/(w+1))throw\
    \ std::length_error(\"grid boundary dimensions\");\n    for(const auto& a:occupied)if(a.size()!=w)throw\
    \ std::invalid_argument(\"ragged boundary grid\");\n    if(h==0||w==0)return {};\n\
    \    const auto stride=w+1,n=(h+1)*stride;\n    std::vector<std::uint8_t> out(n),visited(n);\n\
    \    const auto index=[&](std::size_t r,std::size_t c){return r*stride+c;};\n\
    \    for(std::size_t r=0;r<h;++r)for(std::size_t c=0;c<w;++c)if(occupied[r][c]){\n\
    \        if(r==0||!occupied[r-1][c])out[index(r,c)]|=1;\n        if(c+1==w||!occupied[r][c+1])out[index(r,c+1)]|=2;\n\
    \        if(r+1==h||!occupied[r+1][c])out[index(r+1,c+1)]|=4;\n        if(c==0||!occupied[r][c-1])out[index(r+1,c)]|=8;\n\
    \    }\n    const auto advance=[&](std::size_t v,int d){\n        if(d==0)return\
    \ v+1;\n        if(d==1)return v+stride;\n        if(d==2)return v-1;\n      \
    \  return v-stride;\n    };\n    std::vector<std::vector<GridCorner>> answer;\n\
    \    for(std::size_t i=0;i<n;++i)for(int start=0;start<4;++start){\n        const\
    \ auto mask=(1u<<start);\n        if(!(out[i]&mask)||(visited[i]&mask))continue;\n\
    \        auto v=i;int d=start;\n        auto& ring=answer.emplace_back();\n  \
    \      do{\n            ring.emplace_back(v/stride,v%stride);\n            visited[v]|=1u<<d;\n\
    \            v=advance(v,d);\n            for(int turn:{1,0,3}){\n           \
    \     auto k=(d+turn)%4;\n                if(out[v]&(1u<<k)){d=k;break;}\n   \
    \         }\n        }while(v!=i||d!=start);\n    }\n    return answer;\n}\n\n\
    } // namespace eez::daily\n#line 2 \"daily/geometry/PolygonLineSection.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/geometry/PolygonLineSection.hpp.html\n\
    #line 2 \"daily/geometry/PlanarProjection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PlanarProjection.hpp.html\n\
    #include <algorithm>\n#include <complex>\n#line 6 \"daily/geometry/PlanarProjection.hpp\"\
    \n\nnamespace eez::daily::planar {\n\nusing Point = std::complex<long double>;\n\
    inline long double dot(Point a, Point b) {\n    return a.real() * b.real() + a.imag()\
    \ * b.imag();\n}\ninline long double cross(Point a, Point b) {\n    return a.real()\
    \ * b.imag() - a.imag() * b.real();\n}\ninline Point unit_vector(Point a) {\n\
    \    auto len = std::abs(a);\n    if (len == 0) throw std::invalid_argument(\"\
    zero planar direction\");\n    return a / len;\n}\ninline Point project_line(Point\
    \ p, Point a, Point b) {\n    const auto u = unit_vector(b - a);\n    return a\
    \ + dot(p - a, u) * u;\n}\ninline Point project_segment(Point p, Point a, Point\
    \ b) {\n    const auto d = b - a;\n    const auto len = std::abs(d);\n    if (len\
    \ == 0) return a;\n    const auto u = d / len;\n    const auto t = dot(p - a,\
    \ u);\n    return t <= 0 ? a : t >= len ? b : a + t * u;\n}\ninline Point reflect_line(Point\
    \ p, Point a, Point b) {\n    auto foot = project_line(p, a, b);\n    return foot\
    \ + (foot - p);\n}\ninline long double distance_line(Point p, Point a, Point b)\
    \ {\n    return std::abs(cross(unit_vector(b - a), p - a));\n}\ninline long double\
    \ distance_segment(Point p, Point a, Point b) {\n    return std::abs(p - project_segment(p,\
    \ a, b));\n}\n\n} // namespace eez::daily::planar\n#line 5 \"daily/geometry/PolygonLineSection.hpp\"\
    \n#include <cmath>\n#include <span>\n#line 10 \"daily/geometry/PolygonLineSection.hpp\"\
    \n\nnamespace eez::daily::planar {\n\n// Sorted closed intervals along line(t)=origin\
    \ + t*unit(direction).\ninline std::vector<std::pair<long double,long double>>\
    \ polygon_line_section(\n    std::span<const Point> polygon, Point origin, Point\
    \ direction, long double eps=0) {\n    if(!std::isfinite(eps)||eps<0)throw std::invalid_argument(\"\
    invalid line section tolerance\");\n    const auto u=unit_vector(direction);\n\
    \    if(polygon.empty())return {};\n    std::vector<long double> crossings;\n\
    \    std::vector<std::pair<long double,long double>> pieces;\n    const auto position=[&](Point\
    \ p){\n        p-=origin;\n        auto sd=cross(u,p);\n        return std::pair{dot(u,p),std::abs(sd)<=eps?0.L:sd};\n\
    \    };\n    if(polygon.size()==2){\n        auto [a,x]=position(polygon[0]);auto\
    \ [b,y]=position(polygon[1]);\n        if(x==0&&y==0)return {{std::min(a,b),std::max(a,b)}};\n\
    \        if(x==0)return {{a,a}};\n        if(y==0)return {{b,b}};\n        if((x>0)==(y>0))return\
    \ {};\n        auto t=a+(b-a)*(x/(x-y));\n        return {{t,t}};\n    }\n   \
    \ for(std::size_t i=0;i<polygon.size();++i){\n        auto [a,x]=position(polygon[i]);\n\
    \        auto [b,y]=position(polygon[(i+1)%polygon.size()]);\n        if(x==0&&y==0)\
    \ pieces.emplace_back(std::min(a,b),std::max(a,b));\n        else{\n         \
    \   if(x==0)pieces.emplace_back(a,a);\n            if(y==0)pieces.emplace_back(b,b);\n\
    \        }\n        if((x>0)!=(y>0)){\n            auto t=x==0?a:y==0?b:a+(b-a)*(x/(x-y));\n\
    \            crossings.push_back(t);\n        }\n    }\n    std::sort(crossings.begin(),crossings.end());\n\
    \    for(std::size_t i=1;i<crossings.size();i+=2)pieces.emplace_back(crossings[i-1],crossings[i]);\n\
    \    std::sort(pieces.begin(),pieces.end());\n    std::size_t n=0;\n    for(auto\
    \ p:pieces){\n        if(n!=0&&pieces[n-1].second>=p.first)pieces[n-1].second=std::max(pieces[n-1].second,p.second);\n\
    \        else pieces[n++]=p;\n    }\n    pieces.resize(n);\n    return pieces;\n\
    }\n\n} // namespace eez::daily::planar\n#line 2 \"daily/geometry/SegmentIntersectionSweep.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/SegmentIntersectionSweep.hpp.html\n\
    #line 2 \"daily/geometry/IntegerGeometry.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/IntegerGeometry.hpp.html\n\
    #line 4 \"daily/geometry/IntegerGeometry.hpp\"\n#include <compare>\n#line 6 \"\
    daily/geometry/IntegerGeometry.hpp\"\n\nnamespace eez::daily {\n\n// Each coordinate\
    \ must lie in [-10^9, 10^9].\nstruct IntPoint {\n    std::int64_t x, y;\n    friend\
    \ auto operator<=>(const IntPoint&, const IntPoint&) = default;\n};\n\nconstexpr\
    \ std::int64_t cross(IntPoint a, IntPoint b, IntPoint c) {\n    return (b.x -\
    \ a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);\n}\nconstexpr int orientation(IntPoint\
    \ a, IntPoint b, IntPoint c) {\n    auto v = cross(a, b, c);\n    return (v >\
    \ 0) - (v < 0);\n}\nconstexpr bool on_segment(IntPoint a, IntPoint b, IntPoint\
    \ p) {\n    return cross(a, b, p) == 0 && std::min(a, b) <= p && p <= std::max(a,\
    \ b);\n}\nconstexpr std::int64_t squared_distance(IntPoint a, IntPoint b) {\n\
    \    auto x = a.x - b.x, y = a.y - b.y;\n    return x * x + y * y;\n}\n\nenum\
    \ class SegmentRelation { disjoint, touch, proper_cross, overlap };\nconstexpr\
    \ SegmentRelation segment_relation(IntPoint a, IntPoint b, IntPoint c, IntPoint\
    \ d) {\n    using R = SegmentRelation;\n    int x = orientation(a, b, c), y =\
    \ orientation(a, b, d);\n    int u = orientation(c, d, a), v = orientation(c,\
    \ d, b);\n    if (!(x || y || u || v)) {\n        auto lo = std::max(std::min(a,\
    \ b), std::min(c, d));\n        auto hi = std::min(std::max(a, b), std::max(c,\
    \ d));\n        return hi < lo ? R::disjoint : hi == lo ? R::touch : R::overlap;\n\
    \    }\n    if (x * y < 0 && u * v < 0) return R::proper_cross;\n    if (on_segment(a,\
    \ b, c) || on_segment(a, b, d) ||\n        on_segment(c, d, a) || on_segment(c,\
    \ d, b)) return R::touch;\n    return R::disjoint;\n}\n\n} // namespace eez::daily\n\
    #line 7 \"daily/geometry/SegmentIntersectionSweep.hpp\"\n#include <iterator>\n\
    #include <optional>\n#include <set>\n#line 12 \"daily/geometry/SegmentIntersectionSweep.hpp\"\
    \n#include <tuple>\n#line 15 \"daily/geometry/SegmentIntersectionSweep.hpp\"\n\
    \nnamespace eez::daily {\n\nstruct IntSegment { IntPoint a,b; };\n\n// Returns\
    \ any intersecting pair of closed segments, including touching or coincident ones.\n\
    inline std::optional<std::pair<std::size_t,std::size_t>>\nany_segment_intersection(std::span<const\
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
    \    }\n    return std::nullopt;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/SquareCount2D.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/SquareCount2D.hpp.html\n\
    #line 11 \"daily/geometry/SquareCount2D.hpp\"\n\nnamespace eez::daily {\n\ninline\
    \ std::uint64_t count_point_set_squares(std::span<const IntPoint> points){\n \
    \   std::vector<IntPoint> p(points.begin(),points.end());\n    std::sort(p.begin(),p.end());\n\
    \    p.erase(std::unique(p.begin(),p.end()),p.end());\n    std::uint64_t count=0;\n\
    \    for(std::size_t i=0;i<p.size();++i)for(std::size_t j=i+1;j<p.size();++j){\n\
    \        const auto a=p[i],b=p[j];\n        for(auto sign:{-1,1}){\n         \
    \   const auto x=sign*(a.y-b.y),y=sign*(b.x-a.x);\n            const IntPoint\
    \ c{b.x+x,b.y+y},d{a.x+x,a.y+y};\n            // Count only from the smallest\
    \ vertex along its smaller adjacent vertex.\n            if(!(a<c&&b<d))continue;\n\
    \            if(!std::binary_search(p.begin(),p.end(),c)||!std::binary_search(p.begin(),p.end(),d))continue;\n\
    \            if(count==std::numeric_limits<std::uint64_t>::max())throw std::overflow_error(\"\
    grid square count\");\n            ++count;\n        }\n    }\n    return count;\n\
    }\n\n} // namespace eez::daily\n#line 5 \"tests/daily_sweep_and_contours.cpp\"\
    \n\n#line 7 \"tests/daily_sweep_and_contours.cpp\"\n#include <array>\n#include\
    \ <cassert>\n#line 12 \"tests/daily_sweep_and_contours.cpp\"\n#include <random>\n\
    #line 15 \"tests/daily_sweep_and_contours.cpp\"\n\nusing namespace eez::daily;\n\
    using eez::daily::planar::Point;\n\nstatic void sweep(std::mt19937& rng){\n  \
    \  const auto compare=[](const std::vector<IntSegment>& a){\n        bool expected=false;\n\
    \        for(std::size_t i=0;i<a.size();++i)for(std::size_t j=i+1;j<a.size();++j)\n\
    \            expected|=segment_relation(a[i].a,a[i].b,a[j].a,a[j].b)!=SegmentRelation::disjoint;\n\
    \        auto found=any_segment_intersection(a);\n        assert(bool(found)==expected);\n\
    \        if(found){\n            auto [i,j]=*found;\n            assert(i<j&&j<a.size());\n\
    \            assert(segment_relation(a[i].a,a[i].b,a[j].a,a[j].b)!=SegmentRelation::disjoint);\n\
    \        }\n    };\n    for(int rep=0;rep<11'000;++rep){\n        std::vector<IntSegment>\
    \ a(rng()%32);\n        int band=0;\n        for(auto& s:a){\n            auto\
    \ x=static_cast<int>(rng()%45)-22,y=static_cast<int>(rng()%45)-22;\n         \
    \   auto b=static_cast<int>(rng()%13)-6,c=static_cast<int>(rng()%13)-6;\n    \
    \        if(rep%2==0){s={{x,y},{x+b,y+c}};}\n            else {band+=1+static_cast<int>(rng()%4);s={{x,8*band+y%3},{x+b,8*band+c%3}};}\n\
    \            if(rng()%2)std::swap(s.a,s.b);\n        }\n        if(rep%5==0)a.push_back({{0,-7},{0,160}});\n\
    \        if(rep%11==0)a.push_back({{-2,80},{9,116}});\n        std::shuffle(a.begin(),a.end(),rng);\n\
    \        compare(a);\n    }\n    const std::vector<IntSegment> wide{{{-1'000'000,-1'000'000},{1'000'000,-1'000'000}},\n\
    \                                      {{0,1'000'000},{0,-1'000'000}},\n     \
    \                                 {{1'000'000,1'000'000},{-1'000'000,1'000'000}}};\n\
    \    compare(wide);\n    std::vector<IntSegment> parallel;\n    for(int i=0;i<170'000;++i)parallel.push_back({{-1'000'000,i},{1'000'000,i+1000}});\n\
    \    assert(!any_segment_intersection(parallel));\n}\n\nstatic void boundary(std::mt19937&\
    \ rng){\n    using Edge=std::pair<GridCorner,GridCorner>;\n    for(int rep=0;rep<4500;++rep){\n\
    \        int h=rng()%12,w=rng()%12;\n        std::vector<std::vector<bool>> a(h,std::vector<bool>(w));\n\
    \        auto density=rng()%11;\n        std::set<Edge> expected;\n        std::int64_t\
    \ cells=0;\n        for(int i=0;i<h;++i)for(int j=0;j<w;++j)if(rng()%11<density){\n\
    \            a[i][j]=true;++cells;\n            std::array<GridCorner,4> corners{{GridCorner(i,j),GridCorner(i,j+1),\n\
    \                                               GridCorner(i+1,j+1),GridCorner(i+1,j)}};\n\
    \            for(int d=0;d<4;++d){\n                auto x=corners[d],y=corners[(d+1)%4];\n\
    \                if(!expected.erase({y,x}))expected.emplace(x,y);\n          \
    \  }\n        }\n        auto lines=grid_region_boundary(a);\n        std::int64_t\
    \ signed_area=0;\n        std::set<Edge> got;\n        for(const auto& p:lines){\n\
    \            assert(p.size()>=4);\n            for(std::size_t i=0;i<p.size();++i){\n\
    \                auto x=p[i],y=p[(i+1)%p.size()];\n                assert(got.emplace(x,y).second);\n\
    \                signed_area+=std::int64_t(x.second)*std::int64_t(y.first)-\n\
    \                             std::int64_t(x.first)*std::int64_t(y.second);\n\
    \            }\n        }\n        assert(got==expected&&signed_area==2*cells);\n\
    \    }\n    const std::vector<std::vector<bool>> diagonal{{true,false},{false,true}};\n\
    \    auto lines=grid_region_boundary(diagonal);\n    assert(lines.size()==2 &&\
    \ lines[0].size()==4 && lines[1].size()==4);\n    const std::vector<std::vector<bool>>\
    \ donut{{true,true,true},{true,false,true},{true,true,true}};\n    lines=grid_region_boundary(donut);\n\
    \    assert(lines.size()==2);\n    assert((lines[0].size()==12&&lines[1].size()==4)||(lines[1].size()==12&&lines[0].size()==4));\n\
    }\n\nstatic void square(std::mt19937& rng){\n    for(int rep=0;rep<3400;++rep){\n\
    \        std::vector<IntPoint> a(rng()%21);\n        for(auto& p:a)p={static_cast<int>(rng()%9)-4,static_cast<int>(rng()%9)-4};\n\
    \        auto p=a;\n        std::sort(p.begin(),p.end());\n        p.erase(std::unique(p.begin(),p.end()),p.end());\n\
    \        std::uint64_t ref=0;\n        auto dist=[](IntPoint a,IntPoint b) {\n\
    \            auto u=a.x-b.x,v=a.y-b.y;return u*u+v*v;\n        };\n        for(std::size_t\
    \ i=0;i<p.size();++i)for(std::size_t j=i+1;j<p.size();++j)\n            for(std::size_t\
    \ k=j+1;k<p.size();++k)for(std::size_t l=k+1;l<p.size();++l){\n              \
    \  std::array<std::int64_t,6>d{{dist(p[i],p[j]),dist(p[i],p[k]),dist(p[i],p[l]),\n\
    \                                            dist(p[j],p[k]),dist(p[j],p[l]),dist(p[k],p[l])}};\n\
    \                std::sort(d.begin(),d.end());\n                ref+=d[0]>0&&d[0]==d[3]&&d[4]==d[5]&&d[4]==2*d[0];\n\
    \            }\n        assert(count_point_set_squares(a)==ref);\n    }\n    const\
    \ std::vector<IntPoint> p{{-1'000'000'000,0},{0,-1'000'000'000},{1'000'000'000,0},{0,1'000'000'000}};\n\
    \    assert(count_point_set_squares(p)==1);\n}\n\nstatic void line(std::mt19937&\
    \ rng){\n    constexpr auto eps=1e-10L;\n    for(int z=0;z<6200;++z){\n      \
    \  int l=static_cast<int>(rng()%24)-12,b=static_cast<int>(rng()%24)-12;\n    \
    \    int r=l+2+rng()%20,t=b+2+rng()%20,mx=l+1+rng()%(r-l-1),my=b+1+rng()%(t-b-1);\n\
    \        std::vector<Point> polygon{Point(l,b),Point(r,b),Point(r,my),\n     \
    \                              Point(mx,my),Point(mx,t),Point(l,t)};\n       \
    \ if(rng()%2)std::reverse(polygon.begin(),polygon.end());\n        Point o(static_cast<int>(rng()%41)-20,static_cast<int>(rng()%41)-20);\n\
    \        Point u(static_cast<int>(rng()%11)-5,static_cast<int>(rng()%11)-5);\n\
    \        if(u==Point{})u=Point(1,0);\n        u/=std::abs(u);\n        std::vector<std::pair<long\
    \ double,long double>> ref;\n        auto add=[&](int xa,int xb,int ya,int yb)\
    \ {\n            long double a=-1e9L,c=1e9L;\n            const auto slab=[&](int\
    \ l,int r,long double p,long double d) {\n                if(d==0)return l<=p&&p<=r;\n\
    \                auto x=(l-p)/d,y=(r-p)/d;\n                if(x>y)std::swap(x,y);\n\
    \                a=std::max(a,x);c=std::min(c,y);\n                return a<=c+eps;\n\
    \            };\n            if(slab(xa,xb,o.real(),u.real())&&slab(ya,yb,o.imag(),u.imag()))\n\
    \                ref.emplace_back(a,std::max(a,c));\n        };\n        add(l,r,b,my);add(l,mx,my,t);\n\
    \        std::sort(ref.begin(),ref.end());\n        if(ref.size()==2&&ref[0].second+eps>=ref[1].first){\n\
    \            ref[0].second=std::max(ref[0].second,ref[1].second);ref.pop_back();\n\
    \        }\n        auto got=eez::daily::planar::polygon_line_section(polygon,o,u,eps);\n\
    \        if(got.size()>1&&got[0].second+eps>=got[1].first){\n            got[0].second=std::max(got[0].second,got[1].second);got.erase(got.begin()+1);\n\
    \        }\n        assert(got.size()==ref.size());\n        for(std::size_t i=0;i<ref.size();++i)\
    \ {\n            assert(std::abs(got[i].first-ref[i].first)<eps);\n          \
    \  assert(std::abs(got[i].second-ref[i].second)<eps);\n        }\n    }\n}\n\n\
    int main(){\n    std::mt19937 rng(5283381);\n    sweep(rng);boundary(rng);square(rng);line(rng);\n\
    }\n"
  code: "#include \"../daily/geometry/GridRegionBoundary.hpp\"\n#include \"../daily/geometry/PolygonLineSection.hpp\"\
    \n#include \"../daily/geometry/SegmentIntersectionSweep.hpp\"\n#include \"../daily/geometry/SquareCount2D.hpp\"\
    \n\n#include <algorithm>\n#include <array>\n#include <cassert>\n#include <cmath>\n\
    #include <cstdint>\n#include <limits>\n#include <random>\n#include <set>\n#include\
    \ <vector>\n\nusing namespace eez::daily;\nusing eez::daily::planar::Point;\n\n\
    static void sweep(std::mt19937& rng){\n    const auto compare=[](const std::vector<IntSegment>&\
    \ a){\n        bool expected=false;\n        for(std::size_t i=0;i<a.size();++i)for(std::size_t\
    \ j=i+1;j<a.size();++j)\n            expected|=segment_relation(a[i].a,a[i].b,a[j].a,a[j].b)!=SegmentRelation::disjoint;\n\
    \        auto found=any_segment_intersection(a);\n        assert(bool(found)==expected);\n\
    \        if(found){\n            auto [i,j]=*found;\n            assert(i<j&&j<a.size());\n\
    \            assert(segment_relation(a[i].a,a[i].b,a[j].a,a[j].b)!=SegmentRelation::disjoint);\n\
    \        }\n    };\n    for(int rep=0;rep<11'000;++rep){\n        std::vector<IntSegment>\
    \ a(rng()%32);\n        int band=0;\n        for(auto& s:a){\n            auto\
    \ x=static_cast<int>(rng()%45)-22,y=static_cast<int>(rng()%45)-22;\n         \
    \   auto b=static_cast<int>(rng()%13)-6,c=static_cast<int>(rng()%13)-6;\n    \
    \        if(rep%2==0){s={{x,y},{x+b,y+c}};}\n            else {band+=1+static_cast<int>(rng()%4);s={{x,8*band+y%3},{x+b,8*band+c%3}};}\n\
    \            if(rng()%2)std::swap(s.a,s.b);\n        }\n        if(rep%5==0)a.push_back({{0,-7},{0,160}});\n\
    \        if(rep%11==0)a.push_back({{-2,80},{9,116}});\n        std::shuffle(a.begin(),a.end(),rng);\n\
    \        compare(a);\n    }\n    const std::vector<IntSegment> wide{{{-1'000'000,-1'000'000},{1'000'000,-1'000'000}},\n\
    \                                      {{0,1'000'000},{0,-1'000'000}},\n     \
    \                                 {{1'000'000,1'000'000},{-1'000'000,1'000'000}}};\n\
    \    compare(wide);\n    std::vector<IntSegment> parallel;\n    for(int i=0;i<170'000;++i)parallel.push_back({{-1'000'000,i},{1'000'000,i+1000}});\n\
    \    assert(!any_segment_intersection(parallel));\n}\n\nstatic void boundary(std::mt19937&\
    \ rng){\n    using Edge=std::pair<GridCorner,GridCorner>;\n    for(int rep=0;rep<4500;++rep){\n\
    \        int h=rng()%12,w=rng()%12;\n        std::vector<std::vector<bool>> a(h,std::vector<bool>(w));\n\
    \        auto density=rng()%11;\n        std::set<Edge> expected;\n        std::int64_t\
    \ cells=0;\n        for(int i=0;i<h;++i)for(int j=0;j<w;++j)if(rng()%11<density){\n\
    \            a[i][j]=true;++cells;\n            std::array<GridCorner,4> corners{{GridCorner(i,j),GridCorner(i,j+1),\n\
    \                                               GridCorner(i+1,j+1),GridCorner(i+1,j)}};\n\
    \            for(int d=0;d<4;++d){\n                auto x=corners[d],y=corners[(d+1)%4];\n\
    \                if(!expected.erase({y,x}))expected.emplace(x,y);\n          \
    \  }\n        }\n        auto lines=grid_region_boundary(a);\n        std::int64_t\
    \ signed_area=0;\n        std::set<Edge> got;\n        for(const auto& p:lines){\n\
    \            assert(p.size()>=4);\n            for(std::size_t i=0;i<p.size();++i){\n\
    \                auto x=p[i],y=p[(i+1)%p.size()];\n                assert(got.emplace(x,y).second);\n\
    \                signed_area+=std::int64_t(x.second)*std::int64_t(y.first)-\n\
    \                             std::int64_t(x.first)*std::int64_t(y.second);\n\
    \            }\n        }\n        assert(got==expected&&signed_area==2*cells);\n\
    \    }\n    const std::vector<std::vector<bool>> diagonal{{true,false},{false,true}};\n\
    \    auto lines=grid_region_boundary(diagonal);\n    assert(lines.size()==2 &&\
    \ lines[0].size()==4 && lines[1].size()==4);\n    const std::vector<std::vector<bool>>\
    \ donut{{true,true,true},{true,false,true},{true,true,true}};\n    lines=grid_region_boundary(donut);\n\
    \    assert(lines.size()==2);\n    assert((lines[0].size()==12&&lines[1].size()==4)||(lines[1].size()==12&&lines[0].size()==4));\n\
    }\n\nstatic void square(std::mt19937& rng){\n    for(int rep=0;rep<3400;++rep){\n\
    \        std::vector<IntPoint> a(rng()%21);\n        for(auto& p:a)p={static_cast<int>(rng()%9)-4,static_cast<int>(rng()%9)-4};\n\
    \        auto p=a;\n        std::sort(p.begin(),p.end());\n        p.erase(std::unique(p.begin(),p.end()),p.end());\n\
    \        std::uint64_t ref=0;\n        auto dist=[](IntPoint a,IntPoint b) {\n\
    \            auto u=a.x-b.x,v=a.y-b.y;return u*u+v*v;\n        };\n        for(std::size_t\
    \ i=0;i<p.size();++i)for(std::size_t j=i+1;j<p.size();++j)\n            for(std::size_t\
    \ k=j+1;k<p.size();++k)for(std::size_t l=k+1;l<p.size();++l){\n              \
    \  std::array<std::int64_t,6>d{{dist(p[i],p[j]),dist(p[i],p[k]),dist(p[i],p[l]),\n\
    \                                            dist(p[j],p[k]),dist(p[j],p[l]),dist(p[k],p[l])}};\n\
    \                std::sort(d.begin(),d.end());\n                ref+=d[0]>0&&d[0]==d[3]&&d[4]==d[5]&&d[4]==2*d[0];\n\
    \            }\n        assert(count_point_set_squares(a)==ref);\n    }\n    const\
    \ std::vector<IntPoint> p{{-1'000'000'000,0},{0,-1'000'000'000},{1'000'000'000,0},{0,1'000'000'000}};\n\
    \    assert(count_point_set_squares(p)==1);\n}\n\nstatic void line(std::mt19937&\
    \ rng){\n    constexpr auto eps=1e-10L;\n    for(int z=0;z<6200;++z){\n      \
    \  int l=static_cast<int>(rng()%24)-12,b=static_cast<int>(rng()%24)-12;\n    \
    \    int r=l+2+rng()%20,t=b+2+rng()%20,mx=l+1+rng()%(r-l-1),my=b+1+rng()%(t-b-1);\n\
    \        std::vector<Point> polygon{Point(l,b),Point(r,b),Point(r,my),\n     \
    \                              Point(mx,my),Point(mx,t),Point(l,t)};\n       \
    \ if(rng()%2)std::reverse(polygon.begin(),polygon.end());\n        Point o(static_cast<int>(rng()%41)-20,static_cast<int>(rng()%41)-20);\n\
    \        Point u(static_cast<int>(rng()%11)-5,static_cast<int>(rng()%11)-5);\n\
    \        if(u==Point{})u=Point(1,0);\n        u/=std::abs(u);\n        std::vector<std::pair<long\
    \ double,long double>> ref;\n        auto add=[&](int xa,int xb,int ya,int yb)\
    \ {\n            long double a=-1e9L,c=1e9L;\n            const auto slab=[&](int\
    \ l,int r,long double p,long double d) {\n                if(d==0)return l<=p&&p<=r;\n\
    \                auto x=(l-p)/d,y=(r-p)/d;\n                if(x>y)std::swap(x,y);\n\
    \                a=std::max(a,x);c=std::min(c,y);\n                return a<=c+eps;\n\
    \            };\n            if(slab(xa,xb,o.real(),u.real())&&slab(ya,yb,o.imag(),u.imag()))\n\
    \                ref.emplace_back(a,std::max(a,c));\n        };\n        add(l,r,b,my);add(l,mx,my,t);\n\
    \        std::sort(ref.begin(),ref.end());\n        if(ref.size()==2&&ref[0].second+eps>=ref[1].first){\n\
    \            ref[0].second=std::max(ref[0].second,ref[1].second);ref.pop_back();\n\
    \        }\n        auto got=eez::daily::planar::polygon_line_section(polygon,o,u,eps);\n\
    \        if(got.size()>1&&got[0].second+eps>=got[1].first){\n            got[0].second=std::max(got[0].second,got[1].second);got.erase(got.begin()+1);\n\
    \        }\n        assert(got.size()==ref.size());\n        for(std::size_t i=0;i<ref.size();++i)\
    \ {\n            assert(std::abs(got[i].first-ref[i].first)<eps);\n          \
    \  assert(std::abs(got[i].second-ref[i].second)<eps);\n        }\n    }\n}\n\n\
    int main(){\n    std::mt19937 rng(5283381);\n    sweep(rng);boundary(rng);square(rng);line(rng);\n\
    }\n"
  dependsOn:
  - daily/geometry/GridRegionBoundary.hpp
  - daily/geometry/PolygonLineSection.hpp
  - daily/geometry/PlanarProjection.hpp
  - daily/geometry/SegmentIntersectionSweep.hpp
  - daily/geometry/IntegerGeometry.hpp
  - daily/geometry/SquareCount2D.hpp
  isVerificationFile: false
  path: tests/daily_sweep_and_contours.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_sweep_and_contours.cpp
layout: document
redirect_from:
- /library/tests/daily_sweep_and_contours.cpp
- /library/tests/daily_sweep_and_contours.cpp.html
title: tests/daily_sweep_and_contours.cpp
---
