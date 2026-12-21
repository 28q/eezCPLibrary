---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/DiskRangeAddPoints.hpp
    title: "\u56FA\u5B9A\u70B9\u96C6\u5408\u3078\u306E\u5186\u677F\u4E00\u62EC\u52A0\
      \u7B97"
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
  bundledCode: "#line 2 \"daily/geometry/DiskRangeAddPoints.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/DiskRangeAddPoints.hpp.html\n\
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
    #line 5 \"daily/geometry/DiskRangeAddPoints.hpp\"\n#include <cstddef>\n#line 7\
    \ \"daily/geometry/DiskRangeAddPoints.hpp\"\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// T with Op\
    \ and identity is a commutative monoid.\ntemplate<class T, class Op>\nclass DiskRangeAddPoints\
    \ {\n    using I = std::int64_t;\n    struct Box {\n        IntPoint lo, hi;\n\
    \        I near2(IntPoint p) const {\n            return squared_distance(p,{std::clamp(p.x,lo.x,hi.x),std::clamp(p.y,lo.y,hi.y)});\n\
    \        }\n        I far2(IntPoint p) const {\n            const I x = std::max(hi.x-p.x,p.x-lo.x),\
    \ y = std::max(hi.y-p.y,p.y-lo.y);\n            return x*x + y*y;\n        }\n\
    \        Box merge(Box b) const {\n            return { {std::min(lo.x,b.lo.x),std::min(lo.y,b.lo.y)},\n\
    \                     {std::max(hi.x,b.hi.x),std::max(hi.y,b.hi.y)} };\n     \
    \   }\n    };\n    struct Node { Box box; T lazy; };\n    struct Entry { IntPoint\
    \ p; std::size_t id; };\n    T identity_;\n    Op op_;\n    std::vector<Node>\
    \ nodes_;\n    std::vector<std::size_t> perm_, inverse_;\n\n    static void validate(IntPoint\
    \ p) {\n        constexpr I bound = 1000000000;\n        if (p.x < -bound || p.x\
    \ > bound || p.y < -bound || p.y > bound)\n            throw std::out_of_range(\"\
    disk coverage coordinate out of range\");\n    }\n    void build(std::vector<Entry>&\
    \ a,std::size_t l,std::size_t r,bool axis) {\n        const auto v=nodes_.size();\n\
    \        nodes_.push_back({ {a[l].p,a[l].p},identity_ });\n        if (r-l==1)\
    \ { perm_[l]=a[l].id; inverse_[a[l].id]=l; return; }\n        const auto m=l+(r-l)/2;\n\
    \        std::nth_element(a.begin()+l,a.begin()+m,a.begin()+r,[axis](Entry x,Entry\
    \ y) {\n            auto u=axis?x.p.y:x.p.x, w=axis?y.p.y:y.p.x;\n           \
    \ return u!=w?u<w:x.id<y.id;\n        });\n        build(a,l,m,!axis);\n     \
    \   build(a,m,r,!axis);\n        nodes_[v].box=nodes_[v+1].box.merge(nodes_[v+2*(m-l)].box);\n\
    \    }\n    void update(std::size_t v,std::size_t l,std::size_t r,IntPoint p,I\
    \ radius2,const T& weight) {\n        auto& node=nodes_[v];\n        if (node.box.near2(p)>radius2)\
    \ return;\n        if (node.box.far2(p)<=radius2) { node.lazy=op_(node.lazy,weight);\
    \ return; }\n        // Singleton boxes have equal near2 and far2, so split only\
    \ nonleaves.\n        const auto m=l+(r-l)/2;\n        update(v+1,l,m,p,radius2,weight);\n\
    \        update(v+2*(m-l),m,r,p,radius2,weight);\n    }\n    void collect(std::size_t\
    \ v,std::size_t l,std::size_t r,const T& up,std::vector<T>& out) const {\n   \
    \     const T acc=op_(up,nodes_[v].lazy);\n        if (r-l==1) { out[perm_[l]]=acc;\
    \ return; }\n        const auto m=l+(r-l)/2;\n        collect(v+1,l,m,acc,out);\n\
    \        collect(v+2*(m-l),m,r,acc,out);\n    }\npublic:\n    DiskRangeAddPoints(std::span<const\
    \ IntPoint> points,T identity,Op op)\n        : identity_(std::move(identity)),op_(std::move(op))\
    \ {\n        const auto n=points.size();\n        if (n>nodes_.max_size()/2) throw\
    \ std::length_error(\"too many disk coverage points\");\n        std::vector<Entry>\
    \ a;\n        a.reserve(n);\n        for (std::size_t i=0;i<n;++i) {\n       \
    \     validate(points[i]);\n            a.push_back({points[i],i});\n        }\n\
    \        perm_.resize(n);\n        inverse_.resize(n);\n        if (n) {\n   \
    \         nodes_.reserve(2*n-1);\n            build(a,0,n,false);\n        }\n\
    \    }\n    std::size_t size() const { return perm_.size(); }\n    // radius_squared\
    \ is already squared; valid range is [0, INT64_MAX].\n    void add_disk(IntPoint\
    \ center,I radius_squared,const T& weight) {\n        validate(center);\n    \
    \    if (radius_squared<0) throw std::invalid_argument(\"negative squared radius\"\
    );\n        if (size()) update(0,0,size(),center,radius_squared,weight);\n   \
    \ }\n    T value(std::size_t id) const {\n        auto i=inverse_.at(id);\n  \
    \      std::size_t l=0,r=size(),v=0;\n        T acc=identity_;\n        for (;;)\
    \ {\n            acc=op_(acc,nodes_[v].lazy);\n            if (r-l==1) return\
    \ acc;\n            const auto m=l+(r-l)/2;\n            if (i<m) { ++v; r=m;\
    \ }\n            else { v+=2*(m-l); l=m; }\n        }\n    }\n    std::vector<T>\
    \ values() const {\n        std::vector<T> out(size(),identity_);\n        if\
    \ (size()) collect(0,0,size(),identity_,out);\n        return out;\n    }\n};\n\
    \n} // namespace eez::daily\n#line 2 \"tests/daily_disk_range_add_points.cpp\"\
    \n#include <cassert>\n#include <functional>\n#include <limits>\n#include <random>\n\
    #line 7 \"tests/daily_disk_range_add_points.cpp\"\nusing namespace eez::daily;\n\
    using I=std::int64_t;\n\nint main() {\n    std::mt19937 rng(3885);\n    for (int\
    \ t=0;t<2800;++t) {\n        std::vector<IntPoint> points(rng()%85);\n       \
    \ for (auto& p:points) p={int(rng()%23)-11,int(rng()%23)-11};\n        DiskRangeAddPoints\
    \ kd(points,I(0),std::plus<>{});\n        std::vector<I> a(points.size(),0);\n\
    \        for (int q=0;q<55;++q) {\n            IntPoint c{int(rng()%31)-15,int(rng()%31)-15};\n\
    \            const I s = (q%9==0 ? 0 : rng()%222);\n            const I w = int(rng()%40)-20;\n\
    \            kd.add_disk(c,s,w);\n            for (std::size_t i=0;i<a.size();++i)\
    \ {\n                const auto x=points[i].x-c.x,y=points[i].y-c.y;\n       \
    \         if (x*x+y*y<=s) a[i]+=w;\n            }\n            if (!a.empty())\
    \ {\n                auto i=rng()%a.size();\n                assert(kd.value(i)==a[i]);\n\
    \            }\n            if (q%9==0) assert(kd.values()==a);\n        }\n \
    \       assert(kd.values()==a);\n    }\n    constexpr I b=1000000000;\n    const\
    \ IntPoint p[]={{-b,-b},{b,b},{b,b},{0,0},{-b,b},{b,-b}};\n    auto max_op=[](int\
    \ a,int b) { return a>b?a:b; };\n    DiskRangeAddPoints kd(p,0,max_op);\n    kd.add_disk({-b,-b},8*b*b-1,3);\n\
    \    kd.add_disk({b,b},0,2);\n    assert(kd.values()==std::vector<int>({3,2,2,3,3,3}));\n\
    \    kd.add_disk({-b,-b},8*b*b,5);\n    assert(kd.values()==std::vector<int>(6,5));\n\
    \    try {\n        kd.add_disk({b+1,0},0,100); assert(false);\n    } catch (const\
    \ std::out_of_range&) {}\n    try {\n        kd.add_disk({0,0},-1,100); assert(false);\n\
    \    } catch (const std::invalid_argument&) {}\n    assert(kd.values()==std::vector<int>(6,5));\n\
    \    std::vector<IntPoint> big(200001);\n    for (int i=0;i<200001;++i) big[i]={i,0};\n\
    \    DiskRangeAddPoints all(big,I(0),std::plus<>{});\n    for (int q=0;q<100000;++q)\
    \ {\n        all.add_disk({0,0},std::numeric_limits<I>::max(),1);\n        all.add_disk({-1,0},0,-5);\n\
    \    }\n    all.add_disk({100000,0},1000000,7);\n    const auto answer=all.values();\n\
    \    for (int i=0;i<200001;++i)\n        assert(answer[i]==100000+(99000<=i &&\
    \ i<=101000?7:0));\n}\n"
  code: "#include \"../daily/geometry/DiskRangeAddPoints.hpp\"\n#include <cassert>\n\
    #include <functional>\n#include <limits>\n#include <random>\n#include <vector>\n\
    using namespace eez::daily;\nusing I=std::int64_t;\n\nint main() {\n    std::mt19937\
    \ rng(3885);\n    for (int t=0;t<2800;++t) {\n        std::vector<IntPoint> points(rng()%85);\n\
    \        for (auto& p:points) p={int(rng()%23)-11,int(rng()%23)-11};\n       \
    \ DiskRangeAddPoints kd(points,I(0),std::plus<>{});\n        std::vector<I> a(points.size(),0);\n\
    \        for (int q=0;q<55;++q) {\n            IntPoint c{int(rng()%31)-15,int(rng()%31)-15};\n\
    \            const I s = (q%9==0 ? 0 : rng()%222);\n            const I w = int(rng()%40)-20;\n\
    \            kd.add_disk(c,s,w);\n            for (std::size_t i=0;i<a.size();++i)\
    \ {\n                const auto x=points[i].x-c.x,y=points[i].y-c.y;\n       \
    \         if (x*x+y*y<=s) a[i]+=w;\n            }\n            if (!a.empty())\
    \ {\n                auto i=rng()%a.size();\n                assert(kd.value(i)==a[i]);\n\
    \            }\n            if (q%9==0) assert(kd.values()==a);\n        }\n \
    \       assert(kd.values()==a);\n    }\n    constexpr I b=1000000000;\n    const\
    \ IntPoint p[]={{-b,-b},{b,b},{b,b},{0,0},{-b,b},{b,-b}};\n    auto max_op=[](int\
    \ a,int b) { return a>b?a:b; };\n    DiskRangeAddPoints kd(p,0,max_op);\n    kd.add_disk({-b,-b},8*b*b-1,3);\n\
    \    kd.add_disk({b,b},0,2);\n    assert(kd.values()==std::vector<int>({3,2,2,3,3,3}));\n\
    \    kd.add_disk({-b,-b},8*b*b,5);\n    assert(kd.values()==std::vector<int>(6,5));\n\
    \    try {\n        kd.add_disk({b+1,0},0,100); assert(false);\n    } catch (const\
    \ std::out_of_range&) {}\n    try {\n        kd.add_disk({0,0},-1,100); assert(false);\n\
    \    } catch (const std::invalid_argument&) {}\n    assert(kd.values()==std::vector<int>(6,5));\n\
    \    std::vector<IntPoint> big(200001);\n    for (int i=0;i<200001;++i) big[i]={i,0};\n\
    \    DiskRangeAddPoints all(big,I(0),std::plus<>{});\n    for (int q=0;q<100000;++q)\
    \ {\n        all.add_disk({0,0},std::numeric_limits<I>::max(),1);\n        all.add_disk({-1,0},0,-5);\n\
    \    }\n    all.add_disk({100000,0},1000000,7);\n    const auto answer=all.values();\n\
    \    for (int i=0;i<200001;++i)\n        assert(answer[i]==100000+(99000<=i &&\
    \ i<=101000?7:0));\n}\n"
  dependsOn:
  - daily/geometry/DiskRangeAddPoints.hpp
  - daily/geometry/IntegerGeometry.hpp
  isVerificationFile: false
  path: tests/daily_disk_range_add_points.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_disk_range_add_points.cpp
layout: document
redirect_from:
- /library/tests/daily_disk_range_add_points.cpp
- /library/tests/daily_disk_range_add_points.cpp.html
title: tests/daily_disk_range_add_points.cpp
---
