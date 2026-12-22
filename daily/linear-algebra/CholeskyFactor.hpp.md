---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_poset_codes_and_cholesky.cpp
    title: tests/daily_poset_codes_and_cholesky.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/linear-algebra/CholeskyFactor.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/CholeskyFactor.hpp
  bundledCode: "#line 2 \"daily/linear-algebra/CholeskyFactor.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/linear-algebra/CholeskyFactor.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nclass CholeskyFactor\
    \ {\n    using R=long double;\n    std::vector<std::vector<R>> l_;\n\npublic:\n\
    \    // Symmetric positive definite finite matrix. Pivot tolerance is after max-entry\
    \ scaling.\n    explicit CholeskyFactor(const std::vector<std::vector<R>>& a,R\
    \ pivot_tolerance=0) : l_(a.size()) {\n        if(!(pivot_tolerance>=0 && pivot_tolerance<1))\
    \ throw std::invalid_argument(\"invalid Cholesky tolerance\");\n        const\
    \ auto n=a.size();\n        if(!n) return;\n        R scale=0;\n        for(const\
    \ auto& row:a) {\n            if(row.size()!=n) throw std::invalid_argument(\"\
    Cholesky matrix must be square\");\n            for(auto x:row) {\n          \
    \      if(!std::isfinite(x)) throw std::invalid_argument(\"nonfinite Cholesky\
    \ matrix\");\n                scale=std::max(scale,std::abs(x));\n           \
    \ }\n        }\n        if(!scale) throw std::domain_error(\"Cholesky matrix must\
    \ be positive definite\");\n        for(std::size_t i=0;i<n;++i) {\n         \
    \   l_[i].resize(i+1);\n            for(std::size_t j=0;j<=i;++j) {\n        \
    \        if(a[i][j]!=a[j][i]) throw std::invalid_argument(\"Cholesky matrix must\
    \ be symmetric\");\n                auto v=a[i][j]/scale;\n                for(std::size_t\
    \ k=0;k<j;++k) v=std::fma(-l_[i][k],l_[j][k],v);\n                if(i==j && !(v>pivot_tolerance))\
    \ throw std::domain_error(\"nonpositive Cholesky pivot\");\n                l_[i][j]=i==j?std::sqrt(v):v/l_[j][j];\n\
    \                if(!std::isfinite(l_[i][j])) throw std::overflow_error(\"Cholesky\
    \ factor overflows\");\n            }\n        }\n        const auto factor=std::sqrt(scale);\n\
    \        for(auto& row:l_) for(auto& v:row) v*=factor;\n        for(std::size_t\
    \ i=0;i<n;++i) if(!(l_[i][i]>0)) throw std::underflow_error(\"Cholesky pivot underflows\"\
    );\n    }\n\n    std::size_t size() const { return l_.size(); }\n    const std::vector<std::vector<R>>&\
    \ lower() const { return l_; }\n\n    R log_determinant() const {\n        R out=0;\n\
    \        for(std::size_t i=0;i<size();++i) out+=2*std::log(l_[i][i]);\n      \
    \  return out;\n    }\n\n    std::vector<R> solve(std::span<const R> rhs) const\
    \ {\n        const auto n=size();\n        if(rhs.size()!=n) throw std::invalid_argument(\"\
    Cholesky RHS length mismatch\");\n        std::vector<R> x(rhs.begin(),rhs.end());\n\
    \        for(auto v:x) if(!std::isfinite(v)) throw std::invalid_argument(\"nonfinite\
    \ Cholesky RHS\");\n        for(std::size_t i=0;i<n;++i) {\n            for(std::size_t\
    \ j=0;j<i;++j) x[i]=std::fma(-l_[i][j],x[j],x[i]);\n            x[i]/=l_[i][i];\n\
    \            if(!std::isfinite(x[i])) throw std::overflow_error(\"Cholesky solution\
    \ overflows\");\n        }\n        for(auto i=n;i-- >0;) {\n            for(auto\
    \ j=i+1;j<n;++j) x[i]=std::fma(-l_[j][i],x[j],x[i]);\n            x[i]/=l_[i][i];\n\
    \            if(!std::isfinite(x[i])) throw std::overflow_error(\"Cholesky solution\
    \ overflows\");\n        }\n        return x;\n    }\n\n    // Apply A +/- vv^T\
    \ in O(n^2). On failed factorization, this object is unchanged.\n    bool rank_one_change(std::span<const\
    \ R> v,bool downdate=false) {\n        const auto n=size();\n        if(v.size()!=n)\
    \ throw std::invalid_argument(\"Cholesky update length mismatch\");\n        std::vector<R>\
    \ x(v.begin(),v.end());\n        for(auto y:x) if(!std::isfinite(y)) throw std::invalid_argument(\"\
    nonfinite Cholesky update\");\n        auto lower=l_;\n        for(std::size_t\
    \ k=0;k<n;++k) {\n            const auto diag=lower[k][k],s=x[k]/diag;\n     \
    \       R c=0,r=0;\n            if(downdate) {\n                const auto t=std::abs(s);\n\
    \                if(!(t<1)) return false;\n                c=std::sqrt((1-t)*(1+t));\n\
    \                r=diag*c;\n            } else {\n                r=std::hypot(diag,x[k]);\n\
    \                c=r/diag;\n            }\n            if(!(r>0 && c>0 && std::isfinite(r)\
    \ && std::isfinite(c))) return false;\n            lower[k][k]=r;\n          \
    \  for(auto i=k+1;i<n;++i) {\n                lower[i][k]=std::fma(downdate?-s:s,x[i],lower[i][k])/c;\n\
    \                x[i]=std::fma(-s,lower[i][k],c*x[i]);\n                if(!std::isfinite(lower[i][k])\
    \ || !std::isfinite(x[i])) return false;\n            }\n        }\n        l_.swap(lower);\n\
    \        return true;\n    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/linear-algebra/CholeskyFactor.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/linear-algebra/CholeskyFactor.hpp.html\n\
    #include <algorithm>\n#include <cmath>\n#include <cstddef>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\nclass CholeskyFactor\
    \ {\n    using R=long double;\n    std::vector<std::vector<R>> l_;\n\npublic:\n\
    \    // Symmetric positive definite finite matrix. Pivot tolerance is after max-entry\
    \ scaling.\n    explicit CholeskyFactor(const std::vector<std::vector<R>>& a,R\
    \ pivot_tolerance=0) : l_(a.size()) {\n        if(!(pivot_tolerance>=0 && pivot_tolerance<1))\
    \ throw std::invalid_argument(\"invalid Cholesky tolerance\");\n        const\
    \ auto n=a.size();\n        if(!n) return;\n        R scale=0;\n        for(const\
    \ auto& row:a) {\n            if(row.size()!=n) throw std::invalid_argument(\"\
    Cholesky matrix must be square\");\n            for(auto x:row) {\n          \
    \      if(!std::isfinite(x)) throw std::invalid_argument(\"nonfinite Cholesky\
    \ matrix\");\n                scale=std::max(scale,std::abs(x));\n           \
    \ }\n        }\n        if(!scale) throw std::domain_error(\"Cholesky matrix must\
    \ be positive definite\");\n        for(std::size_t i=0;i<n;++i) {\n         \
    \   l_[i].resize(i+1);\n            for(std::size_t j=0;j<=i;++j) {\n        \
    \        if(a[i][j]!=a[j][i]) throw std::invalid_argument(\"Cholesky matrix must\
    \ be symmetric\");\n                auto v=a[i][j]/scale;\n                for(std::size_t\
    \ k=0;k<j;++k) v=std::fma(-l_[i][k],l_[j][k],v);\n                if(i==j && !(v>pivot_tolerance))\
    \ throw std::domain_error(\"nonpositive Cholesky pivot\");\n                l_[i][j]=i==j?std::sqrt(v):v/l_[j][j];\n\
    \                if(!std::isfinite(l_[i][j])) throw std::overflow_error(\"Cholesky\
    \ factor overflows\");\n            }\n        }\n        const auto factor=std::sqrt(scale);\n\
    \        for(auto& row:l_) for(auto& v:row) v*=factor;\n        for(std::size_t\
    \ i=0;i<n;++i) if(!(l_[i][i]>0)) throw std::underflow_error(\"Cholesky pivot underflows\"\
    );\n    }\n\n    std::size_t size() const { return l_.size(); }\n    const std::vector<std::vector<R>>&\
    \ lower() const { return l_; }\n\n    R log_determinant() const {\n        R out=0;\n\
    \        for(std::size_t i=0;i<size();++i) out+=2*std::log(l_[i][i]);\n      \
    \  return out;\n    }\n\n    std::vector<R> solve(std::span<const R> rhs) const\
    \ {\n        const auto n=size();\n        if(rhs.size()!=n) throw std::invalid_argument(\"\
    Cholesky RHS length mismatch\");\n        std::vector<R> x(rhs.begin(),rhs.end());\n\
    \        for(auto v:x) if(!std::isfinite(v)) throw std::invalid_argument(\"nonfinite\
    \ Cholesky RHS\");\n        for(std::size_t i=0;i<n;++i) {\n            for(std::size_t\
    \ j=0;j<i;++j) x[i]=std::fma(-l_[i][j],x[j],x[i]);\n            x[i]/=l_[i][i];\n\
    \            if(!std::isfinite(x[i])) throw std::overflow_error(\"Cholesky solution\
    \ overflows\");\n        }\n        for(auto i=n;i-- >0;) {\n            for(auto\
    \ j=i+1;j<n;++j) x[i]=std::fma(-l_[j][i],x[j],x[i]);\n            x[i]/=l_[i][i];\n\
    \            if(!std::isfinite(x[i])) throw std::overflow_error(\"Cholesky solution\
    \ overflows\");\n        }\n        return x;\n    }\n\n    // Apply A +/- vv^T\
    \ in O(n^2). On failed factorization, this object is unchanged.\n    bool rank_one_change(std::span<const\
    \ R> v,bool downdate=false) {\n        const auto n=size();\n        if(v.size()!=n)\
    \ throw std::invalid_argument(\"Cholesky update length mismatch\");\n        std::vector<R>\
    \ x(v.begin(),v.end());\n        for(auto y:x) if(!std::isfinite(y)) throw std::invalid_argument(\"\
    nonfinite Cholesky update\");\n        auto lower=l_;\n        for(std::size_t\
    \ k=0;k<n;++k) {\n            const auto diag=lower[k][k],s=x[k]/diag;\n     \
    \       R c=0,r=0;\n            if(downdate) {\n                const auto t=std::abs(s);\n\
    \                if(!(t<1)) return false;\n                c=std::sqrt((1-t)*(1+t));\n\
    \                r=diag*c;\n            } else {\n                r=std::hypot(diag,x[k]);\n\
    \                c=r/diag;\n            }\n            if(!(r>0 && c>0 && std::isfinite(r)\
    \ && std::isfinite(c))) return false;\n            lower[k][k]=r;\n          \
    \  for(auto i=k+1;i<n;++i) {\n                lower[i][k]=std::fma(downdate?-s:s,x[i],lower[i][k])/c;\n\
    \                x[i]=std::fma(-s,lower[i][k],c*x[i]);\n                if(!std::isfinite(lower[i][k])\
    \ || !std::isfinite(x[i])) return false;\n            }\n        }\n        l_.swap(lower);\n\
    \        return true;\n    }\n};\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/linear-algebra/CholeskyFactor.hpp
  requiredBy:
  - tests/daily_poset_codes_and_cholesky.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/linear-algebra/CholeskyFactor.hpp
layout: document
title: "Cholesky \u5206\u89E3\u3068\u968E\u6570 1 \u66F4\u65B0"
---

## 問題

実対称正定値行列 $$A$$ が与えられる。$$A=LL^\top$$ の分解を作り、連立方程式や $$A\pm vv^\top$$ の更新を処理する。

## API

`CholeskyFactor(A[,pivot_tolerance]), lower(), solve(b), log_determinant(), rank_one_change(v[,downdate])`

有限な `long double` の対称行列を渡す。`lower()` は下三角因子、`log_determinant()` は行列式の自然対数。
`rank_one_change` は既定で加算。減算で正のピボットが得られない場合や中間演算が非有限になる場合は偽を返し、元の因子を変更しない。
丸めを伴う近似計算。悪条件では失敗することがあり、厳密な正定値判定には使えない。

## 計算量

構築 $$O(n^3)$$、照会・更新 $$O(n^2)$$、領域 $$O(n^2)$$。

## 使用例

~~~cpp
#include "daily/linear-algebra/CholeskyFactor.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    eez::daily::CholeskyFactor c({ {1,0},{0,1} });
    assert(c.rank_one_change(std::vector<long double>{1,0}));
    const auto x=c.solve(std::vector<long double>{2,3});
    assert(std::abs(x[0]-1)<1e-12L && std::abs(x[1]-3)<1e-12L);
}
~~~
