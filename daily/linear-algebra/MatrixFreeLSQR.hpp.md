---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_matrix_free_lsqr.cpp
    title: tests/daily_matrix_free_lsqr.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/MatrixFreeLSQR.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/MatrixFreeLSQR.hpp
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
    \    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/MatrixFreeLSQR.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/MatrixFreeLSQR.hpp.html\n\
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
    \    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/MatrixFreeLSQR.hpp
  requiredBy:
  - tests/daily_matrix_free_lsqr.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/MatrixFreeLSQR.hpp
layout: document
title: "\u884C\u5217\u3092\u4FDD\u5B58\u3057\u306A\u3044\u6700\u5C0F\u4E8C\u4E57\u6CD5\
  \ LSQR"
---

## 問題

実行列 \\(A\\) と転置 \\(A^\mathsf{T}\\) の行列ベクトル積、右辺 \\(b\\) に対して、
$$\lVert Ax-b\rVert_2$$ を最小化する近似解を求める。
行列は長方形でもよく、\\(Ax=b\\) に厳密な解がなくても使える。

## API

`matrix_free_lsqr(apply,transpose,b,columns,options,initial)`:
apply と transpose は long double の span を受け取り、\\(Ax\\) と \\(A^\mathsf{T}y\\) のベクトルを返す。
initial を省略した場合はゼロから開始する。不正な長さや設定・非有限の入力は std::invalid_argument。

- LSQROptions: 最大反復数 max_iterations、直接残差の検査間隔 residual_refresh、
  相対許容誤差 relative_tolerance、残差の絶対許容誤差 absolute_residual と
  正規方程式残差の absolute_normal_residual。
- LSQRResult は x、直接評価した $$\lVert b-Ax\rVert_2$$ と $$\lVert A^\mathsf{T}(b-Ax)\rVert_2$$、
  反復数と二種類の行列ベクトル積回数を返す。
- status は residual_tolerance、stationary、iteration_limit、breakdown。
  最初の二つは、直接再計算した残差または正規方程式残差が許容内に入った状態。

残差の閾値は絶対許容誤差と $$\mathrm{relative\_tolerance}\lVert b\rVert_2$$ の大きい方。
正規方程式残差は同様に、相対誤差の基準として初期の正規方程式残差を使う。
不整合な系では、解が最小二乗の停留点に近くても通常の残差はゼロにならない。
すべての条件数での収束や最小ノルムの解の保証はない。行列や正規方程式そのものは構築しない。

## 計算量

行数を $M$、列数を $N$ とする。行列ベクトル積を除き、初期化と各反復はそれぞれ $O(M+N)$ 時間、作業領域は $O(M+N)$。
各反復は Golub–Kahan 双対角化と Givens 回転で更新し、必要な段階で直接残差を検査する。

[Paige・Saunders の LSQR 論文](https://web.stanford.edu/group/SOL/software/lsqr/lsqr-toms82a.pdf) に基づく。

## 使用例

~~~cpp
#include "daily/linear-algebra/MatrixFreeLSQR.hpp"
#include <cassert>
#include <cmath>
int main() {
    using namespace eez::daily;
    const std::vector<long double> b{3,5};
    const auto a=[](std::span<const long double> x){return std::vector<long double>{x[0],x[0]};};
    const auto at=[](std::span<const long double> y){return std::vector<long double>{y[0]+y[1]};};
    const auto r=matrix_free_lsqr(a,at,b,1);
    assert(r.status==LSQRStatus::stationary&&std::abs(r.x[0]-4)<1e-12L);
}
~~~
