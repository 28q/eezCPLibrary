---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_exact_structure.cpp
    title: tests/daily_exact_structure.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/fps/DividedPowerSeries.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/fps/DividedPowerSeries.hpp
  bundledCode: "#line 2 \"daily/fps/DividedPowerSeries.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/DividedPowerSeries.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nnamespace divided_power_detail\
    \ {\ntemplate<class T,class Step>\nstd::vector<T> rows(std::size_t n,const T&\
    \ zero,const T& one,Step step) {\n    std::vector<T> b(n,zero),choose(n,zero);\n\
    \    if(n)choose[0]=one;\n    for(std::size_t i=0;i<n;++i){\n        step(i,choose,b);\n\
    \        if(i+1<n)for(std::size_t j=i+1;j>0;--j)choose[j]=choose[j]+choose[j-1];\n\
    \    }\n    return b;\n}\n}\n\n// Coefficients refer to the divided-power basis\
    \ x^[n], not the ordinary x^n.\ntemplate<class T>\nstd::vector<T> divided_power_product(std::span<const\
    \ T> a,std::span<const T> b,\n    std::size_t n,const T& zero,const T& one) {\n\
    \    return divided_power_detail::rows<T>(n,zero,one,[&](auto i,const auto& c,auto&\
    \ out){\n        const auto lo=i>=b.size()?i-b.size()+1:0;\n        const auto\
    \ hi=std::min(a.size(),i+1);\n        for(auto j=lo;j<hi;++j)out[i]=out[i]+c[j]*a[j]*b[i-j];\n\
    \    });\n}\n\ntemplate<class T,class Inverse>\nstd::vector<T> divided_power_inverse(std::span<const\
    \ T> a,std::size_t n,\n    const T& zero,const T& one,Inverse inv) {\n    if(!n)return\
    \ {};\n    if(a.empty())throw std::invalid_argument(\"divided-power inverse needs\
    \ a unit constant\");\n    const T unit=inv(a[0]);\n    return divided_power_detail::rows<T>(n,zero,one,[&](auto\
    \ i,const auto& c,auto& ans){\n        if(!i){ans[0]=unit;return;}\n        T\
    \ x=zero;\n        for(std::size_t j=1;j<std::min(a.size(),i+1);++j)x=x+c[j]*a[j]*ans[i-j];\n\
    \        ans[i]=(zero-x)*unit;\n    });\n}\n\ntemplate<class T>\nstd::vector<T>\
    \ divided_power_exp(std::span<const T> a,std::size_t n,\n    const T& zero,const\
    \ T& one) {\n    if(!n)return {};\n    if(!a.empty()&&!(a[0]==zero))throw std::invalid_argument(\"\
    divided-power exp needs zero constant\");\n    std::vector<T> ans(n,zero);\n \
    \   ans[0]=one;\n    divided_power_detail::rows<T>(n-1,zero,one,[&](auto i,const\
    \ auto& c,auto&){\n        for(std::size_t j=0;a.size()>1&&j<std::min(a.size()-1,i+1);++j)\n\
    \            ans[i+1]=ans[i+1]+c[j]*a[j+1]*ans[i-j];\n    });\n    return ans;\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/DividedPowerSeries.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/fps/DividedPowerSeries.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nnamespace divided_power_detail\
    \ {\ntemplate<class T,class Step>\nstd::vector<T> rows(std::size_t n,const T&\
    \ zero,const T& one,Step step) {\n    std::vector<T> b(n,zero),choose(n,zero);\n\
    \    if(n)choose[0]=one;\n    for(std::size_t i=0;i<n;++i){\n        step(i,choose,b);\n\
    \        if(i+1<n)for(std::size_t j=i+1;j>0;--j)choose[j]=choose[j]+choose[j-1];\n\
    \    }\n    return b;\n}\n}\n\n// Coefficients refer to the divided-power basis\
    \ x^[n], not the ordinary x^n.\ntemplate<class T>\nstd::vector<T> divided_power_product(std::span<const\
    \ T> a,std::span<const T> b,\n    std::size_t n,const T& zero,const T& one) {\n\
    \    return divided_power_detail::rows<T>(n,zero,one,[&](auto i,const auto& c,auto&\
    \ out){\n        const auto lo=i>=b.size()?i-b.size()+1:0;\n        const auto\
    \ hi=std::min(a.size(),i+1);\n        for(auto j=lo;j<hi;++j)out[i]=out[i]+c[j]*a[j]*b[i-j];\n\
    \    });\n}\n\ntemplate<class T,class Inverse>\nstd::vector<T> divided_power_inverse(std::span<const\
    \ T> a,std::size_t n,\n    const T& zero,const T& one,Inverse inv) {\n    if(!n)return\
    \ {};\n    if(a.empty())throw std::invalid_argument(\"divided-power inverse needs\
    \ a unit constant\");\n    const T unit=inv(a[0]);\n    return divided_power_detail::rows<T>(n,zero,one,[&](auto\
    \ i,const auto& c,auto& ans){\n        if(!i){ans[0]=unit;return;}\n        T\
    \ x=zero;\n        for(std::size_t j=1;j<std::min(a.size(),i+1);++j)x=x+c[j]*a[j]*ans[i-j];\n\
    \        ans[i]=(zero-x)*unit;\n    });\n}\n\ntemplate<class T>\nstd::vector<T>\
    \ divided_power_exp(std::span<const T> a,std::size_t n,\n    const T& zero,const\
    \ T& one) {\n    if(!n)return {};\n    if(!a.empty()&&!(a[0]==zero))throw std::invalid_argument(\"\
    divided-power exp needs zero constant\");\n    std::vector<T> ans(n,zero);\n \
    \   ans[0]=one;\n    divided_power_detail::rows<T>(n-1,zero,one,[&](auto i,const\
    \ auto& c,auto&){\n        for(std::size_t j=0;a.size()>1&&j<std::min(a.size()-1,i+1);++j)\n\
    \            ans[i+1]=ans[i+1]+c[j]*a[j+1]*ans[i-j];\n    });\n    return ans;\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/fps/DividedPowerSeries.hpp
  requiredBy:
  - tests/daily_exact_structure.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/fps/DividedPowerSeries.hpp
layout: document
title: "\u5206\u5272\u51AA\u57FA\u5E95\u306E\u7D1A\u6570\u6F14\u7B97"
---

分割冪基底 $x^{[n]}$ の係数列に対して、積・逆元・指数関数の先頭 $N$ 項を求める。

## API

- `divided_power_product<T>(a,b,n,zero,one)`：積の係数 $c_i=\sum_{j=0}^i\binom ij a_jb_{i-j}$。
- `divided_power_inverse<T>(a,n,zero,one,inv)`：定数項の逆元を使い、積が定数1となる級数を求める。`inv(a[0])` は逆元そのものを返す関数で、単元かどうかの検証は利用側の責任。
  $N>0$ で入力が空なら `std::invalid_argument`。
- `divided_power_exp<T>(a,n,zero,one)`：空入力は零級数として扱う。$N>0$ で定数項が0でなければ `std::invalid_argument`。定数項0のもとで、$$b'=a'b$$、$b_0=1$ を満たす級数を返す。
- 各入力は `span<const T>`。範囲外の係数は0とみなし、戻り値は長さ $N$。$N=0$ は定数項を検査せず、逆元も計算せずに空列を返す。
- 通常の $x^i$ の係数ではない。階乗が可逆でない可換環でも使える。

## 計算量

二項係数を Pascal の漸化式で更新し、$O(N^2)$ 環演算、$O(N)$ 領域。

~~~cpp
#include "daily/fps/DividedPowerSeries.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>
int main() {
    using F=eez::daily::ModInt<2>;
    const std::vector<F> x{0,1};
    const auto p=eez::daily::divided_power_exp<F>(x,5,0,1);
    assert(p==std::vector<F>(5,1));
}
~~~
