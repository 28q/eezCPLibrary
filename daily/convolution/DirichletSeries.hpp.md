---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_series_and_factorization.cpp
    title: tests/daily_series_and_factorization.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/convolution/DirichletSeries.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/DirichletSeries.hpp
  bundledCode: "#line 2 \"daily/convolution/DirichletSeries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/DirichletSeries.hpp.html\n\
    #include <cstddef>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Index 0 is ignored. (a*b)(k)=sum_{d|k} a(d)b(k/d).\n\
    template<class T,class Add,class Multiply>\nstd::vector<T> dirichlet_product(std::span<const\
    \ T> a,std::span<const T> b,\n                                  const T& zero,Add\
    \ add,Multiply mul) {\n    if(a.size()!=b.size()) throw std::invalid_argument(\"\
    Dirichlet series length mismatch\");\n    std::vector<T> c(a.size(),zero);\n \
    \   if(a.empty()) return c;\n    const auto n=a.size()-1;\n    for(std::size_t\
    \ i=1;i<=n;++i)\n        for(std::size_t j=1;j<=n/i;++j)\n            c[i*j]=add(c[i*j],mul(a[i],b[j]));\n\
    \    return c;\n}\n\n// Left factor a satisfies a*result = delta. inv(a[1]) must\
    \ be a two-sided inverse.\ntemplate<class T,class Inverse>\nstd::vector<T> dirichlet_inverse(std::span<const\
    \ T> a,const T& zero,Inverse inv) {\n    std::vector<T> b(a.size(),zero);\n  \
    \  if(a.size()<2) return b;\n    const auto n=a.size()-1;\n    const T q=inv(a[1]);\n\
    \    b[1]=q;\n    for(std::size_t i=1;i<=n;++i){\n        if(i>1)b[i]=q*b[i];\n\
    \        for(std::size_t j=2;j<=n/i;++j)\n            b[i*j]=b[i*j]-a[j]*b[i];\n\
    \    }\n    return b;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/DirichletSeries.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/convolution/DirichletSeries.hpp.html\n\
    #include <cstddef>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Index 0 is ignored. (a*b)(k)=sum_{d|k} a(d)b(k/d).\n\
    template<class T,class Add,class Multiply>\nstd::vector<T> dirichlet_product(std::span<const\
    \ T> a,std::span<const T> b,\n                                  const T& zero,Add\
    \ add,Multiply mul) {\n    if(a.size()!=b.size()) throw std::invalid_argument(\"\
    Dirichlet series length mismatch\");\n    std::vector<T> c(a.size(),zero);\n \
    \   if(a.empty()) return c;\n    const auto n=a.size()-1;\n    for(std::size_t\
    \ i=1;i<=n;++i)\n        for(std::size_t j=1;j<=n/i;++j)\n            c[i*j]=add(c[i*j],mul(a[i],b[j]));\n\
    \    return c;\n}\n\n// Left factor a satisfies a*result = delta. inv(a[1]) must\
    \ be a two-sided inverse.\ntemplate<class T,class Inverse>\nstd::vector<T> dirichlet_inverse(std::span<const\
    \ T> a,const T& zero,Inverse inv) {\n    std::vector<T> b(a.size(),zero);\n  \
    \  if(a.size()<2) return b;\n    const auto n=a.size()-1;\n    const T q=inv(a[1]);\n\
    \    b[1]=q;\n    for(std::size_t i=1;i<=n;++i){\n        if(i>1)b[i]=q*b[i];\n\
    \        for(std::size_t j=2;j<=n/i;++j)\n            b[i*j]=b[i*j]-a[j]*b[i];\n\
    \    }\n    return b;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/convolution/DirichletSeries.hpp
  requiredBy:
  - tests/daily_series_and_factorization.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/convolution/DirichletSeries.hpp
layout: document
title: "\u30C7\u30A3\u30EA\u30AF\u30EC\u7573\u307F\u8FBC\u307F\u3068\u9006\u5143"
---

$1$ から $N$ までの数論的関数の値に対して、ディリクレ積またはディリクレ逆元の値を求める。

## API

- `dirichlet_product<T>(a,b,zero,add,mul)`：$c(k)=\sum_{d\mid k}a(d)b(k/d)$。両入力の長さは同じ。異なる長さなら `std::invalid_argument`。`add` は零元が `zero` の加算、乗算は記載した順。
- `dirichlet_inverse<T>(a,zero,inv)`：$a*b=\delta$ を満たす $b$。$\delta(1)=1$、$\delta(k)=0$ ($k>1$)。乗法が非可換でもよいが、$a(1)$ に両側逆元が必要で、`inv` はその逆元を返す。
- 添字0は読み飛ばす。入力と同じ長さを返し、添字0があれば `zero`。長さ0の入力には空列を、長さ1には `{zero}` を返し、逆元は計算しない。

## 計算量

約数とその商の組を列挙する。$N\ge2$ では積・逆元ともに環演算 $O(N\log N)$、結果の領域 $O(N)$。逆元では $N\ge1$ のとき追加で逆元計算1回、作業領域は結果を除き $O(1)$。

~~~cpp
#include "daily/convolution/DirichletSeries.hpp"
#include <cassert>
#include <functional>
int main() {
    std::vector<int> ones(7,1);
    auto mu=eez::daily::dirichlet_inverse<int>(ones,0,[](int x){return x;});
    auto e=eez::daily::dirichlet_product<int>(ones,mu,0,std::plus<>{},std::multiplies<>{});
    assert(mu[6]==1 && mu[4]==0 && e[1]==1 && e[6]==0);
}
~~~
