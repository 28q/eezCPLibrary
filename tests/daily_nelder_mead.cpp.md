---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/optimization/NelderMead.hpp
    title: "Nelder\u2013Mead \u6CD5"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/optimization/NelderMead.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/NelderMead.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <concepts>\n#include <cstddef>\n\
    #include <limits>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<std::floating_point Real>\n\
    struct NelderMeadResult {\n    std::vector<Real> point;\n    Real value;\n   \
    \ std::size_t iterations,evaluations;\n    bool converged;\n};\n\n// Local derivative-free\
    \ minimization. The user provides all n+1 simplex vertices.\ntemplate<std::floating_point\
    \ Real,class Function>\nNelderMeadResult<Real> nelder_mead(std::vector<std::vector<Real>>\
    \ simplex,Function objective,\n    Real x_tolerance,Real f_tolerance,std::size_t\
    \ max_iterations) {\n    struct Vertex { std::vector<Real> x; Real f; };\n   \
    \ if (simplex.size()<2||!(x_tolerance>=0)||!(f_tolerance>=0)||\n        !std::isfinite(x_tolerance)||!std::isfinite(f_tolerance))\n\
    \        throw std::invalid_argument(\"Nelder-Mead parameters\");\n    const auto\
    \ n=simplex.size()-1;\n    const Real inf=std::numeric_limits<Real>::infinity();\n\
    \    auto finite=[](Real x) { return std::isfinite(x); };\n    for (const auto&\
    \ x:simplex)\n        if (x.size()!=n||!std::all_of(x.begin(),x.end(),finite))\n\
    \            throw std::invalid_argument(\"Nelder-Mead simplex dimensions or coordinates\"\
    );\n    std::size_t evaluations=0;\n    auto evaluate=[&](const std::vector<Real>&\
    \ x) -> Real {\n        if (!std::all_of(x.begin(),x.end(),finite)) return inf;\n\
    \        ++evaluations;\n        const Real f=objective(std::span<const Real>(x));\n\
    \        return finite(f)?f:inf;\n    };\n    std::vector<Vertex> vertices;\n\
    \    vertices.reserve(n+1);\n    for (auto& x:simplex) {\n        const Real f=evaluate(x);\n\
    \        if (!finite(f)) throw std::invalid_argument(\"Nelder-Mead initial objective\
    \ is not finite\");\n        vertices.push_back({std::move(x),f});\n    }\n  \
    \  auto trial=[&](const std::vector<Real>& a,const std::vector<Real>& b,Real weight)\
    \ {\n        std::vector<Real> x(n);\n        for (std::size_t j=0;j<n;++j) x[j]=std::lerp(a[j],b[j],weight);\n\
    \        const Real f=evaluate(x);\n        return Vertex{std::move(x),f};\n \
    \   };\n    std::vector<Real> center(n);\n    for (std::size_t iteration=0;;++iteration)\
    \ {\n        std::sort(vertices.begin(),vertices.end(),[](const auto& a,const\
    \ auto& b){return a.f<b.f;});\n        const auto& best=vertices.front();\n  \
    \      auto& worst=vertices.back();\n        bool converged=worst.f-best.f<=f_tolerance;\n\
    \        if (converged)\n            for (std::size_t i=1;i<=n&&converged;++i)\n\
    \                for (std::size_t j=0;j<n;++j)\n                    if (std::abs(vertices[i].x[j]-best.x[j])>x_tolerance)\
    \ { converged=false; break; }\n        if (converged||iteration==max_iterations)\n\
    \            return {best.x,best.f,iteration,evaluations,converged};\n       \
    \ center=best.x;\n        for (std::size_t i=1;i<n;++i)\n            for (std::size_t\
    \ j=0;j<n;++j)\n                center[j]=std::lerp(center[j],vertices[i].x[j],Real{1}/static_cast<Real>(i+1));\n\
    \        auto reflected=trial(center,worst.x,Real{-1});\n        if (reflected.f<best.f)\
    \ {\n            auto expanded=trial(center,worst.x,Real{-2});\n            worst=expanded.f<reflected.f?std::move(expanded):std::move(reflected);\n\
    \        } else if (reflected.f<vertices[n-1].f) {\n            worst=std::move(reflected);\n\
    \        } else {\n            const bool outside=reflected.f<worst.f;\n     \
    \       auto contracted=trial(center,worst.x,outside?Real{-0.5}:Real{0.5});\n\
    \            if ((outside&&contracted.f<=reflected.f)||(!outside&&contracted.f<worst.f))\n\
    \                worst=std::move(contracted);\n            else\n            \
    \    for (std::size_t i=1;i<=n;++i) vertices[i]=trial(best.x,vertices[i].x,Real{0.5});\n\
    \        }\n    }\n}\n\n} // namespace eez::daily\n#line 2 \"tests/daily_nelder_mead.cpp\"\
    \n#include <array>\n#include <cassert>\n#include <random>\n\nint main() {\n  \
    \  using eez::daily::nelder_mead;\n    using V=std::vector<double>;\n    using\
    \ S=std::span<const double>;\n    // Analytic minimizers of random nonseparable\
    \ positive-definite quadratics.\n    std::mt19937 rng(210545);\n    auto rnd=[&](int\
    \ hi){return static_cast<int>(rng()%static_cast<unsigned>(hi));};\n    for (int\
    \ z=0;z<550;++z) {\n        const std::size_t n=static_cast<std::size_t>(1+rnd(6));\n\
    \        V target(n),initial(n),cross(n);\n        for (std::size_t i=0;i<n;++i)\
    \ {\n            target[i]=rnd(201)-100;\n            initial[i]=target[i]+rnd(61)-30;\n\
    \            cross[i]=(rnd(201)-100)*0.01;\n        }\n        double scale=(1+rnd(7))*0.5;\n\
    \        auto f=[&](S x) {\n            double sum=0,v=0;\n            for (std::size_t\
    \ i=0;i<n;++i) {\n                const double d=x[i]-target[i];\n           \
    \     sum+=d*d*(static_cast<double>(i)+1);\n                v+=d*cross[i];\n \
    \           }\n            return scale*sum+v*v;\n        };\n        std::vector<V>\
    \ simplex(n+1,initial);\n        for (std::size_t i=0;i<n;++i) simplex[i+1][i]+=1+rnd(9);\n\
    \        auto r=nelder_mead(simplex,f,1e-8,1e-11,2200);\n        assert(r.converged&&r.value<1e-13&&f(r.point)==r.value);\n\
    \        for (std::size_t i=0;i<n;++i) assert(std::abs(r.point[i]-target[i])<1e-6);\n\
    \    }\n    auto rb=[](S x){return std::pow(1-x[0],2)+100*std::pow(x[1]-x[0]*x[0],2);};\n\
    \    auto r=nelder_mead<double>({{-1.2,1},{-1,1},{-1.2,1.2}},rb,1e-9,1e-12,3000);\n\
    \    assert(r.converged&&r.value<1e-14&&std::abs(r.point[0]-1)<1e-6);\n    //\
    \ Exact one-step independent fixture for each decision in one dimension.\n   \
    \ // Table values for x = -2,-1,-1/2,0,1/2,1.\n    for (std::array<double,8> row:\
    \ {\n            std::array<double,8>{-2,-1,0,1,2,3,-2,4}, // expansion\n    \
    \        {-0.5,-1,0,1,2,3,-1,4},                 // expansion rejected\n     \
    \       {9,2,1,0,4,3,0,4},                      // outside contraction\n     \
    \       {9,4,8,0,1,3,0,4},                      // inside contraction\n      \
    \      {9,4,8,0,3,3,0,5}}) {                   // unsuccessful contraction ->\
    \ shrink\n        auto f=[&](S x) {\n            const double k=x[0];\n      \
    \      if(k==-2) return row[0];\n            if(k==-1) return row[1];\n      \
    \      if(k==-0.5) return row[2];\n            if(k==0) return row[3];\n     \
    \       if(k==0.5) return row[4];\n            assert(k==1);\n            return\
    \ row[5];\n        };\n        auto p=nelder_mead<double>({{0},{1}},f,0.,0.,1);\n\
    \        assert(p.iterations==1&&p.evaluations==row[7]&&p.point[0]==row[6]);\n\
    \    }\n    // Dimension two ordinary reflection branch; record each objective\
    \ argument.\n    std::vector<V> calls;\n    auto trace=[&](S x) {\n        calls.emplace_back(x.begin(),x.end());\n\
    \        return x[1]<0 ? 0.5 : x[0]/2+2*x[1];\n    };\n    auto q=nelder_mead<double>({{0,0},{2,0},{0,2}},trace,0.,0.,1);\n\
    \    assert(q.evaluations==4 && calls[3]==V({2,-2}));\n    auto barrier=[](S x)\
    \ { return x[0]<0 ? std::numeric_limits<double>::quiet_NaN() :\n        (x[0]-0.25)*(x[0]-0.25);\
    \ };\n    r=nelder_mead<double>({{0},{1}},barrier,1e-10,1e-13,200);\n    assert(r.converged&&r.point[0]==0.25);\n\
    \    r=nelder_mead<double>({{0},{1}},barrier,0.,0.,0);\n    assert(!r.converged&&r.evaluations==2&&r.iterations==0);\n\
    \    auto flat=[](S){return 10.;};\n    r=nelder_mead<double>({{-1e300},{1e300}},flat,1e295,0.,100);\n\
    \    assert(r.converged&&r.iterations>10);\n    for (auto invalid:std::vector<std::vector<V>>{{},{{0},{1,2}},{{-1},{1}},{{INFINITY},{1}}})\
    \ {\n        try { (void)nelder_mead(invalid,barrier,1e-8,1e-8,10); assert(false);\
    \ }\n        catch (const std::invalid_argument&) {}\n    }\n}\n"
  code: "#include \"../daily/optimization/NelderMead.hpp\"\n#include <array>\n#include\
    \ <cassert>\n#include <random>\n\nint main() {\n    using eez::daily::nelder_mead;\n\
    \    using V=std::vector<double>;\n    using S=std::span<const double>;\n    //\
    \ Analytic minimizers of random nonseparable positive-definite quadratics.\n \
    \   std::mt19937 rng(210545);\n    auto rnd=[&](int hi){return static_cast<int>(rng()%static_cast<unsigned>(hi));};\n\
    \    for (int z=0;z<550;++z) {\n        const std::size_t n=static_cast<std::size_t>(1+rnd(6));\n\
    \        V target(n),initial(n),cross(n);\n        for (std::size_t i=0;i<n;++i)\
    \ {\n            target[i]=rnd(201)-100;\n            initial[i]=target[i]+rnd(61)-30;\n\
    \            cross[i]=(rnd(201)-100)*0.01;\n        }\n        double scale=(1+rnd(7))*0.5;\n\
    \        auto f=[&](S x) {\n            double sum=0,v=0;\n            for (std::size_t\
    \ i=0;i<n;++i) {\n                const double d=x[i]-target[i];\n           \
    \     sum+=d*d*(static_cast<double>(i)+1);\n                v+=d*cross[i];\n \
    \           }\n            return scale*sum+v*v;\n        };\n        std::vector<V>\
    \ simplex(n+1,initial);\n        for (std::size_t i=0;i<n;++i) simplex[i+1][i]+=1+rnd(9);\n\
    \        auto r=nelder_mead(simplex,f,1e-8,1e-11,2200);\n        assert(r.converged&&r.value<1e-13&&f(r.point)==r.value);\n\
    \        for (std::size_t i=0;i<n;++i) assert(std::abs(r.point[i]-target[i])<1e-6);\n\
    \    }\n    auto rb=[](S x){return std::pow(1-x[0],2)+100*std::pow(x[1]-x[0]*x[0],2);};\n\
    \    auto r=nelder_mead<double>({{-1.2,1},{-1,1},{-1.2,1.2}},rb,1e-9,1e-12,3000);\n\
    \    assert(r.converged&&r.value<1e-14&&std::abs(r.point[0]-1)<1e-6);\n    //\
    \ Exact one-step independent fixture for each decision in one dimension.\n   \
    \ // Table values for x = -2,-1,-1/2,0,1/2,1.\n    for (std::array<double,8> row:\
    \ {\n            std::array<double,8>{-2,-1,0,1,2,3,-2,4}, // expansion\n    \
    \        {-0.5,-1,0,1,2,3,-1,4},                 // expansion rejected\n     \
    \       {9,2,1,0,4,3,0,4},                      // outside contraction\n     \
    \       {9,4,8,0,1,3,0,4},                      // inside contraction\n      \
    \      {9,4,8,0,3,3,0,5}}) {                   // unsuccessful contraction ->\
    \ shrink\n        auto f=[&](S x) {\n            const double k=x[0];\n      \
    \      if(k==-2) return row[0];\n            if(k==-1) return row[1];\n      \
    \      if(k==-0.5) return row[2];\n            if(k==0) return row[3];\n     \
    \       if(k==0.5) return row[4];\n            assert(k==1);\n            return\
    \ row[5];\n        };\n        auto p=nelder_mead<double>({{0},{1}},f,0.,0.,1);\n\
    \        assert(p.iterations==1&&p.evaluations==row[7]&&p.point[0]==row[6]);\n\
    \    }\n    // Dimension two ordinary reflection branch; record each objective\
    \ argument.\n    std::vector<V> calls;\n    auto trace=[&](S x) {\n        calls.emplace_back(x.begin(),x.end());\n\
    \        return x[1]<0 ? 0.5 : x[0]/2+2*x[1];\n    };\n    auto q=nelder_mead<double>({{0,0},{2,0},{0,2}},trace,0.,0.,1);\n\
    \    assert(q.evaluations==4 && calls[3]==V({2,-2}));\n    auto barrier=[](S x)\
    \ { return x[0]<0 ? std::numeric_limits<double>::quiet_NaN() :\n        (x[0]-0.25)*(x[0]-0.25);\
    \ };\n    r=nelder_mead<double>({{0},{1}},barrier,1e-10,1e-13,200);\n    assert(r.converged&&r.point[0]==0.25);\n\
    \    r=nelder_mead<double>({{0},{1}},barrier,0.,0.,0);\n    assert(!r.converged&&r.evaluations==2&&r.iterations==0);\n\
    \    auto flat=[](S){return 10.;};\n    r=nelder_mead<double>({{-1e300},{1e300}},flat,1e295,0.,100);\n\
    \    assert(r.converged&&r.iterations>10);\n    for (auto invalid:std::vector<std::vector<V>>{{},{{0},{1,2}},{{-1},{1}},{{INFINITY},{1}}})\
    \ {\n        try { (void)nelder_mead(invalid,barrier,1e-8,1e-8,10); assert(false);\
    \ }\n        catch (const std::invalid_argument&) {}\n    }\n}\n"
  dependsOn:
  - daily/optimization/NelderMead.hpp
  isVerificationFile: false
  path: tests/daily_nelder_mead.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_nelder_mead.cpp
layout: document
redirect_from:
- /library/tests/daily_nelder_mead.cpp
- /library/tests/daily_nelder_mead.cpp.html
title: tests/daily_nelder_mead.cpp
---
