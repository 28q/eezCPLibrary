---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/BoxUnionVolume.hpp
    title: "\u8EF8\u5E73\u884C\u306A3\u6B21\u5143\u76F4\u65B9\u4F53\u306E\u548C\u96C6\
      \u5408\u306E\u4F53\u7A4D"
  - icon: ':warning:'
    path: daily/geometry/DiscreteFrechet.hpp
    title: "\u6298\u308C\u7DDA\u306E\u96E2\u6563\u30D5\u30EC\u30B7\u30A7\u8DDD\u96E2\
      \u3068\u5BFE\u5FDC"
  - icon: ':warning:'
    path: daily/geometry/GridRegionBoundary.hpp
    title: "\u4E8C\u5024\u683C\u5B50\u306E\u9818\u57DF\u5883\u754C\u9589\u8DEF\u30FB\
      \u7A74\u30FB\u659C\u3081\u63A5\u89E6"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/MovingPointProximity.hpp
    title: "\u7B49\u901F\u3067\u79FB\u52D5\u3059\u308B\u5E73\u9762\u4E0A\u306E2\u70B9\
      \u304C\u8FD1\u63A5\u3059\u308B\u6642\u523B"
  - icon: ':warning:'
    path: daily/geometry/OrthogonalPolygonBoolean.hpp
    title: "\u76F4\u4EA4\u591A\u89D2\u5F62\u306E\u8AD6\u7406\u6F14\u7B97\u3068\u5883\
      \u754C\u8F2A\u90ED"
  - icon: ':warning:'
    path: daily/geometry/PlanarProjection.hpp
    title: "\u76F4\u7DDA\u30FB\u7DDA\u5206\u3078\u306E\u5C04\u5F71\u3068\u8DDD\u96E2"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/BoxUnionVolume.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/BoxUnionVolume.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <tuple>\n#include <vector>\n\n\
    namespace eez::daily {\n\nstruct AxisAlignedBox3 {std::int64_t xl,xr,yl,yr,zl,zr;};\n\
    \ninline std::uint64_t box_union_volume(std::span<const AxisAlignedBox3> boxes){\n\
    \    using I=std::int64_t;\n    using U=std::uint64_t;\n    struct Event{I x;bool\
    \ enter;std::size_t box;};\n    std::vector<I> z;\n    std::vector<Event> ex,ey;\n\
    \    for(std::size_t i=0;i<boxes.size();++i){\n        auto b=boxes[i];\n    \
    \    if(b.xl>b.xr||b.yl>b.yr||b.zl>b.zr)throw std::invalid_argument(\"reversed\
    \ box bounds\");\n        if(b.xl==b.xr||b.yl==b.yr||b.zl==b.zr)continue;\n  \
    \      ex.push_back({b.xl,true,i});ex.push_back({b.xr,false,i});\n        ey.push_back({b.yl,true,i});ey.push_back({b.yr,false,i});\n\
    \        z.push_back(b.zl);z.push_back(b.zr);\n    }\n    if(ex.empty())return\
    \ 0;\n    const auto order=[](Event a,Event b){return std::tie(a.x,a.enter,a.box)<std::tie(b.x,b.enter,b.box);};\n\
    \    std::sort(ex.begin(),ex.end(),order);std::sort(ey.begin(),ey.end(),order);\n\
    \    std::sort(z.begin(),z.end());z.erase(std::unique(z.begin(),z.end()),z.end());\n\
    \    const auto n=z.size()-1;\n    if(n>std::vector<U>{}.max_size()/4)throw std::length_error(\"\
    box coordinates too large\");\n    struct Run{std::size_t l,r;};\n    std::vector<Run>\
    \ zs(boxes.size());\n    for(std::size_t i=0;i<boxes.size();++i){\n        zs[i]={static_cast<std::size_t>(std::lower_bound(z.begin(),z.end(),boxes[i].zl)-z.begin()),\n\
    \               static_cast<std::size_t>(std::lower_bound(z.begin(),z.end(),boxes[i].zr)-z.begin())};\n\
    \    }\n    std::vector<std::size_t> covers(4*n);\n    std::vector<U> width(4*n);\n\
    \    const auto mark=[&](auto&& self,std::size_t v,std::size_t l,std::size_t r,\n\
    \                        std::size_t ql,std::size_t qr,bool enter)->void{\n  \
    \      if(qr<=l||r<=ql)return;\n        if(ql<=l&&r<=qr){if(enter)++covers[v];else\
    \ --covers[v];}\n        else{\n            auto m=l+(r-l)/2;\n            self(self,2*v,l,m,ql,qr,enter);self(self,2*v+1,m,r,ql,qr,enter);\n\
    \        }\n        if(covers[v])width[v]=U(z[r])-U(z[l]);\n        else width[v]=r-l==1?0:width[2*v]+width[2*v+1];\n\
    \    };\n    const auto add_product=[](U& sum,U a,U b){\n        if(a&&b>(std::numeric_limits<U>::max()-sum)/a)\n\
    \            throw std::overflow_error(\"box union volume\");\n        sum+=a*b;\n\
    \    };\n    std::vector<bool> active(boxes.size());\n    const auto section=[&]{\n\
    \        std::fill(covers.begin(),covers.end(),0);\n        std::fill(width.begin(),width.end(),0);\n\
    \        U area=0;\n        I prev=ey.front().x;\n        for(auto e:ey)if(active[e.box]){\n\
    \            add_product(area,width[1],U(e.x)-U(prev));\n            auto [l,r]=zs[e.box];\n\
    \            mark(mark,1,0,n,l,r,e.enter);\n            prev=e.x;\n        }\n\
    \        return area;\n    };\n    U volume=0;\n    for(std::size_t i=0;i<ex.size();){\n\
    \        auto x=ex[i].x;\n        do{auto e=ex[i++];active[e.box]=e.enter;}while(i<ex.size()&&ex[i].x==x);\n\
    \        if(i<ex.size())add_product(volume,section(),U(ex[i].x)-U(x));\n    }\n\
    \    return volume;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/DiscreteFrechet.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/DiscreteFrechet.hpp.html\n\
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
    #line 8 \"daily/geometry/DiscreteFrechet.hpp\"\n#include <optional>\n#line 11\
    \ \"daily/geometry/DiscreteFrechet.hpp\"\n#include <utility>\n#line 13 \"daily/geometry/DiscreteFrechet.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct DiscreteFrechetResult {\n    std::int64_t\
    \ distance_squared;\n    std::vector<std::pair<std::size_t,std::size_t>> correspondence;\n\
    };\n\ninline std::optional<DiscreteFrechetResult> discrete_frechet(\n    std::span<const\
    \ IntPoint> a,std::span<const IntPoint> b,bool reconstruct=true) {\n    const\
    \ auto n=a.size(),m=b.size();\n    if(!n||!m){\n        if(n||m)return std::nullopt;\n\
    \        return DiscreteFrechetResult{0,{}};\n    }\n    constexpr auto inf=std::numeric_limits<std::int64_t>::max();\n\
    \    std::vector<std::int64_t> row(m,inf),next(m,inf);\n    std::vector<std::uint8_t>\
    \ parent;\n    if(reconstruct){\n        if(n>parent.max_size()/m)throw std::length_error(\"\
    Fr\xE9chet correspondence too large\");\n        parent.resize(n*m);\n    }\n\
    \    for(std::size_t i=0;i<n;++i){\n        for(std::size_t j=0;j<m;++j){\n  \
    \          std::int64_t best=inf;\n            std::uint8_t which=0;\n       \
    \     if(i&&j){best=row[j-1];which=1;}\n            if(i&&row[j]<best){best=row[j];which=2;}\n\
    \            if(j&&next[j-1]<best){best=next[j-1];which=3;}\n            if(!i&&!j)best=0;\n\
    \            next[j]=std::max(best,squared_distance(a[i],b[j]));\n           \
    \ if(reconstruct)parent[i*m+j]=which;\n        }\n        row.swap(next);\n  \
    \  }\n    DiscreteFrechetResult out{row.back(),{}};\n    if(reconstruct){\n  \
    \      auto i=n-1,j=m-1;\n        for(;;){\n            out.correspondence.emplace_back(i,j);\n\
    \            auto k=parent[i*m+j];\n            if(!k)break;\n            if(k==1||k==2)--i;\n\
    \            if(k==1||k==3)--j;\n        }\n        std::reverse(out.correspondence.begin(),out.correspondence.end());\n\
    \    }\n    return out;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/MovingPointProximity.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/MovingPointProximity.hpp.html\n\
    #line 2 \"daily/geometry/PlanarProjection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PlanarProjection.hpp.html\n\
    #line 4 \"daily/geometry/PlanarProjection.hpp\"\n#include <complex>\n#line 6 \"\
    daily/geometry/PlanarProjection.hpp\"\n\nnamespace eez::daily::planar {\n\nusing\
    \ Point = std::complex<long double>;\ninline long double dot(Point a, Point b)\
    \ {\n    return a.real() * b.real() + a.imag() * b.imag();\n}\ninline long double\
    \ cross(Point a, Point b) {\n    return a.real() * b.imag() - a.imag() * b.real();\n\
    }\ninline Point unit_vector(Point a) {\n    auto len = std::abs(a);\n    if (len\
    \ == 0) throw std::invalid_argument(\"zero planar direction\");\n    return a\
    \ / len;\n}\ninline Point project_line(Point p, Point a, Point b) {\n    const\
    \ auto u = unit_vector(b - a);\n    return a + dot(p - a, u) * u;\n}\ninline Point\
    \ project_segment(Point p, Point a, Point b) {\n    const auto d = b - a;\n  \
    \  const auto len = std::abs(d);\n    if (len == 0) return a;\n    const auto\
    \ u = d / len;\n    const auto t = dot(p - a, u);\n    return t <= 0 ? a : t >=\
    \ len ? b : a + t * u;\n}\ninline Point reflect_line(Point p, Point a, Point b)\
    \ {\n    auto foot = project_line(p, a, b);\n    return foot + (foot - p);\n}\n\
    inline long double distance_line(Point p, Point a, Point b) {\n    return std::abs(cross(unit_vector(b\
    \ - a), p - a));\n}\ninline long double distance_segment(Point p, Point a, Point\
    \ b) {\n    return std::abs(p - project_segment(p, a, b));\n}\n\n} // namespace\
    \ eez::daily::planar\n#line 5 \"daily/geometry/MovingPointProximity.hpp\"\n#include\
    \ <cmath>\n#line 9 \"daily/geometry/MovingPointProximity.hpp\"\n\nnamespace eez::daily::planar\
    \ {\n\nstruct MovingPlanarPoint {Point position,velocity;}; // position at t=0\n\
    \ninline std::optional<std::pair<long double,long double>> moving_point_proximity(\n\
    \    MovingPlanarPoint a,MovingPlanarPoint b,long double radius,long double lo,long\
    \ double hi){\n    const auto valid=[](Point p){return std::abs(p.real())<=1e12L&&std::abs(p.imag())<=1e12L;};\n\
    \    if(!(std::abs(lo)<=1e12L&&std::abs(hi)<=1e12L&&lo<=hi&&0<=radius&&radius<=1e12L&&\n\
    \         valid(a.position)&&valid(a.velocity)&&valid(b.position)&&valid(b.velocity)))\n\
    \        throw std::invalid_argument(\"invalid proximity query\");\n    auto base=a.position-b.position,\
    \ v=a.velocity-b.velocity;\n    auto speed=std::abs(v);\n    if(speed==0){\n \
    \       if(std::abs(base)<=radius)return std::pair{lo,hi};\n        return std::nullopt;\n\
    \    }\n    auto u=v/speed;\n    auto side=std::abs(cross(u,base));\n    if(side>radius)return\
    \ std::nullopt;\n    auto along=dot(u,base);\n    const auto product=(radius-side)*(radius+side);\n\
    \    const auto half=side==0?radius:product>0?std::sqrt(product):\n        std::sqrt(radius-side)*std::sqrt(radius+side);\n\
    \    auto enter=std::max(lo,(-half-along)/speed);\n    auto leave=std::min(hi,(half-along)/speed);\n\
    \    if(enter>leave)return std::nullopt;\n    return std::pair{enter,leave};\n\
    }\n\n} // namespace eez::daily::planar\n#line 2 \"daily/geometry/OrthogonalPolygonBoolean.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/OrthogonalPolygonBoolean.hpp.html\n\
    #line 2 \"daily/geometry/GridRegionBoundary.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/GridRegionBoundary.hpp.html\n\
    #line 9 \"daily/geometry/GridRegionBoundary.hpp\"\n\nnamespace eez::daily {\n\n\
    using GridCorner=std::pair<std::size_t,std::size_t>; // (row,column), row grows\
    \ with y\n\n// Contours oriented with occupied cells on the left. At diagonal\
    \ contacts use 4-connectivity.\ninline std::vector<std::vector<GridCorner>>\n\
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
    } // namespace eez::daily\n#line 13 \"daily/geometry/OrthogonalPolygonBoolean.hpp\"\
    \n\nnamespace eez::daily {\n\nenum class OrthogonalBoolean : unsigned {\n    intersection=8,\
    \ combine=14, difference=2, reverse_difference=4, symmetric_difference=6\n};\n\
    struct OrthogonalBooleanResult {\n    std::uint64_t area=0,perimeter=0;\n    std::vector<std::vector<IntPoint>>\
    \ contours;\n};\n\n// Even/odd fill for each polygon set. Output is regularized:\
    \ isolated edges/points are omitted.\ninline OrthogonalBooleanResult orthogonal_polygon_boolean(\n\
    \    std::span<const std::vector<IntPoint>> a,std::span<const std::vector<IntPoint>>\
    \ b,\n    OrthogonalBoolean operation,std::size_t cell_budget=2'000'000){\n  \
    \  using I=std::int64_t;\n    using U=std::uint64_t;\n    const auto mask=static_cast<unsigned>(operation);\n\
    \    if(mask>15||(mask&1))throw std::invalid_argument(\"unbounded orthogonal boolean\
    \ operation\");\n    struct Vertical{I x,lo,hi;unsigned bit;};\n    std::vector<I>\
    \ xs,ys;\n    std::vector<Vertical> edges;\n    const auto read=[&](auto rings,unsigned\
    \ bit){\n        for(const auto& ring:rings){\n            if(ring.empty())continue;\n\
    \            if(ring.size()<4)throw std::invalid_argument(\"short orthogonal ring\"\
    );\n            auto prev=ring.back();\n            for(auto p:ring){\n      \
    \          if((p.x==prev.x)==(p.y==prev.y))throw std::invalid_argument(\"invalid\
    \ orthogonal edge\");\n                xs.push_back(p.x);ys.push_back(p.y);\n\
    \                if(p.x==prev.x)edges.push_back({p.x,std::min(p.y,prev.y),std::max(p.y,prev.y),bit});\n\
    \                prev=p;\n            }\n        }\n    };\n    read(a,1);read(b,2);\n\
    \    const auto uniq=[](auto& a){std::sort(a.begin(),a.end());a.erase(std::unique(a.begin(),a.end()),a.end());};\n\
    \    uniq(xs);uniq(ys);\n    if(xs.size()<2||ys.size()<2)return {};\n    const\
    \ auto w=xs.size()-1,h=ys.size()-1;\n    if(w>cell_budget/h)throw std::length_error(\"\
    orthogonal boolean cell budget\");\n    std::sort(edges.begin(),edges.end(),[](auto\
    \ l,auto r){return l.x<r.x;});\n    std::vector<unsigned> diff(ys.size());\n \
    \   std::vector<std::vector<bool>> grid(h,std::vector<bool>(w));\n    OrthogonalBooleanResult\
    \ out;\n    std::size_t i=0;\n    constexpr auto lim=std::numeric_limits<U>::max();\n\
    \    for(std::size_t c=0;c<w;++c){\n        while(i<edges.size()&&edges[i].x==xs[c]){\n\
    \            const auto e=edges[i++];\n            diff[std::lower_bound(ys.begin(),ys.end(),e.lo)-ys.begin()]^=e.bit;\n\
    \            diff[std::lower_bound(ys.begin(),ys.end(),e.hi)-ys.begin()]^=e.bit;\n\
    \        }\n        const auto dx=U(xs[c+1])-U(xs[c]);\n        unsigned state=0;\n\
    \        for(std::size_t r=0;r<h;++r){\n            state^=diff[r];\n        \
    \    if(!(mask&(1u<<state)))continue;\n            grid[r][c]=true;\n        \
    \    auto dy=U(ys[r+1])-U(ys[r]);\n            if(dy>(lim-out.area)/dx)throw std::overflow_error(\"\
    orthogonal boolean area\");\n            out.area+=dx*dy;\n        }\n    }\n\
    \    const auto distance=[](I a,I b){return U(std::max(a,b))-U(std::min(a,b));};\n\
    \    for(const auto& ring:grid_region_boundary(grid)){\n        auto& q=out.contours.emplace_back();\n\
    \        for(auto [r,c]:ring)q.push_back({xs[c],ys[r]});\n        auto prev=q.back();\n\
    \        for(auto p:q){\n            const U len=p.x==prev.x?distance(p.y,prev.y):distance(p.x,prev.x);\n\
    \            if(len>lim-out.perimeter)throw std::overflow_error(\"orthogonal boolean\
    \ perimeter\");\n            out.perimeter+=len;\n            prev=p;\n      \
    \  }\n    }\n    return out;\n}\n\n} // namespace eez::daily\n#line 5 \"tests/daily_curve_and_box.cpp\"\
    \n\n#line 7 \"tests/daily_curve_and_box.cpp\"\n#include <array>\n#include <cassert>\n\
    #line 12 \"tests/daily_curve_and_box.cpp\"\n#include <random>\n#line 15 \"tests/daily_curve_and_box.cpp\"\
    \n\nusing namespace eez::daily;\nusing namespace eez::daily::planar;\nusing I=std::int64_t;\n\
    \nstatic void frechet(std::mt19937& rng){\n    for(int z=0;z<5500;++z){\n    \
    \    std::vector<IntPoint> a(rng()%8),b(rng()%8);\n        for(auto* p:{&a,&b})for(auto&\
    \ q:*p)q={I(rng()%11)-5,I(rng()%11)-5};\n        auto r=discrete_frechet(a,b),s=discrete_frechet(a,b,false);\n\
    \        if(a.empty()||b.empty()){\n            assert(bool(r)==(a.empty()&&b.empty()));\n\
    \            if(r)assert(r->distance_squared==0&&r->correspondence.empty());\n\
    \            continue;\n        }\n        I best=std::numeric_limits<I>::max();\n\
    \        const auto visit=[&](auto&& self,std::size_t i,std::size_t j,I running)->void{\n\
    \            running=std::max(running,squared_distance(a[i],b[j]));\n        \
    \    if(running>=best)return;\n            if(i+1==a.size()&&j+1==b.size())best=running;\n\
    \            if(i+1<a.size())self(self,i+1,j,running);\n            if(j+1<b.size())self(self,i,j+1,running);\n\
    \            if(i+1<a.size()&&j+1<b.size())self(self,i+1,j+1,running);\n     \
    \   };\n        visit(visit,0,0,0);\n        assert(r&&s&&r->distance_squared==best&&s->distance_squared==best&&s->correspondence.empty());\n\
    \        auto& p=r->correspondence;\n        assert(p.front().first==0&&p.front().second==0&&p.back().first+1==a.size()&&p.back().second+1==b.size());\n\
    \        for(std::size_t i=0;i<p.size();++i){\n            auto [x,y]=p[i];\n\
    \            assert(x<a.size()&&y<b.size()&&squared_distance(a[x],b[y])<=best);\n\
    \            if(i){\n                auto [u,v]=p[i-1];\n                assert(u<=x&&x-u<=1&&v<=y&&y-v<=1&&(x!=u||y!=v));\n\
    \            }\n        }\n    }\n    const std::vector<IntPoint> a{{-1'000'000'000,-1'000'000'000}},\
    \ b{{1'000'000'000,1'000'000'000}};\n    assert(discrete_frechet(a,b)->distance_squared==8'000'000'000'000'000'000LL);\n\
    }\n\nstatic void moving(std::mt19937& rng){\n    for(int z=0;z<7400;++z){\n  \
    \      long double x=I(rng()%61)-30,y=I(rng()%31)-15,v=I(rng()%19)-9;\n      \
    \  long double radius=rng()%21,lo=I(rng()%25)-12,hi=lo+rng()%23;\n        long\
    \ double l=lo,h=hi;\n        bool expected=true;\n        if(v==0)expected=x*x+y*y<=radius*radius;\n\
    \        else if(y*y>radius*radius)expected=false;\n        else{\n          \
    \  auto hw=std::sqrt(radius*radius-y*y);\n            auto u=(-hw-x)/v,w=(hw-x)/v;\n\
    \            if(u>w)std::swap(u,w);\n            l=std::max(lo,u);h=std::min(hi,w);\n\
    \            expected=l<=h;\n        }\n        // Leave exact tangency and interval-boundary\
    \ checks unrotated, since they\n        // intentionally have no numerical tolerance.\n\
    \        auto angle=0.L;\n        if(expected&&h-l>1e-5L&&std::abs(y)<radius&&v!=0)angle=(rng()%201)/40.L;\n\
    \        const auto rot=Point(std::cos(angle),std::sin(angle));\n        Point\
    \ shift(11,-8),common(-3,5);\n        auto q=moving_point_proximity({Point(x,y)*rot+shift,Point(v,0)*rot+common},{shift,common},radius,lo,hi);\n\
    \        assert(bool(q)==expected);\n        if(q)assert(std::abs(q->first-l)<1e-10L&&std::abs(q->second-h)<1e-10L);\n\
    \    }\n}\n\nstatic void volume(std::mt19937& rng){\n    for(int z=0;z<4400;++z){\n\
    \        std::vector<AxisAlignedBox3> p(rng()%17);\n        for(auto& q:p){\n\
    \            int a=int(rng()%9)-4,b=int(rng()%9)-4,c=int(rng()%9)-4,d=int(rng()%9)-4;\n\
    \            int e=int(rng()%9)-4,f=int(rng()%9)-4;\n            q={std::min(a,b),std::max(a,b),std::min(c,d),std::max(c,d),std::min(e,f),std::max(e,f)};\n\
    \        }\n        std::uint64_t n=0;\n        for(int x=-4;x<4;++x)for(int y=-4;y<4;++y)for(int\
    \ z=-4;z<4;++z)\n            for(auto b:p)if(b.xl<=x&&x<b.xr&&b.yl<=y&&y<b.yr&&b.zl<=z&&z<b.zr){++n;break;}\n\
    \        assert(box_union_volume(p)==n);\n    }\n    constexpr auto lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \    std::vector<AxisAlignedBox3> p{{lo,hi,0,1,0,1}};\n    assert(box_union_volume(p)==std::numeric_limits<std::uint64_t>::max());\n\
    \    p.push_back({0,1,1,2,0,1});\n    try{(void)box_union_volume(p);assert(false);}catch(const\
    \ std::overflow_error&){}\n}\n\nstatic std::vector<IntPoint> rectangle(int l,int\
    \ r,int b,int t){\n    return {{l,b},{r,b},{r,t},{l,t}};\n}\nstatic void boolean(std::mt19937&\
    \ rng){\n    constexpr int sz=16;\n    for(int z=0;z<3800;++z){\n        std::array<std::vector<std::vector<IntPoint>>,2>\
    \ p;\n        std::array<std::array<unsigned,sz*sz>,2> grid{};\n        for(int\
    \ n=0;n<2;++n){\n            const int k=rng()%12;\n            for(int i=0;i<k;++i){\n\
    \                int l=rng()%(sz-1),r=l+1+rng()%(sz-l),b=rng()%(sz-1),t=b+1+rng()%(sz-b);\n\
    \                auto q=rectangle(l,r,b,t);\n                if(rng()%2)std::reverse(q.begin(),q.end());\n\
    \                p[n].push_back(q);\n                for(int x=l;x<r;++x)for(int\
    \ y=b;y<t;++y)grid[n][y*sz+x]^=1;\n            }\n        }\n        for(auto\
    \ f:{OrthogonalBoolean::intersection,OrthogonalBoolean::combine,OrthogonalBoolean::difference,\n\
    \                    OrthogonalBoolean::reverse_difference,OrthogonalBoolean::symmetric_difference}){\n\
    \            auto got=orthogonal_polygon_boolean(p[0],p[1],f);\n            const\
    \ auto inside=[&](int y,int x){\n                if(x<0||y<0||x>=sz||y>=sz)return\
    \ false;\n                auto id=y*sz+x;auto u=static_cast<unsigned>(f);\n  \
    \              return bool((u>>(grid[0][id]+2*grid[1][id]))&1u);\n           \
    \ };\n            std::uint64_t area=0,per=0;\n            for(int y=0;y<sz;++y)for(int\
    \ x=0;x<sz;++x)if(inside(y,x)){\n                ++area;per+=!inside(y-1,x)+!inside(y+1,x)+!inside(y,x-1)+!inside(y,x+1);\n\
    \            }\n            I signed_area=0;\n            for(const auto& ring:got.contours){\n\
    \                auto prev=ring.back();\n                for(auto q:ring){signed_area+=prev.x*q.y-prev.y*q.x;prev=q;}\n\
    \            }\n            assert(got.area==area&&got.perimeter==per&&signed_area==I(2*area));\n\
    \        }\n    }\n    const std::vector<std::vector<IntPoint>> l{{{0,0},{8,0},{8,2},{2,2},{2,8},{0,8}}};\n\
    \    const std::vector<std::vector<IntPoint>> box{rectangle(1,5,1,5)};\n    auto\
    \ hit=orthogonal_polygon_boolean(l,box,OrthogonalBoolean::intersection);\n   \
    \ assert(hit.area==7&&hit.perimeter==16&&hit.contours.size()==1);\n    try{(void)orthogonal_polygon_boolean(l,box,OrthogonalBoolean::intersection,1);assert(false);}\n\
    \    catch(const std::length_error&){}\n}\nint main(){\n    std::mt19937 rng(343500);\n\
    \    frechet(rng);moving(rng);volume(rng);boolean(rng);\n}\n"
  code: "#include \"../daily/geometry/BoxUnionVolume.hpp\"\n#include \"../daily/geometry/DiscreteFrechet.hpp\"\
    \n#include \"../daily/geometry/MovingPointProximity.hpp\"\n#include \"../daily/geometry/OrthogonalPolygonBoolean.hpp\"\
    \n\n#include <algorithm>\n#include <array>\n#include <cassert>\n#include <cmath>\n\
    #include <cstdint>\n#include <limits>\n#include <random>\n#include <stdexcept>\n\
    #include <vector>\n\nusing namespace eez::daily;\nusing namespace eez::daily::planar;\n\
    using I=std::int64_t;\n\nstatic void frechet(std::mt19937& rng){\n    for(int\
    \ z=0;z<5500;++z){\n        std::vector<IntPoint> a(rng()%8),b(rng()%8);\n   \
    \     for(auto* p:{&a,&b})for(auto& q:*p)q={I(rng()%11)-5,I(rng()%11)-5};\n  \
    \      auto r=discrete_frechet(a,b),s=discrete_frechet(a,b,false);\n        if(a.empty()||b.empty()){\n\
    \            assert(bool(r)==(a.empty()&&b.empty()));\n            if(r)assert(r->distance_squared==0&&r->correspondence.empty());\n\
    \            continue;\n        }\n        I best=std::numeric_limits<I>::max();\n\
    \        const auto visit=[&](auto&& self,std::size_t i,std::size_t j,I running)->void{\n\
    \            running=std::max(running,squared_distance(a[i],b[j]));\n        \
    \    if(running>=best)return;\n            if(i+1==a.size()&&j+1==b.size())best=running;\n\
    \            if(i+1<a.size())self(self,i+1,j,running);\n            if(j+1<b.size())self(self,i,j+1,running);\n\
    \            if(i+1<a.size()&&j+1<b.size())self(self,i+1,j+1,running);\n     \
    \   };\n        visit(visit,0,0,0);\n        assert(r&&s&&r->distance_squared==best&&s->distance_squared==best&&s->correspondence.empty());\n\
    \        auto& p=r->correspondence;\n        assert(p.front().first==0&&p.front().second==0&&p.back().first+1==a.size()&&p.back().second+1==b.size());\n\
    \        for(std::size_t i=0;i<p.size();++i){\n            auto [x,y]=p[i];\n\
    \            assert(x<a.size()&&y<b.size()&&squared_distance(a[x],b[y])<=best);\n\
    \            if(i){\n                auto [u,v]=p[i-1];\n                assert(u<=x&&x-u<=1&&v<=y&&y-v<=1&&(x!=u||y!=v));\n\
    \            }\n        }\n    }\n    const std::vector<IntPoint> a{{-1'000'000'000,-1'000'000'000}},\
    \ b{{1'000'000'000,1'000'000'000}};\n    assert(discrete_frechet(a,b)->distance_squared==8'000'000'000'000'000'000LL);\n\
    }\n\nstatic void moving(std::mt19937& rng){\n    for(int z=0;z<7400;++z){\n  \
    \      long double x=I(rng()%61)-30,y=I(rng()%31)-15,v=I(rng()%19)-9;\n      \
    \  long double radius=rng()%21,lo=I(rng()%25)-12,hi=lo+rng()%23;\n        long\
    \ double l=lo,h=hi;\n        bool expected=true;\n        if(v==0)expected=x*x+y*y<=radius*radius;\n\
    \        else if(y*y>radius*radius)expected=false;\n        else{\n          \
    \  auto hw=std::sqrt(radius*radius-y*y);\n            auto u=(-hw-x)/v,w=(hw-x)/v;\n\
    \            if(u>w)std::swap(u,w);\n            l=std::max(lo,u);h=std::min(hi,w);\n\
    \            expected=l<=h;\n        }\n        // Leave exact tangency and interval-boundary\
    \ checks unrotated, since they\n        // intentionally have no numerical tolerance.\n\
    \        auto angle=0.L;\n        if(expected&&h-l>1e-5L&&std::abs(y)<radius&&v!=0)angle=(rng()%201)/40.L;\n\
    \        const auto rot=Point(std::cos(angle),std::sin(angle));\n        Point\
    \ shift(11,-8),common(-3,5);\n        auto q=moving_point_proximity({Point(x,y)*rot+shift,Point(v,0)*rot+common},{shift,common},radius,lo,hi);\n\
    \        assert(bool(q)==expected);\n        if(q)assert(std::abs(q->first-l)<1e-10L&&std::abs(q->second-h)<1e-10L);\n\
    \    }\n}\n\nstatic void volume(std::mt19937& rng){\n    for(int z=0;z<4400;++z){\n\
    \        std::vector<AxisAlignedBox3> p(rng()%17);\n        for(auto& q:p){\n\
    \            int a=int(rng()%9)-4,b=int(rng()%9)-4,c=int(rng()%9)-4,d=int(rng()%9)-4;\n\
    \            int e=int(rng()%9)-4,f=int(rng()%9)-4;\n            q={std::min(a,b),std::max(a,b),std::min(c,d),std::max(c,d),std::min(e,f),std::max(e,f)};\n\
    \        }\n        std::uint64_t n=0;\n        for(int x=-4;x<4;++x)for(int y=-4;y<4;++y)for(int\
    \ z=-4;z<4;++z)\n            for(auto b:p)if(b.xl<=x&&x<b.xr&&b.yl<=y&&y<b.yr&&b.zl<=z&&z<b.zr){++n;break;}\n\
    \        assert(box_union_volume(p)==n);\n    }\n    constexpr auto lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \    std::vector<AxisAlignedBox3> p{{lo,hi,0,1,0,1}};\n    assert(box_union_volume(p)==std::numeric_limits<std::uint64_t>::max());\n\
    \    p.push_back({0,1,1,2,0,1});\n    try{(void)box_union_volume(p);assert(false);}catch(const\
    \ std::overflow_error&){}\n}\n\nstatic std::vector<IntPoint> rectangle(int l,int\
    \ r,int b,int t){\n    return {{l,b},{r,b},{r,t},{l,t}};\n}\nstatic void boolean(std::mt19937&\
    \ rng){\n    constexpr int sz=16;\n    for(int z=0;z<3800;++z){\n        std::array<std::vector<std::vector<IntPoint>>,2>\
    \ p;\n        std::array<std::array<unsigned,sz*sz>,2> grid{};\n        for(int\
    \ n=0;n<2;++n){\n            const int k=rng()%12;\n            for(int i=0;i<k;++i){\n\
    \                int l=rng()%(sz-1),r=l+1+rng()%(sz-l),b=rng()%(sz-1),t=b+1+rng()%(sz-b);\n\
    \                auto q=rectangle(l,r,b,t);\n                if(rng()%2)std::reverse(q.begin(),q.end());\n\
    \                p[n].push_back(q);\n                for(int x=l;x<r;++x)for(int\
    \ y=b;y<t;++y)grid[n][y*sz+x]^=1;\n            }\n        }\n        for(auto\
    \ f:{OrthogonalBoolean::intersection,OrthogonalBoolean::combine,OrthogonalBoolean::difference,\n\
    \                    OrthogonalBoolean::reverse_difference,OrthogonalBoolean::symmetric_difference}){\n\
    \            auto got=orthogonal_polygon_boolean(p[0],p[1],f);\n            const\
    \ auto inside=[&](int y,int x){\n                if(x<0||y<0||x>=sz||y>=sz)return\
    \ false;\n                auto id=y*sz+x;auto u=static_cast<unsigned>(f);\n  \
    \              return bool((u>>(grid[0][id]+2*grid[1][id]))&1u);\n           \
    \ };\n            std::uint64_t area=0,per=0;\n            for(int y=0;y<sz;++y)for(int\
    \ x=0;x<sz;++x)if(inside(y,x)){\n                ++area;per+=!inside(y-1,x)+!inside(y+1,x)+!inside(y,x-1)+!inside(y,x+1);\n\
    \            }\n            I signed_area=0;\n            for(const auto& ring:got.contours){\n\
    \                auto prev=ring.back();\n                for(auto q:ring){signed_area+=prev.x*q.y-prev.y*q.x;prev=q;}\n\
    \            }\n            assert(got.area==area&&got.perimeter==per&&signed_area==I(2*area));\n\
    \        }\n    }\n    const std::vector<std::vector<IntPoint>> l{{{0,0},{8,0},{8,2},{2,2},{2,8},{0,8}}};\n\
    \    const std::vector<std::vector<IntPoint>> box{rectangle(1,5,1,5)};\n    auto\
    \ hit=orthogonal_polygon_boolean(l,box,OrthogonalBoolean::intersection);\n   \
    \ assert(hit.area==7&&hit.perimeter==16&&hit.contours.size()==1);\n    try{(void)orthogonal_polygon_boolean(l,box,OrthogonalBoolean::intersection,1);assert(false);}\n\
    \    catch(const std::length_error&){}\n}\nint main(){\n    std::mt19937 rng(343500);\n\
    \    frechet(rng);moving(rng);volume(rng);boolean(rng);\n}\n"
  dependsOn:
  - daily/geometry/BoxUnionVolume.hpp
  - daily/geometry/DiscreteFrechet.hpp
  - daily/geometry/IntegerGeometry.hpp
  - daily/geometry/MovingPointProximity.hpp
  - daily/geometry/PlanarProjection.hpp
  - daily/geometry/OrthogonalPolygonBoolean.hpp
  - daily/geometry/GridRegionBoundary.hpp
  isVerificationFile: false
  path: tests/daily_curve_and_box.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_curve_and_box.cpp
layout: document
redirect_from:
- /library/tests/daily_curve_and_box.cpp
- /library/tests/daily_curve_and_box.cpp.html
title: tests/daily_curve_and_box.cpp
---
