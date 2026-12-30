---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/fps/PolynomialMatrixProduct.hpp
    title: "\u591A\u9805\u5F0F\u4FC2\u6570\u306E\u7DDA\u5F62\u6F38\u5316\u5F0F\u30FB\
      \u591A\u9805\u5F0F\u884C\u5217\u306E\u9023\u7D9A\u7A4D"
  - icon: ':warning:'
    path: daily/fps/PolynomialSamples.hpp
    title: "\u9023\u7D9A\u30B5\u30F3\u30D7\u30EB\u304B\u3089\u306E\u7B49\u6BD4\u91CD\
      \u307F\u4ED8\u304D\u533A\u9593\u548C\u30FB\u524D\u9032\u5DEE\u5206\u30FB\u96E2\
      \u6563\u7573\u307F\u8FBC\u307F"
  - icon: ':heavy_check_mark:'
    path: daily/math/PrimeFactorialIndex.hpp
    title: "\u5927\u304D\u306A\u968E\u4E57\u306E\u7D20\u6570\u6CD5\u8A08\u7B97"
  - icon: ':warning:'
    path: fast/math/HarmonicNumber.hpp
    title: "\u7D20\u6570 mod \u3067\u306E\u8ABF\u548C\u6570\u3068\u533A\u9593\u9006\
      \u6570\u548C"
  - icon: ':warning:'
    path: tests/daily_exact_structure.cpp
    title: tests/daily_exact_structure.cpp
  - icon: ':warning:'
    path: tests/daily_factorial_coprime_and_chain.cpp
    title: tests/daily_factorial_coprime_and_chain.cpp
  - icon: ':warning:'
    path: tests/daily_fps_steps.cpp
    title: tests/daily_fps_steps.cpp
  - icon: ':warning:'
    path: tests/harmonic_number.cpp
    title: tests/harmonic_number.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-fps/yosupo-daily-sample-shift.test.cpp
    title: verify/verify-yosupo-fps/yosupo-daily-sample-shift.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-daily-prime-factorial-index.test.cpp
    title: verify/verify-yosupo-math/yosupo-daily-prime-factorial-index.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/fps/ConsecutiveSampleShift.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/fps/ConsecutiveSampleShift.hpp
  bundledCode: "#line 2 \"daily/fps/ConsecutiveSampleShift.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/ConsecutiveSampleShift.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n// Given\
    \ f(0),...,f(n-1) for deg f<n over a field, find f(c),...,f(c+m-1).\ntemplate<class\
    \ T,class Convolution,class Inverse>\nstd::vector<T> consecutive_sample_shift(std::span<const\
    \ T> y,const T& c,std::size_t m,\n    const T& zero,const T& one,Convolution conv,Inverse\
    \ inv) {\n    const auto n=y.size();\n    if(!m||!n)return std::vector<T>(m,zero);\n\
    \    if(n==1)return std::vector<T>(m,y[0]);\n    if(n>std::numeric_limits<std::size_t>::max()-m)\n\
    \        throw std::length_error(\"sample-shift length overflows\");\n    T factorial=one,idx=one;\n\
    \    for(std::size_t i=1;i<n;++i){\n        factorial=factorial*idx;\n       \
    \ idx=idx+one;\n    }\n    if(factorial==zero)throw std::invalid_argument(\"sample\
    \ points must be distinct\");\n    std::vector<T> invfact(n,one);\n    invfact.back()=inv(factorial);\n\
    \    idx=idx-one;\n    const T start=c-idx;\n    for(std::size_t i=n-1;i>0;--i){invfact[i-1]=invfact[i]*idx;idx=idx-one;}\n\
    \    std::vector<T> weights(n,zero);\n    for(std::size_t i=0;i<n;++i){\n    \
    \    const auto j=n-1-i;\n        weights[i]=y[i]*invfact[i]*invfact[j];\n   \
    \     if(j&1)weights[i]=zero-weights[i];\n    }\n    const auto width=n+m-1;\n\
    \    std::vector<T> terms(width,zero),reciprocal(width,zero);\n    T product=one,t=start;\n\
    \    for(std::size_t i=0;i<width;++i){\n        terms[i]=t;reciprocal[i]=product;\n\
    \        if(!(t==zero))product=product*t;\n        t=t+one;\n    }\n    product=inv(product);\n\
    \    for(std::size_t i=width;i-- >0;){\n        if(terms[i]==zero)reciprocal[i]=zero;\n\
    \        else {\n            reciprocal[i]=reciprocal[i]*product;\n          \
    \  product=product*terms[i];\n        }\n    }\n    auto sum=conv(weights,reciprocal);\n\
    \    std::vector<T> values(m,zero);\n    product=one;\n    std::size_t zeros=0,zero_position=0;\n\
    \    const auto enter=[&](std::size_t i){\n        if(terms[i]==zero){++zeros;zero_position=i;}\n\
    \        else product=product*terms[i];\n    };\n    for(std::size_t i=0;i<n;++i)enter(i);\n\
    \    for(std::size_t j=0;j<m;++j){\n        const auto i=n-1+j;\n        if(zeros)values[j]=y[i-zero_position];\n\
    \        else if(i<sum.size())values[j]=sum[i]*product;\n        if(j+1<m){\n\
    \            if(terms[j]==zero)--zeros;\n            else product=product*reciprocal[j];\n\
    \            enter(i+1);\n        }\n    }\n    return values;\n}\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/ConsecutiveSampleShift.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/fps/ConsecutiveSampleShift.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n// Given\
    \ f(0),...,f(n-1) for deg f<n over a field, find f(c),...,f(c+m-1).\ntemplate<class\
    \ T,class Convolution,class Inverse>\nstd::vector<T> consecutive_sample_shift(std::span<const\
    \ T> y,const T& c,std::size_t m,\n    const T& zero,const T& one,Convolution conv,Inverse\
    \ inv) {\n    const auto n=y.size();\n    if(!m||!n)return std::vector<T>(m,zero);\n\
    \    if(n==1)return std::vector<T>(m,y[0]);\n    if(n>std::numeric_limits<std::size_t>::max()-m)\n\
    \        throw std::length_error(\"sample-shift length overflows\");\n    T factorial=one,idx=one;\n\
    \    for(std::size_t i=1;i<n;++i){\n        factorial=factorial*idx;\n       \
    \ idx=idx+one;\n    }\n    if(factorial==zero)throw std::invalid_argument(\"sample\
    \ points must be distinct\");\n    std::vector<T> invfact(n,one);\n    invfact.back()=inv(factorial);\n\
    \    idx=idx-one;\n    const T start=c-idx;\n    for(std::size_t i=n-1;i>0;--i){invfact[i-1]=invfact[i]*idx;idx=idx-one;}\n\
    \    std::vector<T> weights(n,zero);\n    for(std::size_t i=0;i<n;++i){\n    \
    \    const auto j=n-1-i;\n        weights[i]=y[i]*invfact[i]*invfact[j];\n   \
    \     if(j&1)weights[i]=zero-weights[i];\n    }\n    const auto width=n+m-1;\n\
    \    std::vector<T> terms(width,zero),reciprocal(width,zero);\n    T product=one,t=start;\n\
    \    for(std::size_t i=0;i<width;++i){\n        terms[i]=t;reciprocal[i]=product;\n\
    \        if(!(t==zero))product=product*t;\n        t=t+one;\n    }\n    product=inv(product);\n\
    \    for(std::size_t i=width;i-- >0;){\n        if(terms[i]==zero)reciprocal[i]=zero;\n\
    \        else {\n            reciprocal[i]=reciprocal[i]*product;\n          \
    \  product=product*terms[i];\n        }\n    }\n    auto sum=conv(weights,reciprocal);\n\
    \    std::vector<T> values(m,zero);\n    product=one;\n    std::size_t zeros=0,zero_position=0;\n\
    \    const auto enter=[&](std::size_t i){\n        if(terms[i]==zero){++zeros;zero_position=i;}\n\
    \        else product=product*terms[i];\n    };\n    for(std::size_t i=0;i<n;++i)enter(i);\n\
    \    for(std::size_t j=0;j<m;++j){\n        const auto i=n-1+j;\n        if(zeros)values[j]=y[i-zero_position];\n\
    \        else if(i<sum.size())values[j]=sum[i]*product;\n        if(j+1<m){\n\
    \            if(terms[j]==zero)--zeros;\n            else product=product*reciprocal[j];\n\
    \            enter(i+1);\n        }\n    }\n    return values;\n}\n\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/fps/ConsecutiveSampleShift.hpp
  requiredBy:
  - fast/math/HarmonicNumber.hpp
  - daily/fps/PolynomialMatrixProduct.hpp
  - daily/fps/PolynomialSamples.hpp
  - daily/math/PrimeFactorialIndex.hpp
  - tests/daily_fps_steps.cpp
  - tests/daily_factorial_coprime_and_chain.cpp
  - tests/daily_exact_structure.cpp
  - tests/harmonic_number.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-daily-prime-factorial-index.test.cpp
  - verify/verify-yosupo-fps/yosupo-daily-sample-shift.test.cpp
documentation_of: daily/fps/ConsecutiveSampleShift.hpp
layout: document
title: "\u591A\u9805\u5F0F\u306E\u9023\u7D9A\u30B5\u30F3\u30D7\u30EB\uFF08\u8A55\u4FA1\
  \u5024\uFF09\u306E\u5E73\u884C\u79FB\u52D5"
---

次数が $N$ 未満である多項式の値 $f(0),\dots,f(N-1)$ と $c$ に対して、$f(c),\dots,f(c+M-1)$ を求める。

## API

- `consecutive_sample_shift<T>(values,c,m,zero,one,conv,inv)`：`std::span<const T>` の標本を受け取り、$c$ から1ずつ進めた $M$ 個の値を返す。`zero`、`one` は体の零元と単位元。
- 体上で入力点 $0,\dots,N-1$ が相異なること。`conv` は通常の線形畳み込み（末尾の零は省略可）、`inv` は非零の逆元。$(N-1)!$ が零なら `std::invalid_argument`。
- 出力点と入力点が一致すれば元の値を返す。有限標数で出力点が巡回してもよい。
- 入力が空なら零多項式、1項なら定数多項式を返す。出力長が0なら空列。これらでは畳み込み・逆元のコールバックは呼ばない。

## 計算量

$M_{\mathrm{conv}}(K)$ を長さ $O(K)$ の畳み込み時間（係数列の読み書きを含む）として、$N\ge2$ かつ $M>0$ で $O(M_{\mathrm{conv}}(N+M))$ 時間と逆元計算2回。畳み込みを除き $O(N+M)$ 領域。本体の畳み込みには長さ $N$ と $N+M-1$ を渡す。

~~~cpp
#include "daily/fps/ConsecutiveSampleShift.hpp"
#include "daily/convolution/ntt998.hpp"
#include <cassert>
int main() {
    namespace ntt=eez::daily::ntt998;
    std::vector<ntt::mint> s{0,1,4};
    auto r=eez::daily::consecutive_sample_shift<ntt::mint>(
        s,3,3,0,1,ntt::convolution,[](ntt::mint x){return x.inv();});
    assert(r[0].val()==9 && r[1].val()==16 && r[2].val()==25);
}
~~~
