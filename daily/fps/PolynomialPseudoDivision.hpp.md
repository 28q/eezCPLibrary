---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_sparse_and_polynomial.cpp
    title: tests/daily_sparse_and_polynomial.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/fps/PolynomialPseudoDivision.hpp\"\n#include <cstddef>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class T>\nstruct PolynomialPseudoDivision {\n    T scale;\n  \
    \  std::vector<T> quotient, remainder;\n};\n\n// Computes scale*A = B*quotient\
    \ + remainder without dividing by lead(B).\n// Coefficients ascend, trailing zero\
    \ coefficients are removed.\ntemplate<class T>\nPolynomialPseudoDivision<T> polynomial_pseudo_divide(\n\
    \    std::vector<T> a,std::vector<T> b,const T& zero,const T& one) {\n    const\
    \ auto trim=[&](auto& p){ while(!p.empty()&&p.back()==zero) p.pop_back(); };\n\
    \    trim(a); trim(b);\n    if(b.empty()) throw std::invalid_argument(\"zero polynomial\
    \ divisor\");\n    if(a.size()<b.size()) return {one,{},std::move(a)};\n    const\
    \ auto count=a.size()-b.size()+1;\n    const T lead=b.back();\n    T scale=one;\n\
    \    std::vector<T> q(count,zero);\n    for(std::size_t i=count;i-- >0;){\n  \
    \      const T c=a.back();\n        scale=scale*lead;\n        for(std::size_t\
    \ j=i+1;j<count;++j) q[j]=q[j]*lead;\n        q[i]=c;\n        for(auto& x:a)\
    \ x=x*lead;\n        for(std::size_t j=0;j<b.size();++j) a[i+j]=a[i+j]-c*b[j];\n\
    \        a.pop_back();\n    }\n    trim(q); trim(a);\n    return {scale,std::move(q),std::move(a)};\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once\n#include <cstddef>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\ntemplate<class T>\nstruct PolynomialPseudoDivision\
    \ {\n    T scale;\n    std::vector<T> quotient, remainder;\n};\n\n// Computes\
    \ scale*A = B*quotient + remainder without dividing by lead(B).\n// Coefficients\
    \ ascend, trailing zero coefficients are removed.\ntemplate<class T>\nPolynomialPseudoDivision<T>\
    \ polynomial_pseudo_divide(\n    std::vector<T> a,std::vector<T> b,const T& zero,const\
    \ T& one) {\n    const auto trim=[&](auto& p){ while(!p.empty()&&p.back()==zero)\
    \ p.pop_back(); };\n    trim(a); trim(b);\n    if(b.empty()) throw std::invalid_argument(\"\
    zero polynomial divisor\");\n    if(a.size()<b.size()) return {one,{},std::move(a)};\n\
    \    const auto count=a.size()-b.size()+1;\n    const T lead=b.back();\n    T\
    \ scale=one;\n    std::vector<T> q(count,zero);\n    for(std::size_t i=count;i--\
    \ >0;){\n        const T c=a.back();\n        scale=scale*lead;\n        for(std::size_t\
    \ j=i+1;j<count;++j) q[j]=q[j]*lead;\n        q[i]=c;\n        for(auto& x:a)\
    \ x=x*lead;\n        for(std::size_t j=0;j<b.size();++j) a[i+j]=a[i+j]-c*b[j];\n\
    \        a.pop_back();\n    }\n    trim(q); trim(a);\n    return {scale,std::move(q),std::move(a)};\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/fps/PolynomialPseudoDivision.hpp
  requiredBy:
  - tests/daily_sparse_and_polynomial.cpp
  timestamp: '2026-12-19 01:55:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/fps/PolynomialPseudoDivision.hpp
layout: document
title: "\u591A\u9805\u5F0F\u306E\u64EC\u9664\u7B97"
---

可換環上の多項式 $A,B$ に対して、$B$ の最高次係数が可逆でなくても除算に相当する商と余りを求める。

## API

- `polynomial_pseudo_divide(a,b,zero,one)`：`scale,quotient,remainder` を返す。係数は低次順。
- $sA=BQ+R$、$\deg R<\deg B$。ここで $s=\mathrm{lc}(B)^{\max(0,\deg A-\deg B+1)}$。
- ゼロ多項式を空列として返す。ゼロの除数は例外。零因子がある環では $s=0$ になることもある。

## 計算量

長さを $N,M$、更新回数を $K=\max(0,N-M+1)$ として $O(N+M+KN)$ 環演算、$O(N+M)$ 領域。逆元は不要。

~~~cpp
#include "daily/fps/PolynomialPseudoDivision.hpp"
#include <cassert>
int main() {
    auto v = eez::daily::polynomial_pseudo_divide(
        std::vector<long long>{0,0,1},std::vector<long long>{1,2},0LL,1LL);
    assert(v.scale==4 && v.quotient[0]==-1 && v.quotient[1]==2 && v.remainder[0]==1);
}
~~~
