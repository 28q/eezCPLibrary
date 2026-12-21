---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/geometry/WeightedManhattanMedian.hpp
    title: "\u91CD\u307F\u4ED8\u304D\u30DE\u30F3\u30CF\u30C3\u30BF\u30F3\u8DDD\u96E2\
      \u548C\u306E\u6700\u5C0F\u5316"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/geometry/WeightedManhattanMedian.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/geometry/WeightedManhattanMedian.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily::planar {\n\nstruct WeightedManhattanPoint {\n    std::int64_t\
    \ x,y;\n    std::uint64_t weight;\n};\nstruct ManhattanMedianBox {\n    std::int64_t\
    \ min_x=INT64_MIN,max_x=INT64_MAX;\n    std::int64_t min_y=INT64_MIN,max_y=INT64_MAX;\n\
    };\nstruct WeightedManhattanMedianResult {\n    ManhattanMedianBox minimizers;\n\
    \    std::optional<std::uint64_t> cost;\n};\n\n// All sides are inclusive. If\
    \ the cost cannot fit in uint64_t, the box\n// is still exact and cost is nullopt.\n\
    inline WeightedManhattanMedianResult weighted_manhattan_median(\n        std::span<const\
    \ WeightedManhattanPoint> points,ManhattanMedianBox bounds={}) {\n    using I=std::int64_t;\n\
    \    using U=std::uint64_t;\n    constexpr auto max=std::numeric_limits<U>::max();\n\
    \    if(bounds.min_x>bounds.max_x||bounds.min_y>bounds.max_y)\n        throw std::invalid_argument(\"\
    empty Manhattan median box\");\n    U total=0;\n    for(auto p:points){\n    \
    \    if(p.weight>max-total)throw std::overflow_error(\"Manhattan median total\
    \ weight\");\n        total+=p.weight;\n    }\n    if(!total)return {bounds,U{0}};\n\
    \    std::vector<std::pair<I,U>> coords;\n    coords.reserve(points.size());\n\
    \    auto axis=[&](bool y,I low,I high){\n        coords.clear();\n        for(auto\
    \ p:points)if(p.weight)coords.emplace_back(y?p.y:p.x,p.weight);\n        std::sort(coords.begin(),coords.end());\n\
    \        // The two central ranks of the expanded weighted list.\n        U a=(total-1)/2,b=total/2;\n\
    \        I left=0,right=0;\n        bool found=false;\n        for(auto [x,w]:coords){\n\
    \            if(!found){\n                if(a<w){left=x;found=true;}\n      \
    \          else a-=w;\n            }\n            if(b<w){right=x;break;}\n  \
    \          b-=w;\n        }\n        return std::pair{std::clamp(left,low,high),std::clamp(right,low,high)};\n\
    \    };\n    auto [lx,rx]=axis(false,bounds.min_x,bounds.max_x);\n    auto [ly,ry]=axis(true,bounds.min_y,bounds.max_y);\n\
    \    const auto dist=[](I a,I b){return a<b?U(b)-U(a):U(a)-U(b);};\n    U cost=0;\n\
    \    WeightedManhattanMedianResult out{{lx,rx,ly,ry},std::nullopt};\n    for(auto\
    \ p:points)if(p.weight){\n        for(U d:{dist(p.x,lx),dist(p.y,ly)}){\n    \
    \        if(d>(max-cost)/p.weight)return out;\n            cost+=d*p.weight;\n\
    \        }\n    }\n    out.cost=cost;\n    return out;\n}\n\n} // namespace eez::daily::planar\n\
    #line 2 \"tests/daily_weighted_manhattan_median.cpp\"\n#include <cassert>\n#include\
    \ <random>\n\nusing namespace eez::daily::planar;\n\nint main(){\n    std::mt19937\
    \ g(29386);\n    auto rnd=[&](int k){return int(g()%unsigned(k));};\n    for(int\
    \ it=0;it<8800;++it){\n        std::vector<WeightedManhattanPoint> pts;\n    \
    \    const int n=rnd(15);\n        for(int i=0;i<n;++i)pts.push_back({rnd(31)-15,rnd(31)-15,std::uint64_t(rnd(9))});\n\
    \        int l=rnd(23)-11,r=l+rnd(19),b=rnd(23)-11,t=b+rnd(19);\n        auto\
    \ res=weighted_manhattan_median(pts,{l,r,b,t});\n        auto value=[&](int x,int\
    \ y){\n            std::uint64_t ans=0;\n            for(auto p:pts)ans+=p.weight*std::uint64_t(std::abs(p.x-x)+std::abs(p.y-y));\n\
    \            return ans;\n        };\n        auto best=UINT64_MAX;\n        for(int\
    \ x=l;x<=r;++x)for(int y=b;y<=t;++y)best=std::min(best,value(x,y));\n        assert(res.cost==best);\n\
    \        auto c=res.minimizers;\n        assert(l<=c.min_x&&c.min_x<=c.max_x&&c.max_x<=r);\n\
    \        assert(b<=c.min_y&&c.min_y<=c.max_y&&c.max_y<=t);\n        for(int x=l;x<=r;++x)for(int\
    \ y=b;y<=t;++y)\n            assert((value(x,y)==best)==(c.min_x<=x&&x<=c.max_x&&c.min_y<=y&&y<=c.max_y));\n\
    \    }\n    const std::vector<WeightedManhattanPoint> ends{{INT64_MIN,123,1},{INT64_MAX,123,1}};\n\
    \    auto d=weighted_manhattan_median(ends);\n    assert(d.cost==UINT64_MAX&&d.minimizers.min_x==INT64_MIN&&d.minimizers.max_x==INT64_MAX);\n\
    \    d=weighted_manhattan_median(ends,{0,1,124,125});\n    assert(!d.cost&&d.minimizers.min_x==0&&d.minimizers.max_x==1&&d.minimizers.min_y==124&&d.minimizers.max_y==124);\n\
    \    d=weighted_manhattan_median(std::vector<WeightedManhattanPoint>{{13,-3,UINT64_MAX}});\n\
    \    assert(d.cost==0&&d.minimizers.min_x==13&&d.minimizers.min_y==-3);\n    d=weighted_manhattan_median(std::vector<WeightedManhattanPoint>{{13,13,UINT64_MAX}},{14,14,13,13});\n\
    \    assert(d.cost==UINT64_MAX);\n    d=weighted_manhattan_median(std::vector<WeightedManhattanPoint>{{1,2,0}});\n\
    \    assert(d.cost==0&&d.minimizers.min_x==INT64_MIN&&d.minimizers.max_y==INT64_MAX);\n\
    \    try{\n        (void)weighted_manhattan_median(std::vector<WeightedManhattanPoint>{{0,0,UINT64_MAX},{1,1,1}});\n\
    \        assert(false);\n    }catch(const std::overflow_error&){}\n    try{(void)weighted_manhattan_median({},{2,1});assert(false);}\n\
    \    catch(const std::invalid_argument&){}\n}\n"
  code: "#include \"../daily/geometry/WeightedManhattanMedian.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily::planar;\n\nint main(){\n    std::mt19937\
    \ g(29386);\n    auto rnd=[&](int k){return int(g()%unsigned(k));};\n    for(int\
    \ it=0;it<8800;++it){\n        std::vector<WeightedManhattanPoint> pts;\n    \
    \    const int n=rnd(15);\n        for(int i=0;i<n;++i)pts.push_back({rnd(31)-15,rnd(31)-15,std::uint64_t(rnd(9))});\n\
    \        int l=rnd(23)-11,r=l+rnd(19),b=rnd(23)-11,t=b+rnd(19);\n        auto\
    \ res=weighted_manhattan_median(pts,{l,r,b,t});\n        auto value=[&](int x,int\
    \ y){\n            std::uint64_t ans=0;\n            for(auto p:pts)ans+=p.weight*std::uint64_t(std::abs(p.x-x)+std::abs(p.y-y));\n\
    \            return ans;\n        };\n        auto best=UINT64_MAX;\n        for(int\
    \ x=l;x<=r;++x)for(int y=b;y<=t;++y)best=std::min(best,value(x,y));\n        assert(res.cost==best);\n\
    \        auto c=res.minimizers;\n        assert(l<=c.min_x&&c.min_x<=c.max_x&&c.max_x<=r);\n\
    \        assert(b<=c.min_y&&c.min_y<=c.max_y&&c.max_y<=t);\n        for(int x=l;x<=r;++x)for(int\
    \ y=b;y<=t;++y)\n            assert((value(x,y)==best)==(c.min_x<=x&&x<=c.max_x&&c.min_y<=y&&y<=c.max_y));\n\
    \    }\n    const std::vector<WeightedManhattanPoint> ends{{INT64_MIN,123,1},{INT64_MAX,123,1}};\n\
    \    auto d=weighted_manhattan_median(ends);\n    assert(d.cost==UINT64_MAX&&d.minimizers.min_x==INT64_MIN&&d.minimizers.max_x==INT64_MAX);\n\
    \    d=weighted_manhattan_median(ends,{0,1,124,125});\n    assert(!d.cost&&d.minimizers.min_x==0&&d.minimizers.max_x==1&&d.minimizers.min_y==124&&d.minimizers.max_y==124);\n\
    \    d=weighted_manhattan_median(std::vector<WeightedManhattanPoint>{{13,-3,UINT64_MAX}});\n\
    \    assert(d.cost==0&&d.minimizers.min_x==13&&d.minimizers.min_y==-3);\n    d=weighted_manhattan_median(std::vector<WeightedManhattanPoint>{{13,13,UINT64_MAX}},{14,14,13,13});\n\
    \    assert(d.cost==UINT64_MAX);\n    d=weighted_manhattan_median(std::vector<WeightedManhattanPoint>{{1,2,0}});\n\
    \    assert(d.cost==0&&d.minimizers.min_x==INT64_MIN&&d.minimizers.max_y==INT64_MAX);\n\
    \    try{\n        (void)weighted_manhattan_median(std::vector<WeightedManhattanPoint>{{0,0,UINT64_MAX},{1,1,1}});\n\
    \        assert(false);\n    }catch(const std::overflow_error&){}\n    try{(void)weighted_manhattan_median({},{2,1});assert(false);}\n\
    \    catch(const std::invalid_argument&){}\n}\n"
  dependsOn:
  - daily/geometry/WeightedManhattanMedian.hpp
  isVerificationFile: false
  path: tests/daily_weighted_manhattan_median.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_weighted_manhattan_median.cpp
layout: document
redirect_from:
- /library/tests/daily_weighted_manhattan_median.cpp
- /library/tests/daily_weighted_manhattan_median.cpp.html
title: tests/daily_weighted_manhattan_median.cpp
---
