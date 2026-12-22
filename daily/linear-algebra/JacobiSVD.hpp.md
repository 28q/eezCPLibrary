---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dimer_svd_and_annealing.cpp
    title: tests/daily_dimer_svd_and_annealing.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/JacobiSVD.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/JacobiSVD.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/JacobiSVD.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/JacobiSVD.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct JacobiSVDOptions {\n    long\
    \ double rank_tolerance=1e-12L;\n    long double orthogonality_tolerance=64*std::numeric_limits<long\
    \ double>::epsilon();\n    std::size_t max_sweeps=64;\n};\n\n// One-sided Jacobi.\
    \ Stores singular vectors only for the selected numerical rank.\nclass JacobiSVD\
    \ {\n    using R=long double;\n    using V=std::vector<R>;\n    std::size_t rows_,cols_;\n\
    \    bool converged_=true;\n    V values_;\n    std::vector<V> left_,right_;\n\
    \npublic:\n    JacobiSVD(std::size_t columns,const std::vector<V>& a,JacobiSVDOptions\
    \ options={})\n        : rows_(a.size()),cols_(columns) {\n        if(!(options.rank_tolerance>=0\
    \ && options.rank_tolerance<1) ||\n           !(options.orthogonality_tolerance>0\
    \ && options.orthogonality_tolerance<1))\n            throw std::invalid_argument(\"\
    invalid Jacobi SVD tolerances\");\n        const auto d=std::min(rows_,cols_),m=std::max(rows_,cols_);\n\
    \        values_.resize(d,0);\n        R scale=0;\n        for(const auto& row:a)\
    \ {\n            if(row.size()!=cols_) throw std::invalid_argument(\"ragged Jacobi\
    \ SVD matrix\");\n            for(auto x:row) {\n                if(!std::isfinite(x))\
    \ throw std::invalid_argument(\"nonfinite Jacobi SVD matrix\");\n            \
    \    scale=std::max(scale,std::abs(x));\n            }\n        }\n        if(!scale)\
    \ return;\n        std::vector<V> b(d,V(m)),v(d,V(d));\n        const bool transposed=rows_<cols_;\n\
    \        for(std::size_t i=0;i<d;++i) {\n            v[i][i]=1;\n            for(std::size_t\
    \ j=0;j<m;++j) b[i][j]=(transposed?a[i][j]:a[j][i])/scale;\n        }\n      \
    \  const auto negligible=options.rank_tolerance*options.rank_tolerance;\n    \
    \    const auto sweep=[&](bool rotate) {\n            bool complete=true;\n  \
    \          for(std::size_t p=0;p<d;++p) for(auto q=p+1;q<d;++q) {\n          \
    \      R aa=0,bb=0,ab=0;\n                for(std::size_t i=0;i<m;++i) {\n   \
    \                 aa=std::fma(b[p][i],b[p][i],aa);\n                    bb=std::fma(b[q][i],b[q][i],bb);\n\
    \                    ab=std::fma(b[p][i],b[q][i],ab);\n                }\n   \
    \             if(std::min(aa,bb)<=negligible ||\n                   std::abs(ab)<=options.orthogonality_tolerance*std::sqrt(aa)*std::sqrt(bb))\
    \ continue;\n                if(!rotate) return false;\n                complete=false;\n\
    \                const auto delta=(bb-aa)/2;\n                const auto t=delta==0?std::copysign(R{1},ab):\n\
    \                    std::copysign(R{1},delta)*(ab/(std::abs(delta)+std::hypot(delta,ab)));\n\
    \                const auto c=1/std::sqrt(1+t*t),s=c*t;\n                const\
    \ auto spin=[&](V& x,V& y) {\n                    for(std::size_t i=0;i<x.size();++i)\
    \ {\n                        const auto a0=x[i],b0=y[i];\n                   \
    \     x[i]=std::fma(-s,b0,c*a0);\n                        y[i]=std::fma(s,a0,c*b0);\n\
    \                    }\n                };\n                spin(b[p],b[q]);spin(v[p],v[q]);\n\
    \            }\n            return complete;\n        };\n        converged_=false;\n\
    \        for(std::size_t i=0;i<options.max_sweeps;++i)\n            if(sweep(true))\
    \ { converged_=true;break; }\n        if(!converged_) converged_=sweep(false);\n\
    \        V norm(d,0);\n        for(std::size_t i=0;i<d;++i) for(auto x:b[i]) norm[i]=std::hypot(norm[i],x);\n\
    \        std::vector<std::size_t> index(d);\n        std::iota(index.begin(),index.end(),0);\n\
    \        std::stable_sort(index.begin(),index.end(),[&](auto p,auto q){return\
    \ norm[p]>norm[q];});\n        const auto min_norm=options.rank_tolerance*norm[index[0]];\n\
    \        for(std::size_t i=0;i<d;++i) {\n            const auto k=index[i];\n\
    \            values_[i]=norm[k]*scale;\n            if(!std::isfinite(values_[i]))\
    \ throw std::overflow_error(\"singular value overflows\");\n            if(norm[k]<=min_norm\
    \ || !values_[i]) continue;\n            for(auto& x:b[k]) x/=norm[k];\n     \
    \       if(transposed) {\n                left_.push_back(std::move(v[k]));right_.push_back(std::move(b[k]));\n\
    \            } else {\n                left_.push_back(std::move(b[k]));right_.push_back(std::move(v[k]));\n\
    \            }\n        }\n    }\n\n    bool converged() const { return converged_;\
    \ }\n    std::size_t rank() const { return left_.size(); }\n    const V& singular_values()\
    \ const { return values_; }\n    const std::vector<V>& left_vectors() const {\
    \ return left_; }\n    const std::vector<V>& right_vectors() const { return right_;\
    \ }\n\n    V solve_least_squares(std::span<const R> b) const {\n        if(b.size()!=rows_)\
    \ throw std::invalid_argument(\"SVD right-hand side length mismatch\");\n    \
    \    for(auto x:b) if(!std::isfinite(x)) throw std::invalid_argument(\"nonfinite\
    \ SVD right-hand side\");\n        if(!converged_) throw std::domain_error(\"\
    Jacobi SVD did not converge\");\n        V x(cols_,0);\n        for(std::size_t\
    \ k=0;k<rank();++k) {\n            R projection=0;\n            for(std::size_t\
    \ i=0;i<rows_;++i) projection=std::fma(left_[k][i],b[i],projection);\n       \
    \     projection/=values_[k];\n            for(std::size_t i=0;i<cols_;++i) x[i]=std::fma(projection,right_[k][i],x[i]);\n\
    \        }\n        for(auto v:x) if(!std::isfinite(v)) throw std::overflow_error(\"\
    SVD solution overflows\");\n        return x;\n    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/JacobiSVD.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/JacobiSVD.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct JacobiSVDOptions {\n    long\
    \ double rank_tolerance=1e-12L;\n    long double orthogonality_tolerance=64*std::numeric_limits<long\
    \ double>::epsilon();\n    std::size_t max_sweeps=64;\n};\n\n// One-sided Jacobi.\
    \ Stores singular vectors only for the selected numerical rank.\nclass JacobiSVD\
    \ {\n    using R=long double;\n    using V=std::vector<R>;\n    std::size_t rows_,cols_;\n\
    \    bool converged_=true;\n    V values_;\n    std::vector<V> left_,right_;\n\
    \npublic:\n    JacobiSVD(std::size_t columns,const std::vector<V>& a,JacobiSVDOptions\
    \ options={})\n        : rows_(a.size()),cols_(columns) {\n        if(!(options.rank_tolerance>=0\
    \ && options.rank_tolerance<1) ||\n           !(options.orthogonality_tolerance>0\
    \ && options.orthogonality_tolerance<1))\n            throw std::invalid_argument(\"\
    invalid Jacobi SVD tolerances\");\n        const auto d=std::min(rows_,cols_),m=std::max(rows_,cols_);\n\
    \        values_.resize(d,0);\n        R scale=0;\n        for(const auto& row:a)\
    \ {\n            if(row.size()!=cols_) throw std::invalid_argument(\"ragged Jacobi\
    \ SVD matrix\");\n            for(auto x:row) {\n                if(!std::isfinite(x))\
    \ throw std::invalid_argument(\"nonfinite Jacobi SVD matrix\");\n            \
    \    scale=std::max(scale,std::abs(x));\n            }\n        }\n        if(!scale)\
    \ return;\n        std::vector<V> b(d,V(m)),v(d,V(d));\n        const bool transposed=rows_<cols_;\n\
    \        for(std::size_t i=0;i<d;++i) {\n            v[i][i]=1;\n            for(std::size_t\
    \ j=0;j<m;++j) b[i][j]=(transposed?a[i][j]:a[j][i])/scale;\n        }\n      \
    \  const auto negligible=options.rank_tolerance*options.rank_tolerance;\n    \
    \    const auto sweep=[&](bool rotate) {\n            bool complete=true;\n  \
    \          for(std::size_t p=0;p<d;++p) for(auto q=p+1;q<d;++q) {\n          \
    \      R aa=0,bb=0,ab=0;\n                for(std::size_t i=0;i<m;++i) {\n   \
    \                 aa=std::fma(b[p][i],b[p][i],aa);\n                    bb=std::fma(b[q][i],b[q][i],bb);\n\
    \                    ab=std::fma(b[p][i],b[q][i],ab);\n                }\n   \
    \             if(std::min(aa,bb)<=negligible ||\n                   std::abs(ab)<=options.orthogonality_tolerance*std::sqrt(aa)*std::sqrt(bb))\
    \ continue;\n                if(!rotate) return false;\n                complete=false;\n\
    \                const auto delta=(bb-aa)/2;\n                const auto t=delta==0?std::copysign(R{1},ab):\n\
    \                    std::copysign(R{1},delta)*(ab/(std::abs(delta)+std::hypot(delta,ab)));\n\
    \                const auto c=1/std::sqrt(1+t*t),s=c*t;\n                const\
    \ auto spin=[&](V& x,V& y) {\n                    for(std::size_t i=0;i<x.size();++i)\
    \ {\n                        const auto a0=x[i],b0=y[i];\n                   \
    \     x[i]=std::fma(-s,b0,c*a0);\n                        y[i]=std::fma(s,a0,c*b0);\n\
    \                    }\n                };\n                spin(b[p],b[q]);spin(v[p],v[q]);\n\
    \            }\n            return complete;\n        };\n        converged_=false;\n\
    \        for(std::size_t i=0;i<options.max_sweeps;++i)\n            if(sweep(true))\
    \ { converged_=true;break; }\n        if(!converged_) converged_=sweep(false);\n\
    \        V norm(d,0);\n        for(std::size_t i=0;i<d;++i) for(auto x:b[i]) norm[i]=std::hypot(norm[i],x);\n\
    \        std::vector<std::size_t> index(d);\n        std::iota(index.begin(),index.end(),0);\n\
    \        std::stable_sort(index.begin(),index.end(),[&](auto p,auto q){return\
    \ norm[p]>norm[q];});\n        const auto min_norm=options.rank_tolerance*norm[index[0]];\n\
    \        for(std::size_t i=0;i<d;++i) {\n            const auto k=index[i];\n\
    \            values_[i]=norm[k]*scale;\n            if(!std::isfinite(values_[i]))\
    \ throw std::overflow_error(\"singular value overflows\");\n            if(norm[k]<=min_norm\
    \ || !values_[i]) continue;\n            for(auto& x:b[k]) x/=norm[k];\n     \
    \       if(transposed) {\n                left_.push_back(std::move(v[k]));right_.push_back(std::move(b[k]));\n\
    \            } else {\n                left_.push_back(std::move(b[k]));right_.push_back(std::move(v[k]));\n\
    \            }\n        }\n    }\n\n    bool converged() const { return converged_;\
    \ }\n    std::size_t rank() const { return left_.size(); }\n    const V& singular_values()\
    \ const { return values_; }\n    const std::vector<V>& left_vectors() const {\
    \ return left_; }\n    const std::vector<V>& right_vectors() const { return right_;\
    \ }\n\n    V solve_least_squares(std::span<const R> b) const {\n        if(b.size()!=rows_)\
    \ throw std::invalid_argument(\"SVD right-hand side length mismatch\");\n    \
    \    for(auto x:b) if(!std::isfinite(x)) throw std::invalid_argument(\"nonfinite\
    \ SVD right-hand side\");\n        if(!converged_) throw std::domain_error(\"\
    Jacobi SVD did not converge\");\n        V x(cols_,0);\n        for(std::size_t\
    \ k=0;k<rank();++k) {\n            R projection=0;\n            for(std::size_t\
    \ i=0;i<rows_;++i) projection=std::fma(left_[k][i],b[i],projection);\n       \
    \     projection/=values_[k];\n            for(std::size_t i=0;i<cols_;++i) x[i]=std::fma(projection,right_[k][i],x[i]);\n\
    \        }\n        for(auto v:x) if(!std::isfinite(v)) throw std::overflow_error(\"\
    SVD solution overflows\");\n        return x;\n    }\n};\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/JacobiSVD.hpp
  requiredBy:
  - tests/daily_dimer_svd_and_annealing.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/JacobiSVD.hpp
layout: document
title: "Jacobi \u6CD5\u306B\u3088\u308B\u5B9F\u884C\u5217\u306E\u7279\u7570\u5024\u5206\
  \u89E3"
---

## 問題

実矩形行列 $$A$$ が与えられる。特異値と有効な特異ベクトルを求め、指定の右辺に対する最小ノルム最小二乗解を近似する。

## API

`JacobiSVD(columns,A[,options]), converged(), rank(), singular_values(), left_vectors(), right_vectors(), solve_least_squares(b)`

有限な $$m\times n$$ 実行列を扱う。特異値列は降順で $$\min(m,n)$$ 個、ベクトル列は数値ランク $$r$$ 個を返す。
特異方向の切捨てには最大特異値に対する相対閾値を用いる。最小ノルム解は残った特異方向に対するもの。
$S$ は最終確認用の掃引も含む回数。反復上限で直交化できないときは `converged()=false` となり、解照会は例外を返す。
浮動小数点の近似。悪条件や閾値付近の厳密ランク判定は保証しない。

## 計算量

構築 $O(mn+Smn\min(m,n))$、領域 $O(mn)$。解の照会は階数 $r>0$ で $O((m+n)r)$、階数0では右辺を検査して零の解を返すため $O(m+n)$。幅0の構築は各行の幅の確認に $O(m)$、追加領域は定数。

## 使用例

~~~cpp
#include "daily/linear-algebra/JacobiSVD.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    const eez::daily::JacobiSVD a(2,{ {1,1} });
    const auto x=a.solve_least_squares(std::vector<long double>{4});
    assert(a.rank()==1 && std::abs(x[0]-2)<1e-12L && std::abs(x[1]-2)<1e-12L);
}
~~~
