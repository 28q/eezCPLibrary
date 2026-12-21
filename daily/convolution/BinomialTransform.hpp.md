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
    - https://28q.github.io/eezCPLibrary/daily/convolution/BinomialTransform.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/BinomialTransform.hpp
  bundledCode: "#line 2 \"daily/convolution/BinomialTransform.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/convolution/BinomialTransform.hpp.html\n\
    #include <cstddef>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// b[n] = sum_{k<=n} C(n,k)*a[k]. Inverse weights\
    \ the terms by (-1)^(n-k).\ntemplate<class T,class Convolution,class Inverse>\n\
    std::vector<T> binomial_transform(std::span<const T> a,const T& zero,const T&\
    \ one,\n                                   Convolution conv,Inverse inv,bool inverse=false)\
    \ {\n    const auto n=a.size();\n    if(n<=1) return std::vector<T>(a.begin(),a.end());\n\
    \    std::vector<T> fact(n,one),ifact(n,one),x(n,zero),y(n,zero);\n    T i_ring=one;\n\
    \    for(std::size_t i=1;i<n;++i) {\n        fact[i]=fact[i-1]*i_ring;\n     \
    \   i_ring=i_ring+one;\n    }\n    if(fact.back()==zero) throw std::invalid_argument(\"\
    nonunit factorial in binomial transform\");\n    ifact.back()=inv(fact.back());\n\
    \    i_ring=i_ring-one;\n    for(std::size_t i=n-1;i>0;--i){\n        ifact[i-1]=ifact[i]*i_ring;\n\
    \        i_ring=i_ring-one;\n    }\n    for(std::size_t i=0;i<n;++i){\n      \
    \  x[i]=a[i]*ifact[i];\n        y[i]=inverse&&(i&1) ? zero-ifact[i] : ifact[i];\n\
    \    }\n    auto p=conv(x,y);\n    for(std::size_t i=0;i<n;++i) x[i]=i<p.size()\
    \ ? p[i]*fact[i] : zero;\n    return x;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/convolution/BinomialTransform.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/convolution/BinomialTransform.hpp.html\n\
    #include <cstddef>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// b[n] = sum_{k<=n} C(n,k)*a[k]. Inverse weights\
    \ the terms by (-1)^(n-k).\ntemplate<class T,class Convolution,class Inverse>\n\
    std::vector<T> binomial_transform(std::span<const T> a,const T& zero,const T&\
    \ one,\n                                   Convolution conv,Inverse inv,bool inverse=false)\
    \ {\n    const auto n=a.size();\n    if(n<=1) return std::vector<T>(a.begin(),a.end());\n\
    \    std::vector<T> fact(n,one),ifact(n,one),x(n,zero),y(n,zero);\n    T i_ring=one;\n\
    \    for(std::size_t i=1;i<n;++i) {\n        fact[i]=fact[i-1]*i_ring;\n     \
    \   i_ring=i_ring+one;\n    }\n    if(fact.back()==zero) throw std::invalid_argument(\"\
    nonunit factorial in binomial transform\");\n    ifact.back()=inv(fact.back());\n\
    \    i_ring=i_ring-one;\n    for(std::size_t i=n-1;i>0;--i){\n        ifact[i-1]=ifact[i]*i_ring;\n\
    \        i_ring=i_ring-one;\n    }\n    for(std::size_t i=0;i<n;++i){\n      \
    \  x[i]=a[i]*ifact[i];\n        y[i]=inverse&&(i&1) ? zero-ifact[i] : ifact[i];\n\
    \    }\n    auto p=conv(x,y);\n    for(std::size_t i=0;i<n;++i) x[i]=i<p.size()\
    \ ? p[i]*fact[i] : zero;\n    return x;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/convolution/BinomialTransform.hpp
  requiredBy:
  - tests/daily_series_and_factorization.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/convolution/BinomialTransform.hpp
layout: document
title: "\u4E8C\u9805\u5909\u63DB\u3068\u9006\u5909\u63DB"
---

係数列 $a$ に対して、$b_n=\sum_{i=0}^n\binom ni a_i$ の全項を求める。また、逆変換を求める。

## API

- `binomial_transform<T>(a,zero,one,conv,inv,inverse=false)`：入力は `std::span<const T>`。結果は長さ $N=a.size()$ の `std::vector<T>`。
- `inverse=true` なら項に $(-1)^{n-i}$ を掛けた逆変換。
- `zero`, `one` は可換環の零元・単位元。$N\ge2$ では $(N-1)!$ が可逆であること。`inv` はこの階乗の逆元を返す。階乗が零なら実装は例外を投げるが、零でない非単元は検出しない。
- `conv` は低次から並べた係数列の通常の多項式積。末尾の零は省略できる。空列・1項では両コールバックを呼ばず、入力をコピーして返す。

## 計算量

$M(N)$ を長さ $N$ 同士の積の時間（係数列の読み書きを含む）とする。$N\ge2$ で $O(M(N))$ 時間（逆元計算1回は別）、畳み込みを除く領域 $O(N)$。$N\le1$ では定数時間。

~~~cpp
#include "daily/convolution/BinomialTransform.hpp"
#include "daily/convolution/ntt998.hpp"
#include <cassert>
int main() {
    namespace ntt=eez::daily::ntt998;
    const std::vector<ntt::mint> a{1,2,3};
    auto b=eez::daily::binomial_transform<ntt::mint>(
        a,0,1,ntt::convolution,[](ntt::mint v){return v.inv();});
    assert(b[0].val()==1 && b[1].val()==3 && b[2].val()==8);
}
~~~
