---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/linear-algebra/MatrixFreeLSQR.hpp
    title: "\u884C\u5217\u3092\u4FDD\u5B58\u3057\u306A\u3044\u6700\u5C0F\u4E8C\u4E57\
      \u6CD5 LSQR"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/linear-algebra/MatrixFreeLSQR.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/MatrixFreeLSQR.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nenum class LSQRStatus { residual_tolerance,stationary,iteration_limit,breakdown\
    \ };\nstruct LSQROptions {\n    std::size_t max_iterations=300,residual_refresh=8;\n\
    \    long double relative_tolerance=1e-10L,absolute_residual=0,absolute_normal_residual=0;\n\
    };\nstruct LSQRResult {\n    std::vector<long double> x;\n    long double residual_norm,normal_residual_norm;\n\
    \    std::size_t iterations=0,applications=0,transpose_applications=0;\n    LSQRStatus\
    \ status=LSQRStatus::breakdown;\n};\n\n// Solve min_x ||Ax-b||_2 from matrix-vector\
    \ and transpose-vector callbacks.\ntemplate<class Apply,class ApplyTranspose>\n\
    LSQRResult matrix_free_lsqr(Apply&& apply,ApplyTranspose&& transpose,std::span<const\
    \ long double> b,\n    std::size_t columns,LSQROptions options={},std::span<const\
    \ long double> initial={}) {\n    using R=long double;\n    using V=std::vector<R>;\n\
    \    const auto m=b.size(),n=columns;\n    const R inf=std::numeric_limits<R>::infinity();\n\
    \    const auto nonnegative=[](R x){return std::isfinite(x)&&x>=0;};\n    if ((!initial.empty()&&initial.size()!=n)||!options.residual_refresh||\n\
    \        !(options.relative_tolerance>=0&&options.relative_tolerance<1)||\n  \
    \      !nonnegative(options.absolute_residual)||!nonnegative(options.absolute_normal_residual))\n\
    \        throw std::invalid_argument(\"invalid LSQR options\");\n    const auto\
    \ finite=[](std::span<const R> v) {\n        return std::all_of(v.begin(),v.end(),[](R\
    \ x){return std::isfinite(x);});\n    };\n    const auto norm=[](std::span<const\
    \ R> v) {\n        R s=0;\n        for (const auto x:v) s=std::hypot(s,x);\n \
    \       return s;\n    };\n    if (!finite(b)||!finite(initial)) throw std::invalid_argument(\"\
    nonfinite LSQR input\");\n    LSQRResult out{V(n),inf,inf};\n    if (!initial.empty())\
    \ std::copy(initial.begin(),initial.end(),out.x.begin());\n    const R bnorm=norm(b);\n\
    \    if (!std::isfinite(bnorm)) return out;\n    const R tolerance=std::max(options.absolute_residual,options.relative_tolerance*bnorm);\n\
    \    if (!m||!n) {\n        out.residual_norm=bnorm;out.normal_residual_norm=0;\n\
    \        out.status=bnorm<=tolerance?LSQRStatus::residual_tolerance:LSQRStatus::stationary;\n\
    \        return out;\n    }\n    const auto a=[&](std::span<const R> x) {\n  \
    \      V y=apply(x);\n        ++out.applications;\n        if (y.size()!=m) throw\
    \ std::invalid_argument(\"LSQR matrix callback size\");\n        return y;\n \
    \   };\n    const auto at=[&](std::span<const R> x) {\n        V y=transpose(x);\n\
    \        ++out.transpose_applications;\n        if (y.size()!=n) throw std::invalid_argument(\"\
    LSQR transpose callback size\");\n        return y;\n    };\n    const auto measure=[&](const\
    \ V& candidate,V& r,V& g) {\n        r=a(candidate);\n        for (std::size_t\
    \ i=0;i<m;++i) r[i]=b[i]-r[i];\n        const R nr=finite(r)?norm(r):inf;\n  \
    \      if (!std::isfinite(nr)) return false;\n        g=at(r);\n        const\
    \ R ng=finite(g)?norm(g):inf;\n        if (!std::isfinite(ng)) return false;\n\
    \        out.residual_norm=nr;\n        out.normal_residual_norm=ng;\n       \
    \ return true;\n    };\n    V u,v;\n    if (!measure(out.x,u,v)) return out;\n\
    \    const R normal_tolerance=std::max(options.absolute_normal_residual,\n   \
    \                                   options.relative_tolerance*out.normal_residual_norm);\n\
    \    const auto done=[&] {\n        if (out.residual_norm<=tolerance) { out.status=LSQRStatus::residual_tolerance;return\
    \ true; }\n        if (out.normal_residual_norm<=normal_tolerance) { out.status=LSQRStatus::stationary;return\
    \ true; }\n        return false;\n    };\n    if (done()) return out;\n    if\
    \ (!options.max_iterations) { out.status=LSQRStatus::iteration_limit;return out;\
    \ }\n    R beta=out.residual_norm,alpha=out.normal_residual_norm/beta;\n    if\
    \ (!std::isfinite(alpha)||!(alpha>0)) return out;\n    for (auto& x:u) x/=beta;\n\
    \    for (auto& x:v) x/=out.normal_residual_norm;\n    V w=v,candidate=out.x;\n\
    \    R rho_bar=alpha,phi_bar=beta;\n\n    while (out.iterations<options.max_iterations)\
    \ {\n        V next_u=a(v);\n        ++out.iterations;\n        for (std::size_t\
    \ i=0;i<m;++i) next_u[i]=std::fma(-alpha,u[i],next_u[i]);\n        if (!finite(next_u))\
    \ return out;\n        beta=norm(next_u);\n        if (!std::isfinite(beta)) return\
    \ out;\n        V next_v(n);\n        if (beta) {\n            for (auto& x:next_u)\
    \ x/=beta;\n            next_v=at(next_u);\n            for (std::size_t i=0;i<n;++i)\
    \ next_v[i]=std::fma(-beta,v[i],next_v[i]);\n        }\n        if (!finite(next_v))\
    \ return out;\n        alpha=norm(next_v);\n        if (!std::isfinite(alpha))\
    \ return out;\n        if (alpha) for (auto& x:next_v) x/=alpha;\n\n        const\
    \ R rho=std::hypot(rho_bar,beta);\n        if (!(rho>0)||!std::isfinite(rho))\
    \ return out;\n        const R c=rho_bar/rho,s=beta/rho,theta=s*alpha,phi=c*phi_bar;\n\
    \        rho_bar=-c*alpha;\n        phi_bar=s*phi_bar;\n        for (std::size_t\
    \ i=0;i<n;++i) {\n            candidate[i]=std::fma(phi/rho,w[i],candidate[i]);\n\
    \            w[i]=std::fma(-theta/rho,w[i],next_v[i]);\n        }\n        if\
    \ (!finite(candidate)||!finite(w)) return out;\n        u.swap(next_u);\n    \
    \    v.swap(next_v);\n        const bool closed=!alpha||!beta;\n        if (closed||out.iterations==options.max_iterations||\n\
    \            out.iterations%options.residual_refresh==0||std::abs(phi_bar)<=tolerance||\n\
    \            alpha*std::abs(s*phi)<=normal_tolerance) {\n            V r,g;\n\
    \            if (!measure(candidate,r,g)) return out;\n            out.x=candidate;\n\
    \            if (done()||closed) return out;\n        }\n    }\n    out.status=LSQRStatus::iteration_limit;\n\
    \    return out;\n}\n\n} // namespace eez::daily\n#line 2 \"tests/daily_matrix_free_lsqr.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing\
    \ R=long double;\nusing V=std::vector<R>;\nusing Mat=std::vector<V>;\n\nint main()\
    \ {\n    std::mt19937 rng(909112);\n    for (int trial=0;trial<1500;++trial) {\n\
    \        const auto n=1+rng()%16;\n        Mat a(n,V(n));\n        for (std::size_t\
    \ i=0;i<n;++i) {\n            R row=0;\n            for (std::size_t j=0;j<n;++j)\
    \ if (i!=j) {\n                a[i][j]=(int(rng()%15)-7)/11.L;\n             \
    \   row+=std::abs(a[i][j]);\n            }\n            a[i][i]=row+2;\n     \
    \   }\n        std::size_t applications=0,transposes=0;\n        const auto apply=[&](std::span<const\
    \ R> x) {\n            ++applications;\n            V out(2*n);\n            for\
    \ (std::size_t i=0;i<n;++i) {\n                for (std::size_t j=0;j<n;++j) out[i]+=a[i][j]*x[j];\n\
    \                out[n+i]=out[i];\n            }\n            return out;\n  \
    \      };\n        const auto transpose=[&](std::span<const R> x) {\n        \
    \    ++transposes;\n            V out(n);\n            for (std::size_t j=0;j<n;++j)\n\
    \                for (std::size_t i=0;i<n;++i) out[j]+=a[i][j]*(x[i]+x[n+i]);\n\
    \            return out;\n        };\n        V truth(n),initial(n);\n       \
    \ for (auto& t:truth) t=(int(rng()%201)-100)/13.L;\n        for (auto& t:initial)\
    \ t=(int(rng()%201)-100)/13.L;\n        auto rhs=apply(truth);\n        R ref=0;\n\
    \        if (trial%2)\n            for (std::size_t i=0;i<n;++i) {\n         \
    \       const R noise=(int(rng()%200)-100)/20.L;\n                ref+=2*noise*noise;\n\
    \                rhs[i]+=noise;rhs[n+i]-=noise; // Exactly in the orthogonal complement\
    \ to [A;A].\n            }\n        applications=0;\n        const auto out=matrix_free_lsqr(apply,transpose,rhs,n,{160,7,1e-12L,0,0},initial);\n\
    \        assert(out.status==LSQRStatus::residual_tolerance||out.status==LSQRStatus::stationary);\n\
    \        assert(out.applications==applications&&out.transpose_applications==transposes);\n\
    \        for (std::size_t i=0;i<n;++i) assert(std::abs(out.x[i]-truth[i])<1e-8L);\n\
    \        assert(std::abs(out.residual_norm-std::sqrt(ref))<1e-8L);\n        const\
    \ auto ax=apply(out.x);\n        V r(rhs.size());\n        for (std::size_t i=0;i<rhs.size();++i)\
    \ r[i]=rhs[i]-ax[i];\n        R norm=0;\n        for (const auto y:transpose(r))\
    \ norm=std::hypot(norm,y);\n        assert(norm==out.normal_residual_norm);\n\
    \    }\n    const auto a=[](std::span<const R> x){return V{2*x[0],0,3*x[0]};};\n\
    \    const auto at=[](std::span<const R> y){return V{2*y[0]+3*y[2],0};};\n   \
    \ const V b{4,9,6},initial{1,17};\n    const auto deficient=matrix_free_lsqr(a,at,b,2,{},initial);\n\
    \    assert(deficient.status==LSQRStatus::stationary&&std::abs(deficient.x[0]-2)<1e-12L&&deficient.x[1]==17);\n\
    \    assert(std::abs(deficient.residual_norm-9)<1e-12L);\n    const auto exhausted=matrix_free_lsqr(a,at,b,2,{0,8,1e-10L,0,0});\n\
    \    assert(exhausted.status==LSQRStatus::iteration_limit&&exhausted.iterations==0);\n\
    \    const auto infcase=matrix_free_lsqr([](std::span<const R>){return V(3,std::numeric_limits<R>::infinity());},at,b,2);\n\
    \    assert(infcase.status==LSQRStatus::breakdown);\n    try { (void)matrix_free_lsqr(a,at,b,2,{1,0,1e-10L,0,0});assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    const auto forward=[](std::span<const\
    \ R> x) {\n        V y(x.size()+3);\n        for (std::size_t i=0;i<x.size();++i)\
    \ y[i]=(1+i%7)*x[i];\n        return y;\n    };\n    const auto backward=[](std::span<const\
    \ R> y) {\n        V x(y.size()-3);\n        for (std::size_t i=0;i<x.size();++i)\
    \ x[i]=(1+i%7)*y[i];\n        return x;\n    };\n    const V target(2000,3);\n\
    \    auto rhs=forward(target);\n    rhs.back()=2;\n    const auto big=matrix_free_lsqr(forward,backward,rhs,target.size());\n\
    \    assert(big.status==LSQRStatus::stationary&&std::abs(big.residual_norm-2)<1e-10L);\n\
    \    for (const auto q:big.x) assert(std::abs(q-3)<1e-9L);\n}\n"
  code: "#include \"../daily/linear-algebra/MatrixFreeLSQR.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\nusing R=long double;\nusing\
    \ V=std::vector<R>;\nusing Mat=std::vector<V>;\n\nint main() {\n    std::mt19937\
    \ rng(909112);\n    for (int trial=0;trial<1500;++trial) {\n        const auto\
    \ n=1+rng()%16;\n        Mat a(n,V(n));\n        for (std::size_t i=0;i<n;++i)\
    \ {\n            R row=0;\n            for (std::size_t j=0;j<n;++j) if (i!=j)\
    \ {\n                a[i][j]=(int(rng()%15)-7)/11.L;\n                row+=std::abs(a[i][j]);\n\
    \            }\n            a[i][i]=row+2;\n        }\n        std::size_t applications=0,transposes=0;\n\
    \        const auto apply=[&](std::span<const R> x) {\n            ++applications;\n\
    \            V out(2*n);\n            for (std::size_t i=0;i<n;++i) {\n      \
    \          for (std::size_t j=0;j<n;++j) out[i]+=a[i][j]*x[j];\n             \
    \   out[n+i]=out[i];\n            }\n            return out;\n        };\n   \
    \     const auto transpose=[&](std::span<const R> x) {\n            ++transposes;\n\
    \            V out(n);\n            for (std::size_t j=0;j<n;++j)\n          \
    \      for (std::size_t i=0;i<n;++i) out[j]+=a[i][j]*(x[i]+x[n+i]);\n        \
    \    return out;\n        };\n        V truth(n),initial(n);\n        for (auto&\
    \ t:truth) t=(int(rng()%201)-100)/13.L;\n        for (auto& t:initial) t=(int(rng()%201)-100)/13.L;\n\
    \        auto rhs=apply(truth);\n        R ref=0;\n        if (trial%2)\n    \
    \        for (std::size_t i=0;i<n;++i) {\n                const R noise=(int(rng()%200)-100)/20.L;\n\
    \                ref+=2*noise*noise;\n                rhs[i]+=noise;rhs[n+i]-=noise;\
    \ // Exactly in the orthogonal complement to [A;A].\n            }\n        applications=0;\n\
    \        const auto out=matrix_free_lsqr(apply,transpose,rhs,n,{160,7,1e-12L,0,0},initial);\n\
    \        assert(out.status==LSQRStatus::residual_tolerance||out.status==LSQRStatus::stationary);\n\
    \        assert(out.applications==applications&&out.transpose_applications==transposes);\n\
    \        for (std::size_t i=0;i<n;++i) assert(std::abs(out.x[i]-truth[i])<1e-8L);\n\
    \        assert(std::abs(out.residual_norm-std::sqrt(ref))<1e-8L);\n        const\
    \ auto ax=apply(out.x);\n        V r(rhs.size());\n        for (std::size_t i=0;i<rhs.size();++i)\
    \ r[i]=rhs[i]-ax[i];\n        R norm=0;\n        for (const auto y:transpose(r))\
    \ norm=std::hypot(norm,y);\n        assert(norm==out.normal_residual_norm);\n\
    \    }\n    const auto a=[](std::span<const R> x){return V{2*x[0],0,3*x[0]};};\n\
    \    const auto at=[](std::span<const R> y){return V{2*y[0]+3*y[2],0};};\n   \
    \ const V b{4,9,6},initial{1,17};\n    const auto deficient=matrix_free_lsqr(a,at,b,2,{},initial);\n\
    \    assert(deficient.status==LSQRStatus::stationary&&std::abs(deficient.x[0]-2)<1e-12L&&deficient.x[1]==17);\n\
    \    assert(std::abs(deficient.residual_norm-9)<1e-12L);\n    const auto exhausted=matrix_free_lsqr(a,at,b,2,{0,8,1e-10L,0,0});\n\
    \    assert(exhausted.status==LSQRStatus::iteration_limit&&exhausted.iterations==0);\n\
    \    const auto infcase=matrix_free_lsqr([](std::span<const R>){return V(3,std::numeric_limits<R>::infinity());},at,b,2);\n\
    \    assert(infcase.status==LSQRStatus::breakdown);\n    try { (void)matrix_free_lsqr(a,at,b,2,{1,0,1e-10L,0,0});assert(false);\
    \ }\n    catch (const std::invalid_argument&) {}\n    const auto forward=[](std::span<const\
    \ R> x) {\n        V y(x.size()+3);\n        for (std::size_t i=0;i<x.size();++i)\
    \ y[i]=(1+i%7)*x[i];\n        return y;\n    };\n    const auto backward=[](std::span<const\
    \ R> y) {\n        V x(y.size()-3);\n        for (std::size_t i=0;i<x.size();++i)\
    \ x[i]=(1+i%7)*y[i];\n        return x;\n    };\n    const V target(2000,3);\n\
    \    auto rhs=forward(target);\n    rhs.back()=2;\n    const auto big=matrix_free_lsqr(forward,backward,rhs,target.size());\n\
    \    assert(big.status==LSQRStatus::stationary&&std::abs(big.residual_norm-2)<1e-10L);\n\
    \    for (const auto q:big.x) assert(std::abs(q-3)<1e-9L);\n}\n"
  dependsOn:
  - daily/linear-algebra/MatrixFreeLSQR.hpp
  isVerificationFile: false
  path: tests/daily_matrix_free_lsqr.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_matrix_free_lsqr.cpp
layout: document
redirect_from:
- /library/tests/daily_matrix_free_lsqr.cpp
- /library/tests/daily_matrix_free_lsqr.cpp.html
title: tests/daily_matrix_free_lsqr.cpp
---
