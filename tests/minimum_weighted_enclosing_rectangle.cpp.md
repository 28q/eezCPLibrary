---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: fast/geometry/MinimumWeightedEnclosingRectangle.hpp
    title: "\u91CD\u307F\u548C\u304C K \u4EE5\u4E0A\u306E\u70B9\u3092\u542B\u3080\u8EF8\
      \u5E73\u884C\u9577\u65B9\u5F62\u306E\u6700\u5C0F\u9762\u7A4D\u30FB\u5468\u9577"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/geometry/MinimumWeightedEnclosingRectangle.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/fast/geometry/MinimumWeightedEnclosingRectangle.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\nstruct EnclosingRectanglePoint {\n    std::int64_t x, y;\n    std::uint64_t\
    \ weight = 1;\n};\n\nenum class EnclosingRectangleObjective { area, perimeter\
    \ };\n\nstruct WeightedEnclosingRectangle {\n    std::int64_t xl = 0, yl = 0,\
    \ xr = 0, yr = 0;\n    __uint128_t objective = 0;\n    std::uint64_t covered_weight\
    \ = 0;\n};\n\nnamespace enclosing_rectangle_detail {\nusing I = std::int64_t;\n\
    using U = std::uint64_t;\nusing W = __uint128_t;\n\ninline W score(I xl, I yl,\
    \ I xr, I yr, EnclosingRectangleObjective mode) {\n    const U dx = U(xr)-U(xl),\
    \ dy = U(yr)-U(yl);\n    return mode == EnclosingRectangleObjective::area ? W(dx)*dy\
    \ : 2*(W(dx)+dy);\n}\n\nstruct Core {\n    I xl=0, yl=0, xr=0, yr=0;\n    U weight=0;\n\
    \    void add(EnclosingRectanglePoint p) {\n        if (!weight) {\n         \
    \   xl=xr=p.x;\n            yl=yr=p.y;\n        } else {\n            xl=std::min(xl,p.x);\n\
    \            xr=std::max(xr,p.x);\n            yl=std::min(yl,p.y);\n        \
    \    yr=std::max(yr,p.y);\n        }\n        weight+=p.weight;\n    }\n};\n\n\
    inline std::vector<I> coordinates(const std::vector<EnclosingRectanglePoint>&\
    \ p,\n                                  Core c, bool swapped) {\n    std::vector<I>\
    \ out;\n    out.reserve(p.size()+2);\n    for (auto q : p) out.push_back(swapped?q.y:q.x);\n\
    \    if(c.weight) {\n        out.push_back(swapped?c.yl:c.xl);\n        out.push_back(swapped?c.yr:c.xr);\n\
    \    }\n    std::sort(out.begin(),out.end());\n    out.erase(std::unique(out.begin(),out.end()),out.end());\n\
    \    return out;\n}\n\ninline W bands(const std::vector<I>& a, Core c, bool swapped)\
    \ {\n    if (!c.weight) return W(a.size())*(W(a.size())+1)/2;\n    const auto\
    \ l=std::upper_bound(a.begin(),a.end(),swapped?c.yl:c.xl)-a.begin();\n    const\
    \ auto r=a.end()-std::lower_bound(a.begin(),a.end(),swapped?c.yr:c.xr);\n    return\
    \ W(l)*std::size_t(r);\n}\n} // namespace enclosing_rectangle_detail\n\n// Closed\
    \ rectangles, including zero width/height. target==0 returns {0,0,0,0}\n// with\
    \ its actual weight. Returns nullopt only if the target exceeds total.\n// work_budget\
    \ bounds (candidate bands)*(retained point count + 1).\ninline std::optional<WeightedEnclosingRectangle>\
    \ minimum_weighted_enclosing_rectangle(\n    std::span<const EnclosingRectanglePoint>\
    \ input, std::uint64_t target,\n    EnclosingRectangleObjective mode=EnclosingRectangleObjective::area,\n\
    \    std::size_t work_budget=60'000'000\n) {\n    using namespace enclosing_rectangle_detail;\n\
    \    if (mode!=EnclosingRectangleObjective::area && mode!=EnclosingRectangleObjective::perimeter)\n\
    \        throw std::invalid_argument(\"invalid rectangle objective\");\n    U\
    \ total=0, at_origin=0;\n    Core all;\n    U on_xl=0,on_xr=0,on_yl=0,on_yr=0;\n\
    \    for (auto q : input) if (q.weight) {\n        if (q.weight>std::numeric_limits<U>::max()-total)\n\
    \            throw std::overflow_error(\"enclosing rectangle total weight\");\n\
    \        total+=q.weight;\n        if(q.x==0&&q.y==0) at_origin+=q.weight;\n \
    \       if(!all.weight||q.x<all.xl) on_xl=q.weight;\n        else if(q.x==all.xl)\
    \ on_xl+=q.weight;\n        if(!all.weight||q.x>all.xr) on_xr=q.weight;\n    \
    \    else if(q.x==all.xr) on_xr+=q.weight;\n        if(!all.weight||q.y<all.yl)\
    \ on_yl=q.weight;\n        else if(q.y==all.yl) on_yl+=q.weight;\n        if(!all.weight||q.y>all.yr)\
    \ on_yr=q.weight;\n        else if(q.y==all.yr) on_yr+=q.weight;\n        all.add(q);\n\
    \    }\n    if(!target) return WeightedEnclosingRectangle{0,0,0,0,0,at_origin};\n\
    \    if(target>total) return std::nullopt;\n    const U discard=total-target;\n\
    \    if(on_xl>discard&&on_xr>discard&&on_yl>discard&&on_yr>discard) return WeightedEnclosingRectangle{\n\
    \        all.xl,all.yl,all.xr,all.yr,score(all.xl,all.yl,all.xr,all.yr,mode),all.weight\n\
    \    };\n    std::vector<EnclosingRectanglePoint> p;\n    p.reserve(input.size());\n\
    \    for (auto q : input) if (q.weight) p.push_back(q);\n    std::vector<std::size_t>\
    \ order(p.size());\n    std::iota(order.begin(),order.end(),std::size_t(0));\n\
    \    std::vector<bool> fringe(p.size());\n    const auto mark_axis = [&](bool\
    \ y) {\n        const U low_mass=y?on_yl:on_xl, high_mass=y?on_yr:on_xr;\n   \
    \     if(low_mass>discard&&high_mass>discard) return;\n        const auto v =\
    \ [&](std::size_t i) { return y?p[i].y:p[i].x; };\n        std::sort(order.begin(),order.end(),[&](auto\
    \ a,auto b){return v(a)<v(b);});\n        const auto scan = [&](bool backwards)\
    \ {\n            U used=0;\n            const auto at = [&](std::size_t j) {return\
    \ order[backwards?order.size()-1-j:j];};\n            for (std::size_t i=0;i<order.size();)\
    \ {\n                const I coord=v(at(i));\n                std::size_t j=i;\n\
    \                U mass=0;\n                do {mass+=p[at(j++)].weight;} while\
    \ (j<order.size()&&v(at(j))==coord);\n                if (mass>discard-used) break;\n\
    \                used+=mass;\n                while(i<j) fringe[at(i++)]=true;\n\
    \            }\n        };\n        if(low_mass<=discard) scan(false);\n     \
    \   if(high_mass<=discard) scan(true);\n    };\n    mark_axis(false);\n    mark_axis(true);\n\
    \    Core core;\n    std::size_t keep=0;\n    for(std::size_t i=0;i<p.size();++i)\
    \ {\n        if(fringe[i]) p[keep++]=p[i];\n        else core.add(p[i]);\n   \
    \ }\n    p.resize(keep);\n    auto result=WeightedEnclosingRectangle{};\n    const\
    \ auto actual = [&](WeightedEnclosingRectangle r) {\n        for (const auto&\
    \ q : input) if (r.xl<=q.x&&q.x<=r.xr&&r.yl<=q.y&&q.y<=r.yr)\n            r.covered_weight+=q.weight;\n\
    \        return r;\n    };\n    if(core.weight>=target) return actual(WeightedEnclosingRectangle{\n\
    \        core.xl,core.yl,core.xr,core.yr,score(core.xl,core.yl,core.xr,core.yr,mode),0\n\
    \    });\n\n    const U needed=target-core.weight;\n    auto xx=coordinates(p,core,false),\
    \ yy=coordinates(p,core,true);\n    const bool swapped=bands(yy,core,true)<bands(xx,core,false);\n\
    \    const auto& a=swapped?yy:xx;\n    if(bands(a,core,swapped)>W(work_budget)/(W(p.size())+1))\n\
    \        throw std::length_error(\"enclosing rectangle work budget\");\n    if(swapped)\
    \ {\n        for(auto& q:p) std::swap(q.x,q.y);\n        std::swap(core.xl,core.yl);\n\
    \        std::swap(core.xr,core.yr);\n    }\n    std::sort(p.begin(),p.end(),[](auto\
    \ a,auto b){return a.y<b.y;});\n    const auto left_end=core.weight?std::upper_bound(a.begin(),a.end(),core.xl):a.end();\n\
    \    const auto right_begin=core.weight?std::lower_bound(a.begin(),a.end(),core.xr):a.begin();\n\
    \    std::vector<std::pair<I,U>> active;\n    active.reserve(p.size());\n    bool\
    \ found=false;\n    for(auto l=a.begin();l!=left_end;++l) {\n        for(auto\
    \ r=std::max(l,right_begin);r!=a.end();++r) {\n            U mass=0;\n       \
    \     active.clear();\n            for(auto q:p) if(*l<=q.x&&q.x<=*r) {\n    \
    \            if(!active.empty()&&active.back().first==q.y) active.back().second+=q.weight;\n\
    \                else active.emplace_back(q.y,q.weight);\n                mass+=q.weight;\n\
    \            }\n            if(mass<needed) continue;\n            U sum=0;\n\
    \            std::size_t j=0;\n            for(std::size_t i=0;i<active.size();++i)\
    \ {\n                while(j<active.size()&&sum<needed) sum+=active[j++].second;\n\
    \                if(sum<needed) break;\n                const auto y0=core.weight?std::min(core.yl,active[i].first):active[i].first;\n\
    \                const auto y1=core.weight?std::max(core.yr,active[j-1].first):active[j-1].first;\n\
    \                const W value=score(*l,y0,*r,y1,mode);\n                if(!found||value<result.objective)\
    \ {\n                    found=true;\n                    result=swapped?WeightedEnclosingRectangle{y0,*l,y1,*r,value,0}\n\
    \                                  :WeightedEnclosingRectangle{*l,y0,*r,y1,value,0};\n\
    \                    if(!value) return actual(result);\n                }\n  \
    \              sum-=active[i].second;\n            }\n        }\n    }\n    return\
    \ found?std::optional{actual(result)}:std::nullopt;\n}\n\n} // namespace eez::fast\n\
    #line 3 \"tests/minimum_weighted_enclosing_rectangle.cpp\"\n#include <cassert>\n\
    #line 5 \"tests/minimum_weighted_enclosing_rectangle.cpp\"\n#include <iostream>\n\
    #line 8 \"tests/minimum_weighted_enclosing_rectangle.cpp\"\n#include <random>\n\
    #line 10 \"tests/minimum_weighted_enclosing_rectangle.cpp\"\n\nusing I=std::int64_t;\n\
    using U=std::uint64_t;\nusing W=__uint128_t;\nusing P=eez::fast::EnclosingRectanglePoint;\n\
    using O=eez::fast::EnclosingRectangleObjective;\nusing eez::fast::minimum_weighted_enclosing_rectangle;\n\
    \nstatic W value(I a,I b,I c,I d,O mode) {\n    const __int128_t x=__int128_t(c)-a,y=__int128_t(d)-b;\n\
    \    assert(x>=0&&y>=0);\n    return mode==O::area ? W(x)*W(y) : 2*(W(x)+W(y));\n\
    }\n\nstatic std::optional<W> brute(const std::vector<P>& p,U target,O mode) {\n\
    \    if(!target)return W(0);\n    std::vector<I> xs,ys;\n    for(auto q:p){xs.push_back(q.x);ys.push_back(q.y);}\n\
    \    std::sort(xs.begin(),xs.end());xs.erase(std::unique(xs.begin(),xs.end()),xs.end());\n\
    \    std::sort(ys.begin(),ys.end());ys.erase(std::unique(ys.begin(),ys.end()),ys.end());\n\
    \    std::optional<W> best;\n    for(I a:xs)for(I b:ys)for(I c:xs)if(a<=c)for(I\
    \ d:ys)if(b<=d){\n        U weight=0;\n        for(auto q:p)if(a<=q.x&&q.x<=c&&b<=q.y&&q.y<=d)weight+=q.weight;\n\
    \        if(weight<target)continue;\n        W new_value=value(a,b,c,d,mode);\n\
    \        if(!best||new_value<*best)best=new_value;\n    }\n    return best;\n\
    }\n\nstatic void check(const std::vector<P>&p,U target,O mode) {\n    auto got=minimum_weighted_enclosing_rectangle(p,target,mode);\n\
    \    auto expected=brute(p,target,mode);\n    assert(bool(got)==bool(expected));\n\
    \    if(!got)return;\n    auto [a,b,c,d,v,total]=*got;\n    U wt=0;for(auto q:p)if(a<=q.x&&q.x<=c&&b<=q.y&&q.y<=d)wt+=q.weight;\n\
    \    assert(wt>=target&&wt==total&&v==value(a,b,c,d,mode)&&v==*expected);\n}\n\
    \nint main(){\n    constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \    for(const auto& p:std::vector<std::vector<P>>{\n        {}, {{0,0,0}}, {{0,0,11}},\
    \ {{lo,lo,4},{hi,hi,3}}, {{lo,0,3},{hi,0,5}},\n        {{2,2,15},{2,2,2},{2,2,0},{3,2,14},{1,7,1}},\n\
    \        {{0,3,4},{1,2,3},{2,1,1},{3,0,2}},\n        {{-3,-2,1},{-3,4,18},{1,2,1},{2,-7,1},{9,-8,1},{9,6,1}}\n\
    \    })for(U k:{0,1,2,5,6,7,8,11,15,17,20,25,31,100})for(auto o:{O::area,O::perimeter})check(p,k,o);\n\
    \    std::mt19937_64 g(1299602);\n    for(int t=0;t<9500;t++){\n        std::vector<P>p;\n\
    \        const int n=g()%13;U m=0;\n        auto coord=[&]()->I{\n           \
    \ if(t%11==0&&g()%5==0)return g()%2?lo:hi;\n            return I(g()%15)-7;\n\
    \        };\n        for(int i=0;i<n;i++){\n            U w=g()%21;\n        \
    \    p.push_back({coord(),coord(),w});\n            m+=w;\n        }\n       \
    \ U near=m-std::min(m,g()%20), any=g()%(m+3);\n        for(auto o:{O::area,O::perimeter}){check(p,near,o);check(p,any,o);}\n\
    \    }\n    {\n        std::vector<P>p{{lo,lo,1},{hi,hi,std::numeric_limits<U>::max()-1}};\n\
    \        auto a=minimum_weighted_enclosing_rectangle(p,std::numeric_limits<U>::max());\n\
    \        assert(a&&a->objective==W(std::numeric_limits<U>::max())*std::numeric_limits<U>::max());\n\
    \        assert(a->covered_weight==std::numeric_limits<U>::max());\n        p.push_back({0,0,1});\n\
    \        bool overflow=false;\n        try{(void)minimum_weighted_enclosing_rectangle(p,0);}\n\
    \        catch(const std::overflow_error&){overflow=true;}\n        assert(overflow);\n\
    \    }\n    {\n        std::vector<P>p{{0,0,1},{1,1,1},{2,2,1}};\n        bool\
    \ blocked=false;\n        try{(void)minimum_weighted_enclosing_rectangle(p,2,O::area,0);}\n\
    \        catch(const std::length_error&){blocked=true;}\n        assert(blocked);\n\
    \    }\n    std::cout<<\"38,224 independent minimum-area/perimeter and witness\
    \ cases\\n\";\n}\n"
  code: "#include \"../fast/geometry/MinimumWeightedEnclosingRectangle.hpp\"\n#include\
    \ <algorithm>\n#include <cassert>\n#include <cstdint>\n#include <iostream>\n#include\
    \ <limits>\n#include <optional>\n#include <random>\n#include <vector>\n\nusing\
    \ I=std::int64_t;\nusing U=std::uint64_t;\nusing W=__uint128_t;\nusing P=eez::fast::EnclosingRectanglePoint;\n\
    using O=eez::fast::EnclosingRectangleObjective;\nusing eez::fast::minimum_weighted_enclosing_rectangle;\n\
    \nstatic W value(I a,I b,I c,I d,O mode) {\n    const __int128_t x=__int128_t(c)-a,y=__int128_t(d)-b;\n\
    \    assert(x>=0&&y>=0);\n    return mode==O::area ? W(x)*W(y) : 2*(W(x)+W(y));\n\
    }\n\nstatic std::optional<W> brute(const std::vector<P>& p,U target,O mode) {\n\
    \    if(!target)return W(0);\n    std::vector<I> xs,ys;\n    for(auto q:p){xs.push_back(q.x);ys.push_back(q.y);}\n\
    \    std::sort(xs.begin(),xs.end());xs.erase(std::unique(xs.begin(),xs.end()),xs.end());\n\
    \    std::sort(ys.begin(),ys.end());ys.erase(std::unique(ys.begin(),ys.end()),ys.end());\n\
    \    std::optional<W> best;\n    for(I a:xs)for(I b:ys)for(I c:xs)if(a<=c)for(I\
    \ d:ys)if(b<=d){\n        U weight=0;\n        for(auto q:p)if(a<=q.x&&q.x<=c&&b<=q.y&&q.y<=d)weight+=q.weight;\n\
    \        if(weight<target)continue;\n        W new_value=value(a,b,c,d,mode);\n\
    \        if(!best||new_value<*best)best=new_value;\n    }\n    return best;\n\
    }\n\nstatic void check(const std::vector<P>&p,U target,O mode) {\n    auto got=minimum_weighted_enclosing_rectangle(p,target,mode);\n\
    \    auto expected=brute(p,target,mode);\n    assert(bool(got)==bool(expected));\n\
    \    if(!got)return;\n    auto [a,b,c,d,v,total]=*got;\n    U wt=0;for(auto q:p)if(a<=q.x&&q.x<=c&&b<=q.y&&q.y<=d)wt+=q.weight;\n\
    \    assert(wt>=target&&wt==total&&v==value(a,b,c,d,mode)&&v==*expected);\n}\n\
    \nint main(){\n    constexpr I lo=std::numeric_limits<I>::min(),hi=std::numeric_limits<I>::max();\n\
    \    for(const auto& p:std::vector<std::vector<P>>{\n        {}, {{0,0,0}}, {{0,0,11}},\
    \ {{lo,lo,4},{hi,hi,3}}, {{lo,0,3},{hi,0,5}},\n        {{2,2,15},{2,2,2},{2,2,0},{3,2,14},{1,7,1}},\n\
    \        {{0,3,4},{1,2,3},{2,1,1},{3,0,2}},\n        {{-3,-2,1},{-3,4,18},{1,2,1},{2,-7,1},{9,-8,1},{9,6,1}}\n\
    \    })for(U k:{0,1,2,5,6,7,8,11,15,17,20,25,31,100})for(auto o:{O::area,O::perimeter})check(p,k,o);\n\
    \    std::mt19937_64 g(1299602);\n    for(int t=0;t<9500;t++){\n        std::vector<P>p;\n\
    \        const int n=g()%13;U m=0;\n        auto coord=[&]()->I{\n           \
    \ if(t%11==0&&g()%5==0)return g()%2?lo:hi;\n            return I(g()%15)-7;\n\
    \        };\n        for(int i=0;i<n;i++){\n            U w=g()%21;\n        \
    \    p.push_back({coord(),coord(),w});\n            m+=w;\n        }\n       \
    \ U near=m-std::min(m,g()%20), any=g()%(m+3);\n        for(auto o:{O::area,O::perimeter}){check(p,near,o);check(p,any,o);}\n\
    \    }\n    {\n        std::vector<P>p{{lo,lo,1},{hi,hi,std::numeric_limits<U>::max()-1}};\n\
    \        auto a=minimum_weighted_enclosing_rectangle(p,std::numeric_limits<U>::max());\n\
    \        assert(a&&a->objective==W(std::numeric_limits<U>::max())*std::numeric_limits<U>::max());\n\
    \        assert(a->covered_weight==std::numeric_limits<U>::max());\n        p.push_back({0,0,1});\n\
    \        bool overflow=false;\n        try{(void)minimum_weighted_enclosing_rectangle(p,0);}\n\
    \        catch(const std::overflow_error&){overflow=true;}\n        assert(overflow);\n\
    \    }\n    {\n        std::vector<P>p{{0,0,1},{1,1,1},{2,2,1}};\n        bool\
    \ blocked=false;\n        try{(void)minimum_weighted_enclosing_rectangle(p,2,O::area,0);}\n\
    \        catch(const std::length_error&){blocked=true;}\n        assert(blocked);\n\
    \    }\n    std::cout<<\"38,224 independent minimum-area/perimeter and witness\
    \ cases\\n\";\n}\n"
  dependsOn:
  - fast/geometry/MinimumWeightedEnclosingRectangle.hpp
  isVerificationFile: false
  path: tests/minimum_weighted_enclosing_rectangle.cpp
  requiredBy: []
  timestamp: '2026-12-22 14:21:42+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/minimum_weighted_enclosing_rectangle.cpp
layout: document
redirect_from:
- /library/tests/minimum_weighted_enclosing_rectangle.cpp
- /library/tests/minimum_weighted_enclosing_rectangle.cpp.html
title: tests/minimum_weighted_enclosing_rectangle.cpp
---
