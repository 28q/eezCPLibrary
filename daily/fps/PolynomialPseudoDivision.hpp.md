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
    links:
    - https://28q.github.io/eezCPLibrary/daily/fps/PolynomialPseudoDivision.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/fps/PolynomialPseudoDivision.hpp
  bundledCode: "#line 2 \"daily/fps/PolynomialPseudoDivision.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/PolynomialPseudoDivision.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class T>\nstruct PolynomialPseudoDivision\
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
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/PolynomialPseudoDivision.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/fps/PolynomialPseudoDivision.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class T>\nstruct PolynomialPseudoDivision\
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
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/fps/PolynomialPseudoDivision.hpp
layout: document
title: "\u591A\u9805\u5F0F\u306E\u64EC\u9664\u7B97"
---

可換環上の多項式 $A,B$ に対して、除数の最高次係数で割らずに、多項式の擬商・余り・被除数に掛けた係数を求める。

## API

- `eez::daily::polynomial_pseudo_divide(a,b,zero,one)`：係数を低次順の `std::vector` で渡し、`scale`・`quotient`・`remainder` を返す。最高次数側の零は無視する。
- $sA=BQ+R$ を満たし、余り $R$ は零または $\deg R<\deg B$。$A$ が零または $\deg A<\deg B$ なら $(s,Q,R)=(1,0,A)$。それ以外なら $s=\operatorname{lc}(B)^{\deg A-\deg B+1}$。
- 戻り値の零多項式は空列。零の除数には `invalid_argument`。零因子がある環では $s=0$ になることもあり、通常の商への変換は保証しない。

## 計算量

入力の係数列長を $N_0,M_0$、最高次数側の零を除いた長さを $N,M$ とする。
更新回数 $K=\max(0,N-M+1)$ として時間 $O(N_0+M_0+KN)$、領域 $O(N_0+M_0)$。逆元や除算は不要。途中値の収まる係数型を使う。

~~~cpp
#include "daily/fps/PolynomialPseudoDivision.hpp"
#include <cassert>
int main() {
    auto v = eez::daily::polynomial_pseudo_divide(
        std::vector<long long>{0,0,1},std::vector<long long>{1,2},0LL,1LL);
    assert(v.scale==4 && v.quotient[0]==-1 && v.quotient[1]==2 && v.remainder[0]==1);
}
~~~
