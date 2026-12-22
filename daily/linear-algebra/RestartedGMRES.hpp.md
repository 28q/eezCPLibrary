---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_restarted_gmres.cpp
    title: tests/daily_restarted_gmres.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/RestartedGMRES.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/RestartedGMRES.hpp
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
    \    return out;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/RestartedGMRES.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/RestartedGMRES.hpp.html\n\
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
    \    return out;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/RestartedGMRES.hpp
  requiredBy:
  - tests/daily_restarted_gmres.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/RestartedGMRES.hpp
layout: document
title: "\u518D\u59CB\u52D5\u4ED8\u304D GMRES"
---

## 問題

実正方行列をベクトルに掛ける関数と右辺 \\(b\\) に対して、
\\(Ax=b\\) の近似解を求める。行列自体を保存せず、非対称行列にも使える。

## API

`restarted_gmres(apply,b,options,initial)`:
apply は長さ \\(N\\) の long double の span を受け取り、同じ長さの積ベクトルを `vector<long double>` で返す。
initial を省略するとゼロベクトルから始める。右辺と初期値は有限とする。

- GMRESOptions: restart（再始動幅、正、既定30）、max_iterations（Arnoldi の段数の上限、既定300）。
  反復上限を0にしても初期残差は検査する。空の系は行列積なしで収束扱い。
  relative_tolerance（\\([0,1)\\)）、absolute_tolerance（有限かつ非負）。
- GMRESResult: x、直接計算した残差ノルム residual_norm、
  Krylov 反復数 iterations、残差再計算も含めた行列積回数 applications。
- status: converged、iteration_limit、breakdown。収束は再計算した残差が
  $$\max(\mathrm{absolute\_tolerance},\mathrm{relative\_tolerance}\lVert b\rVert_2)$$ 以下の場合にのみ返す。
  breakdown は Krylov 基底が閉じた後の未収束、停滞、または非有限な中間値など。
  最初の残差を計算できない場合は `residual_norm` が正の無限大になる。
  途中の新しい試行で失敗した場合、`x` と `residual_norm` は最後に残差を計算できた解候補を表す。

不正な設定やベクトル長は std::invalid_argument。
全行列での収束は保証しない。小さい残差が解の小さい前進誤差を保証するものでもない。

## 計算量

$$M=\min(N,\mathrm{restart},\mathrm{max\_iterations})$$、実際の反復数を \\(I\\) とする。
行列ベクトル積を除く算術演算は $I>0$ で $O(INM)$、反復しない場合も残差の初期化に $O(N)$ 時間。作業領域は $O(NM)$（$M=0$ なら $O(N)$）。
行列積は初期残差・各 Arnoldi 段・各試行解の検査にそれぞれ必要。
空でない系で行列積を始めた場合、反復が0回でも行列積は1回あり、その後を含めて高々 $1+2I$ 回。
Krylov 基底は再直交化付き修正 Gram–Schmidt 法で作り、小さい最小二乗問題を Givens 回転で更新する。

## 使用例

~~~cpp
#include "daily/linear-algebra/RestartedGMRES.hpp"
#include <cassert>
#include <cmath>
int main() {
    const std::vector<long double> b{4,3};
    const auto r=eez::daily::restarted_gmres([](std::span<const long double> x) {
        return std::vector<long double>{2*x[0]+x[1],3*x[1]};
    },b);
    assert(r.status==eez::daily::GMRESStatus::converged);
    assert(std::abs(r.x[0]-1.5L)<1e-9L&&std::abs(r.x[1]-1)<1e-9L);
}
~~~
