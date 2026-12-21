---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_banded_and_counting.cpp
    title: tests/daily_banded_and_counting.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-bernoulli-number.test.cpp
    title: verify/verify-yosupo-math/yosupo-bernoulli-number.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/BernoulliNumbers.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/BernoulliNumbers.hpp
  bundledCode: "#line 2 \"daily/math/BernoulliNumbers.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/BernoulliNumbers.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nnamespace bernoulli_detail {\ntemplate<class F>\n\
    F divide(const F& x,const F& y) {\n    if constexpr(requires { x/y; }) return\
    \ x/y;\n    else return x*y.inv();\n}\n}  // namespace bernoulli_detail\n\n//\
    \ Inv inverts the provided ordinary power series through n coefficients.\ntemplate<class\
    \ F,class Inv>\nstd::vector<F> bernoulli_numbers(std::size_t n,Inv inv) {\n  \
    \  if(!n) return {};\n    if(n==std::numeric_limits<std::size_t>::max())\n   \
    \     throw std::length_error(\"Bernoulli coefficient count too large\");\n  \
    \  F fact{1};\n    for(std::size_t i=2;i<=n;++i) fact=fact*static_cast<F>(i);\n\
    \    if(fact==F{0}) throw std::invalid_argument(\"need invertible n!\");\n   \
    \ std::vector<F> f(n,F{0});\n    F inverse=bernoulli_detail::divide(F{1},fact);\n\
    \    for(auto i=n;i>0;--i) {\n        f[i-1]=inverse;\n        inverse=inverse*static_cast<F>(i);\n\
    \    }\n    auto a=inv(f,n);\n    if(a.size()!=n) throw std::invalid_argument(\"\
    FPS inverse returned wrong length\");\n    fact=F{1};\n    for(std::size_t i=1;i<n;++i)\
    \ {\n        fact=fact*static_cast<F>(i);\n        a[i]=a[i]*fact;\n    }\n  \
    \  return a;\n}\n\n// Faulhaber query sum_{i=0}^{n-1} i^k; B is an ordinary Bernoulli\
    \ table.\ntemplate<class F>\nF bernoulli_power_sum(F n,std::size_t k,const std::vector<F>&\
    \ b) {\n    if(k>=b.size()) throw std::invalid_argument(\"Bernoulli table too\
    \ short\");\n    F choose{1}, acc{0};\n    for(std::size_t i=0;i<=k;++i) {\n \
    \       acc=acc*n+choose*b[i];\n        if(i<k) {\n            const auto den=static_cast<F>(i+1);\n\
    \            if(den==F{0}) throw std::invalid_argument(\"nonunit Faulhaber denominator\"\
    );\n            choose=bernoulli_detail::divide(choose*static_cast<F>(k+1-i),den);\n\
    \        }\n    }\n    const auto den=static_cast<F>(k+1);\n    if(den==F{0})\
    \ throw std::invalid_argument(\"nonunit Faulhaber denominator\");\n    return\
    \ bernoulli_detail::divide(acc*n,den);\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/BernoulliNumbers.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/BernoulliNumbers.hpp.html\n#include\
    \ <cstddef>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nnamespace bernoulli_detail {\ntemplate<class F>\nF divide(const\
    \ F& x,const F& y) {\n    if constexpr(requires { x/y; }) return x/y;\n    else\
    \ return x*y.inv();\n}\n}  // namespace bernoulli_detail\n\n// Inv inverts the\
    \ provided ordinary power series through n coefficients.\ntemplate<class F,class\
    \ Inv>\nstd::vector<F> bernoulli_numbers(std::size_t n,Inv inv) {\n    if(!n)\
    \ return {};\n    if(n==std::numeric_limits<std::size_t>::max())\n        throw\
    \ std::length_error(\"Bernoulli coefficient count too large\");\n    F fact{1};\n\
    \    for(std::size_t i=2;i<=n;++i) fact=fact*static_cast<F>(i);\n    if(fact==F{0})\
    \ throw std::invalid_argument(\"need invertible n!\");\n    std::vector<F> f(n,F{0});\n\
    \    F inverse=bernoulli_detail::divide(F{1},fact);\n    for(auto i=n;i>0;--i)\
    \ {\n        f[i-1]=inverse;\n        inverse=inverse*static_cast<F>(i);\n   \
    \ }\n    auto a=inv(f,n);\n    if(a.size()!=n) throw std::invalid_argument(\"\
    FPS inverse returned wrong length\");\n    fact=F{1};\n    for(std::size_t i=1;i<n;++i)\
    \ {\n        fact=fact*static_cast<F>(i);\n        a[i]=a[i]*fact;\n    }\n  \
    \  return a;\n}\n\n// Faulhaber query sum_{i=0}^{n-1} i^k; B is an ordinary Bernoulli\
    \ table.\ntemplate<class F>\nF bernoulli_power_sum(F n,std::size_t k,const std::vector<F>&\
    \ b) {\n    if(k>=b.size()) throw std::invalid_argument(\"Bernoulli table too\
    \ short\");\n    F choose{1}, acc{0};\n    for(std::size_t i=0;i<=k;++i) {\n \
    \       acc=acc*n+choose*b[i];\n        if(i<k) {\n            const auto den=static_cast<F>(i+1);\n\
    \            if(den==F{0}) throw std::invalid_argument(\"nonunit Faulhaber denominator\"\
    );\n            choose=bernoulli_detail::divide(choose*static_cast<F>(k+1-i),den);\n\
    \        }\n    }\n    const auto den=static_cast<F>(k+1);\n    if(den==F{0})\
    \ throw std::invalid_argument(\"nonunit Faulhaber denominator\");\n    return\
    \ bernoulli_detail::divide(acc*n,den);\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/BernoulliNumbers.hpp
  requiredBy:
  - tests/daily_banded_and_counting.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-bernoulli-number.test.cpp
documentation_of: daily/math/BernoulliNumbers.hpp
layout: document
title: "Bernoulli \u6570\u3068\u7D2F\u4E57\u548C"
---

## 問題

係数数 \(N\) が与えられる。母関数 \(x/(e^x-1)\) で定義される Bernoulli 数 \(B_0,\ldots,B_{N-1}\) を求める。

## API

`bernoulli_numbers<F>(N,inv), bernoulli_power_sum(n,k,table)`

体上で \(N!\) が零でない範囲で利用する。\(N=0\) は空列を返し、コールバックは呼ばない。`inv(p,N)` は通常の FPS 逆元の係数をちょうど N 個返す。
\(B_1=-1/2\)。`bernoulli_power_sum` の第1引数は非負整数 \(n\) を体に写した値で、\(0\le i<n\) の \(i^k\) の和を体の元として評価する。\(0^0=1\) とする。表は \(B_k\) を含み、\(1,\ldots,k+1\) が体で可逆であること。
\(I(N)\) は FPS 逆元の計算時間。

## 計算量

前処理は \(O(N)\) 回の演算と、\(N!\) による除算1回、FPS 反転 \(I(N)\)。照会は \(k\ge1\) で \(O(k)\) 回の演算（除算を含む）、\(k=0\) は定数回。追加領域 \(O(N)\) と FPS 反転の作業領域。

## 使用例

~~~cpp
#include "daily/math/BernoulliNumbers.hpp"
#include "daily/fps/fps998.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using F=fps998::mint;
    const auto b=bernoulli_numbers<F>(5,[](const auto& v,std::size_t n) { return fps998::inv(v,n); });
    assert(bernoulli_power_sum(F(5),2,b)==F(30));
}
~~~
