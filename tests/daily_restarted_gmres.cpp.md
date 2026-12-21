---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/linear-algebra/RestartedGMRES.hpp
    title: "\u518D\u59CB\u52D5\u4ED8\u304D GMRES"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/linear-algebra/RestartedGMRES.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/RestartedGMRES.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nenum class GMRESStatus { converged,iteration_limit,breakdown\
    \ };\nstruct GMRESOptions {\n    std::size_t restart=30,max_iterations=300;\n\
    \    long double relative_tolerance=1e-10L,absolute_tolerance=0;\n};\nstruct GMRESResult\
    \ {\n    std::vector<long double> x;\n    long double residual_norm;\n    std::size_t\
    \ iterations=0,applications=0;\n    GMRESStatus status=GMRESStatus::breakdown;\n\
    };\n\ntemplate<class Apply>\nGMRESResult restarted_gmres(Apply&& apply,std::span<const\
    \ long double> b,\n                            GMRESOptions options={},std::span<const\
    \ long double> initial={}) {\n    using R=long double;\n    using V=std::vector<R>;\n\
    \    const auto n=b.size();\n    if ((!initial.empty()&&initial.size()!=n)||!options.restart||\n\
    \        !(options.relative_tolerance>=0&&options.relative_tolerance<1)||\n  \
    \      !std::isfinite(options.absolute_tolerance)||options.absolute_tolerance<0)\n\
    \        throw std::invalid_argument(\"invalid GMRES options\");\n    const auto\
    \ finite=[](std::span<const R> v) {\n        return std::all_of(v.begin(),v.end(),[](R\
    \ x){return std::isfinite(x);});\n    };\n    if (!finite(b)||!finite(initial))\
    \ throw std::invalid_argument(\"nonfinite GMRES input\");\n    const auto norm=[](std::span<const\
    \ R> v) {\n        R s=0;\n        for (const auto x:v) s=std::hypot(s,x);\n \
    \       return s;\n    };\n    GMRESResult out{V(n),std::numeric_limits<R>::infinity()};\n\
    \    if (!initial.empty()) std::copy(initial.begin(),initial.end(),out.x.begin());\n\
    \    if (!n) { out.residual_norm=0;out.status=GMRESStatus::converged;return out;\
    \ }\n    const auto bnorm=norm(b);\n    if (!std::isfinite(bnorm)) return out;\n\
    \    const R tolerance=std::max(options.absolute_tolerance,options.relative_tolerance*bnorm);\n\
    \    const auto product=[&](std::span<const R> x) {\n        V v=apply(x);\n \
    \       ++out.applications;\n        if (v.size()!=n) throw std::invalid_argument(\"\
    GMRES callback size\");\n        return v;\n    };\n    V r(n);\n    const auto\
    \ measure=[&](std::span<const R> x) {\n        auto ax=product(x);\n        for\
    \ (std::size_t i=0;i<n;++i) r[i]=b[i]-ax[i];\n        return finite(r)?norm(r):std::numeric_limits<R>::infinity();\n\
    \    };\n    out.residual_norm=measure(out.x);\n    if (!std::isfinite(out.residual_norm))\
    \ return out;\n    if (out.residual_norm<=tolerance) { out.status=GMRESStatus::converged;return\
    \ out; }\n    const auto m=std::min({n,options.restart,options.max_iterations});\n\
    \    if (!m) { out.status=GMRESStatus::iteration_limit;return out; }\n\n    std::vector<V>\
    \ basis(m+1,V(n)),h(m+1,V(m));\n    V c(m),s(m),g(m+1),z(m);\n    while (out.iterations<options.max_iterations)\
    \ {\n        for (std::size_t i=0;i<n;++i) basis[0][i]=r[i]/out.residual_norm;\n\
    \        g[0]=out.residual_norm;\n        std::size_t used=0;\n        bool closed=false;\n\
    \        for (std::size_t j=0;j<m&&out.iterations<options.max_iterations;++j)\
    \ {\n            V w=product(basis[j]);\n            ++out.iterations;\n     \
    \       if (!finite(w)) return out;\n            for (std::size_t k=0;k<=j;++k)\
    \ h[k][j]=0;\n            // Two MGS passes help keep the Krylov basis orthogonal.\n\
    \            for (int pass=0;pass<2;++pass)\n                for (std::size_t\
    \ k=0;k<=j;++k) {\n                    R dot=0;\n                    for (std::size_t\
    \ i=0;i<n;++i) dot=std::fma(w[i],basis[k][i],dot);\n                    h[k][j]+=dot;\n\
    \                    for (std::size_t i=0;i<n;++i) w[i]=std::fma(-dot,basis[k][i],w[i]);\n\
    \                }\n            const R next=norm(w);\n            if (!finite(w)||!std::isfinite(next))\
    \ return out;\n            closed=next==0;\n            h[j+1][j]=next;\n    \
    \        if (!closed) for (std::size_t i=0;i<n;++i) basis[j+1][i]=w[i]/next;\n\
    \            for (std::size_t k=0;k<j;++k) {\n                const R p=h[k][j],q=h[k+1][j];\n\
    \                h[k][j]=c[k]*p+s[k]*q;\n                h[k+1][j]=c[k]*q-s[k]*p;\n\
    \            }\n            const R d=std::hypot(h[j][j],h[j+1][j]);\n       \
    \     if (!(d>0)||!std::isfinite(d)) return out;\n            c[j]=h[j][j]/d;\n\
    \            s[j]=h[j+1][j]/d;\n            h[j][j]=d;\n            g[j+1]=-s[j]*g[j];\n\
    \            g[j]=c[j]*g[j];\n            ++used;\n            if (closed||std::abs(g[j+1])<=tolerance)\
    \ break;\n        }\n        for (std::size_t i=used;i-->0;) {\n            R\
    \ value=g[i];\n            for (std::size_t j=i+1;j<used;++j) value=std::fma(-h[i][j],z[j],value);\n\
    \            z[i]=value/h[i][i];\n        }\n        V trial=out.x;\n        for\
    \ (std::size_t j=0;j<used;++j)\n            for (std::size_t i=0;i<n;++i) trial[i]=std::fma(z[j],basis[j][i],trial[i]);\n\
    \        if (!finite(trial)) return out;\n        const R residual=measure(trial);\n\
    \        if (!std::isfinite(residual)) return out;\n        const bool stagnant=trial==out.x;\n\
    \        out.x=std::move(trial);\n        out.residual_norm=residual;\n      \
    \  if (residual<=tolerance) { out.status=GMRESStatus::converged;return out; }\n\
    \        if (closed||stagnant) return out;\n    }\n    out.status=GMRESStatus::iteration_limit;\n\
    \    return out;\n}\n\n} // namespace eez::daily\n#line 2 \"tests/daily_restarted_gmres.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing\
    \ R=long double;\nusing V=std::vector<R>;\n\nint main() {\n    std::mt19937 rng(2704499);\n\
    \    for (int z=0;z<1150;++z) {\n        const auto n=1+rng()%18;\n        std::vector<V>\
    \ a(n,V(n));\n        for (std::size_t i=0;i<n;++i) {\n            R abs_sum=0;\n\
    \            for (std::size_t j=0;j<n;++j) if (i!=j) {\n                a[i][j]=(int(rng()%13)-6)/8.L;\n\
    \                abs_sum+=std::abs(a[i][j]);\n            }\n            a[i][i]=abs_sum+3;\n\
    \        }\n        std::size_t calls=0;\n        const auto apply=[&](std::span<const\
    \ R> x) {\n            ++calls;\n            V y(n);\n            for (std::size_t\
    \ i=0;i<n;++i)\n                for (std::size_t j=0;j<n;++j) y[i]+=a[i][j]*x[j];\n\
    \            return y;\n        };\n        V target(n),start(n);\n        for\
    \ (auto& d:target) d=(int(rng()%260)-130)/8.L;\n        for (auto& d:start) d=(int(rng()%260)-130)/8.L;\n\
    \        const V b=apply(target);\n        calls=0;\n        const GMRESOptions\
    \ options{1+rng()%15,250,1e-12L,1e-12L};\n        const auto out=restarted_gmres(apply,b,options,start);\n\
    \        assert(out.status==GMRESStatus::converged&&out.applications==calls);\n\
    \        const auto ax=apply(out.x);\n        R resid=0;\n        for (std::size_t\
    \ i=0;i<n;++i) {\n            resid=std::hypot(resid,b[i]-ax[i]);\n          \
    \  assert(std::abs(out.x[i]-target[i])<1e-8L);\n        }\n        assert(resid==out.residual_norm);\n\
    \    }\n    // A nonnormal Jordan band (not SPD); no dense matrix storage.\n \
    \   const V v(1200,1);\n    const auto band=[](std::span<const R> x) {\n     \
    \   V y(x.size());\n        for (std::size_t i=0;i<x.size();++i)\n           \
    \ y[i]=3*x[i]+(i+1<x.size()?2*x[i+1]:0);\n        return y;\n    };\n    const\
    \ auto b=band(v);\n    const auto wide=restarted_gmres(band,b,{12,180,1e-12L,0});\n\
    \    assert(wide.status==GMRESStatus::converged);\n    for (auto e:wide.x) assert(std::abs(e-1)<1e-8L);\n\
    \    const V zeros(v.size());\n    const auto zero=restarted_gmres(band,zeros);\n\
    \    assert(zero.status==GMRESStatus::converged&&zero.iterations==0&&zero.residual_norm==0);\n\
    \    const auto limited=restarted_gmres(band,b,{1,1,1e-18L,0});\n    assert(limited.status==GMRESStatus::iteration_limit&&limited.iterations==1&&limited.applications==3);\n\
    \    const auto singular=restarted_gmres([](std::span<const R> x){return V(x.size());},b);\n\
    \    assert(singular.status==GMRESStatus::breakdown&&singular.residual_norm>0);\n\
    \    const auto nonfinite=restarted_gmres([](std::span<const R> x){return V(x.size(),std::numeric_limits<R>::infinity());},b);\n\
    \    assert(nonfinite.status==GMRESStatus::breakdown&&!std::isfinite(nonfinite.residual_norm));\n\
    \    try { (void)restarted_gmres(band,b,{0});assert(false); }\n    catch (const\
    \ std::invalid_argument&) {}\n    try { (void)restarted_gmres([](std::span<const\
    \ R>){return V();},b);assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n}\n"
  code: "#include \"../daily/linear-algebra/RestartedGMRES.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\nusing R=long double;\nusing\
    \ V=std::vector<R>;\n\nint main() {\n    std::mt19937 rng(2704499);\n    for (int\
    \ z=0;z<1150;++z) {\n        const auto n=1+rng()%18;\n        std::vector<V>\
    \ a(n,V(n));\n        for (std::size_t i=0;i<n;++i) {\n            R abs_sum=0;\n\
    \            for (std::size_t j=0;j<n;++j) if (i!=j) {\n                a[i][j]=(int(rng()%13)-6)/8.L;\n\
    \                abs_sum+=std::abs(a[i][j]);\n            }\n            a[i][i]=abs_sum+3;\n\
    \        }\n        std::size_t calls=0;\n        const auto apply=[&](std::span<const\
    \ R> x) {\n            ++calls;\n            V y(n);\n            for (std::size_t\
    \ i=0;i<n;++i)\n                for (std::size_t j=0;j<n;++j) y[i]+=a[i][j]*x[j];\n\
    \            return y;\n        };\n        V target(n),start(n);\n        for\
    \ (auto& d:target) d=(int(rng()%260)-130)/8.L;\n        for (auto& d:start) d=(int(rng()%260)-130)/8.L;\n\
    \        const V b=apply(target);\n        calls=0;\n        const GMRESOptions\
    \ options{1+rng()%15,250,1e-12L,1e-12L};\n        const auto out=restarted_gmres(apply,b,options,start);\n\
    \        assert(out.status==GMRESStatus::converged&&out.applications==calls);\n\
    \        const auto ax=apply(out.x);\n        R resid=0;\n        for (std::size_t\
    \ i=0;i<n;++i) {\n            resid=std::hypot(resid,b[i]-ax[i]);\n          \
    \  assert(std::abs(out.x[i]-target[i])<1e-8L);\n        }\n        assert(resid==out.residual_norm);\n\
    \    }\n    // A nonnormal Jordan band (not SPD); no dense matrix storage.\n \
    \   const V v(1200,1);\n    const auto band=[](std::span<const R> x) {\n     \
    \   V y(x.size());\n        for (std::size_t i=0;i<x.size();++i)\n           \
    \ y[i]=3*x[i]+(i+1<x.size()?2*x[i+1]:0);\n        return y;\n    };\n    const\
    \ auto b=band(v);\n    const auto wide=restarted_gmres(band,b,{12,180,1e-12L,0});\n\
    \    assert(wide.status==GMRESStatus::converged);\n    for (auto e:wide.x) assert(std::abs(e-1)<1e-8L);\n\
    \    const V zeros(v.size());\n    const auto zero=restarted_gmres(band,zeros);\n\
    \    assert(zero.status==GMRESStatus::converged&&zero.iterations==0&&zero.residual_norm==0);\n\
    \    const auto limited=restarted_gmres(band,b,{1,1,1e-18L,0});\n    assert(limited.status==GMRESStatus::iteration_limit&&limited.iterations==1&&limited.applications==3);\n\
    \    const auto singular=restarted_gmres([](std::span<const R> x){return V(x.size());},b);\n\
    \    assert(singular.status==GMRESStatus::breakdown&&singular.residual_norm>0);\n\
    \    const auto nonfinite=restarted_gmres([](std::span<const R> x){return V(x.size(),std::numeric_limits<R>::infinity());},b);\n\
    \    assert(nonfinite.status==GMRESStatus::breakdown&&!std::isfinite(nonfinite.residual_norm));\n\
    \    try { (void)restarted_gmres(band,b,{0});assert(false); }\n    catch (const\
    \ std::invalid_argument&) {}\n    try { (void)restarted_gmres([](std::span<const\
    \ R>){return V();},b);assert(false); }\n    catch (const std::invalid_argument&)\
    \ {}\n}\n"
  dependsOn:
  - daily/linear-algebra/RestartedGMRES.hpp
  isVerificationFile: false
  path: tests/daily_restarted_gmres.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_restarted_gmres.cpp
layout: document
redirect_from:
- /library/tests/daily_restarted_gmres.cpp
- /library/tests/daily_restarted_gmres.cpp.html
title: tests/daily_restarted_gmres.cpp
---
