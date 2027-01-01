---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/minimum_weighted_enclosing_rectangle.cpp
    title: benchmarks/minimum_weighted_enclosing_rectangle.cpp
  - icon: ':warning:'
    path: tests/minimum_weighted_enclosing_rectangle.cpp
    title: tests/minimum_weighted_enclosing_rectangle.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/geometry/MinimumWeightedEnclosingRectangle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/MinimumWeightedEnclosingRectangle.hpp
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
    \ found?std::optional{actual(result)}:std::nullopt;\n}\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/MinimumWeightedEnclosingRectangle.hpp\n\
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
    \ found?std::optional{actual(result)}:std::nullopt;\n}\n\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/geometry/MinimumWeightedEnclosingRectangle.hpp
  requiredBy:
  - tests/minimum_weighted_enclosing_rectangle.cpp
  - benchmarks/minimum_weighted_enclosing_rectangle.cpp
  timestamp: '2026-12-22 14:21:42+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/geometry/MinimumWeightedEnclosingRectangle.hpp
layout: document
title: "\u91CD\u307F\u548C\u304C K \u4EE5\u4E0A\u306E\u70B9\u3092\u542B\u3080\u8EF8\
  \u5E73\u884C\u9577\u65B9\u5F62\u306E\u6700\u5C0F\u9762\u7A4D\u30FB\u5468\u9577"
---

## 問題

座標と非負重みが付いた点の列に対し、含まれる点の重みの合計が $K$ 以上となる、面積または周長が最小の軸平行長方形を求める。点の大部分を含め、小さい重み分だけを外に出せる場合に向く。

長方形は閉領域で、幅や高さが0でもよい。重み1を指定すると、点を少なくとも $K$ 個含む長方形を求める。同じ座標にある点の重みはすべて数える。

## API

| 項目 | 意味 |
| --- | --- |
| `eez::fast::EnclosingRectanglePoint{x,y,weight}` | 符号付き64ビット座標と、非負の64ビット重み。既定の重みは1。 |
| `minimum_weighted_enclosing_rectangle(points,K,objective,work_budget)` | 最適な長方形を1つ返す。合計重みが $K$ 未満なら `std::nullopt`。 |
| `EnclosingRectangleObjective::area / perimeter` | 面積・周長のうち最小にする量。既定は面積。 |
| `result.xl,yl,xr,yr` | 長方形の4端点。 |
| `result.objective` | 最適値。符号なし128ビット。 |
| `result.covered_weight` | 返した長方形が実際に含む重み。 |

入力重みの合計は `UINT64_MAX` 以下。超える場合は `std::overflow_error`。$K=0$ なら原点だけの長方形を返す。最適解が複数ある場合の端点の辞書順は保証しない。

`work_budget` は「調べる軸方向の候補帯の数 ×（残した点の数 + 1）」の上限で、既定は6,000万。上限を超えたときは `std::length_error` を送出し、近似値は返さない。

## 計算量と仕組み

入力点数を $N$、外に出せる重みを $H$、候補として残す正重みの点数を $F$ とする。左右または上下のどれかに端から順に除いたとき、累積重みが $H$ を超えない範囲の点だけを残す。端と同じ座標の点はまとめて扱う。残らなかった点はどの実行可能解にも含まれるため、その合計重みと包囲長方形だけを保持すればよい。四辺とも動かせないと分かる場合は、整列せずに包囲長方形を返す。

候補の横帯を試し、帯の内側にある点を縦座標順に見て、二本のポインタで必要重みを満たす最小の縦幅を求める。必須点の包囲長方形は常に含める。横・縦を入れ替えた方が候補帯が少ない場合は、縦帯を試す。

時間は $N\ge2$ で $O(N\log N+F^3)$（点が高々1つなら定数）、追加領域は $O(N)$。正重みは整数なので $F \le \min(N,4H)$ だが、同一座標の点がまとまる場合や個々の重みが大きい場合はさらに小さくなる。除外できる重みが大きい一般入力で準二乗時間を保証するものではない。

## 使用例

~~~cpp
#include "fast/geometry/MinimumWeightedEnclosingRectangle.hpp"
#include <cassert>
#include <vector>
int main() {
    using P = eez::fast::EnclosingRectanglePoint;
    const std::vector<P> points{ {0,0,3}, {3,4,3}, {100,200,1} };
    const auto r = eez::fast::minimum_weighted_enclosing_rectangle(points, 6);
    assert(r && r->objective == 12 && r->covered_weight == 6);
}
~~~

## 実測

`benchmarks/minimum_weighted_enclosing_rectangle.cpp` では、横の候補帯だけを除外可能重みで絞り、各帯で縦方向に全点を調べる方法と比較した。四辺が動かせないケースは両方式で直接返す。GCC 14、`-O3 -mno-avx -mno-avx2`、前処理込みの交互5回の中央値。全て最適値を照合した。

| 点数・条件 | 横方向だけで絞る | 四辺で絞る |
| --- | ---: | ---: |
| 50,000点、単位重み、除外できる重み24 | 119.86 ms | 10.93 ms |
| 16,000点、単位重み、除外できる重み55 | 176.38 ms | 5.47 ms |
| 65,000点、同一座標が多く四辺固定 | 0.33 ms | 0.41 ms |
| 150点、除外できる重み145（周長） | 4.45 ms | 5.90 ms |

除外できる点が少ない場合に効果が大きい。小さい入力で外に出せる点が多い場合は、この絞り込みの方が遅くなることがある。

## 参考文献

- [Chan–Har-Peled, Smallest $k$-Enclosing Rectangle Revisited (2019), §2.2](https://arxiv.org/abs/1903.06785)。点数が基準の場合に、除外できる点数が少なければ四辺の端の点だけを残す還元が示されている。ここでは座標が等しい点のグループと重みを扱い、残った点を二本のポインタで探索する。
