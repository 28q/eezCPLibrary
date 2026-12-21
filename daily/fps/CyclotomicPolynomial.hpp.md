---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_cyclotomic_polynomial.cpp
    title: tests/daily_cyclotomic_polynomial.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/fps/CyclotomicPolynomial.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/fps/CyclotomicPolynomial.hpp
  bundledCode: "#line 2 \"daily/fps/CyclotomicPolynomial.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/fps/CyclotomicPolynomial.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Monic Phi_n coefficients, stored\
    \ in increasing degree order. Only + and - are needed.\ntemplate<class Ring>\n\
    std::vector<Ring> cyclotomic_polynomial(std::uint32_t n,std::size_t max_degree=1000000)\
    \ {\n    if (!n) throw std::invalid_argument(\"cyclotomic index must be positive\"\
    );\n    std::vector<std::uint32_t> primes;\n    std::uint32_t remaining=n,phi=n;\n\
    \    for (std::uint32_t p=2;p<=remaining/p;++p) if (remaining%p==0) {\n      \
    \  primes.push_back(p);\n        phi-=phi/p;\n        do { remaining/=p; } while\
    \ (remaining%p==0);\n    }\n    if (remaining>1) {\n        primes.push_back(remaining);\n\
    \        phi-=phi/remaining;\n    }\n    if (phi>max_degree || phi>=std::vector<Ring>{}.max_size())\n\
    \        throw std::length_error(\"cyclotomic degree budget\");\n    if (n==1)\
    \ return {Ring{}-Ring{1},Ring{1}};\n    std::vector<std::pair<std::uint32_t,bool>>\
    \ squarefree{{1,true}};\n    for (const auto p:primes) {\n        const auto m=squarefree.size();\n\
    \        for (std::size_t j=0;j<m;++j) {\n            const auto [d,positive]=squarefree[j];\n\
    \            squarefree.emplace_back(d*p,!positive);\n        }\n    }\n    const\
    \ auto degree=static_cast<std::size_t>(phi);\n    std::vector<Ring> result(degree+1);\n\
    \    result[0]=Ring{1};\n    for (const auto& [divisor,positive]:squarefree) {\n\
    \        const auto shift=n/divisor;\n        if (shift>phi) continue;\n     \
    \   if (positive) {\n            // Multiply by 1-x^shift while reading only old\
    \ coefficients.\n            for (std::size_t i=degree+1;i-->shift;) result[i]=result[i]-result[i-shift];\n\
    \        } else {\n            // Divide by 1-x^shift as a formal series, reading\
    \ reconstructed coefficients.\n            for (std::size_t i=shift;i<=degree;++i)\
    \ result[i]=result[i]+result[i-shift];\n        }\n    }\n    return result;\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/fps/CyclotomicPolynomial.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/fps/CyclotomicPolynomial.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Monic Phi_n coefficients, stored\
    \ in increasing degree order. Only + and - are needed.\ntemplate<class Ring>\n\
    std::vector<Ring> cyclotomic_polynomial(std::uint32_t n,std::size_t max_degree=1000000)\
    \ {\n    if (!n) throw std::invalid_argument(\"cyclotomic index must be positive\"\
    );\n    std::vector<std::uint32_t> primes;\n    std::uint32_t remaining=n,phi=n;\n\
    \    for (std::uint32_t p=2;p<=remaining/p;++p) if (remaining%p==0) {\n      \
    \  primes.push_back(p);\n        phi-=phi/p;\n        do { remaining/=p; } while\
    \ (remaining%p==0);\n    }\n    if (remaining>1) {\n        primes.push_back(remaining);\n\
    \        phi-=phi/remaining;\n    }\n    if (phi>max_degree || phi>=std::vector<Ring>{}.max_size())\n\
    \        throw std::length_error(\"cyclotomic degree budget\");\n    if (n==1)\
    \ return {Ring{}-Ring{1},Ring{1}};\n    std::vector<std::pair<std::uint32_t,bool>>\
    \ squarefree{{1,true}};\n    for (const auto p:primes) {\n        const auto m=squarefree.size();\n\
    \        for (std::size_t j=0;j<m;++j) {\n            const auto [d,positive]=squarefree[j];\n\
    \            squarefree.emplace_back(d*p,!positive);\n        }\n    }\n    const\
    \ auto degree=static_cast<std::size_t>(phi);\n    std::vector<Ring> result(degree+1);\n\
    \    result[0]=Ring{1};\n    for (const auto& [divisor,positive]:squarefree) {\n\
    \        const auto shift=n/divisor;\n        if (shift>phi) continue;\n     \
    \   if (positive) {\n            // Multiply by 1-x^shift while reading only old\
    \ coefficients.\n            for (std::size_t i=degree+1;i-->shift;) result[i]=result[i]-result[i-shift];\n\
    \        } else {\n            // Divide by 1-x^shift as a formal series, reading\
    \ reconstructed coefficients.\n            for (std::size_t i=shift;i<=degree;++i)\
    \ result[i]=result[i]+result[i-shift];\n        }\n    }\n    return result;\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/fps/CyclotomicPolynomial.hpp
  requiredBy:
  - tests/daily_cyclotomic_polynomial.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/fps/CyclotomicPolynomial.hpp
layout: document
title: "\u5186\u5206\u591A\u9805\u5F0F"
---

## 問題

正整数 \\(n\\) に対して、原始 \\(n\\) 乗根を根に持つモニック多項式
\\(\Phi_n(x)\\) の係数を求める。整数係数を指定の環に写した値も求められる。

## API

`cyclotomic_polynomial<Ring>(n, max_degree=1000000)`:
\\(n\\) は正の uint32_t。係数を低次数から長さ $\varphi(n)+1$ の `std::vector<Ring>` で返す。型 `Ring` は明示する。
\\(n=0\\) は std::invalid_argument。出力次数 \\(\varphi(n)\\) が予算を越えるか、係数配列の上限を越えれば `std::length_error`。$n=1$ は $x-1$ で、この場合も次数予算 $1$ が必要。

`Ring{}` が $0$、`Ring{1}` が $1$ を表し、加減算できる型を使う。係数の除算や逆元は不要で、合成数を法とする剰余環でも使える。
固定幅整数の途中値のオーバーフローは検査しない。円分多項式の計算を根の明示的な列挙や
剰余環上での既約因数分解として使う API ではない。

## 計算量

試し割りで相異なる素因数を求める。
素因数の個数を \\(\omega(n)\\)、次数を \\(D=\varphi(n)\\) とすると、
時間 \\(O(\sqrt n+2^{\omega(n)}D)\\)、空間 \\(O(D+2^{\omega(n)})\\)。

\\(n>1\\) では
\\(\Phi_n(x)=\prod_{d\mid n}(1-x^d)^{\mu(n/d)}\\) を使う。
指数が 1 の因子は降順の差分、指数が −1 の因子は昇順の累積で形式的に処理し、
次数が \\(D\\) を超える係数は作らない。指数が 0 の約数は列挙しない。

## 使用例

~~~cpp
#include "daily/fps/CyclotomicPolynomial.hpp"
#include <cassert>
int main() {
    const auto phi=eez::daily::cyclotomic_polynomial<int>(12);
    assert((phi==std::vector<int>{1,0,-1,0,1}));
}
~~~
