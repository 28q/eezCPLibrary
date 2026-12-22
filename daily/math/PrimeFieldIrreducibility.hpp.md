---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/math/PolynomialExtensionField.hpp
    title: "\u591A\u9805\u5F0F\u3092\u6CD5\u3068\u3059\u308B\u4F53\u62E1\u5927\u30FB\
      \u5270\u4F59\u74B0\u306E\u56DB\u5247\u6F14\u7B97"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/math/FieldExtension.hpp
    title: "\u4F53\u62E1\u5927\u306E\u7D71\u4E00 API\u30FB\u5E73\u65B9\u6839\u30FB\
      k \u4E57\u6839\u30FB\u4EE3\u6570\u62E1\u5927\u3068\u6709\u9650\u4F53"
  - icon: ':warning:'
    path: daily/math/QuadraticExtensionRoots.hpp
    title: "\u6709\u7406\u6570\u306E k \u4E57\u6839\u3068\u4E8C\u6B21\u62E1\u5927\u306E\
      \u5E73\u65B9\u6839"
  - icon: ':warning:'
    path: tests/field_extensions_interop.cpp
    title: tests/field_extensions_interop.cpp
  - icon: ':warning:'
    path: tests/prime_field_irreducibility.cpp
    title: tests/prime_field_irreducibility.cpp
  - icon: ':warning:'
    path: tests/unified_field_extension.cpp
    title: tests/unified_field_extension.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/PrimeFieldIrreducibility.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/PrimeFieldIrreducibility.hpp
  bundledCode: "#line 2 \"daily/math/PrimeFieldIrreducibility.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PrimeFieldIrreducibility.hpp.html\n\
    #line 2 \"daily/math/PolynomialExtensionField.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PolynomialExtensionField.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Arithmetic in F[X]/(modulus). F is an exact field; the quotient is a\
    \ field\n// if the supplied monic modulus is irreducible. Coordinates are low\
    \ to high.\ntemplate<class F>\nclass PolynomialExtensionField {\npublic:\n   \
    \ using Scalar = F;\n    using Element = std::vector<F>;\n\nprivate:\n    Element\
    \ mod_;\n\n    void check(const Element& a) const {\n        if (a.size() != degree())\
    \ throw std::invalid_argument(\"extension element length\");\n    }\n\n    static\
    \ void trim(Element& a) {\n        while (!a.empty() && a.back() == F(0)) a.pop_back();\n\
    \    }\n\n    // Subtract q * X^shift * b in place; the caller provides enough\
    \ space.\n    static void sub_shift(Element& a, const Element& b, std::size_t\
    \ count,\n                          std::size_t shift, const F& q) {\n       \
    \ for (std::size_t j = 0; j < count; ++j)\n            a[shift + j] = a[shift\
    \ + j] - q * b[j];\n    }\n\npublic:\n    explicit PolynomialExtensionField(Element\
    \ monic_modulus) : mod_(std::move(monic_modulus)) {\n        if (mod_.size() <\
    \ 2 || !(mod_.back() == F(1)))\n            throw std::invalid_argument(\"expected\
    \ a monic modulus of positive degree\");\n    }\n\n    std::size_t degree() const\
    \ noexcept { return mod_.size() - 1; }\n    const Element& modulus() const noexcept\
    \ { return mod_; }\n    Element zero() const { return Element(degree(), F(0));\
    \ }\n    Element constant(const F& a) const { auto r = zero(); r[0] = a; return\
    \ r; }\n    Element one() const { return constant(F(1)); }\n    Element generator()\
    \ const { return reduce({F(0), F(1)}); }\n\n    // Unlike arithmetic operations,\
    \ reduce accepts any polynomial length.\n    Element reduce(Element a) const {\n\
    \        const auto d = degree();\n        while (a.size() > d) {\n          \
    \  const auto q = a.back();\n            a.pop_back();\n            if (!(q ==\
    \ F(0))) sub_shift(a, mod_, d, a.size() - d, q);\n        }\n        a.resize(d,\
    \ F(0));\n        return a;\n    }\n\n    Element add(Element a, const Element&\
    \ b) const {\n        check(a); check(b);\n        for (std::size_t i = 0; i <\
    \ degree(); ++i) a[i] = a[i] + b[i];\n        return a;\n    }\n    Element sub(Element\
    \ a, const Element& b) const {\n        check(a); check(b);\n        for (std::size_t\
    \ i = 0; i < degree(); ++i) a[i] = a[i] - b[i];\n        return a;\n    }\n  \
    \  Element neg(Element a) const {\n        check(a);\n        for (auto& v : a)\
    \ v = F(0) - v;\n        return a;\n    }\n    Element mul(const Element& a, const\
    \ Element& b) const {\n        check(a); check(b);\n        Element c(degree()\
    \ + (degree() - 1), F(0));\n        for (std::size_t i = 0; i < degree(); ++i)\n\
    \            for (std::size_t j = 0; j < degree(); ++j)\n                c[i+j]\
    \ = c[i+j] + a[i] * b[j];\n        return reduce(std::move(c));\n    }\n\n   \
    \ Element pow(Element a, std::uint64_t e) const {\n        check(a);\n       \
    \ if (e == 0) return one();\n        auto r = a;\n        auto bit = std::uint64_t{1}\
    \ << (std::bit_width(e)-1);\n        while ((bit >>= 1) != 0) {\n            r\
    \ = mul(r, r);\n            if (e & bit) r = mul(r, a);\n        }\n        return\
    \ r;\n    }\n\n    // Extended Euclid: r_i == t_i * a (mod mod_). The final nonzero\
    \ r\n    // is a unit precisely when it is constant. This works for reducible\
    \ mod_ too.\n    std::optional<Element> try_inverse(Element a) const {\n     \
    \   check(a);\n        trim(a);\n        Element r0 = mod_, t0, t1{F(1)};\n  \
    \      while (!a.empty()) {\n            const F inv_lead = F(1) / a.back();\n\
    \            const auto n = r0.size() - a.size() + 1;\n            // Polynomial\
    \ long division; update the Bezout coefficient directly.\n            if (!t1.empty()\
    \ && t0.size() < (n-1) + t1.size())\n                t0.resize((n-1) + t1.size(),\
    \ F(0));\n            while (r0.size() >= a.size()) {\n                const auto\
    \ shift = r0.size() - a.size();\n                const F q = r0.back() * inv_lead;\n\
    \                r0.pop_back();\n                sub_shift(r0, a, a.size()-1,\
    \ shift, q);\n                sub_shift(t0, t1, t1.size(), shift, q);\n      \
    \          trim(r0);\n            }\n            trim(t0);\n            r0.swap(a);\
    \ t0.swap(t1);\n        }\n        if (r0.size() != 1) return std::nullopt;\n\
    \        const F scale = F(1) / r0[0];\n        for (auto& v : t0) v = v * scale;\n\
    \        t0.resize(degree(), F(0));\n        return t0;\n    }\n\n    std::optional<Element>\
    \ try_divide(const Element& a, const Element& b) const {\n        check(a);\n\
    \        if (auto inv = try_inverse(b)) return mul(a, *inv);\n        return std::nullopt;\n\
    \    }\n\n    // Evaluate a polynomial over F at an extension element (Horner).\n\
    \    Element evaluate(const Element& polynomial, const Element& a) const {\n \
    \       check(a);\n        if (polynomial.empty()) return zero();\n        auto\
    \ r = constant(polynomial.back());\n        for (std::size_t i = polynomial.size()-1;\
    \ i > 0; --i) {\n            r = mul(r, a);\n            r[0] = r[0] + polynomial[i-1];\n\
    \        }\n        return r;\n    }\n};\n\n}  // namespace eez::daily\n#line\
    \ 6 \"daily/math/PrimeFieldIrreducibility.hpp\"\n#include <limits>\n#line 10 \"\
    daily/math/PrimeFieldIrreducibility.hpp\"\n\nnamespace eez::daily {\n\nnamespace\
    \ prime_field_irred_detail {\nconstexpr bool prime(std::uint32_t p) {\n    if\
    \ (p < 2 || p % 2 == 0) return p == 2;\n    for (std::uint32_t i = 3; i <= p /\
    \ i; i += 2)\n        if (p % i == 0) return false;\n    return true;\n}\n} //\
    \ namespace prime_field_irred_detail\n\n// Over the prime residue field F, return\
    \ F[X]/f only if f is irreducible.\n// Ascending coefficients; scalar multiples\
    \ and high zero padding are accepted.\ntemplate<class F>\nstd::optional<PolynomialExtensionField<F>>\
    \ try_make_prime_field_extension(std::vector<F> f) {\n    constexpr auto p = F::modulus();\n\
    \    static_assert(p >= 2 && p <= std::numeric_limits<std::uint32_t>::max()\n\
    \                  && prime_field_irred_detail::prime(static_cast<std::uint32_t>(p)),\n\
    \                  \"F must be a static prime residue field with a 32-bit modulus\"\
    );\n    while (!f.empty() && f.back() == F(0)) f.pop_back();\n    if (f.size()\
    \ < 2) return std::nullopt;\n    if (f.back() != F(1)) {\n        const F scale\
    \ = F(1) / f.back();\n        for (F& c : f) c = c * scale;\n    }\n    // Do\
    \ not make the returned field retain arbitrarily long zero padding.\n    if (f.capacity()\
    \ / 2 >= f.size()) std::vector<F>(f.begin(), f.end()).swap(f);\n    PolynomialExtensionField<F>\
    \ algebra(std::move(f));\n    const std::size_t n = algebra.degree();\n    if\
    \ (n == 1) return algebra;\n\n    // Checkpoints n/q for distinct prime divisors\
    \ q of n, largest first.\n    std::vector<std::size_t> checks;\n    std::size_t\
    \ rest = n;\n    for (std::size_t q = 2; q <= rest / q; ++q) {\n        if (rest\
    \ % q != 0) continue;\n        checks.push_back(n / q);\n        do { rest /=\
    \ q; } while (rest % q == 0);\n    }\n    if (rest > 1) checks.push_back(n / rest);\n\
    \n    const auto x = algebra.generator();\n    auto h = x;\n    for (std::size_t\
    \ i = 1; i <= n; ++i) {\n        h = algebra.pow(h, p);  // X^(p^i) mod f; p^i\
    \ itself need not fit.\n        if (!checks.empty() && checks.back() == i) {\n\
    \            // Unit modulo f iff gcd(h-X,f) == 1; do not assume f is irreducible.\n\
    \            if (!algebra.try_inverse(algebra.sub(h, x))) return std::nullopt;\n\
    \            checks.pop_back();\n        }\n    }\n    if (h != x) return std::nullopt;\n\
    \    return algebra;\n}\n\ntemplate<class F>\nbool is_irreducible_prime_field(std::vector<F>\
    \ f) {\n    return try_make_prime_field_extension(std::move(f)).has_value();\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/PrimeFieldIrreducibility.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/PrimeFieldIrreducibility.hpp.html\n\
    #include \"PolynomialExtensionField.hpp\"\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <optional>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nnamespace prime_field_irred_detail {\nconstexpr bool\
    \ prime(std::uint32_t p) {\n    if (p < 2 || p % 2 == 0) return p == 2;\n    for\
    \ (std::uint32_t i = 3; i <= p / i; i += 2)\n        if (p % i == 0) return false;\n\
    \    return true;\n}\n} // namespace prime_field_irred_detail\n\n// Over the prime\
    \ residue field F, return F[X]/f only if f is irreducible.\n// Ascending coefficients;\
    \ scalar multiples and high zero padding are accepted.\ntemplate<class F>\nstd::optional<PolynomialExtensionField<F>>\
    \ try_make_prime_field_extension(std::vector<F> f) {\n    constexpr auto p = F::modulus();\n\
    \    static_assert(p >= 2 && p <= std::numeric_limits<std::uint32_t>::max()\n\
    \                  && prime_field_irred_detail::prime(static_cast<std::uint32_t>(p)),\n\
    \                  \"F must be a static prime residue field with a 32-bit modulus\"\
    );\n    while (!f.empty() && f.back() == F(0)) f.pop_back();\n    if (f.size()\
    \ < 2) return std::nullopt;\n    if (f.back() != F(1)) {\n        const F scale\
    \ = F(1) / f.back();\n        for (F& c : f) c = c * scale;\n    }\n    // Do\
    \ not make the returned field retain arbitrarily long zero padding.\n    if (f.capacity()\
    \ / 2 >= f.size()) std::vector<F>(f.begin(), f.end()).swap(f);\n    PolynomialExtensionField<F>\
    \ algebra(std::move(f));\n    const std::size_t n = algebra.degree();\n    if\
    \ (n == 1) return algebra;\n\n    // Checkpoints n/q for distinct prime divisors\
    \ q of n, largest first.\n    std::vector<std::size_t> checks;\n    std::size_t\
    \ rest = n;\n    for (std::size_t q = 2; q <= rest / q; ++q) {\n        if (rest\
    \ % q != 0) continue;\n        checks.push_back(n / q);\n        do { rest /=\
    \ q; } while (rest % q == 0);\n    }\n    if (rest > 1) checks.push_back(n / rest);\n\
    \n    const auto x = algebra.generator();\n    auto h = x;\n    for (std::size_t\
    \ i = 1; i <= n; ++i) {\n        h = algebra.pow(h, p);  // X^(p^i) mod f; p^i\
    \ itself need not fit.\n        if (!checks.empty() && checks.back() == i) {\n\
    \            // Unit modulo f iff gcd(h-X,f) == 1; do not assume f is irreducible.\n\
    \            if (!algebra.try_inverse(algebra.sub(h, x))) return std::nullopt;\n\
    \            checks.pop_back();\n        }\n    }\n    if (h != x) return std::nullopt;\n\
    \    return algebra;\n}\n\ntemplate<class F>\nbool is_irreducible_prime_field(std::vector<F>\
    \ f) {\n    return try_make_prime_field_extension(std::move(f)).has_value();\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/math/PolynomialExtensionField.hpp
  isVerificationFile: false
  path: daily/math/PrimeFieldIrreducibility.hpp
  requiredBy:
  - daily/math/QuadraticExtensionRoots.hpp
  - daily/math/FieldExtension.hpp
  - tests/field_extensions_interop.cpp
  - tests/prime_field_irreducibility.cpp
  - tests/unified_field_extension.cpp
  timestamp: '2026-12-22 03:23:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/PrimeFieldIrreducibility.hpp
layout: document
title: "\u7D20\u4F53\u4E0A\u306E\u591A\u9805\u5F0F\u306E\u65E2\u7D04\u5224\u5B9A\u3068\
  \u62E1\u5927\u4F53\u306E\u69CB\u7BC9"
---

## 問題

素体 $$\mathbb F_p$$ 上の多項式 $$f(X)$$ が与えられる。$$f$$ が既約か判定し、既約なら $$\mathbb F_p[X]/(f)$$ で四則演算できるようにする。

## API

- `is_irreducible_prime_field(f)`：正の次数の既約多項式なら `true`。零・定数は `false`。
- `try_make_prime_field_extension(f)`：既約ならモニック化した `PolynomialExtensionField<F>`、それ以外は `std::nullopt`。この関数だけで判定と構築を行う。

係数は定数項から順に `std::vector<F>` で渡す。最高次側の余分な 0 や非零定数倍は結果を変えない。
`F` は `ModInt<P>` など、$$\mathbb F_p$$ の元を表す型。コンパイル時定数 `F::modulus()` が 32 ビット符号なし整数の範囲の素数であることを検査する。

## 使用例

~~~cpp
#include "daily/math/ModInt.hpp"
#include "daily/math/PrimeFieldIrreducibility.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    using F = ModInt<3>;
    auto K = try_make_prime_field_extension<F>({2, 0, 2}); // 2(X²+1)
    assert(K);
    auto u = K->generator();
    assert(K->mul(u, u) == K->constant(2)); // u² = −1
    assert(!try_make_prime_field_extension<F>({2, 0, 1})); // X²−1
}
~~~

## 判定法と計算量

$$d=\deg f\ge1$$ とする。$$X^{p^d}-X$$ は次数が $$d$$ を割り切る既約多項式をちょうど 1 回ずつ含む。
そこで $$X^{p^d}\equiv X\pmod f$$ を確認し、さらに $$d$$ の各素因数 $$q$$ について $$X^{p^{d/q}}-X$$ と $$f$$ が互いに素であることを確認する。
後者で $$d$$ の真の約数を次数とする因子が除かれる。これは [Rabin の既約判定](https://doi.org/10.1137/0209024) の決定的な条件である。

入力の係数数を $$L$$ とすると、時間は $$O(L+d^3\log p)$$ 体演算。$$p$$ 乗を剰余環内で順に $$d$$ 回行い、$$p^d$$ 自体は整数に格納しない。
入力用ベクトルを除く作業領域は $$O(d)$$、返す体の保持領域も $$O(d)$$。零・定数の判定は $$O(L)$$。

## 使い分け

- 入力の既約性が保証されている場合や可約な法での商環演算には、[PolynomialExtensionField](https://28q.github.io/eezCPLibrary/daily/math/PolynomialExtensionField.hpp.html) を直接構築すると判定を省ける。
- 実行時に定まる素数と整数係数で判定する場合は既存の [fast::PrimePolynomial::irreducible](https://28q.github.io/eezCPLibrary/fast/fps/PrimePolynomial.hpp.html) を使える。この daily 版は型付き係数を受け取り、そのまま使える拡大体を返す。
