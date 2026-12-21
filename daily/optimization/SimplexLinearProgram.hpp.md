---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_lp_and_euclid.cpp
    title: tests/daily_lp_and_euclid.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/optimization/SimplexLinearProgram.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/SimplexLinearProgram.hpp
  bundledCode: "#line 2 \"daily/optimization/SimplexLinearProgram.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/optimization/SimplexLinearProgram.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nenum class LinearProgramStatus { Optimal, Infeasible, Unbounded, NumericalLimit\
    \ };\nstruct LinearProgramResult {\n    LinearProgramStatus status;\n    long\
    \ double value=0;\n    std::vector<long double> x,ray;\n};\n\nnamespace simplex_lp_detail\
    \ {\nclass Solver {\n    using R=long double;\n    using I=std::size_t;\n    const\
    \ I m_,n_,art_;\n    I remaining_;\n    const R tol_;\n    std::vector<I> basic_,nonbasic_;\n\
    \    std::vector<std::vector<R>> d_;\n    R scale_=1;\n\n    bool pivot(I r,I\
    \ s) {\n        if(!remaining_) return false;\n        --remaining_;\n       \
    \ const R inv=1/d_[r][s];\n        for(I i=0;i<m_+2;++i) if(i!=r) {\n        \
    \    const auto k=d_[i][s]*inv;\n            for(I j=0;j<n_+2;++j) if(j!=s) d_[i][j]-=d_[r][j]*k;\n\
    \            d_[i][s]=-k;\n        }\n        for(I j=0;j<n_+2;++j) if(j!=s) d_[r][j]*=inv;\n\
    \        d_[r][s]=inv;\n        std::swap(basic_[r],nonbasic_[s]);\n        for(const\
    \ auto& row:d_) for(const auto x:row) if(!std::isfinite(x)) return false;\n  \
    \      return true;\n    }\n\n    LinearProgramStatus optimize(I objective,I&\
    \ entering) {\n        for(;;) {\n            entering=n_+1;\n            for(I\
    \ j=0;j<=n_;++j) {\n                if(nonbasic_[j]==art_ || d_[objective][j]>=-tol_)\
    \ continue;\n                if(entering==n_+1 || nonbasic_[j]<nonbasic_[entering])\
    \ entering=j;\n            }\n            if(entering==n_+1) return LinearProgramStatus::Optimal;\n\
    \            I leaving=m_;\n            R best=0;\n            for(I i=0;i<m_;++i)\
    \ if(d_[i][entering]>tol_) {\n                const auto r=std::max(R{0},d_[i][n_+1])/d_[i][entering];\n\
    \                if(!std::isfinite(r)) return LinearProgramStatus::NumericalLimit;\n\
    \                if(leaving==m_ || r<best-tol_ || (std::abs(r-best)<=tol_ && basic_[i]<basic_[leaving]))\
    \ {\n                    leaving=i;best=r;\n                }\n            }\n\
    \            if(leaving==m_) return LinearProgramStatus::Unbounded;\n        \
    \    if(!pivot(leaving,entering)) return LinearProgramStatus::NumericalLimit;\n\
    \        }\n    }\n\n    std::vector<R> current_point() const {\n        std::vector<R>\
    \ x(n_);\n        for(I i=0;i<m_;++i) if(basic_[i]<n_) x[basic_[i]]=std::max(R{0},d_[i][n_+1]);\n\
    \        return x;\n    }\n\npublic:\n    Solver(const std::vector<std::vector<R>>&\
    \ a,const std::vector<R>& b,const std::vector<R>& c,\n           R tol,I iterations)\n\
    \        : m_(b.size()),n_(c.size()),art_(m_+n_),remaining_(iterations),tol_(tol),\n\
    \          basic_(m_),nonbasic_(n_+1),d_(m_+2,std::vector<R>(n_+2)) {\n      \
    \  for(I i=0;i<m_;++i) {\n            R scale=0;\n            for(auto v:a[i])\
    \ scale=std::max(scale,std::abs(v));\n            if(!scale) scale=1;\n      \
    \      if(!std::isfinite(b[i]/scale)) scale=std::max(scale,std::abs(b[i]));\n\
    \            for(I j=0;j<n_;++j) d_[i][j]=a[i][j]/scale;\n            d_[i][n_]=-1;\n\
    \            d_[i][n_+1]=b[i]/scale;\n            basic_[i]=n_+i;\n        }\n\
    \        scale_=0;\n        for(auto v:c) scale_=std::max(scale_,std::abs(v));\n\
    \        if(!scale_) scale_=1;\n        for(I j=0;j<n_;++j) {\n            nonbasic_[j]=j;\n\
    \            d_[m_][j]=-c[j]/scale_;\n        }\n        nonbasic_[n_]=art_;\n\
    \        d_[m_+1][n_]=1;\n    }\n\n    LinearProgramResult solve() {\n       \
    \ const auto limit=LinearProgramResult{LinearProgramStatus::NumericalLimit,0,{},{}};\n\
    \        I leaving=m_,entering=0;\n        for(I i=0;i<m_;++i)\n            if(d_[i][n_+1]<-tol_\
    \ && (leaving==m_ || d_[i][n_+1]<d_[leaving][n_+1])) leaving=i;\n        if(leaving!=m_)\
    \ {\n            if(!pivot(leaving,n_)) return limit;\n            if(optimize(m_+1,entering)!=LinearProgramStatus::Optimal)\
    \ return limit;\n            const auto phase=d_[m_+1][n_+1];\n            if(phase<-tol_)\
    \ return {LinearProgramStatus::Infeasible,0,{},{}};\n            if(phase>tol_)\
    \ return limit;\n            for(I i=0;i<m_;++i) if(basic_[i]==art_) {\n     \
    \           I s=n_+1;\n                for(I j=0;j<=n_;++j) if(std::abs(d_[i][j])>tol_\
    \ &&\n                    (s==n_+1 || nonbasic_[j]<nonbasic_[s])) s=j;\n     \
    \           if(s!=n_+1 && !pivot(i,s)) return limit;\n            }\n        }\n\
    \        const auto status=optimize(m_,entering);\n        if(status==LinearProgramStatus::Optimal)\
    \ {\n            const auto value=d_[m_][n_+1]*scale_;\n            if(!std::isfinite(value))\
    \ return limit;\n            return {status,value,current_point(),{}};\n     \
    \   }\n        if(status==LinearProgramStatus::Unbounded) {\n            auto\
    \ ray=std::vector<R>(n_,0);\n            if(nonbasic_[entering]<n_) ray[nonbasic_[entering]]=1;\n\
    \            for(I i=0;i<m_;++i)\n                if(basic_[i]<n_) ray[basic_[i]]=std::max(R{0},-d_[i][entering]);\n\
    \            return {status,0,current_point(),std::move(ray)};\n        }\n  \
    \      return limit;\n    }\n};\n}  // namespace simplex_lp_detail\n\n// Maximize\
    \ c*x subject to A*x <= b and x >= 0.\ninline LinearProgramResult simplex_linear_program(\n\
    \    const std::vector<std::vector<long double>>& a,const std::vector<long double>&\
    \ b,\n    const std::vector<long double>& c,long double tolerance=1e-12L,std::size_t\
    \ max_pivots=100000) {\n    constexpr auto max=std::numeric_limits<std::size_t>::max();\n\
    \    if(a.size()!=b.size() || !(tolerance>0 && tolerance<1) || b.size()>max-2\
    \ ||\n       c.size()>max-2-b.size()) throw std::invalid_argument(\"invalid simplex\
    \ dimensions or tolerance\");\n    for(const auto& row:a) {\n        if(row.size()!=c.size())\
    \ throw std::invalid_argument(\"ragged simplex matrix\");\n        for(const auto\
    \ x:row) if(!std::isfinite(x)) throw std::invalid_argument(\"nonfinite simplex\
    \ input\");\n    }\n    for(const auto x:b) if(!std::isfinite(x)) throw std::invalid_argument(\"\
    nonfinite simplex RHS\");\n    for(const auto x:c) if(!std::isfinite(x)) throw\
    \ std::invalid_argument(\"nonfinite simplex objective\");\n    for(std::size_t\
    \ i=0;i<a.size();++i)\n        if(b[i]<0 && std::all_of(a[i].begin(),a[i].end(),[](long\
    \ double x){return x==0;}))\n            return {LinearProgramStatus::Infeasible,0,{},{}};\n\
    \    return simplex_lp_detail::Solver(a,b,c,tolerance,max_pivots).solve();\n}\n\
    }  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/SimplexLinearProgram.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/optimization/SimplexLinearProgram.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nenum class LinearProgramStatus { Optimal, Infeasible, Unbounded, NumericalLimit\
    \ };\nstruct LinearProgramResult {\n    LinearProgramStatus status;\n    long\
    \ double value=0;\n    std::vector<long double> x,ray;\n};\n\nnamespace simplex_lp_detail\
    \ {\nclass Solver {\n    using R=long double;\n    using I=std::size_t;\n    const\
    \ I m_,n_,art_;\n    I remaining_;\n    const R tol_;\n    std::vector<I> basic_,nonbasic_;\n\
    \    std::vector<std::vector<R>> d_;\n    R scale_=1;\n\n    bool pivot(I r,I\
    \ s) {\n        if(!remaining_) return false;\n        --remaining_;\n       \
    \ const R inv=1/d_[r][s];\n        for(I i=0;i<m_+2;++i) if(i!=r) {\n        \
    \    const auto k=d_[i][s]*inv;\n            for(I j=0;j<n_+2;++j) if(j!=s) d_[i][j]-=d_[r][j]*k;\n\
    \            d_[i][s]=-k;\n        }\n        for(I j=0;j<n_+2;++j) if(j!=s) d_[r][j]*=inv;\n\
    \        d_[r][s]=inv;\n        std::swap(basic_[r],nonbasic_[s]);\n        for(const\
    \ auto& row:d_) for(const auto x:row) if(!std::isfinite(x)) return false;\n  \
    \      return true;\n    }\n\n    LinearProgramStatus optimize(I objective,I&\
    \ entering) {\n        for(;;) {\n            entering=n_+1;\n            for(I\
    \ j=0;j<=n_;++j) {\n                if(nonbasic_[j]==art_ || d_[objective][j]>=-tol_)\
    \ continue;\n                if(entering==n_+1 || nonbasic_[j]<nonbasic_[entering])\
    \ entering=j;\n            }\n            if(entering==n_+1) return LinearProgramStatus::Optimal;\n\
    \            I leaving=m_;\n            R best=0;\n            for(I i=0;i<m_;++i)\
    \ if(d_[i][entering]>tol_) {\n                const auto r=std::max(R{0},d_[i][n_+1])/d_[i][entering];\n\
    \                if(!std::isfinite(r)) return LinearProgramStatus::NumericalLimit;\n\
    \                if(leaving==m_ || r<best-tol_ || (std::abs(r-best)<=tol_ && basic_[i]<basic_[leaving]))\
    \ {\n                    leaving=i;best=r;\n                }\n            }\n\
    \            if(leaving==m_) return LinearProgramStatus::Unbounded;\n        \
    \    if(!pivot(leaving,entering)) return LinearProgramStatus::NumericalLimit;\n\
    \        }\n    }\n\n    std::vector<R> current_point() const {\n        std::vector<R>\
    \ x(n_);\n        for(I i=0;i<m_;++i) if(basic_[i]<n_) x[basic_[i]]=std::max(R{0},d_[i][n_+1]);\n\
    \        return x;\n    }\n\npublic:\n    Solver(const std::vector<std::vector<R>>&\
    \ a,const std::vector<R>& b,const std::vector<R>& c,\n           R tol,I iterations)\n\
    \        : m_(b.size()),n_(c.size()),art_(m_+n_),remaining_(iterations),tol_(tol),\n\
    \          basic_(m_),nonbasic_(n_+1),d_(m_+2,std::vector<R>(n_+2)) {\n      \
    \  for(I i=0;i<m_;++i) {\n            R scale=0;\n            for(auto v:a[i])\
    \ scale=std::max(scale,std::abs(v));\n            if(!scale) scale=1;\n      \
    \      if(!std::isfinite(b[i]/scale)) scale=std::max(scale,std::abs(b[i]));\n\
    \            for(I j=0;j<n_;++j) d_[i][j]=a[i][j]/scale;\n            d_[i][n_]=-1;\n\
    \            d_[i][n_+1]=b[i]/scale;\n            basic_[i]=n_+i;\n        }\n\
    \        scale_=0;\n        for(auto v:c) scale_=std::max(scale_,std::abs(v));\n\
    \        if(!scale_) scale_=1;\n        for(I j=0;j<n_;++j) {\n            nonbasic_[j]=j;\n\
    \            d_[m_][j]=-c[j]/scale_;\n        }\n        nonbasic_[n_]=art_;\n\
    \        d_[m_+1][n_]=1;\n    }\n\n    LinearProgramResult solve() {\n       \
    \ const auto limit=LinearProgramResult{LinearProgramStatus::NumericalLimit,0,{},{}};\n\
    \        I leaving=m_,entering=0;\n        for(I i=0;i<m_;++i)\n            if(d_[i][n_+1]<-tol_\
    \ && (leaving==m_ || d_[i][n_+1]<d_[leaving][n_+1])) leaving=i;\n        if(leaving!=m_)\
    \ {\n            if(!pivot(leaving,n_)) return limit;\n            if(optimize(m_+1,entering)!=LinearProgramStatus::Optimal)\
    \ return limit;\n            const auto phase=d_[m_+1][n_+1];\n            if(phase<-tol_)\
    \ return {LinearProgramStatus::Infeasible,0,{},{}};\n            if(phase>tol_)\
    \ return limit;\n            for(I i=0;i<m_;++i) if(basic_[i]==art_) {\n     \
    \           I s=n_+1;\n                for(I j=0;j<=n_;++j) if(std::abs(d_[i][j])>tol_\
    \ &&\n                    (s==n_+1 || nonbasic_[j]<nonbasic_[s])) s=j;\n     \
    \           if(s!=n_+1 && !pivot(i,s)) return limit;\n            }\n        }\n\
    \        const auto status=optimize(m_,entering);\n        if(status==LinearProgramStatus::Optimal)\
    \ {\n            const auto value=d_[m_][n_+1]*scale_;\n            if(!std::isfinite(value))\
    \ return limit;\n            return {status,value,current_point(),{}};\n     \
    \   }\n        if(status==LinearProgramStatus::Unbounded) {\n            auto\
    \ ray=std::vector<R>(n_,0);\n            if(nonbasic_[entering]<n_) ray[nonbasic_[entering]]=1;\n\
    \            for(I i=0;i<m_;++i)\n                if(basic_[i]<n_) ray[basic_[i]]=std::max(R{0},-d_[i][entering]);\n\
    \            return {status,0,current_point(),std::move(ray)};\n        }\n  \
    \      return limit;\n    }\n};\n}  // namespace simplex_lp_detail\n\n// Maximize\
    \ c*x subject to A*x <= b and x >= 0.\ninline LinearProgramResult simplex_linear_program(\n\
    \    const std::vector<std::vector<long double>>& a,const std::vector<long double>&\
    \ b,\n    const std::vector<long double>& c,long double tolerance=1e-12L,std::size_t\
    \ max_pivots=100000) {\n    constexpr auto max=std::numeric_limits<std::size_t>::max();\n\
    \    if(a.size()!=b.size() || !(tolerance>0 && tolerance<1) || b.size()>max-2\
    \ ||\n       c.size()>max-2-b.size()) throw std::invalid_argument(\"invalid simplex\
    \ dimensions or tolerance\");\n    for(const auto& row:a) {\n        if(row.size()!=c.size())\
    \ throw std::invalid_argument(\"ragged simplex matrix\");\n        for(const auto\
    \ x:row) if(!std::isfinite(x)) throw std::invalid_argument(\"nonfinite simplex\
    \ input\");\n    }\n    for(const auto x:b) if(!std::isfinite(x)) throw std::invalid_argument(\"\
    nonfinite simplex RHS\");\n    for(const auto x:c) if(!std::isfinite(x)) throw\
    \ std::invalid_argument(\"nonfinite simplex objective\");\n    for(std::size_t\
    \ i=0;i<a.size();++i)\n        if(b[i]<0 && std::all_of(a[i].begin(),a[i].end(),[](long\
    \ double x){return x==0;}))\n            return {LinearProgramStatus::Infeasible,0,{},{}};\n\
    \    return simplex_lp_detail::Solver(a,b,c,tolerance,max_pivots).solve();\n}\n\
    }  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/optimization/SimplexLinearProgram.hpp
  requiredBy:
  - tests/daily_lp_and_euclid.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/optimization/SimplexLinearProgram.hpp
layout: document
title: "\u7DDA\u5F62\u8A08\u753B\u306E\u4E8C\u6BB5\u968E\u30B7\u30F3\u30D7\u30EC\u30C3\
  \u30AF\u30B9\u6CD5"
---

## 問題

実行列 \(A\)、ベクトル \(b,c\) が与えられる。\(Ax\le b,\ x\ge0\) を満たす点で \(c^\top x\) を最大化する。

## API

`simplex_linear_program(A,b,c[,tolerance,max_pivots])`

\(m\) 本の不等式、\(n\) 個の非負変数。入力値は有限な `long double`。$A$ は $m$ 行 $n$ 列、$b$ は長さ $m$、$c$ は長さ $n$。寸法不一致、非有限な係数、$0<\texttt{tolerance}<1$ に反する指定は `std::invalid_argument`。
`Optimal` では `value` と最適点 `x`、`Unbounded` では実行可能点 `x` と改善方向 `ray` を返す。後者では `value` は無限大ではなく未使用。
`Infeasible` は実行不能、`NumericalLimit` はピボット上限または非有限な中間演算などで結論に達しなかった状態。この2つでは `x,ray` は空。ピボット上限 $0$ も指定でき、ピボット不要なら結論が出る。
許容値は正規化した表に適用される。近似計算であり、悪条件の入力や許容値より小さい差について厳密な判定を保証しない。
\(P\) は実行したピボット数。最悪ピボット回数は指数的であり、整数制約は扱わない。

## 計算量

初期化と一回のピボットは、それぞれ単体表の要素数に比例する。表の要素数は $O((m+1)(n+1))$ で、その分の領域を使う。

## 使用例

~~~cpp
#include "daily/optimization/SimplexLinearProgram.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    const auto r=eez::daily::simplex_linear_program({ {1,1},{1,0} },{4,2},{3,2});
    assert(r.status==eez::daily::LinearProgramStatus::Optimal && std::abs(r.value-10)<1e-12L);
}
~~~
