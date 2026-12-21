---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/optimization/SimplexProjection.hpp
    title: "\u5358\u4F53\u30FBL1 \u7403\u3078\u306E\u30E6\u30FC\u30AF\u30EA\u30C3\u30C9\
      \u5C04\u5F71"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/optimization/SimplexProjection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/SimplexProjection.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <functional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nnamespace simplex_projection_detail {\n\nusing R=long double;\nusing V=std::vector<R>;\n\
    \ninline void validate(std::span<const R> y,R mass) {\n    if (!std::isfinite(mass)||mass<0||\n\
    \        !std::all_of(y.begin(),y.end(),[](R x){return std::isfinite(x);}))\n\
    \        throw std::invalid_argument(\"invalid projection input\");\n}\n\ninline\
    \ V project(std::span<const R> y,R mass) {\n    V out(y.size());\n    if (!mass)\
    \ return out;\n    if (y.empty()) throw std::invalid_argument(\"positive mass\
    \ needs a coordinate\");\n    V sorted(y.begin(),y.end());\n    std::sort(sorted.begin(),sorted.end(),std::greater<R>{});\n\
    \    R remaining=mass;\n    std::size_t active=1;\n    while (active<sorted.size())\
    \ {\n        const R gap=sorted[active-1]-sorted[active],width=static_cast<R>(active);\n\
    \        if (gap!=0) {\n            if (!(gap<remaining/width)) break;\n     \
    \       remaining=std::max(0.L,std::fma(-width,gap,remaining));\n        }\n \
    \       ++active;\n    }\n    // Use a local origin instead of subtracting a global\
    \ Lagrange multiplier,\n    // which can round to the input's large shared offset.\n\
    \    const R pivot=sorted[active-1],level=remaining/static_cast<R>(active);\n\
    \    for (std::size_t i=0;i<y.size();++i) {\n        if (y[i]>=pivot) out[i]=std::min(mass,(y[i]-pivot)+level);\n\
    \    }\n    return out;\n}\n\n} // namespace simplex_projection_detail\n\n// Euclidean\
    \ projection onto {x_i >= 0, sum x_i = mass}.\ninline std::vector<long double>\
    \ simplex_projection(std::span<const long double> y,long double mass=1) {\n  \
    \  simplex_projection_detail::validate(y,mass);\n    return simplex_projection_detail::project(y,mass);\n\
    }\n\n// Euclidean projection onto {sum |x_i| <= radius}.\ninline std::vector<long\
    \ double> l1_ball_projection(std::span<const long double> y,long double radius=1)\
    \ {\n    simplex_projection_detail::validate(y,radius);\n    std::vector<long\
    \ double> z(y.size());\n    auto remaining=radius;\n    bool inside=true;\n  \
    \  for (std::size_t i=0;i<y.size();++i) {\n        z[i]=std::abs(y[i]);\n    \
    \    if (z[i]>remaining) inside=false;\n        else remaining-=z[i];\n    }\n\
    \    if (inside) return {y.begin(),y.end()};\n    auto out=simplex_projection_detail::project(z,radius);\n\
    \    for (std::size_t i=0;i<y.size();++i) out[i]=std::copysign(out[i],y[i]);\n\
    \    return out;\n}\n\n} // namespace eez::daily\n#line 2 \"tests/daily_simplex_projection.cpp\"\
    \n#include <cassert>\n#include <cstdint>\n#include <limits>\n#include <random>\n\
    \nusing namespace eez::daily;\nusing R=long double;\nusing V=std::vector<R>;\n\
    \nstatic V exhaustive(const V& y,R mass) {\n    for (std::uint64_t mask=1;mask<(std::uint64_t{1}<<y.size());++mask)\
    \ {\n        R sum=0;\n        unsigned count=0;\n        for (std::size_t i=0;i<y.size();++i)\
    \ if ((mask>>i)&1) {\n            sum+=y[i];\n            ++count;\n        }\n\
    \        const R threshold=(sum-mass)/count;\n        V out(y.size());\n     \
    \   bool feasible=true;\n        for (std::size_t i=0;i<y.size();++i) {\n    \
    \        if ((mask>>i)&1) {\n                if (y[i]<threshold) { feasible=false;break;\
    \ }\n                out[i]=y[i]-threshold;\n            } else if (y[i]>threshold)\
    \ { feasible=false;break; }\n        }\n        if (feasible) return out;\n  \
    \  }\n    assert(false);\n    return {};\n}\n\nstatic void compare(const V& a,const\
    \ V& b) {\n    assert(a.size()==b.size());\n    for (std::size_t i=0;i<a.size();++i)\
    \ assert(std::abs(a[i]-b[i])<2e-12L);\n}\n\nint main() {\n    std::mt19937 rng(667582);\n\
    \    for (int z=0;z<3800;++z) {\n        V y(1+rng()%11);\n        for (auto&\
    \ v:y) v=(int(rng()%101)-50)/4.L;\n        const R mass=(1+rng()%341)/4.L;\n \
    \       const auto reference=exhaustive(y,mass);\n        const auto x=simplex_projection(y,mass);\n\
    \        compare(x,reference);\n        V abs=y;\n        R total=0;\n       \
    \ for (auto& v:abs) { v=std::abs(v);total+=v; }\n        const auto l1=l1_ball_projection(y,mass);\n\
    \        if (total<=mass) assert(l1==y);\n        else {\n            auto best=exhaustive(abs,mass);\n\
    \            for (std::size_t i=0;i<best.size();++i) best[i]=std::copysign(best[i],y[i]);\n\
    \            compare(l1,best);\n        }\n        // Independently test the variational\
    \ inequality on random feasible points.\n        for (int q=0;q<6;++q) {\n   \
    \         V other(y.size());\n            R sum=0;\n            for (auto& v:other)\
    \ { v=1+rng()%91;sum+=v; }\n            R dot=0;\n            for (std::size_t\
    \ i=0;i<y.size();++i) {\n                const auto p=other[i]*mass/sum;\n   \
    \             dot+=(y[i]-x[i])*(p-x[i]);\n            }\n            assert(dot<1e-10L);\n\
    \        }\n    }\n    const auto wide=std::numeric_limits<R>::max();\n    assert((simplex_projection(V{wide,wide,-wide})==V{0.5L,0.5L,0}));\n\
    \    assert((simplex_projection(V{wide,std::nextafter(wide,0.L),-wide})==V{1,0,0}));\n\
    \    assert((l1_ball_projection(V{-wide,wide,0},4)==V{-2,2,0}));\n    assert((simplex_projection(V{3,-2,5},0)==V{0,0,0}));\n\
    \    assert(simplex_projection({},0).empty()&&l1_ball_projection({},5).empty());\n\
    \    try { (void)simplex_projection({});assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n    try { (void)simplex_projection(V{0,1},-1);assert(false); }\n    catch\
    \ (const std::invalid_argument&) {}\n    try { (void)l1_ball_projection(V{wide,std::numeric_limits<R>::infinity()});assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n}\n"
  code: "#include \"../daily/optimization/SimplexProjection.hpp\"\n#include <cassert>\n\
    #include <cstdint>\n#include <limits>\n#include <random>\n\nusing namespace eez::daily;\n\
    using R=long double;\nusing V=std::vector<R>;\n\nstatic V exhaustive(const V&\
    \ y,R mass) {\n    for (std::uint64_t mask=1;mask<(std::uint64_t{1}<<y.size());++mask)\
    \ {\n        R sum=0;\n        unsigned count=0;\n        for (std::size_t i=0;i<y.size();++i)\
    \ if ((mask>>i)&1) {\n            sum+=y[i];\n            ++count;\n        }\n\
    \        const R threshold=(sum-mass)/count;\n        V out(y.size());\n     \
    \   bool feasible=true;\n        for (std::size_t i=0;i<y.size();++i) {\n    \
    \        if ((mask>>i)&1) {\n                if (y[i]<threshold) { feasible=false;break;\
    \ }\n                out[i]=y[i]-threshold;\n            } else if (y[i]>threshold)\
    \ { feasible=false;break; }\n        }\n        if (feasible) return out;\n  \
    \  }\n    assert(false);\n    return {};\n}\n\nstatic void compare(const V& a,const\
    \ V& b) {\n    assert(a.size()==b.size());\n    for (std::size_t i=0;i<a.size();++i)\
    \ assert(std::abs(a[i]-b[i])<2e-12L);\n}\n\nint main() {\n    std::mt19937 rng(667582);\n\
    \    for (int z=0;z<3800;++z) {\n        V y(1+rng()%11);\n        for (auto&\
    \ v:y) v=(int(rng()%101)-50)/4.L;\n        const R mass=(1+rng()%341)/4.L;\n \
    \       const auto reference=exhaustive(y,mass);\n        const auto x=simplex_projection(y,mass);\n\
    \        compare(x,reference);\n        V abs=y;\n        R total=0;\n       \
    \ for (auto& v:abs) { v=std::abs(v);total+=v; }\n        const auto l1=l1_ball_projection(y,mass);\n\
    \        if (total<=mass) assert(l1==y);\n        else {\n            auto best=exhaustive(abs,mass);\n\
    \            for (std::size_t i=0;i<best.size();++i) best[i]=std::copysign(best[i],y[i]);\n\
    \            compare(l1,best);\n        }\n        // Independently test the variational\
    \ inequality on random feasible points.\n        for (int q=0;q<6;++q) {\n   \
    \         V other(y.size());\n            R sum=0;\n            for (auto& v:other)\
    \ { v=1+rng()%91;sum+=v; }\n            R dot=0;\n            for (std::size_t\
    \ i=0;i<y.size();++i) {\n                const auto p=other[i]*mass/sum;\n   \
    \             dot+=(y[i]-x[i])*(p-x[i]);\n            }\n            assert(dot<1e-10L);\n\
    \        }\n    }\n    const auto wide=std::numeric_limits<R>::max();\n    assert((simplex_projection(V{wide,wide,-wide})==V{0.5L,0.5L,0}));\n\
    \    assert((simplex_projection(V{wide,std::nextafter(wide,0.L),-wide})==V{1,0,0}));\n\
    \    assert((l1_ball_projection(V{-wide,wide,0},4)==V{-2,2,0}));\n    assert((simplex_projection(V{3,-2,5},0)==V{0,0,0}));\n\
    \    assert(simplex_projection({},0).empty()&&l1_ball_projection({},5).empty());\n\
    \    try { (void)simplex_projection({});assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n    try { (void)simplex_projection(V{0,1},-1);assert(false); }\n    catch\
    \ (const std::invalid_argument&) {}\n    try { (void)l1_ball_projection(V{wide,std::numeric_limits<R>::infinity()});assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n}\n"
  dependsOn:
  - daily/optimization/SimplexProjection.hpp
  isVerificationFile: false
  path: tests/daily_simplex_projection.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_simplex_projection.cpp
layout: document
redirect_from:
- /library/tests/daily_simplex_projection.cpp
- /library/tests/daily_simplex_projection.cpp.html
title: tests/daily_simplex_projection.cpp
---
