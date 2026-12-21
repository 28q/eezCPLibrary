---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/optimization/GoldenSectionMinimum.hpp
    title: "\u9EC4\u91D1\u5206\u5272\u63A2\u7D22\u306B\u3088\u308B\u9023\u7D9A\u6700\
      \u5C0F\u5316"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/optimization/GoldenSectionMinimum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/GoldenSectionMinimum.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <numeric>\n\
    #include <stdexcept>\n\nnamespace eez::daily {\n\nenum class GoldenMinimumStatus\
    \ { tolerance, resolution, budget };\n\nstruct GoldenSectionMinimum {\n    long\
    \ double left,right,best,f_best;\n    std::size_t evaluations;\n    GoldenMinimumStatus\
    \ status;\n};\n\n// Minimize a continuous function strictly monotone on each side\
    \ of its (possibly flat) minimum.\ntemplate<class Function>\nGoldenSectionMinimum\
    \ golden_section_minimum(Function&& f,long double left,long double right,\n  \
    \      long double abs_tol=1e-12L,long double rel_tol=1e-12L,std::size_t max_steps=256)\
    \ {\n    using R=long double;\n    if (!std::isfinite(left)||!std::isfinite(right)||left>right||\n\
    \        !std::isfinite(abs_tol)||!(abs_tol>=0)||!(rel_tol>=0&&rel_tol<=1))\n\
    \        throw std::invalid_argument(\"invalid minimization interval or tolerance\"\
    );\n\n    std::size_t calls=0;\n    const auto eval=[&](R x) {\n        const\
    \ R y=f(x);\n        if (!std::isfinite(y)) throw std::domain_error(\"nonfinite\
    \ minimization value\");\n        ++calls;\n        return y;\n    };\n    R a=left,b=right,fa=eval(a),fb=(a==b?fa:eval(b));\n\
    \    R c=a,d=b,fc=fa,fd=fb;\n    const auto done=[&]{\n        const R scale=std::max(std::abs(a),std::abs(b));\n\
    \        return a==b||std::midpoint(-a,b)<=abs_tol/2+rel_tol/2*scale;\n    };\n\
    \    const auto finish=[&](GoldenMinimumStatus stop) {\n        R x=a,y=fa;\n\
    \        const auto use=[&](R u,R v) {\n            if (a<=u&&u<=b&&(v<y||(v==y&&u<x)))\
    \ { x=u;y=v; }\n        };\n        use(b,fb);use(c,fc);use(d,fd);\n        return\
    \ GoldenSectionMinimum{a,b,x,y,calls,stop};\n    };\n    if (done()) return finish(GoldenMinimumStatus::tolerance);\n\
    \    if (!max_steps) return finish(GoldenMinimumStatus::budget);\n    constexpr\
    \ R G=0.618033988749894848204586834365638L;\n    c=std::lerp(a,b,1-G);\n    d=std::lerp(a,b,G);\n\
    \    if (!(a<c&&c<d&&d<b)) {\n        c=a;d=b;\n        const R m=std::midpoint(a,b);\n\
    \        if (a<m&&m<b) { c=m;fc=eval(c); }\n        return finish(GoldenMinimumStatus::resolution);\n\
    \    }\n    fc=eval(c);fd=eval(d);\n\n    for (std::size_t step=0;step<max_steps;++step)\
    \ {\n        if (fc<=fd) {\n            b=d;fb=fd;d=c;fd=fc;\n            if (done())\
    \ return finish(GoldenMinimumStatus::tolerance);\n            if (step+1==max_steps)\
    \ break;\n            const R next=std::lerp(a,b,1-G);\n            if (!(a<next&&next<d))\
    \ return finish(GoldenMinimumStatus::resolution);\n            c=next;fc=eval(c);\n\
    \        } else {\n            a=c;fa=fc;c=d;fc=fd;\n            if (done()) return\
    \ finish(GoldenMinimumStatus::tolerance);\n            if (step+1==max_steps)\
    \ break;\n            const R next=std::lerp(a,b,G);\n            if (!(c<next&&next<b))\
    \ return finish(GoldenMinimumStatus::resolution);\n            d=next;fd=eval(d);\n\
    \        }\n    }\n    return finish(GoldenMinimumStatus::budget);\n}\n\n} //\
    \ namespace eez::daily\n#line 2 \"tests/daily_golden_section_minimum.cpp\"\n#include\
    \ <cassert>\n#include <limits>\n#include <random>\n\nusing namespace eez::daily;\n\
    using R=long double;\n\nint main() {\n    std::mt19937 rng(523929);\n    for (unsigned\
    \ z=0;z<4300;++z) {\n        const R target=(int(rng()%100001)-50000)/1000.L;\n\
    \        const R a=target-(1+rng()%1000)/100.L,b=target+(1+rng()%1000)/100.L;\n\
    \        const R l=0.01L+(rng()%156)/10.L,r=0.01L+(rng()%156)/10.L;\n        const\
    \ R gap=z%5==0?std::min(target-a,b-target)/4:0;\n        std::size_t calls=0;\n\
    \        const auto f=[&](R x){\n            ++calls;\n            assert(a<=x&&x<=b);\n\
    \            if (x<target-gap) { const R dx=target-gap-x;return (z%3?dx*dx:dx)*l;\
    \ }\n            if (x>target+gap) { const R dx=x-target-gap;return (z%3?dx*dx:dx)*r;\
    \ }\n            return 0.L;\n        };\n        const auto ans=golden_section_minimum(f,a,b,1e-13L,1e-16L);\n\
    \        assert(ans.status==GoldenMinimumStatus::tolerance);\n        assert(ans.left<=target+gap&&ans.right>=target-gap&&ans.left<=ans.best&&ans.best<=ans.right);\n\
    \        assert(ans.right-ans.left<2e-13L);\n        assert(ans.evaluations==calls&&calls<120&&f(ans.best)==ans.f_best);\n\
    \    }\n    const auto inc=golden_section_minimum([](R x){return x;},-6,7);\n\
    \    assert(inc.left==-6&&inc.best==-6&&inc.f_best==-6);\n    const auto dec=golden_section_minimum([](R\
    \ x){return -x;},-6,7);\n    assert(dec.right==7&&dec.best==7&&dec.f_best==-7);\n\
    \    const auto near=std::nextafter(1.L,2.L);\n    const auto precision=golden_section_minimum([](R\
    \ x){return x;},1,near,0,0);\n    assert(precision.status==GoldenMinimumStatus::resolution&&precision.evaluations==2&&precision.best==1);\n\
    \    const auto stop=golden_section_minimum([](R x){return x*x;},-2,3,0,0,5);\n\
    \    assert(stop.status==GoldenMinimumStatus::budget&&stop.left<=0&&0<=stop.right&&stop.evaluations==8);\n\
    \    const auto point=golden_section_minimum([](R x){return x*x;},8,8);\n    assert(point.status==GoldenMinimumStatus::tolerance&&point.evaluations==1&&point.f_best==64);\n\
    \    const R max=std::numeric_limits<R>::max();\n    const auto wide=golden_section_minimum([&](R\
    \ x){const auto y=x/max;return y*y;},-max,max,max*1e-12L,0);\n    assert(wide.status==GoldenMinimumStatus::tolerance&&wide.left<=0&&wide.right>=0);\n\
    \    const auto flat=golden_section_minimum([](R){return 0;},-9,12);\n    assert(flat.status==GoldenMinimumStatus::tolerance&&flat.left<=flat.best&&flat.best<=flat.right);\n\
    \    try { (void)golden_section_minimum([](R){return 0;},4,3);assert(false); }\n\
    \    catch (const std::invalid_argument&) {}\n    try { (void)golden_section_minimum([](R){return\
    \ std::numeric_limits<R>::infinity();},0,1);assert(false); }\n    catch (const\
    \ std::domain_error&) {}\n}\n"
  code: "#include \"../daily/optimization/GoldenSectionMinimum.hpp\"\n#include <cassert>\n\
    #include <limits>\n#include <random>\n\nusing namespace eez::daily;\nusing R=long\
    \ double;\n\nint main() {\n    std::mt19937 rng(523929);\n    for (unsigned z=0;z<4300;++z)\
    \ {\n        const R target=(int(rng()%100001)-50000)/1000.L;\n        const R\
    \ a=target-(1+rng()%1000)/100.L,b=target+(1+rng()%1000)/100.L;\n        const\
    \ R l=0.01L+(rng()%156)/10.L,r=0.01L+(rng()%156)/10.L;\n        const R gap=z%5==0?std::min(target-a,b-target)/4:0;\n\
    \        std::size_t calls=0;\n        const auto f=[&](R x){\n            ++calls;\n\
    \            assert(a<=x&&x<=b);\n            if (x<target-gap) { const R dx=target-gap-x;return\
    \ (z%3?dx*dx:dx)*l; }\n            if (x>target+gap) { const R dx=x-target-gap;return\
    \ (z%3?dx*dx:dx)*r; }\n            return 0.L;\n        };\n        const auto\
    \ ans=golden_section_minimum(f,a,b,1e-13L,1e-16L);\n        assert(ans.status==GoldenMinimumStatus::tolerance);\n\
    \        assert(ans.left<=target+gap&&ans.right>=target-gap&&ans.left<=ans.best&&ans.best<=ans.right);\n\
    \        assert(ans.right-ans.left<2e-13L);\n        assert(ans.evaluations==calls&&calls<120&&f(ans.best)==ans.f_best);\n\
    \    }\n    const auto inc=golden_section_minimum([](R x){return x;},-6,7);\n\
    \    assert(inc.left==-6&&inc.best==-6&&inc.f_best==-6);\n    const auto dec=golden_section_minimum([](R\
    \ x){return -x;},-6,7);\n    assert(dec.right==7&&dec.best==7&&dec.f_best==-7);\n\
    \    const auto near=std::nextafter(1.L,2.L);\n    const auto precision=golden_section_minimum([](R\
    \ x){return x;},1,near,0,0);\n    assert(precision.status==GoldenMinimumStatus::resolution&&precision.evaluations==2&&precision.best==1);\n\
    \    const auto stop=golden_section_minimum([](R x){return x*x;},-2,3,0,0,5);\n\
    \    assert(stop.status==GoldenMinimumStatus::budget&&stop.left<=0&&0<=stop.right&&stop.evaluations==8);\n\
    \    const auto point=golden_section_minimum([](R x){return x*x;},8,8);\n    assert(point.status==GoldenMinimumStatus::tolerance&&point.evaluations==1&&point.f_best==64);\n\
    \    const R max=std::numeric_limits<R>::max();\n    const auto wide=golden_section_minimum([&](R\
    \ x){const auto y=x/max;return y*y;},-max,max,max*1e-12L,0);\n    assert(wide.status==GoldenMinimumStatus::tolerance&&wide.left<=0&&wide.right>=0);\n\
    \    const auto flat=golden_section_minimum([](R){return 0;},-9,12);\n    assert(flat.status==GoldenMinimumStatus::tolerance&&flat.left<=flat.best&&flat.best<=flat.right);\n\
    \    try { (void)golden_section_minimum([](R){return 0;},4,3);assert(false); }\n\
    \    catch (const std::invalid_argument&) {}\n    try { (void)golden_section_minimum([](R){return\
    \ std::numeric_limits<R>::infinity();},0,1);assert(false); }\n    catch (const\
    \ std::domain_error&) {}\n}\n"
  dependsOn:
  - daily/optimization/GoldenSectionMinimum.hpp
  isVerificationFile: false
  path: tests/daily_golden_section_minimum.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_golden_section_minimum.cpp
layout: document
redirect_from:
- /library/tests/daily_golden_section_minimum.cpp
- /library/tests/daily_golden_section_minimum.cpp.html
title: tests/daily_golden_section_minimum.cpp
---
