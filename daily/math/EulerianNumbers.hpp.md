---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_counts_and_cg.cpp
    title: tests/daily_counts_and_cg.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/EulerianNumbers.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/EulerianNumbers.hpp
  bundledCode: "#line 2 \"daily/math/EulerianNumbers.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/EulerianNumbers.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Entry k counts permutations of n elements with\
    \ exactly k descents.\ntemplate<class T>\nstd::vector<T> eulerian_numbers(std::size_t\
    \ n) {\n    if(!n) return {T{1}};\n    if(n==std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"Eulerian row too large\");\n    std::vector<T> a(n,T{0});\n\
    \    a[0]=T{1};\n    for(std::size_t i=2;i<=n;++i)\n        for(auto k=i;k-- >1;)\n\
    \            a[k]=static_cast<T>(k+1)*a[k]+static_cast<T>(i-k)*a[k-1];\n    return\
    \ a;\n}\n\n// A(n,k) is coefficient k+1 of (1-x)^(n+1) * sum_{j>=0} j^n*x^j.\n\
    template<class F,class Multiply>\nstd::vector<F> eulerian_numbers_fast(std::size_t\
    \ n,Multiply multiply) {\n    if(!n) return {F{1}};\n    if(n>std::numeric_limits<std::size_t>::max()-2)\
    \ throw std::length_error(\"Eulerian row too large\");\n    const auto inv=[](F\
    \ x) {\n        if(x==F{0}) throw std::domain_error(\"Eulerian factorial is not\
    \ a unit\");\n        const F y=[&] {\n            if constexpr(requires { x.inv();\
    \ }) return x.inv();\n            else return F{1}/x;\n        }();\n        if(!(x*y==F{1}))\
    \ throw std::domain_error(\"Eulerian factorial is not a unit\");\n        return\
    \ y;\n    };\n    std::vector<F> fac(n+2,F{1}),ifac(n+2),a(n+1),b(n+1);\n    for(std::size_t\
    \ i=1;i<fac.size();++i) fac[i]=fac[i-1]*static_cast<F>(i);\n    ifac.back()=inv(fac.back());\n\
    \    for(auto i=n+1;i>0;--i) ifac[i-1]=ifac[i]*static_cast<F>(i);\n    for(std::size_t\
    \ i=0;i<=n;++i) {\n        const auto choose=fac.back()*ifac[i]*ifac[n+1-i];\n\
    \        a[i]=i%2?F{0}-choose:choose;\n        F x=static_cast<F>(i),r{1};\n \
    \       for(auto k=n;k;) {\n            if(k&1) r=r*x;\n            k>>=1;\n \
    \           if(k) x=x*x;\n        }\n        b[i]=r;\n    }\n    auto z=multiply(a,b);\n\
    \    z.resize(n+1,F{0});\n    std::vector<F> out(z.begin()+1,z.end());\n    return\
    \ out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/EulerianNumbers.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/EulerianNumbers.hpp.html\n#include\
    \ <cstddef>\n#include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\n// Entry k counts permutations of n elements with exactly k\
    \ descents.\ntemplate<class T>\nstd::vector<T> eulerian_numbers(std::size_t n)\
    \ {\n    if(!n) return {T{1}};\n    if(n==std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"Eulerian row too large\");\n    std::vector<T> a(n,T{0});\n\
    \    a[0]=T{1};\n    for(std::size_t i=2;i<=n;++i)\n        for(auto k=i;k-- >1;)\n\
    \            a[k]=static_cast<T>(k+1)*a[k]+static_cast<T>(i-k)*a[k-1];\n    return\
    \ a;\n}\n\n// A(n,k) is coefficient k+1 of (1-x)^(n+1) * sum_{j>=0} j^n*x^j.\n\
    template<class F,class Multiply>\nstd::vector<F> eulerian_numbers_fast(std::size_t\
    \ n,Multiply multiply) {\n    if(!n) return {F{1}};\n    if(n>std::numeric_limits<std::size_t>::max()-2)\
    \ throw std::length_error(\"Eulerian row too large\");\n    const auto inv=[](F\
    \ x) {\n        if(x==F{0}) throw std::domain_error(\"Eulerian factorial is not\
    \ a unit\");\n        const F y=[&] {\n            if constexpr(requires { x.inv();\
    \ }) return x.inv();\n            else return F{1}/x;\n        }();\n        if(!(x*y==F{1}))\
    \ throw std::domain_error(\"Eulerian factorial is not a unit\");\n        return\
    \ y;\n    };\n    std::vector<F> fac(n+2,F{1}),ifac(n+2),a(n+1),b(n+1);\n    for(std::size_t\
    \ i=1;i<fac.size();++i) fac[i]=fac[i-1]*static_cast<F>(i);\n    ifac.back()=inv(fac.back());\n\
    \    for(auto i=n+1;i>0;--i) ifac[i-1]=ifac[i]*static_cast<F>(i);\n    for(std::size_t\
    \ i=0;i<=n;++i) {\n        const auto choose=fac.back()*ifac[i]*ifac[n+1-i];\n\
    \        a[i]=i%2?F{0}-choose:choose;\n        F x=static_cast<F>(i),r{1};\n \
    \       for(auto k=n;k;) {\n            if(k&1) r=r*x;\n            k>>=1;\n \
    \           if(k) x=x*x;\n        }\n        b[i]=r;\n    }\n    auto z=multiply(a,b);\n\
    \    z.resize(n+1,F{0});\n    std::vector<F> out(z.begin()+1,z.end());\n    return\
    \ out;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/EulerianNumbers.hpp
  requiredBy:
  - tests/daily_counts_and_cg.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/EulerianNumbers.hpp
layout: document
title: "\u4E0B\u964D\u6570\u3054\u3068\u306E\u9806\u5217\u6570 (Eulerian \u6570)"
---

## 問題

順列の長さ \(n\) が与えられる。隣接する値が減少する位置の個数がちょうど \(k\) の順列を、すべての \(k\) について数える。

## API

`eulerian_numbers<T>(n), eulerian_numbers_fast<F>(n,multiply)`

添字 \(k\) が下降回数。\(n>0\) の場合に \(k=0,\ldots,n-1\)、空順列だけは \([1]\) を返す。
漸化式版は加算・乗算だけを使い、除算しない。$n=0$ ではどちらも畳み込みや逆元計算を行わない。
畳み込み版は $n>0$ について $(n+1)!$ が単元となる係数型と、通常の多項式積を返す関数を渡す。
素数法 $p$ なら $n+1<p$ が必要。畳み込み自体にも使用する実装の長さ上限が適用される。
\(M(n)\) は長さ \(n\) 程度の畳み込みにかかる時間。

## 計算量

漸化式版は時間 \(O(n^2)\)、畳み込み版は \(O(n\log n+M(n))\)。追加領域は漸化式版 $O(n)$、畳み込み版 $O(n)$ に畳み込みの作業領域を加えたもの。

## 使用例

~~~cpp
#include "daily/math/EulerianNumbers.hpp"
#include <cassert>
#include <cmath>
#include <vector>
int main() {
    const auto a=eez::daily::eulerian_numbers<long long>(4);
    assert(a==std::vector<long long>({1,11,11,1}));
}
~~~
