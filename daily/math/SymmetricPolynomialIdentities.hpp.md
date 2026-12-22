---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_quadratic_rank_and_symmetric.cpp
    title: tests/daily_quadratic_rank_and_symmetric.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/SymmetricPolynomialIdentities.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/SymmetricPolynomialIdentities.hpp
  bundledCode: "#line 2 \"daily/math/SymmetricPolynomialIdentities.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/SymmetricPolynomialIdentities.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n// Elementary\
    \ and complete coefficients include entry 0=1. Power sums start at p_1.\nnamespace\
    \ symmetric_identities_detail {\ntemplate<class T>\nvoid require_constant(std::span<const\
    \ T> e) {\n    if(e.empty() || !(e[0]==T{1})) throw std::invalid_argument(\"elementary\
    \ coefficients need constant one\");\n}\n}  // namespace symmetric_identities_detail\n\
    \ntemplate<class T>\nstd::vector<T> power_sums_from_elementary(std::span<const\
    \ T> e,std::size_t n) {\n    symmetric_identities_detail::require_constant(e);\n\
    \    std::vector<T> p(n,T{0});\n    for(std::size_t k=1;k<=n;++k) {\n        T\
    \ v{0};\n        for(std::size_t i=1;i<=std::min(k,e.size()-1);++i) {\n      \
    \      const auto term=e[i]*(i==k?static_cast<T>(k):p[k-i-1]);\n            v=i%2?v+term:v-term;\n\
    \        }\n        p[k-1]=v;\n    }\n    return p;\n}\n\ntemplate<class T>\n\
    std::vector<T> complete_symmetric_from_elementary(std::span<const T> e,std::size_t\
    \ n) {\n    symmetric_identities_detail::require_constant(e);\n    if(n==std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"symmetric row too large\");\n    std::vector<T> h(n+1,T{0});\n\
    \    h[0]=T{1};\n    for(std::size_t k=1;k<=n;++k)\n        for(std::size_t i=1;i<=std::min(k,e.size()-1);++i)\n\
    \            h[k]=i%2?h[k]+e[i]*h[k-i]:h[k]-e[i]*h[k-i];\n    return h;\n}\n\n\
    template<class F>\nstd::vector<F> elementary_from_power_sums(std::span<const F>\
    \ p) {\n    if(p.size()==std::numeric_limits<std::size_t>::max()) throw std::length_error(\"\
    symmetric row too large\");\n    std::vector<F> e(p.size()+1,F{0});\n    e[0]=F{1};\n\
    \    for(std::size_t k=1;k<=p.size();++k) {\n        F v{0};\n        for(std::size_t\
    \ i=1;i<=k;++i)\n            v=i%2?v+e[k-i]*p[i-1]:v-e[k-i]*p[i-1];\n        const\
    \ auto d=static_cast<F>(k);\n        if(d==F{0}) throw std::domain_error(\"Newton\
    \ identity denominator is not a unit\");\n        const F inverse=[&] {\n    \
    \        if constexpr(requires { d.inv(); }) return d.inv();\n            else\
    \ return F{1}/d;\n        }();\n        if(!(inverse*d==F{1})) throw std::domain_error(\"\
    Newton identity denominator is not a unit\");\n        e[k]=v*inverse;\n    }\n\
    \    return e;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/SymmetricPolynomialIdentities.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/SymmetricPolynomialIdentities.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n// Elementary\
    \ and complete coefficients include entry 0=1. Power sums start at p_1.\nnamespace\
    \ symmetric_identities_detail {\ntemplate<class T>\nvoid require_constant(std::span<const\
    \ T> e) {\n    if(e.empty() || !(e[0]==T{1})) throw std::invalid_argument(\"elementary\
    \ coefficients need constant one\");\n}\n}  // namespace symmetric_identities_detail\n\
    \ntemplate<class T>\nstd::vector<T> power_sums_from_elementary(std::span<const\
    \ T> e,std::size_t n) {\n    symmetric_identities_detail::require_constant(e);\n\
    \    std::vector<T> p(n,T{0});\n    for(std::size_t k=1;k<=n;++k) {\n        T\
    \ v{0};\n        for(std::size_t i=1;i<=std::min(k,e.size()-1);++i) {\n      \
    \      const auto term=e[i]*(i==k?static_cast<T>(k):p[k-i-1]);\n            v=i%2?v+term:v-term;\n\
    \        }\n        p[k-1]=v;\n    }\n    return p;\n}\n\ntemplate<class T>\n\
    std::vector<T> complete_symmetric_from_elementary(std::span<const T> e,std::size_t\
    \ n) {\n    symmetric_identities_detail::require_constant(e);\n    if(n==std::numeric_limits<std::size_t>::max())\
    \ throw std::length_error(\"symmetric row too large\");\n    std::vector<T> h(n+1,T{0});\n\
    \    h[0]=T{1};\n    for(std::size_t k=1;k<=n;++k)\n        for(std::size_t i=1;i<=std::min(k,e.size()-1);++i)\n\
    \            h[k]=i%2?h[k]+e[i]*h[k-i]:h[k]-e[i]*h[k-i];\n    return h;\n}\n\n\
    template<class F>\nstd::vector<F> elementary_from_power_sums(std::span<const F>\
    \ p) {\n    if(p.size()==std::numeric_limits<std::size_t>::max()) throw std::length_error(\"\
    symmetric row too large\");\n    std::vector<F> e(p.size()+1,F{0});\n    e[0]=F{1};\n\
    \    for(std::size_t k=1;k<=p.size();++k) {\n        F v{0};\n        for(std::size_t\
    \ i=1;i<=k;++i)\n            v=i%2?v+e[k-i]*p[i-1]:v-e[k-i]*p[i-1];\n        const\
    \ auto d=static_cast<F>(k);\n        if(d==F{0}) throw std::domain_error(\"Newton\
    \ identity denominator is not a unit\");\n        const F inverse=[&] {\n    \
    \        if constexpr(requires { d.inv(); }) return d.inv();\n            else\
    \ return F{1}/d;\n        }();\n        if(!(inverse*d==F{1})) throw std::domain_error(\"\
    Newton identity denominator is not a unit\");\n        e[k]=v*inverse;\n    }\n\
    \    return e;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/SymmetricPolynomialIdentities.hpp
  requiredBy:
  - tests/daily_quadratic_rank_and_symmetric.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/SymmetricPolynomialIdentities.hpp
layout: document
title: "Newton \u6052\u7B49\u5F0F\u306B\u3088\u308B\u5BFE\u79F0\u5F0F\u306E\u5909\u63DB"
---

## 問題

基本対称式の係数または累乗和が与えられる。Newton の恒等式を使い、累乗和・基本対称式・完全対称式に変換する。

## API

`power_sums_from_elementary<T>(e,n), complete_symmetric_from_elementary<T>(e,n), elementary_from_power_sums<F>(p)`

基本対称式を入力する2関数は、`e[0]=1` の非空配列を要求する。$n=0$ でもこの条件を満たさなければ `std::invalid_argument`。
累乗和は、添字0から一次・二次…と並ぶ長さ $n$ の配列（$p_0$ や変数個数は含まない）。
完全対称式と逆変換した基本対称式は、定数項1を含む長さ $n+1$ の配列。
入力にない高次の基本対称式は 0 とみなす。前二者は除算不要。累乗和から基本対称式への逆方向では $$1,\ldots,n$$ が単元でなければならない。零分母や、逆元として得た値を掛け戻して1にならない場合は `std::domain_error`。
$$E$$ は定数項を含めた基本対称式の入力長。

## 計算量

出力の係数数を $L=n+1$ とすると、前二者は $O(L\min(L,E))$、逆方向は $O(L^2)$、領域は $O(L)$。

## 使用例

~~~cpp
#include "daily/math/SymmetricPolynomialIdentities.hpp"
#include <cassert>
#include <vector>
int main() {
    const std::vector<long long> e{1,5,6};
    const auto p=eez::daily::power_sums_from_elementary<long long>(e,3);
    const auto h=eez::daily::complete_symmetric_from_elementary<long long>(e,2);
    assert(p==std::vector<long long>({5,13,35}) && h==std::vector<long long>({1,5,19}));
}
~~~
