---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_counts_and_cg.cpp
    title: tests/daily_counts_and_cg.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/PreconditionedConjugateGradient.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/PreconditionedConjugateGradient.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/PreconditionedConjugateGradient.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/PreconditionedConjugateGradient.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nenum class ConjugateGradientStatus { Converged, IterationLimit,\
    \ Breakdown };\nstruct ConjugateGradientOptions {\n    long double relative_tolerance=1e-10L,absolute_tolerance=0;\n\
    \    std::size_t max_iterations=1000,residual_refresh=64;\n};\nstruct ConjugateGradientResult\
    \ {\n    std::vector<long double> x;\n    long double residual_norm;\n    std::size_t\
    \ iterations;\n    ConjugateGradientStatus status;\n};\n\n// A and the inverse\
    \ preconditioner must both be symmetric positive definite.\ntemplate<class Apply,class\
    \ ApplyInverse>\nConjugateGradientResult preconditioned_conjugate_gradient(\n\
    \    Apply apply,ApplyInverse precondition,std::span<const long double> b,\n \
    \   ConjugateGradientOptions options={},std::span<const long double> initial={})\
    \ {\n    using R=long double;\n    using V=std::vector<R>;\n    using S=ConjugateGradientStatus;\n\
    \    const auto n=b.size();\n    if((!initial.empty() && initial.size()!=n) ||\n\
    \        !(options.relative_tolerance>=0 && options.relative_tolerance<1) ||\n\
    \        !(options.absolute_tolerance>=0 && std::isfinite(options.absolute_tolerance)))\n\
    \        throw std::invalid_argument(\"invalid conjugate gradient options\");\n\
    \    const auto finite=[](std::span<const R> v) {\n        return std::all_of(v.begin(),v.end(),[](R\
    \ x){return std::isfinite(x);});\n    };\n    if(!finite(b) || !finite(initial))\
    \ throw std::invalid_argument(\"nonfinite conjugate gradient input\");\n    const\
    \ auto norm=[](std::span<const R> v) {\n        R s=0;\n        for(auto x:v)\
    \ s=std::hypot(s,x);\n        return s;\n    };\n    const auto dot=[](std::span<const\
    \ R> a,std::span<const R> c) {\n        R s=0;\n        for(std::size_t i=0;i<a.size();++i)\
    \ s=std::fma(a[i],c[i],s);\n        return s;\n    };\n    V x(n,0),r(n),p(n),next(n);\n\
    \    if(!initial.empty()) std::copy(initial.begin(),initial.end(),x.begin());\n\
    \    if(!n) return {std::move(x),0,0,S::Converged};\n    const auto target=options.absolute_tolerance+options.relative_tolerance*norm(b);\n\
    \    std::size_t completed=0;\n    R residual=std::numeric_limits<R>::infinity();\n\
    \    const auto refresh=[&] {\n        const auto ax=apply(std::span<const R>(x));\n\
    \        if(ax.size()!=n) throw std::invalid_argument(\"CG matrix callback size\"\
    );\n        for(std::size_t i=0;i<n;++i) r[i]=b[i]-ax[i];\n        residual=finite(r)?norm(r):std::numeric_limits<R>::infinity();\n\
    \        return std::isfinite(residual);\n    };\n    if(!std::isfinite(target)\
    \ || !refresh()) return {std::move(x),residual,0,S::Breakdown};\n    R previous_rho=0;\n\
    \    bool restart=true;\n    while(residual>target && completed<options.max_iterations)\
    \ {\n        const auto z=precondition(std::span<const R>(r));\n        if(z.size()!=n)\
    \ throw std::invalid_argument(\"CG preconditioner callback size\");\n        const\
    \ auto rho=dot(r,z);\n        if(!(rho>0 && std::isfinite(rho))) break;\n    \
    \    const auto beta=restart?R{0}:rho/previous_rho;\n        if(!std::isfinite(beta))\
    \ break;\n        for(std::size_t i=0;i<n;++i) p[i]=restart?z[i]:z[i]+beta*p[i];\n\
    \        if(!finite(p)) break;\n        const auto ap=apply(std::span<const R>(p));\n\
    \        if(ap.size()!=n) throw std::invalid_argument(\"CG matrix callback size\"\
    );\n        const auto denom=dot(p,ap);\n        if(!(denom>0 && std::isfinite(denom)))\
    \ break;\n        const auto alpha=rho/denom;\n        if(!(alpha>0 && std::isfinite(alpha)))\
    \ break;\n        for(std::size_t i=0;i<n;++i) next[i]=std::fma(alpha,p[i],x[i]);\n\
    \        if(!finite(next)) break;\n        for(std::size_t i=0;i<n;++i) r[i]=std::fma(-alpha,ap[i],r[i]);\n\
    \        x.swap(next);++completed;\n        if(!finite(r)) break;\n        residual=norm(r);\n\
    \        restart=residual<=target || (options.residual_refresh && completed%options.residual_refresh==0);\n\
    \        if(restart && !refresh()) break;\n        previous_rho=rho;\n    }\n\
    \    if(!refresh()) return {std::move(x),residual,completed,S::Breakdown};\n \
    \   const auto status=residual<=target?S::Converged:\n        completed==options.max_iterations?S::IterationLimit:S::Breakdown;\n\
    \    return {std::move(x),residual,completed,status};\n}\n\ntemplate<class Apply>\n\
    ConjugateGradientResult conjugate_gradient(Apply apply,std::span<const long double>\
    \ b,\n    ConjugateGradientOptions options={},std::span<const long double> initial={})\
    \ {\n    return preconditioned_conjugate_gradient(std::move(apply),\n        [](std::span<const\
    \ long double> x) { return x; },b,options,initial);\n}\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/PreconditionedConjugateGradient.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/PreconditionedConjugateGradient.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nenum class ConjugateGradientStatus { Converged, IterationLimit,\
    \ Breakdown };\nstruct ConjugateGradientOptions {\n    long double relative_tolerance=1e-10L,absolute_tolerance=0;\n\
    \    std::size_t max_iterations=1000,residual_refresh=64;\n};\nstruct ConjugateGradientResult\
    \ {\n    std::vector<long double> x;\n    long double residual_norm;\n    std::size_t\
    \ iterations;\n    ConjugateGradientStatus status;\n};\n\n// A and the inverse\
    \ preconditioner must both be symmetric positive definite.\ntemplate<class Apply,class\
    \ ApplyInverse>\nConjugateGradientResult preconditioned_conjugate_gradient(\n\
    \    Apply apply,ApplyInverse precondition,std::span<const long double> b,\n \
    \   ConjugateGradientOptions options={},std::span<const long double> initial={})\
    \ {\n    using R=long double;\n    using V=std::vector<R>;\n    using S=ConjugateGradientStatus;\n\
    \    const auto n=b.size();\n    if((!initial.empty() && initial.size()!=n) ||\n\
    \        !(options.relative_tolerance>=0 && options.relative_tolerance<1) ||\n\
    \        !(options.absolute_tolerance>=0 && std::isfinite(options.absolute_tolerance)))\n\
    \        throw std::invalid_argument(\"invalid conjugate gradient options\");\n\
    \    const auto finite=[](std::span<const R> v) {\n        return std::all_of(v.begin(),v.end(),[](R\
    \ x){return std::isfinite(x);});\n    };\n    if(!finite(b) || !finite(initial))\
    \ throw std::invalid_argument(\"nonfinite conjugate gradient input\");\n    const\
    \ auto norm=[](std::span<const R> v) {\n        R s=0;\n        for(auto x:v)\
    \ s=std::hypot(s,x);\n        return s;\n    };\n    const auto dot=[](std::span<const\
    \ R> a,std::span<const R> c) {\n        R s=0;\n        for(std::size_t i=0;i<a.size();++i)\
    \ s=std::fma(a[i],c[i],s);\n        return s;\n    };\n    V x(n,0),r(n),p(n),next(n);\n\
    \    if(!initial.empty()) std::copy(initial.begin(),initial.end(),x.begin());\n\
    \    if(!n) return {std::move(x),0,0,S::Converged};\n    const auto target=options.absolute_tolerance+options.relative_tolerance*norm(b);\n\
    \    std::size_t completed=0;\n    R residual=std::numeric_limits<R>::infinity();\n\
    \    const auto refresh=[&] {\n        const auto ax=apply(std::span<const R>(x));\n\
    \        if(ax.size()!=n) throw std::invalid_argument(\"CG matrix callback size\"\
    );\n        for(std::size_t i=0;i<n;++i) r[i]=b[i]-ax[i];\n        residual=finite(r)?norm(r):std::numeric_limits<R>::infinity();\n\
    \        return std::isfinite(residual);\n    };\n    if(!std::isfinite(target)\
    \ || !refresh()) return {std::move(x),residual,0,S::Breakdown};\n    R previous_rho=0;\n\
    \    bool restart=true;\n    while(residual>target && completed<options.max_iterations)\
    \ {\n        const auto z=precondition(std::span<const R>(r));\n        if(z.size()!=n)\
    \ throw std::invalid_argument(\"CG preconditioner callback size\");\n        const\
    \ auto rho=dot(r,z);\n        if(!(rho>0 && std::isfinite(rho))) break;\n    \
    \    const auto beta=restart?R{0}:rho/previous_rho;\n        if(!std::isfinite(beta))\
    \ break;\n        for(std::size_t i=0;i<n;++i) p[i]=restart?z[i]:z[i]+beta*p[i];\n\
    \        if(!finite(p)) break;\n        const auto ap=apply(std::span<const R>(p));\n\
    \        if(ap.size()!=n) throw std::invalid_argument(\"CG matrix callback size\"\
    );\n        const auto denom=dot(p,ap);\n        if(!(denom>0 && std::isfinite(denom)))\
    \ break;\n        const auto alpha=rho/denom;\n        if(!(alpha>0 && std::isfinite(alpha)))\
    \ break;\n        for(std::size_t i=0;i<n;++i) next[i]=std::fma(alpha,p[i],x[i]);\n\
    \        if(!finite(next)) break;\n        for(std::size_t i=0;i<n;++i) r[i]=std::fma(-alpha,ap[i],r[i]);\n\
    \        x.swap(next);++completed;\n        if(!finite(r)) break;\n        residual=norm(r);\n\
    \        restart=residual<=target || (options.residual_refresh && completed%options.residual_refresh==0);\n\
    \        if(restart && !refresh()) break;\n        previous_rho=rho;\n    }\n\
    \    if(!refresh()) return {std::move(x),residual,completed,S::Breakdown};\n \
    \   const auto status=residual<=target?S::Converged:\n        completed==options.max_iterations?S::IterationLimit:S::Breakdown;\n\
    \    return {std::move(x),residual,completed,status};\n}\n\ntemplate<class Apply>\n\
    ConjugateGradientResult conjugate_gradient(Apply apply,std::span<const long double>\
    \ b,\n    ConjugateGradientOptions options={},std::span<const long double> initial={})\
    \ {\n    return preconditioned_conjugate_gradient(std::move(apply),\n        [](std::span<const\
    \ long double> x) { return x; },b,options,initial);\n}\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/PreconditionedConjugateGradient.hpp
  requiredBy:
  - tests/daily_counts_and_cg.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/PreconditionedConjugateGradient.hpp
layout: document
title: "\u524D\u51E6\u7406\u4ED8\u304D\u5171\u5F79\u52FE\u914D\u6CD5"
---

## 問題

実対称正定値行列のベクトル積と右辺 \(b\) が与えられる。連立一次方程式 \(Ax=b\) の近似解を求める。

## API

`conjugate_gradient(apply,b[,options,initial]), preconditioned_conjugate_gradient(apply,precondition,b[,options,initial])`

`apply(x)` は Ax、`precondition(x)` は対称正定値な逆前処理の作用（前処理行列を \(M\) とすれば \(M^{-1}x\)）を返す。どちらも `std::span<const long double>` を受け取り、同じ長さで添字アクセス可能な結果を返す。無前処理版では恒等作用。
結果の `x` と `iterations` は最後に得られた近似解と完了した更新回数。`residual_norm` は返却前に \(b-Ax\) から再計算する（非有限なら破綻）。`status` は `Converged`、`IterationLimit`、`Breakdown`。初期値の空 span は零ベクトル。空の問題はコールバックを呼ばず収束を返す。
絶対許容値＋相対許容値×右辺のノルムで収束を判定する。`residual_refresh` は既定64で、0は定期再計算を無効化する。収束候補の確認と返却前の再計算は0でも行う。`max_iterations=0` では更新しない。形状・許容値・入力の有限性・コールバック出力の長さが不正なら `std::invalid_argument`。
\(I\) は更新回数、\(C,P\) は行列・前処理作用の時間。浮動小数点であり、非正定値や悪条件の入力の解は保証しない。

## 計算量

最終残差と初期状態の検査を含め、時間 \(O((I+1)(N+C+P))\)、追加領域 \(O(N)\)（コールバック内の領域は別）。\(I=0\) でも残差の評価があり得る。

## 使用例

~~~cpp
#include "daily/linear-algebra/PreconditionedConjugateGradient.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    const std::vector<long double> b{4,9};
    const auto r=eez::daily::conjugate_gradient([](auto x) {
        return std::vector<long double>{2*x[0],3*x[1]};
    },b);
    assert(r.status==eez::daily::ConjugateGradientStatus::Converged && std::abs(r.x[1]-3)<1e-9L);
}
~~~
