---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/optimization/LimitedMemoryBFGS.hpp
    title: "\u7121\u5236\u7D04\u306E\u5C40\u6240\u6700\u5C0F\u5316 L-BFGS"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/optimization/LimitedMemoryBFGS.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/LimitedMemoryBFGS.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <deque>\n\
    #include <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nenum class LBFGSStatus { converged,iteration_limit,line_search_failed,breakdown\
    \ };\nstruct LBFGSOptions {\n    std::size_t memory=8,max_iterations=300,max_backtracks=40;\n\
    \    long double gradient_tolerance=1e-8L,initial_step=1,armijo=1e-4L;\n};\nstruct\
    \ LBFGSEvaluation {\n    long double value;\n    std::vector<long double> gradient;\n\
    };\nstruct LBFGSResult {\n    std::vector<long double> x;\n    long double value,gradient_norm;\n\
    \    std::size_t iterations=0,evaluations=0;\n    LBFGSStatus status=LBFGSStatus::breakdown;\n\
    };\n\n// Smooth unconstrained local minimization with objective and gradient callback.\n\
    template<class Evaluate>\nLBFGSResult limited_memory_bfgs(Evaluate&& evaluate,std::vector<long\
    \ double> initial,\n                                LBFGSOptions options={}) {\n\
    \    using R=long double;\n    using V=std::vector<R>;\n    const auto n=initial.size();\n\
    \    const auto finite=[](const V& v) {\n        return std::all_of(v.begin(),v.end(),[](R\
    \ x){return std::isfinite(x);});\n    };\n    if (!finite(initial)||!options.max_backtracks||\n\
    \        !(options.gradient_tolerance>=0&&std::isfinite(options.gradient_tolerance))||\n\
    \        !(options.initial_step>0&&std::isfinite(options.initial_step))||\n  \
    \      !(options.armijo>0&&options.armijo<1))\n        throw std::invalid_argument(\"\
    invalid L-BFGS options or initial point\");\n    const auto norm=[](const V& v)\
    \ {\n        R s=0;\n        for (const auto x:v) s=std::hypot(s,x);\n       \
    \ return s;\n    };\n    const auto dot=[&](const V& a,const V& b) {\n       \
    \ R x=0;\n        for (std::size_t i=0;i<n;++i) x=std::fma(a[i],b[i],x);\n   \
    \     return x;\n    };\n    const auto axpy=[&](V& a,R factor,const V& b) {\n\
    \        for (std::size_t i=0;i<n;++i) a[i]=std::fma(factor,b[i],a[i]);\n    };\n\
    \    const R inf=std::numeric_limits<R>::infinity();\n    LBFGSResult out{std::move(initial),inf,inf};\n\
    \    const auto call=[&](const V& point) {\n        LBFGSEvaluation e=evaluate(point);\n\
    \        ++out.evaluations;\n        if (e.gradient.size()!=n) throw std::invalid_argument(\"\
    invalid L-BFGS gradient size\");\n        return e;\n    };\n    auto current=call(out.x);\n\
    \    if (!std::isfinite(current.value)||!finite(current.gradient)) return out;\n\
    \    out.value=current.value;\n    out.gradient_norm=norm(current.gradient);\n\
    \    if (!std::isfinite(out.gradient_norm)) return out;\n\n    struct Update {\
    \ V s,y; R rho,scale; };\n    std::deque<Update> history;\n    V trial(n),direction;\n\
    \    LBFGSEvaluation next{0,{}};\n    R next_norm=0;\n    const auto line_search=[&](R\
    \ slope) {\n        R step=options.initial_step;\n        for (std::size_t k=0;k<options.max_backtracks&&step>0;++k,step/=2)\
    \ {\n            for (std::size_t i=0;i<n;++i) trial[i]=std::fma(step,direction[i],out.x[i]);\n\
    \            if (trial==out.x) break;\n            if (!finite(trial)) continue;\n\
    \            next=call(trial);\n            if (!std::isfinite(next.value)||!finite(next.gradient))\
    \ continue;\n            if (!(next.value<current.value&&\n                  next.value<=std::fma(options.armijo*step,slope,current.value)))\
    \ continue;\n            next_norm=norm(next.gradient);\n            if (std::isfinite(next_norm))\
    \ return true;\n        }\n        return false;\n    };\n\n    for (;;) {\n \
    \       if (out.gradient_norm<=options.gradient_tolerance) {\n            out.status=LBFGSStatus::converged;\n\
    \            return out;\n        }\n        if (out.iterations==options.max_iterations)\
    \ {\n            out.status=LBFGSStatus::iteration_limit;\n            return\
    \ out;\n        }\n\n        direction=current.gradient;\n        V alpha(history.size());\n\
    \        for (std::size_t i=history.size();i-->0;) {\n            const auto&\
    \ h=history[i];\n            alpha[i]=h.rho*dot(h.s,direction);\n            axpy(direction,-alpha[i],h.y);\n\
    \        }\n        if (!history.empty()) for (auto& x:direction) x*=history.back().scale;\n\
    \        for (std::size_t i=0;i<history.size();++i) {\n            const auto&\
    \ h=history[i];\n            const R beta=h.rho*dot(h.y,direction);\n        \
    \    axpy(direction,alpha[i]-beta,h.s);\n        }\n        for (auto& x:direction)\
    \ x=-x;\n        R slope=dot(current.gradient,direction);\n        const auto\
    \ valid_slope=[](R x){return std::isfinite(x)&&x<0;};\n        const auto steepest=[&]{\n\
    \            history.clear();\n            direction=current.gradient;\n     \
    \       for (auto& x:direction) x=-x;\n            slope=dot(current.gradient,direction);\n\
    \        };\n        if (!valid_slope(slope)||!finite(direction)) steepest();\n\
    \        if (!valid_slope(slope)) return out;\n        bool accepted=line_search(slope);\n\
    \        if (!accepted&&!history.empty()) {\n            steepest();\n       \
    \     if (valid_slope(slope)) accepted=line_search(slope);\n        }\n      \
    \  if (!accepted) { out.status=LBFGSStatus::line_search_failed;return out; }\n\
    \n        if (options.memory) {\n            V s(n),y(n);\n            for (std::size_t\
    \ i=0;i<n;++i) {\n                s[i]=trial[i]-out.x[i];y[i]=next.gradient[i]-current.gradient[i];\n\
    \            }\n            const R sy=dot(s,y),ns=norm(s),ny=norm(y);\n     \
    \       const R cutoff=(32*std::numeric_limits<R>::epsilon()*ns)*ny;\n       \
    \     if (std::isfinite(sy)&&sy>cutoff&&ny>0) {\n                const R scale=(sy/ny)/ny,rho=1/sy;\n\
    \                if (scale>0&&std::isfinite(scale)&&std::isfinite(rho)) {\n  \
    \                  if (history.size()==options.memory) history.pop_front();\n\
    \                    history.push_back({std::move(s),std::move(y),rho,scale});\n\
    \                }\n            }\n        }\n        out.x.swap(trial);\n   \
    \     current=std::move(next);\n        out.value=current.value;\n        out.gradient_norm=next_norm;\n\
    \        ++out.iterations;\n    }\n}\n\n} // namespace eez::daily\n#line 2 \"\
    tests/daily_limited_memory_bfgs.cpp\"\n#include <cassert>\n#line 4 \"tests/daily_limited_memory_bfgs.cpp\"\
    \n#include <random>\n#include <span>\n\nusing namespace eez::daily;\nusing R=long\
    \ double;\nusing V=std::vector<R>;\n\nint main() {\n    std::mt19937 rng(240887);\n\
    \    for (int z=0;z<1400;++z) {\n        const auto n=1+rng()%17;\n        V target(n),start(n),slope(n),coupling(n);\n\
    \        for (std::size_t i=0;i<n;++i) {\n            target[i]=(int(rng()%280)-140)/13.L;\n\
    \            start[i]=(int(rng()%280)-140)/17.L;\n            slope[i]=1+(rng()%60)/10.L;\n\
    \            coupling[i]=(int(rng()%280)-140)/170.L;\n        }\n        std::size_t\
    \ calls=0;\n        const auto f=[&](std::span<const R> x) {\n            ++calls;\n\
    \            R value=0,projection=0;\n            V g(n);\n            for (std::size_t\
    \ i=0;i<n;++i) {\n                const R d=x[i]-target[i];\n                g[i]=d*slope[i];\n\
    \                value+=d*g[i]/2;\n                projection+=d*coupling[i];\n\
    \            }\n            for (std::size_t i=0;i<n;++i) g[i]+=projection*coupling[i];\n\
    \            value+=projection*projection/2;\n            return LBFGSEvaluation{value,std::move(g)};\n\
    \        };\n        const auto opt=limited_memory_bfgs(f,start,{z%4?9U:0U,400,35,1e-9L,z%4?1.L:0.08L,1e-4L});\n\
    \        assert(opt.status==LBFGSStatus::converged&&opt.evaluations==calls);\n\
    \        assert(opt.value<1e-16L&&opt.gradient_norm<=1e-9L);\n        for (std::size_t\
    \ i=0;i<n;++i) assert(std::abs(opt.x[i]-target[i])<1e-8L);\n    }\n    const auto\
    \ rosen=[](std::span<const R> x) {\n        const auto b=x[1]-x[0]*x[0],c=1-x[0];\n\
    \        return LBFGSEvaluation{100*b*b+c*c,V{-400*x[0]*b-2*c,200*b}};\n    };\n\
    \    const auto valley=limited_memory_bfgs(rosen,{-1.2L,1},{10,3000,50,1e-9L,1,1e-4L});\n\
    \    assert(valley.status==LBFGSStatus::converged&&valley.value<1e-16L);\n   \
    \ assert(std::abs(valley.x[0]-1)<1e-8L&&std::abs(valley.x[1]-1)<1e-8L);\n    const\
    \ auto limit=limited_memory_bfgs(rosen,{-1.2L,1},{8,0});\n    assert(limit.status==LBFGSStatus::iteration_limit&&limit.evaluations==1);\n\
    \n    unsigned outside=0;\n    const auto barrier=[&](std::span<const R> x) {\n\
    \        if (x[0]<=0) {++outside;return LBFGSEvaluation{std::numeric_limits<R>::infinity(),V(1)};}\n\
    \        const auto d=x[0]-0.02L;\n        return LBFGSEvaluation{d*d/2-0.001L*std::log(x[0]),V{d-0.001L/x[0]}};\n\
    \    };\n    const auto domain=limited_memory_bfgs(barrier,{1},{8,500,55,1e-8L,20,1e-4L});\n\
    \    const auto analytic=(0.02L+std::sqrt(0.0004L+0.004L))/2;\n    assert(domain.status==LBFGSStatus::converged&&outside&&std::abs(domain.x[0]-analytic)<1e-7L);\n\
    \    const auto open=[](std::span<const R> x) {\n        return LBFGSEvaluation{x[0]>=0?x[0]:std::numeric_limits<R>::infinity(),V{1}};\n\
    \    };\n    const auto blocked=limited_memory_bfgs(open,{0},{8,500,5});\n   \
    \ assert(blocked.status==LBFGSStatus::line_search_failed&&blocked.x[0]==0&&blocked.evaluations==6);\n\
    \    const auto nonfinite=limited_memory_bfgs(open,{-1});\n    assert(nonfinite.status==LBFGSStatus::breakdown);\n\
    \    try { (void)limited_memory_bfgs(rosen,{0,0},{8,300,0});assert(false); }\n\
    \    catch (const std::invalid_argument&) {}\n    try { (void)limited_memory_bfgs([](std::span<const\
    \ R>){return LBFGSEvaluation{0,{}};},{1});assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n}\n"
  code: "#include \"../daily/optimization/LimitedMemoryBFGS.hpp\"\n#include <cassert>\n\
    #include <limits>\n#include <random>\n#include <span>\n\nusing namespace eez::daily;\n\
    using R=long double;\nusing V=std::vector<R>;\n\nint main() {\n    std::mt19937\
    \ rng(240887);\n    for (int z=0;z<1400;++z) {\n        const auto n=1+rng()%17;\n\
    \        V target(n),start(n),slope(n),coupling(n);\n        for (std::size_t\
    \ i=0;i<n;++i) {\n            target[i]=(int(rng()%280)-140)/13.L;\n         \
    \   start[i]=(int(rng()%280)-140)/17.L;\n            slope[i]=1+(rng()%60)/10.L;\n\
    \            coupling[i]=(int(rng()%280)-140)/170.L;\n        }\n        std::size_t\
    \ calls=0;\n        const auto f=[&](std::span<const R> x) {\n            ++calls;\n\
    \            R value=0,projection=0;\n            V g(n);\n            for (std::size_t\
    \ i=0;i<n;++i) {\n                const R d=x[i]-target[i];\n                g[i]=d*slope[i];\n\
    \                value+=d*g[i]/2;\n                projection+=d*coupling[i];\n\
    \            }\n            for (std::size_t i=0;i<n;++i) g[i]+=projection*coupling[i];\n\
    \            value+=projection*projection/2;\n            return LBFGSEvaluation{value,std::move(g)};\n\
    \        };\n        const auto opt=limited_memory_bfgs(f,start,{z%4?9U:0U,400,35,1e-9L,z%4?1.L:0.08L,1e-4L});\n\
    \        assert(opt.status==LBFGSStatus::converged&&opt.evaluations==calls);\n\
    \        assert(opt.value<1e-16L&&opt.gradient_norm<=1e-9L);\n        for (std::size_t\
    \ i=0;i<n;++i) assert(std::abs(opt.x[i]-target[i])<1e-8L);\n    }\n    const auto\
    \ rosen=[](std::span<const R> x) {\n        const auto b=x[1]-x[0]*x[0],c=1-x[0];\n\
    \        return LBFGSEvaluation{100*b*b+c*c,V{-400*x[0]*b-2*c,200*b}};\n    };\n\
    \    const auto valley=limited_memory_bfgs(rosen,{-1.2L,1},{10,3000,50,1e-9L,1,1e-4L});\n\
    \    assert(valley.status==LBFGSStatus::converged&&valley.value<1e-16L);\n   \
    \ assert(std::abs(valley.x[0]-1)<1e-8L&&std::abs(valley.x[1]-1)<1e-8L);\n    const\
    \ auto limit=limited_memory_bfgs(rosen,{-1.2L,1},{8,0});\n    assert(limit.status==LBFGSStatus::iteration_limit&&limit.evaluations==1);\n\
    \n    unsigned outside=0;\n    const auto barrier=[&](std::span<const R> x) {\n\
    \        if (x[0]<=0) {++outside;return LBFGSEvaluation{std::numeric_limits<R>::infinity(),V(1)};}\n\
    \        const auto d=x[0]-0.02L;\n        return LBFGSEvaluation{d*d/2-0.001L*std::log(x[0]),V{d-0.001L/x[0]}};\n\
    \    };\n    const auto domain=limited_memory_bfgs(barrier,{1},{8,500,55,1e-8L,20,1e-4L});\n\
    \    const auto analytic=(0.02L+std::sqrt(0.0004L+0.004L))/2;\n    assert(domain.status==LBFGSStatus::converged&&outside&&std::abs(domain.x[0]-analytic)<1e-7L);\n\
    \    const auto open=[](std::span<const R> x) {\n        return LBFGSEvaluation{x[0]>=0?x[0]:std::numeric_limits<R>::infinity(),V{1}};\n\
    \    };\n    const auto blocked=limited_memory_bfgs(open,{0},{8,500,5});\n   \
    \ assert(blocked.status==LBFGSStatus::line_search_failed&&blocked.x[0]==0&&blocked.evaluations==6);\n\
    \    const auto nonfinite=limited_memory_bfgs(open,{-1});\n    assert(nonfinite.status==LBFGSStatus::breakdown);\n\
    \    try { (void)limited_memory_bfgs(rosen,{0,0},{8,300,0});assert(false); }\n\
    \    catch (const std::invalid_argument&) {}\n    try { (void)limited_memory_bfgs([](std::span<const\
    \ R>){return LBFGSEvaluation{0,{}};},{1});assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n}\n"
  dependsOn:
  - daily/optimization/LimitedMemoryBFGS.hpp
  isVerificationFile: false
  path: tests/daily_limited_memory_bfgs.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_limited_memory_bfgs.cpp
layout: document
redirect_from:
- /library/tests/daily_limited_memory_bfgs.cpp
- /library/tests/daily_limited_memory_bfgs.cpp.html
title: tests/daily_limited_memory_bfgs.cpp
---
