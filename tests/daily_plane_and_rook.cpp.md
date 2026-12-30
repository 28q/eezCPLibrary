---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  - icon: ':warning:'
    path: daily/geometry/GeometricMedian.hpp
    title: "\u5E73\u9762\u4E0A\u306E\u91CD\u307F\u4ED8\u304D\u5E7E\u4F55\u4E2D\u592E\
      \u5024"
  - icon: ':heavy_check_mark:'
    path: daily/geometry/IntegerGeometry.hpp
    title: "\u6574\u6570\u70B9\u30FB\u7DDA\u5206\u306E\u4F4D\u7F6E\u95A2\u4FC2"
  - icon: ':warning:'
    path: daily/geometry/ParallelogramCount.hpp
    title: "\u70B9\u96C6\u5408\u306E\u975E\u9000\u5316\u306A\u5E73\u884C\u56DB\u8FBA\
      \u5F62\u306E\u500B\u6570"
  - icon: ':warning:'
    path: daily/geometry/PlanarProjection.hpp
    title: "\u76F4\u7DDA\u30FB\u7DDA\u5206\u3078\u306E\u5C04\u5F71\u3068\u8DDD\u96E2"
  - icon: ':warning:'
    path: daily/geometry/PolylineSimplification.hpp
    title: "\u6298\u308C\u7DDA\u306E\u8A31\u5BB9\u8DDD\u96E2\u3064\u304D\u8FD1\u4F3C"
  - icon: ':warning:'
    path: daily/geometry/RectangleOverlapCount.hpp
    title: "\u8EF8\u5E73\u884C\u9577\u65B9\u5F62\u306E\u91CD\u306A\u308A\u7D44\u3068\
      \u9577\u65B9\u5F62\u3054\u3068\u306E\u76F8\u624B\u6570"
  - icon: ':warning:'
    path: daily/geometry/RookGridShortestPaths.hpp
    title: "\u969C\u5BB3\u7269\u4ED8\u304D\u683C\u5B50\u306E\u6C34\u5E73\u30FB\u5782\
      \u76F4\u76F4\u7DDA\u79FB\u52D5\u306E\u6700\u5C0F\u56DE\u6570"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/GeometricMedian.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/GeometricMedian.hpp.html\n\
    #line 2 \"daily/geometry/PlanarProjection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PlanarProjection.hpp.html\n\
    #include <algorithm>\n#include <complex>\n#include <stdexcept>\n\nnamespace eez::daily::planar\
    \ {\n\nusing Point = std::complex<long double>;\ninline long double dot(Point\
    \ a, Point b) {\n    return a.real() * b.real() + a.imag() * b.imag();\n}\ninline\
    \ long double cross(Point a, Point b) {\n    return a.real() * b.imag() - a.imag()\
    \ * b.real();\n}\ninline Point unit_vector(Point a) {\n    auto len = std::abs(a);\n\
    \    if (len == 0) throw std::invalid_argument(\"zero planar direction\");\n \
    \   return a / len;\n}\ninline Point project_line(Point p, Point a, Point b) {\n\
    \    const auto u = unit_vector(b - a);\n    return a + dot(p - a, u) * u;\n}\n\
    inline Point project_segment(Point p, Point a, Point b) {\n    const auto d =\
    \ b - a;\n    const auto len = std::abs(d);\n    if (len == 0) return a;\n   \
    \ const auto u = d / len;\n    const auto t = dot(p - a, u);\n    return t <=\
    \ 0 ? a : t >= len ? b : a + t * u;\n}\ninline Point reflect_line(Point p, Point\
    \ a, Point b) {\n    auto foot = project_line(p, a, b);\n    return foot + (foot\
    \ - p);\n}\ninline long double distance_line(Point p, Point a, Point b) {\n  \
    \  return std::abs(cross(unit_vector(b - a), p - a));\n}\ninline long double distance_segment(Point\
    \ p, Point a, Point b) {\n    return std::abs(p - project_segment(p, a, b));\n\
    }\n\n} // namespace eez::daily::planar\n#line 5 \"daily/geometry/GeometricMedian.hpp\"\
    \n#include <cmath>\n#include <cstddef>\n#include <limits>\n#include <span>\n#line\
    \ 10 \"daily/geometry/GeometricMedian.hpp\"\n\nnamespace eez::daily::planar {\n\
    \nstruct WeightedPlanarPoint { Point point; long double weight; };\nstruct GeometricMedianResult\
    \ {\n    Point point;\n    long double objective, gap_upper_estimate;\n    std::size_t\
    \ iterations;\n    bool converged;\n};\n\n// Modified Weiszfeld, with a subgradient\
    \ certificate on the input bounding box.\ninline GeometricMedianResult geometric_median(std::span<const\
    \ WeightedPlanarPoint> sites,\n                                              \
    \ long double abs_gap=1e-9L,\n                                               std::size_t\
    \ max_iterations=512) {\n    if(!std::isfinite(abs_gap)||abs_gap<0)throw std::invalid_argument(\"\
    invalid median tolerance\");\n    long double wmax=0;\n    for(auto [p,w]:sites){\n\
    \        constexpr auto limit=1e12L;\n        if(!(std::abs(p.real())<=limit&&std::abs(p.imag())<=limit&&0<=w&&w<=limit))\n\
    \            throw std::invalid_argument(\"invalid weighted planar point\");\n\
    \        wmax=std::max(wmax,w);\n    }\n    if(wmax==0)return {{},0,0,0,true};\n\
    \    long double lo_x=1e12L,lo_y=1e12L,hi_x=-1e12L,hi_y=-1e12L;\n    const auto\
    \ clamp=[&](Point q){\n        return Point(std::clamp(q.real(),lo_x,hi_x),std::clamp(q.imag(),lo_y,hi_y));\n\
    \    };\n    Point x{};\n    long double total=0;\n    for(auto [p,w]:sites)if(w>0){\n\
    \        const auto a=w/wmax;\n        total+=a;x+=p*a;\n        lo_x=std::min(lo_x,p.real());hi_x=std::max(hi_x,p.real());\n\
    \        lo_y=std::min(lo_y,p.imag());hi_y=std::max(hi_y,p.imag());\n    }\n \
    \   x=clamp(x/total);\n    for(std::size_t it=0;;++it){\n        Point g{};\n\
    \        long double value=0, at_x=0, min_distance=std::numeric_limits<long double>::infinity();\n\
    \        for(auto [p,w]:sites)if(w>0){\n            const auto a=w/wmax;\n   \
    \         auto v=x-p;auto d=std::abs(v);\n            if(d==0)at_x+=a;\n     \
    \       else{\n                min_distance=std::min(min_distance,d);\n      \
    \          g+=(v/d)*a;\n                value+=a*d;\n            }\n        }\n\
    \        const auto magnitude=std::abs(g);\n        const auto fraction=magnitude<=at_x?0.L:1-at_x/magnitude;\n\
    \        const auto s=g*fraction;\n        const auto dx=s.real()>=0?x.real()-lo_x:x.real()-hi_x;\n\
    \        const auto dy=s.imag()>=0?x.imag()-lo_y:x.imag()-hi_y;\n        const\
    \ auto gap=wmax*(s.real()*dx+s.imag()*dy);\n        GeometricMedianResult out{x,value*wmax,gap,it,gap<=abs_gap};\n\
    \        if(out.converged||it==max_iterations)return out;\n        long double\
    \ weight=0;\n        Point correction{};\n        for(auto [p,w]:sites)if(w>0){\n\
    \            auto v=p-x; auto d=std::abs(v);\n            if(d>0){\n         \
    \       auto a=(w/wmax)*(min_distance/d);\n                weight+=a;\n      \
    \          correction+=v*a;\n            }\n        }\n        if(weight==0)return\
    \ out;\n        auto next=clamp(x+(correction/weight)*fraction);\n        if(next==x)return\
    \ out;\n        x=next;\n    }\n}\n\n} // namespace eez::daily::planar\n#line\
    \ 2 \"daily/geometry/PolylineSimplification.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/PolylineSimplification.hpp.html\n\
    #line 8 \"daily/geometry/PolylineSimplification.hpp\"\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily::planar {\n\nstruct SimplifiedPolyline {\n\
    \    std::vector<std::size_t> indices;\n    long double deviation_bound=0;\n};\n\
    \n// Iterative Ramer\u2013Douglas\u2013Peucker with farthest-vertex splitting.\n\
    inline SimplifiedPolyline simplify_polyline(std::span<const Point> p,long double\
    \ tolerance) {\n    if(!std::isfinite(tolerance)||tolerance<0) throw std::invalid_argument(\"\
    invalid polyline tolerance\");\n    if(p.empty())return {};\n    SimplifiedPolyline\
    \ out{{0},0};\n    if(p.size()==1)return out;\n    std::vector<std::pair<std::size_t,std::size_t>>\
    \ todo{{0,p.size()-1}};\n    while(!todo.empty()){\n        auto [l,r]=todo.back();todo.pop_back();\n\
    \        auto pick=l;\n        long double m=0;\n        for(auto i=l+1;i<r;++i){\n\
    \            auto d=distance_segment(p[i],p[l],p[r]);\n            if(d>m){m=d;pick=i;}\n\
    \        }\n        if(m>tolerance){todo.emplace_back(pick,r);todo.emplace_back(l,pick);}\n\
    \        else{\n            out.indices.push_back(r);\n            if(m>out.deviation_bound)out.deviation_bound=m;\n\
    \        }\n    }\n    return out;\n}\n\n} // namespace eez::daily::planar\n#line\
    \ 2 \"daily/geometry/ParallelogramCount.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/ParallelogramCount.hpp.html\n\
    #line 2 \"daily/geometry/IntegerGeometry.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/IntegerGeometry.hpp.html\n\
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
    \n} // namespace eez::daily\n#line 8 \"daily/geometry/ParallelogramCount.hpp\"\
    \n#include <numeric>\n#line 11 \"daily/geometry/ParallelogramCount.hpp\"\n#include\
    \ <tuple>\n#line 13 \"daily/geometry/ParallelogramCount.hpp\"\n\nnamespace eez::daily\
    \ {\n\ninline std::uint64_t count_nondegenerate_parallelograms(std::span<const\
    \ IntPoint> points) {\n    using I=std::int64_t;\n    using U=std::uint64_t;\n\
    \    std::vector<IntPoint> p(points.begin(),points.end());\n    std::sort(p.begin(),p.end());\n\
    \    p.erase(std::unique(p.begin(),p.end()),p.end());\n    struct Diagonal { I\
    \ sx,sy,dx,dy; };\n    std::vector<Diagonal> d;\n    for(std::size_t i=0;i<p.size();++i)for(std::size_t\
    \ j=i+1;j<p.size();++j){\n        auto a=p[i],b=p[j];\n        auto x=b.x-a.x,y=b.y-a.y;\n\
    \        // Sorting the endpoints already makes (x,y) lexicographically positive.\n\
    \        auto g=std::gcd(x,y);\n        d.push_back({a.x+b.x,a.y+b.y,x/g,y/g});\n\
    \    }\n    std::sort(d.begin(),d.end(),[](auto a,auto b) {\n        return std::tie(a.sx,a.sy,a.dx,a.dy)<std::tie(b.sx,b.sy,b.dx,b.dy);\n\
    \    });\n    U ans=0;\n    for(std::size_t i=0,start=0,run=0;i<d.size();++i)\
    \ {\n        if(i==0||d[i].sx!=d[i-1].sx||d[i].sy!=d[i-1].sy)start=run=i;\n  \
    \      else if(d[i].dx!=d[i-1].dx||d[i].dy!=d[i-1].dy)run=i;\n        const U\
    \ add=run-start;\n        if(add>std::numeric_limits<U>::max()-ans)\n        \
    \    throw std::overflow_error(\"parallelogram count\");\n        ans+=add;\n\
    \    }\n    return ans;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/geometry/RectangleOverlapCount.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/RectangleOverlapCount.hpp.html\n\
    #line 2 \"daily/data-structure/FenwickTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/FenwickTree.hpp.html\n\
    #include <bit>\n#line 8 \"daily/data-structure/FenwickTree.hpp\"\n\nnamespace\
    \ eez::daily {\n\ntemplate<class T>\nclass FenwickTree {\n    std::vector<T> tree_;\n\
    \    static std::size_t lowbit(std::size_t n) { return n & (std::size_t(0) - n);\
    \ }\n\npublic:\n    using size_type = std::size_t;\n    explicit FenwickTree(size_type\
    \ n) : tree_(n, T{}) {}\n    explicit FenwickTree(std::vector<T> values) : tree_(std::move(values))\
    \ {\n        for (size_type i = 1; i <= size(); ++i) {\n            const auto\
    \ step = lowbit(i);\n            if (step <= size() - i) tree_[i + step - 1] +=\
    \ tree_[i - 1];\n        }\n    }\n    size_type size() const noexcept { return\
    \ tree_.size(); }\n    void add(size_type i, const T& value) {\n        if (i\
    \ >= size()) throw std::out_of_range(\"Fenwick index\");\n        for (++i;;)\
    \ {\n            tree_[i - 1] += value;\n            const auto step = lowbit(i);\n\
    \            if (step > size() - i) break;\n            i += step;\n        }\n\
    \    }\n    T prefix_sum(size_type r) const {\n        if (r > size()) throw std::out_of_range(\"\
    Fenwick prefix\");\n        T result{};\n        for (; r; r -= lowbit(r)) result\
    \ += tree_[r - 1];\n        return result;\n    }\n    T sum(size_type l, size_type\
    \ r) const {\n        if (l > r) throw std::out_of_range(\"Fenwick range\");\n\
    \        return prefix_sum(r) - prefix_sum(l);\n    }\n    T get(size_type i)\
    \ const {\n        if (i >= size()) throw std::out_of_range(\"Fenwick index\"\
    );\n        return sum(i, i + 1);\n    }\n    void set(size_type i, const T& value)\
    \ { add(i, value - get(i)); }\n\n    // First i with prefix_sum(i+1) >= target;\
    \ size() if none.\n    // Point values must all be nonnegative and prefix sums\
    \ must not overflow.\n    size_type lower_bound(const T& target) const {\n   \
    \     if (!(T{} < target)) return 0;\n        size_type i = 0;\n        T sum{};\n\
    \        for (auto step = std::bit_floor(size()); step; step >>= 1) {\n      \
    \      if (step > size() - i) continue;\n            T next = sum + tree_[i +\
    \ step - 1];\n            if (next < target) {\n                i += step;\n \
    \               sum = std::move(next);\n            }\n        }\n        return\
    \ i;\n    }\n};\n\ntemplate<class T>\nclass RangeFenwickTree {\n    static std::vector<T>\
    \ differences(const std::vector<T>& a, bool weighted) {\n        std::vector<T>\
    \ d = a;\n        for (std::size_t i = a.size(); i > 1; --i) d[i - 1] = a[i -\
    \ 1] - a[i - 2];\n        if (weighted)\n            for (std::size_t i = 0; i\
    \ < d.size(); ++i) d[i] = d[i] * T(i);\n        return d;\n    }\n    FenwickTree<T>\
    \ diff_, weighted_;\n    void endpoint(std::size_t i, const T& value) {\n    \
    \    if (i == size()) return;\n        diff_.add(i, value);\n        weighted_.add(i,\
    \ value * T(i));\n    }\n\npublic:\n    using size_type = std::size_t;\n    explicit\
    \ RangeFenwickTree(size_type n) : diff_(n), weighted_(n) {}\n    explicit RangeFenwickTree(const\
    \ std::vector<T>& a)\n        : diff_(differences(a, false)), weighted_(differences(a,\
    \ true)) {}\n    size_type size() const noexcept { return diff_.size(); }\n  \
    \  void add(size_type l, size_type r, const T& value) {\n        if (l > r ||\
    \ r > size()) throw std::out_of_range(\"RangeFenwick range\");\n        if (l\
    \ == r) return;\n        endpoint(l, value);\n        if (r != size()) endpoint(r,\
    \ T{} - value);\n    }\n    T prefix_sum(size_type r) const { return diff_.prefix_sum(r)\
    \ * T(r) - weighted_.prefix_sum(r); }\n    T sum(size_type l, size_type r) const\
    \ {\n        if (l > r) throw std::out_of_range(\"RangeFenwick range\");\n   \
    \     return prefix_sum(r) - prefix_sum(l);\n    }\n    T get(size_type i) const\
    \ {\n        if (i >= size()) throw std::out_of_range(\"RangeFenwick index\");\n\
    \        return sum(i, i + 1);\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 12 \"daily/geometry/RectangleOverlapCount.hpp\"\n\nnamespace eez::daily {\n\n\
    struct OverlapRectangle { std::int64_t xl,xr,yl,yr; };\nstruct RectangleOverlapCounts\
    \ {\n    std::uint64_t pairs;\n    std::vector<std::uint64_t> by_rectangle;\n\
    };\n\n// Half-open rectangles. Touching edges or vertices do not count.\ninline\
    \ RectangleOverlapCounts rectangle_overlap_count(std::span<const OverlapRectangle>\
    \ rectangles) {\n    using I=std::int64_t;\n    using U=std::uint64_t;\n    struct\
    \ Event { I x; bool open; std::size_t id; };\n    std::vector<I> ys;\n    std::vector<Event>\
    \ events;\n    for(std::size_t i=0;i<rectangles.size();++i){\n        auto [xl,xr,yl,yr]=rectangles[i];\n\
    \        if(xl>xr||yl>yr)throw std::invalid_argument(\"reversed rectangle bounds\"\
    );\n        if(xl==xr||yl==yr)continue;\n        ys.push_back(yl);ys.push_back(yr);\n\
    \        events.push_back({xl,true,i});events.push_back({xr,false,i});\n    }\n\
    \    std::sort(ys.begin(),ys.end());\n    ys.erase(std::unique(ys.begin(),ys.end()),ys.end());\n\
    \    std::sort(events.begin(),events.end(),[](auto a,auto b){\n        return\
    \ std::tie(a.x,a.open,a.id)<std::tie(b.x,b.open,b.id);\n    });\n    struct Counts\
    \ {\n        FenwickTree<U> lower,upper;\n        explicit Counts(std::size_t\
    \ n):lower(n),upper(n){}\n        void add(std::size_t l,std::size_t r,U change){lower.add(l,change);upper.add(r,change);}\n\
    \        U overlap(std::size_t l,std::size_t r)const{return lower.prefix_sum(r)-upper.prefix_sum(l+1);}\n\
    \    };\n    Counts active(ys.size()), seen(ys.size());\n    RectangleOverlapCounts\
    \ out{0,std::vector<U>(rectangles.size())};\n    std::vector<U> at_open(rectangles.size());\n\
    \    for(auto [x,open,id]:events){\n        (void)x;\n        const auto l=std::lower_bound(ys.begin(),ys.end(),rectangles[id].yl)-ys.begin();\n\
    \        const auto r=std::lower_bound(ys.begin(),ys.end(),rectangles[id].yr)-ys.begin();\n\
    \        if(open){\n            auto v=active.overlap(l,r);\n            if(v>std::numeric_limits<U>::max()-out.pairs)\n\
    \                throw std::overflow_error(\"rectangle overlap count\");\n   \
    \         out.pairs+=v;out.by_rectangle[id]=v;\n            active.add(l,r,1);seen.add(l,r,1);\n\
    \            at_open[id]=seen.overlap(l,r);\n        }else{\n            out.by_rectangle[id]+=seen.overlap(l,r)-at_open[id];\n\
    \            active.add(l,r,U(0)-1);\n        }\n    }\n    return out;\n}\n\n\
    } // namespace eez::daily\n#line 2 \"daily/geometry/RookGridShortestPaths.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/geometry/RookGridShortestPaths.hpp.html\n\
    #line 9 \"daily/geometry/RookGridShortestPaths.hpp\"\n\nnamespace eez::daily {\n\
    \nclass RookGridShortestPaths {\n    std::size_t h_,w_;\n    std::vector<std::int32_t>\
    \ dist_;\n    std::vector<std::size_t> parent_;\n    std::size_t cell(std::size_t\
    \ r,std::size_t c)const{\n        if(r>=h_||c>=w_)throw std::out_of_range(\"rook\
    \ grid cell\");\n        return r*w_+c;\n    }\npublic:\n    using Cell=std::pair<std::size_t,std::size_t>;\n\
    \n    // True cells are passable. A move traverses any positive unobstructed axial\
    \ distance.\n    RookGridShortestPaths(const std::vector<std::vector<bool>>& free,std::size_t\
    \ r,std::size_t c)\n        :h_(free.size()),w_(free.empty()?0:free.front().size()){\n\
    \        if(!h_||!w_||h_>static_cast<std::size_t>(std::numeric_limits<std::int32_t>::max())/w_)\n\
    \            throw std::invalid_argument(\"invalid rook grid dimensions\");\n\
    \        for(const auto& row:free)if(row.size()!=w_)throw std::invalid_argument(\"\
    ragged rook grid\");\n        const auto start=cell(r,c);\n        if(!free[r][c])throw\
    \ std::invalid_argument(\"blocked rook grid source\");\n        const auto n=h_*w_;\n\
    \        dist_.assign(n,-1);parent_.assign(n,n);\n        struct Run{std::size_t\
    \ lo,hi;};\n        std::vector<Run> rows(n),cols(n);\n        std::vector<std::size_t>\
    \ row_next(n+1),col_next(n+1);\n        row_next[n]=col_next[n]=n;\n        for(std::size_t\
    \ i=0;i<h_;++i)for(std::size_t lo=0;lo<w_;){\n            if(!free[i][lo]){++lo;continue;}\n\
    \            auto hi=lo+1;\n            while(hi<w_&&free[i][hi])++hi;\n     \
    \       for(auto j=lo;j<hi;++j)rows[i*w_+j]={i*w_+lo,i*w_+hi};\n            lo=hi;\n\
    \        }\n        for(std::size_t j=0;j<w_;++j)for(std::size_t lo=0;lo<h_;){\n\
    \            if(!free[lo][j]){++lo;continue;}\n            auto hi=lo+1;\n   \
    \         while(hi<h_&&free[hi][j])++hi;\n            for(auto i=lo;i<hi;++i)cols[j*h_+i]={j*h_+lo,j*h_+hi};\n\
    \            lo=hi;\n        }\n        for(auto i=n;i-->0;){\n            row_next[i]=free[i/w_][i%w_]?i:row_next[i+1];\n\
    \            col_next[i]=free[i%h_][i/h_]?i:col_next[i+1];\n        }\n      \
    \  const auto find=[](auto& next,std::size_t x){\n            while(next[x]!=x){next[x]=next[next[x]];x=next[x];}\n\
    \            return x;\n        };\n        std::vector<std::size_t> q;\n    \
    \    const auto discover=[&](auto p,auto before,std::int32_t d){\n           \
    \ const auto t=(p%w_)*h_+p/w_;\n            row_next[p]=find(row_next,p+1);\n\
    \            col_next[t]=find(col_next,t+1);\n            dist_[p]=d;parent_[p]=before;q.push_back(p);\n\
    \        };\n        discover(start,n,0);\n        for(std::size_t a=0;a<q.size();++a){\n\
    \            auto p=q[a], t=(p%w_)*h_+p/w_;\n            auto [l,rh]=rows[p];\n\
    \            for(auto v=find(row_next,l);v<rh;v=find(row_next,v))discover(v,p,dist_[p]+1);\n\
    \            auto [u,ch]=cols[t];\n            for(auto v=find(col_next,u);v<ch;v=find(col_next,v))\n\
    \                discover((v%h_)*w_+v/h_,p,dist_[p]+1);\n        }\n    }\n\n\
    \    std::int32_t distance(std::size_t r,std::size_t c)const{return dist_[cell(r,c)];}\n\
    \    std::vector<Cell> path(std::size_t r,std::size_t c)const{\n        auto p=cell(r,c);\n\
    \        if(dist_[p]<0)return {};\n        std::vector<Cell> ans;\n        for(;p!=parent_.size();p=parent_[p])ans.emplace_back(p/w_,p%w_);\n\
    \        return {ans.rbegin(),ans.rend()};\n    }\n};\n\n} // namespace eez::daily\n\
    #line 7 \"tests/daily_plane_and_rook.cpp\"\n#include <cassert>\n#line 11 \"tests/daily_plane_and_rook.cpp\"\
    \n#include <random>\n#line 13 \"tests/daily_plane_and_rook.cpp\"\n\nusing namespace\
    \ eez::daily;\nusing namespace eez::daily::planar;\n\nstatic bool near(long double\
    \ x,long double y,long double eps=1e-10L) {\n    return std::abs(x-y)<=eps*std::max({1.L,std::abs(x),std::abs(y)});\n\
    }\n\nstatic long double segment_distance_independent(Point q,Point a,Point b){\n\
    \    auto x=b.real()-a.real(), y=b.imag()-a.imag();\n    auto u=q.real()-a.real(),\
    \ v=q.imag()-a.imag();\n    auto proj=x*u+y*v, d2=x*x+y*y;\n    if(proj<=0)return\
    \ std::hypot(u,v);\n    if(proj>=d2)return std::hypot(u-x,v-y);\n    return std::abs(x*v-y*u)/std::sqrt(d2);\n\
    }\nstatic void polyline(std::mt19937& rng){\n    for(int z=0;z<3600;++z){\n  \
    \      std::vector<Point> p(rng()%100);\n        for(auto& q:p)q=Point(static_cast<int>(rng()%91)-45,static_cast<int>(rng()%91)-45);\n\
    \        auto tol=(rng()%301)/4.L;\n        auto r=simplify_polyline(p,tol);\n\
    \        if(p.empty()){assert(r.indices.empty());continue;}\n        assert(r.indices.front()==0&&r.indices.back()==p.size()-1);\n\
    \        long double e=0;\n        for(std::size_t j=1;j<r.indices.size();++j){\n\
    \            auto l=r.indices[j-1],h=r.indices[j];\n            assert(l<h);\n\
    \            for(auto i=l+1;i<h;++i)e=std::max(e,segment_distance_independent(p[i],p[l],p[h]));\n\
    \        }\n        assert(e<=tol+1e-10L&&near(e,r.deviation_bound));\n    }\n\
    \    std::vector<Point> zig{{0,0},{1,2},{2,0},{3,2},{4,0}};\n    assert(simplify_polyline(zig,0).indices.size()==5);\n\
    \    assert(simplify_polyline(zig,2).indices.size()==2);\n}\n\nstatic long double\
    \ objective(const std::vector<WeightedPlanarPoint>& a,Point q){\n    long double\
    \ r=0;\n    for(auto [p,w]:a)r+=w*std::abs(p-q);\n    return r;\n}\nstatic void\
    \ median(std::mt19937& rng){\n    for(int z=0;z<2000;++z){\n        std::vector<WeightedPlanarPoint>\
    \ p(1+rng()%19);\n        for(auto& x:p)x={Point(static_cast<int>(rng()%51)-25,0),static_cast<int>(rng()%20)+0.L};\n\
    \        auto r=geometric_median(p,1e-7L,160);\n        auto best=objective(p,p.front().point);\n\
    \        for(auto x:p)best=std::min(best,objective(p,x.point));\n        assert(near(objective(p,r.point),r.objective));\n\
    \        assert(r.objective>=best-1e-10L && r.objective-best<=r.gap_upper_estimate+1e-8L);\n\
    \        if(r.converged)assert(r.objective-best<1.001e-7L);\n    }\n    for(int\
    \ z=0;z<90;++z){\n        std::vector<WeightedPlanarPoint> p(5+rng()%9);\n   \
    \     for(auto& x:p)x={Point(static_cast<int>(rng()%51)-25,static_cast<int>(rng()%51)-25),\n\
    \                         static_cast<int>(rng()%9)+1.L};\n        const auto\
    \ y_at=[&](long double x){\n            long double lo=-25,hi=25;\n          \
    \  for(int i=0;i<72;++i){\n                auto a=(2*lo+hi)/3,b=(lo+2*hi)/3;\n\
    \                if(objective(p,{x,a})<objective(p,{x,b}))hi=b;else lo=a;\n  \
    \          }\n            return objective(p,{x,(lo+hi)/2});\n        };\n   \
    \     long double lo=-25,hi=25;\n        for(int i=0;i<72;++i){\n            auto\
    \ a=(2*lo+hi)/3,b=(lo+2*hi)/3;\n            if(y_at(a)<y_at(b))hi=b;else lo=a;\n\
    \        }\n        auto best=y_at((lo+hi)/2);\n        auto r=geometric_median(p,1e-8L,512);\n\
    \        assert(r.objective>=best-1e-8L && r.objective-best<=r.gap_upper_estimate+1e-8L);\n\
    \    }\n    // Weighted center at a sampled site, plus a zero budget proof of\
    \ nonconvergence.\n    auto r=geometric_median(std::vector<WeightedPlanarPoint>{{{0,0},9},{{5,0},1},{{0,3},2}},1e-7L,512);\n\
    \    assert(std::abs(r.point)<1e-7L && near(r.objective,11,1e-8L));\n    auto\
    \ init=geometric_median(std::vector<WeightedPlanarPoint>{{{0,0},2},{{8,0},1}},1e-15L,0);\n\
    \    assert(!init.converged && init.iterations==0);\n}\n\nstatic void parallelograms(std::mt19937&\
    \ rng){\n    for(int z=0;z<3300;++z){\n        std::vector<IntPoint> p(rng()%18);\n\
    \        for(auto& q:p)q={static_cast<int>(rng()%9)-4,static_cast<int>(rng()%9)-4};\n\
    \        auto dedup=p;\n        std::sort(dedup.begin(),dedup.end());\n      \
    \  dedup.erase(std::unique(dedup.begin(),dedup.end()),dedup.end());\n        auto\
    \ has_shape=[](IntPoint a,IntPoint b,IntPoint c,IntPoint d){\n            return\
    \ a.x+c.x==b.x+d.x&&a.y+c.y==b.y+d.y&&cross(a,b,d)!=0;\n        };\n        std::uint64_t\
    \ ref=0;\n        const auto n=dedup.size();\n        for(std::size_t i=0;i<n;++i)for(std::size_t\
    \ j=i+1;j<n;++j)\n            for(std::size_t k=j+1;k<n;++k)for(std::size_t l=k+1;l<n;++l){\n\
    \                auto a=dedup[i],b=dedup[j],c=dedup[k],d=dedup[l];\n         \
    \       ref+=has_shape(a,b,c,d)||has_shape(a,c,b,d)||has_shape(a,b,d,c);\n   \
    \         }\n        assert(count_nondegenerate_parallelograms(p)==ref);\n   \
    \ }\n    const std::vector<IntPoint> wide={{-1'000'000'000,-1'000'000'000},{-1'000'000'000,1'000'000'000},\n\
    \      {1'000'000'000,-1'000'000'000},{1'000'000'000,1'000'000'000}};\n    assert(count_nondegenerate_parallelograms(wide)==1);\n\
    }\nstatic void overlaps(std::mt19937& rng){\n    constexpr auto lo=std::numeric_limits<std::int64_t>::min(),\
    \ hi=std::numeric_limits<std::int64_t>::max();\n    for(int z=0;z<5400;++z){\n\
    \        std::vector<OverlapRectangle> p(rng()%58);\n        const auto coord=[&]()->std::int64_t{\n\
    \            auto t=rng()%29;\n            if(t==0)return lo;\n            if(t==1)return\
    \ hi;\n            return static_cast<int>(t)/2-7;\n        };\n        for(auto&\
    \ v:p){\n            auto x=coord(),y=coord(),u=coord(),w=coord();\n         \
    \   v={std::min(x,u),std::max(x,u),std::min(y,w),std::max(y,w)};\n        }\n\
    \        std::uint64_t total=0;\n        std::vector<std::uint64_t> deg(p.size());\n\
    \        for(std::size_t i=0;i<p.size();++i)for(std::size_t j=i+1;j<p.size();++j){\n\
    \            auto a=p[i],b=p[j];\n            if(std::max(a.xl,b.xl)<std::min(a.xr,b.xr)&&std::max(a.yl,b.yl)<std::min(a.yr,b.yr)){\n\
    \                ++total;++deg[i];++deg[j];\n            }\n        }\n      \
    \  auto ref=rectangle_overlap_count(p);\n        assert(ref.pairs==total&&ref.by_rectangle==deg);\n\
    \    }\n    std::vector<OverlapRectangle> many(140'000,{lo,hi,lo,hi});\n    auto\
    \ q=rectangle_overlap_count(many);\n    assert(q.pairs==UINT64_C(140000)*139999/2\
    \ && q.by_rectangle.front()==139'999 &&\n           q.by_rectangle.back()==139'999);\n\
    }\n\nstatic void rook(std::mt19937& rng){\n    for(int z=0;z<3700;++z){\n    \
    \    int h=1+rng()%9,w=1+rng()%9,sr=rng()%h,sc=rng()%w;\n        std::vector<std::vector<bool>>\
    \ free(h,std::vector<bool>(w));\n        auto obstacle=rng()%6;\n        for(int\
    \ r=0;r<h;++r)for(int c=0;c<w;++c)free[r][c]=rng()%7>=obstacle;\n        free[sr][sc]=true;\n\
    \        RookGridShortestPaths d(free,sr,sc);\n        std::vector<int> expect(h*w,-1),q{sr*w+sc};\n\
    \        expect[q[0]]=0;\n        for(std::size_t i=0;i<q.size();++i){\n     \
    \       int u=q[i],r=u/w,c=u%w;\n            for(auto [dr,dc]:{std::pair{1,0},std::pair{-1,0},std::pair{0,1},std::pair{0,-1}}){\n\
    \                for(int x=r+dr,y=c+dc;0<=x&&x<h&&0<=y&&y<w&&free[x][y];x+=dr,y+=dc){\n\
    \                    auto v=x*w+y;\n                    if(expect[v]<0){expect[v]=expect[u]+1;q.push_back(v);}\n\
    \                }\n            }\n        }\n        for(int r=0;r<h;++r)for(int\
    \ c=0;c<w;++c){\n            auto path=d.path(r,c);\n            auto e=expect[r*w+c];\n\
    \            assert(d.distance(r,c)==e);\n            if(e<0){assert(path.empty());continue;}\n\
    \            assert(path.size()==std::size_t(e+1));\n            assert((path.front()==RookGridShortestPaths::Cell(sr,sc)));\n\
    \            assert((path.back()==RookGridShortestPaths::Cell(r,c)));\n      \
    \      for(std::size_t i=1;i<path.size();++i){\n                auto [x,y]=path[i-1];auto\
    \ [u,v]=path[i];\n                assert((x==u)!=(y==v));\n                if(x==u)for(auto\
    \ j=std::min(y,v);j<=std::max(y,v);++j)assert(free[x][j]);\n                else\
    \ for(auto j=std::min(x,u);j<=std::max(x,u);++j)assert(free[j][y]);\n        \
    \    }\n        }\n    }\n    const std::vector<std::vector<bool>> free(650,std::vector<bool>(750,true));\n\
    \    RookGridShortestPaths d(free,0,0);\n    assert(d.distance(0,740)==1 && d.distance(630,0)==1\
    \ && d.distance(650-1,750-1)==2);\n}\nint main(){\n    std::mt19937 rng(242641);\n\
    \    polyline(rng);median(rng);parallelograms(rng);overlaps(rng);rook(rng);\n\
    }\n"
  code: "#include \"../daily/geometry/GeometricMedian.hpp\"\n#include \"../daily/geometry/PolylineSimplification.hpp\"\
    \n#include \"../daily/geometry/ParallelogramCount.hpp\"\n#include \"../daily/geometry/RectangleOverlapCount.hpp\"\
    \n#include \"../daily/geometry/RookGridShortestPaths.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cmath>\n#include <cstdint>\n#include <limits>\n\
    #include <random>\n#include <vector>\n\nusing namespace eez::daily;\nusing namespace\
    \ eez::daily::planar;\n\nstatic bool near(long double x,long double y,long double\
    \ eps=1e-10L) {\n    return std::abs(x-y)<=eps*std::max({1.L,std::abs(x),std::abs(y)});\n\
    }\n\nstatic long double segment_distance_independent(Point q,Point a,Point b){\n\
    \    auto x=b.real()-a.real(), y=b.imag()-a.imag();\n    auto u=q.real()-a.real(),\
    \ v=q.imag()-a.imag();\n    auto proj=x*u+y*v, d2=x*x+y*y;\n    if(proj<=0)return\
    \ std::hypot(u,v);\n    if(proj>=d2)return std::hypot(u-x,v-y);\n    return std::abs(x*v-y*u)/std::sqrt(d2);\n\
    }\nstatic void polyline(std::mt19937& rng){\n    for(int z=0;z<3600;++z){\n  \
    \      std::vector<Point> p(rng()%100);\n        for(auto& q:p)q=Point(static_cast<int>(rng()%91)-45,static_cast<int>(rng()%91)-45);\n\
    \        auto tol=(rng()%301)/4.L;\n        auto r=simplify_polyline(p,tol);\n\
    \        if(p.empty()){assert(r.indices.empty());continue;}\n        assert(r.indices.front()==0&&r.indices.back()==p.size()-1);\n\
    \        long double e=0;\n        for(std::size_t j=1;j<r.indices.size();++j){\n\
    \            auto l=r.indices[j-1],h=r.indices[j];\n            assert(l<h);\n\
    \            for(auto i=l+1;i<h;++i)e=std::max(e,segment_distance_independent(p[i],p[l],p[h]));\n\
    \        }\n        assert(e<=tol+1e-10L&&near(e,r.deviation_bound));\n    }\n\
    \    std::vector<Point> zig{{0,0},{1,2},{2,0},{3,2},{4,0}};\n    assert(simplify_polyline(zig,0).indices.size()==5);\n\
    \    assert(simplify_polyline(zig,2).indices.size()==2);\n}\n\nstatic long double\
    \ objective(const std::vector<WeightedPlanarPoint>& a,Point q){\n    long double\
    \ r=0;\n    for(auto [p,w]:a)r+=w*std::abs(p-q);\n    return r;\n}\nstatic void\
    \ median(std::mt19937& rng){\n    for(int z=0;z<2000;++z){\n        std::vector<WeightedPlanarPoint>\
    \ p(1+rng()%19);\n        for(auto& x:p)x={Point(static_cast<int>(rng()%51)-25,0),static_cast<int>(rng()%20)+0.L};\n\
    \        auto r=geometric_median(p,1e-7L,160);\n        auto best=objective(p,p.front().point);\n\
    \        for(auto x:p)best=std::min(best,objective(p,x.point));\n        assert(near(objective(p,r.point),r.objective));\n\
    \        assert(r.objective>=best-1e-10L && r.objective-best<=r.gap_upper_estimate+1e-8L);\n\
    \        if(r.converged)assert(r.objective-best<1.001e-7L);\n    }\n    for(int\
    \ z=0;z<90;++z){\n        std::vector<WeightedPlanarPoint> p(5+rng()%9);\n   \
    \     for(auto& x:p)x={Point(static_cast<int>(rng()%51)-25,static_cast<int>(rng()%51)-25),\n\
    \                         static_cast<int>(rng()%9)+1.L};\n        const auto\
    \ y_at=[&](long double x){\n            long double lo=-25,hi=25;\n          \
    \  for(int i=0;i<72;++i){\n                auto a=(2*lo+hi)/3,b=(lo+2*hi)/3;\n\
    \                if(objective(p,{x,a})<objective(p,{x,b}))hi=b;else lo=a;\n  \
    \          }\n            return objective(p,{x,(lo+hi)/2});\n        };\n   \
    \     long double lo=-25,hi=25;\n        for(int i=0;i<72;++i){\n            auto\
    \ a=(2*lo+hi)/3,b=(lo+2*hi)/3;\n            if(y_at(a)<y_at(b))hi=b;else lo=a;\n\
    \        }\n        auto best=y_at((lo+hi)/2);\n        auto r=geometric_median(p,1e-8L,512);\n\
    \        assert(r.objective>=best-1e-8L && r.objective-best<=r.gap_upper_estimate+1e-8L);\n\
    \    }\n    // Weighted center at a sampled site, plus a zero budget proof of\
    \ nonconvergence.\n    auto r=geometric_median(std::vector<WeightedPlanarPoint>{{{0,0},9},{{5,0},1},{{0,3},2}},1e-7L,512);\n\
    \    assert(std::abs(r.point)<1e-7L && near(r.objective,11,1e-8L));\n    auto\
    \ init=geometric_median(std::vector<WeightedPlanarPoint>{{{0,0},2},{{8,0},1}},1e-15L,0);\n\
    \    assert(!init.converged && init.iterations==0);\n}\n\nstatic void parallelograms(std::mt19937&\
    \ rng){\n    for(int z=0;z<3300;++z){\n        std::vector<IntPoint> p(rng()%18);\n\
    \        for(auto& q:p)q={static_cast<int>(rng()%9)-4,static_cast<int>(rng()%9)-4};\n\
    \        auto dedup=p;\n        std::sort(dedup.begin(),dedup.end());\n      \
    \  dedup.erase(std::unique(dedup.begin(),dedup.end()),dedup.end());\n        auto\
    \ has_shape=[](IntPoint a,IntPoint b,IntPoint c,IntPoint d){\n            return\
    \ a.x+c.x==b.x+d.x&&a.y+c.y==b.y+d.y&&cross(a,b,d)!=0;\n        };\n        std::uint64_t\
    \ ref=0;\n        const auto n=dedup.size();\n        for(std::size_t i=0;i<n;++i)for(std::size_t\
    \ j=i+1;j<n;++j)\n            for(std::size_t k=j+1;k<n;++k)for(std::size_t l=k+1;l<n;++l){\n\
    \                auto a=dedup[i],b=dedup[j],c=dedup[k],d=dedup[l];\n         \
    \       ref+=has_shape(a,b,c,d)||has_shape(a,c,b,d)||has_shape(a,b,d,c);\n   \
    \         }\n        assert(count_nondegenerate_parallelograms(p)==ref);\n   \
    \ }\n    const std::vector<IntPoint> wide={{-1'000'000'000,-1'000'000'000},{-1'000'000'000,1'000'000'000},\n\
    \      {1'000'000'000,-1'000'000'000},{1'000'000'000,1'000'000'000}};\n    assert(count_nondegenerate_parallelograms(wide)==1);\n\
    }\nstatic void overlaps(std::mt19937& rng){\n    constexpr auto lo=std::numeric_limits<std::int64_t>::min(),\
    \ hi=std::numeric_limits<std::int64_t>::max();\n    for(int z=0;z<5400;++z){\n\
    \        std::vector<OverlapRectangle> p(rng()%58);\n        const auto coord=[&]()->std::int64_t{\n\
    \            auto t=rng()%29;\n            if(t==0)return lo;\n            if(t==1)return\
    \ hi;\n            return static_cast<int>(t)/2-7;\n        };\n        for(auto&\
    \ v:p){\n            auto x=coord(),y=coord(),u=coord(),w=coord();\n         \
    \   v={std::min(x,u),std::max(x,u),std::min(y,w),std::max(y,w)};\n        }\n\
    \        std::uint64_t total=0;\n        std::vector<std::uint64_t> deg(p.size());\n\
    \        for(std::size_t i=0;i<p.size();++i)for(std::size_t j=i+1;j<p.size();++j){\n\
    \            auto a=p[i],b=p[j];\n            if(std::max(a.xl,b.xl)<std::min(a.xr,b.xr)&&std::max(a.yl,b.yl)<std::min(a.yr,b.yr)){\n\
    \                ++total;++deg[i];++deg[j];\n            }\n        }\n      \
    \  auto ref=rectangle_overlap_count(p);\n        assert(ref.pairs==total&&ref.by_rectangle==deg);\n\
    \    }\n    std::vector<OverlapRectangle> many(140'000,{lo,hi,lo,hi});\n    auto\
    \ q=rectangle_overlap_count(many);\n    assert(q.pairs==UINT64_C(140000)*139999/2\
    \ && q.by_rectangle.front()==139'999 &&\n           q.by_rectangle.back()==139'999);\n\
    }\n\nstatic void rook(std::mt19937& rng){\n    for(int z=0;z<3700;++z){\n    \
    \    int h=1+rng()%9,w=1+rng()%9,sr=rng()%h,sc=rng()%w;\n        std::vector<std::vector<bool>>\
    \ free(h,std::vector<bool>(w));\n        auto obstacle=rng()%6;\n        for(int\
    \ r=0;r<h;++r)for(int c=0;c<w;++c)free[r][c]=rng()%7>=obstacle;\n        free[sr][sc]=true;\n\
    \        RookGridShortestPaths d(free,sr,sc);\n        std::vector<int> expect(h*w,-1),q{sr*w+sc};\n\
    \        expect[q[0]]=0;\n        for(std::size_t i=0;i<q.size();++i){\n     \
    \       int u=q[i],r=u/w,c=u%w;\n            for(auto [dr,dc]:{std::pair{1,0},std::pair{-1,0},std::pair{0,1},std::pair{0,-1}}){\n\
    \                for(int x=r+dr,y=c+dc;0<=x&&x<h&&0<=y&&y<w&&free[x][y];x+=dr,y+=dc){\n\
    \                    auto v=x*w+y;\n                    if(expect[v]<0){expect[v]=expect[u]+1;q.push_back(v);}\n\
    \                }\n            }\n        }\n        for(int r=0;r<h;++r)for(int\
    \ c=0;c<w;++c){\n            auto path=d.path(r,c);\n            auto e=expect[r*w+c];\n\
    \            assert(d.distance(r,c)==e);\n            if(e<0){assert(path.empty());continue;}\n\
    \            assert(path.size()==std::size_t(e+1));\n            assert((path.front()==RookGridShortestPaths::Cell(sr,sc)));\n\
    \            assert((path.back()==RookGridShortestPaths::Cell(r,c)));\n      \
    \      for(std::size_t i=1;i<path.size();++i){\n                auto [x,y]=path[i-1];auto\
    \ [u,v]=path[i];\n                assert((x==u)!=(y==v));\n                if(x==u)for(auto\
    \ j=std::min(y,v);j<=std::max(y,v);++j)assert(free[x][j]);\n                else\
    \ for(auto j=std::min(x,u);j<=std::max(x,u);++j)assert(free[j][y]);\n        \
    \    }\n        }\n    }\n    const std::vector<std::vector<bool>> free(650,std::vector<bool>(750,true));\n\
    \    RookGridShortestPaths d(free,0,0);\n    assert(d.distance(0,740)==1 && d.distance(630,0)==1\
    \ && d.distance(650-1,750-1)==2);\n}\nint main(){\n    std::mt19937 rng(242641);\n\
    \    polyline(rng);median(rng);parallelograms(rng);overlaps(rng);rook(rng);\n\
    }\n"
  dependsOn:
  - daily/geometry/GeometricMedian.hpp
  - daily/geometry/PlanarProjection.hpp
  - daily/geometry/PolylineSimplification.hpp
  - daily/geometry/ParallelogramCount.hpp
  - daily/geometry/IntegerGeometry.hpp
  - daily/geometry/RectangleOverlapCount.hpp
  - daily/data-structure/FenwickTree.hpp
  - daily/geometry/RookGridShortestPaths.hpp
  isVerificationFile: false
  path: tests/daily_plane_and_rook.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_plane_and_rook.cpp
layout: document
redirect_from:
- /library/tests/daily_plane_and_rook.cpp
- /library/tests/daily_plane_and_rook.cpp.html
title: tests/daily_plane_and_rook.cpp
---
