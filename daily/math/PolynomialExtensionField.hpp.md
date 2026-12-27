---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/math/AlgebraicExtension.hpp
    title: "\u5B9F\u884C\u6642\u306B\u6307\u5B9A\u3057\u305F\u591A\u9805\u5F0F\u306B\
      \u3088\u308B\u4EE3\u6570\u62E1\u5927"
  - icon: ':warning:'
    path: daily/math/FieldExtension.hpp
    title: "\u4F53\u62E1\u5927\u306E\u7D71\u4E00 API\u30FB\u5E73\u65B9\u6839\u30FB\
      k \u4E57\u6839\u30FB\u4EE3\u6570\u62E1\u5927\u3068\u6709\u9650\u4F53"
  - icon: ':warning:'
    path: daily/math/FiniteExtensionField.hpp
    title: "\u6709\u9650\u4F53\u30D5\u30A1\u30AF\u30C8\u30EA\u304C\u8FD4\u3059\u6F14\
      \u7B97\u30AA\u30D6\u30B8\u30A7\u30AF\u30C8"
  - icon: ':warning:'
    path: daily/math/FiniteExtensionTransforms.hpp
    title: "\u6709\u9650\u4F53\u62E1\u5927\u306E\u5171\u5F79\u30FB\u30C8\u30EC\u30FC\
      \u30B9\u30FB\u30CE\u30EB\u30E0\u30FB\u6700\u5C0F\u591A\u9805\u5F0F"
  - icon: ':warning:'
    path: daily/math/PolynomialExtensionMap.hpp
    title: "\u751F\u6210\u5143\u306E\u50CF\u3092\u6307\u5B9A\u3059\u308B\u62E1\u5927\
      \u4F53\u306E\u5199\u50CF\u30FB\u57FA\u5E95\u5909\u63DB"
  - icon: ':warning:'
    path: daily/math/PrimeFieldIrreducibility.hpp
    title: "\u7D20\u4F53\u4E0A\u306E\u591A\u9805\u5F0F\u306E\u65E2\u7D04\u5224\u5B9A\
      \u3068\u62E1\u5927\u4F53\u306E\u69CB\u7BC9"
  - icon: ':warning:'
    path: daily/math/QuadraticExtensionRoots.hpp
    title: "\u6709\u7406\u6570\u306E k \u4E57\u6839\u3068\u4E8C\u6B21\u62E1\u5927\u306E\
      \u5E73\u65B9\u6839"
  - icon: ':warning:'
    path: tests/field_extensions_interop.cpp
    title: tests/field_extensions_interop.cpp
  - icon: ':warning:'
    path: tests/finite_extension_transforms.cpp
    title: tests/finite_extension_transforms.cpp
  - icon: ':warning:'
    path: tests/polynomial_extension_field.cpp
    title: tests/polynomial_extension_field.cpp
  - icon: ':warning:'
    path: tests/polynomial_extension_map.cpp
    title: tests/polynomial_extension_map.cpp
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
    - https://28q.github.io/eezCPLibrary/daily/math/PolynomialExtensionField.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/PolynomialExtensionField.hpp
  bundledCode: "#line 2 \"daily/math/PolynomialExtensionField.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/PolynomialExtensionField.hpp.html\n\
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
    \        }\n        return r;\n    }\n};\n\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/PolynomialExtensionField.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/PolynomialExtensionField.hpp.html\n\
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
    \        }\n        return r;\n    }\n};\n\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/PolynomialExtensionField.hpp
  requiredBy:
  - tests/field_extensions_interop.cpp
  - tests/finite_extension_transforms.cpp
  - tests/prime_field_irreducibility.cpp
  - tests/polynomial_extension_map.cpp
  - tests/polynomial_extension_field.cpp
  - tests/unified_field_extension.cpp
  - daily/math/QuadraticExtensionRoots.hpp
  - daily/math/AlgebraicExtension.hpp
  - daily/math/FiniteExtensionTransforms.hpp
  - daily/math/FiniteExtensionField.hpp
  - daily/math/PolynomialExtensionMap.hpp
  - daily/math/FieldExtension.hpp
  - daily/math/PrimeFieldIrreducibility.hpp
  timestamp: '2026-12-22 03:23:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/PolynomialExtensionField.hpp
layout: document
title: "\u591A\u9805\u5F0F\u3092\u6CD5\u3068\u3059\u308B\u4F53\u62E1\u5927\u30FB\u5270\
  \u4F59\u74B0\u306E\u56DB\u5247\u6F14\u7B97"
---

## 問題

体 $$F$$ 上のモニック多項式 $$f$$ が与えられる。$$f(\alpha)=0$$ を使って、$$\alpha$$ を含む式を $$1,\alpha,\ldots,\alpha^{d-1}$$ の係数に直す。ただし $$d=\deg f\ge1$$。

$$f$$ が既約なら結果は拡大体 $$F(\alpha)$$ の元。可約でも同じ API で剰余環 $$F[X]/(f)$$ を扱えるが、非零元でも割れないことがある。

## 使用例

$$\mathbb F_3$$ 上で $$\alpha^2=-1$$ とする。$$(1+\alpha)^2=2\alpha$$、$$(1+\alpha)^{-1}=2+\alpha$$ を計算する。

~~~cpp
#include "daily/math/PolynomialExtensionField.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>

int main() {
    using F = eez::daily::ModInt<3>;
    using K = eez::daily::PolynomialExtensionField<F>;
    K field({1, 0, 1});                 // f(X) = 1 + X^2
    auto a = field.add(field.one(), field.generator());
    assert((field.mul(a, a) == K::Element{0, 2}));
    assert((field.try_inverse(a) == K::Element{2, 1}));
}
~~~

## API

係数はすべて**低次から**並べる。$$d=3$$ なら元 $$2+\alpha$$ は `{2,1,0}`、基礎体の $$2$$ は `constant(2)`。元は長さ $$d$$ の `std::vector<F>` なので比較・係数参照ができる。表現には法の情報がないため、異なる法で作った元を混ぜない。

| API | 結果 |
|---|---|
| `PolynomialExtensionField<F> K(f)` | 正次数で最高次係数が 1 の法を設定。既約性は判定しない |
| `degree()`, `modulus()` | 次数、法の係数列（定数参照） |
| `zero()`, `one()`, `constant(c)`, `generator()` | $$0,1,c,\alpha$$。一次拡大にも対応 |
| `reduce(poly)` | 任意長の係数列を $$f$$ で還元し、長さ $$d$$ にそろえる。空列は零 |
| `add(a,b)`, `sub(a,b)`, `neg(a)`, `mul(a,b)` | 加減・符号反転・積 |
| `pow(a,e)` | 非負の 64 bit 指数 $$e$$ に対する $$a^e$$。$$0^0=1$$ |
| `try_inverse(a)`, `try_divide(a,b)` | 逆元、または $$ab^{-1}$$。分母が可逆でなければ `std::nullopt` |
| `evaluate(poly,a)` | 基礎体係数の多項式 $$g$$ に対する $$g(a)$$。空列は零 |

法の形が不正、または演算に渡した**元**の長さが $$d$$ と違う場合は `std::invalid_argument`。可約な法で `try_divide` は方程式 $$bx=a$$ の解探索ではなく、$$b$$ の逆元を使った除算を表す。

`F` には $$0,1$$ の構築、正確な等値判定・四則演算（非零元での除算）が必要。例えば素数法の `ModInt<P>`、表現範囲内の `Rational64`。整数除算・浮動小数点近似・合成数法の剰余は、この前提を満たさない。

## 計算量

基礎体の一演算を $$O(1)$$ とする。作業領域は入力・出力を除いて原則 $$O(d)$$。

- 加減と定数・生成元の構築は $$O(d)$$。長さ $$L$$ の任意の多項式の還元は $$L\le d$$ なら $$O(d)$$、$$L>d$$ なら $$O(d(L-d))$$。`reduce` は係数列を値渡しするため、左辺値で渡すと還元用コピーに $$O(L)$$ 空間を使う。
- 積は畳み込みとモニックな法による筆算で $$O(d^2)$$。逆元・除算は多項式の拡張 Euclid 法で $$O(d^2)$$。$$\gcd(a,f)$$ が定数のときだけ、Bézout 係数を正規化して逆元を返す。
- $$e\ge2$$ の累乗は $$O(d^2\log e)$$。指数 0, 1 は $$O(d)$$。
- 長さ $$L\ge2$$ の評価は Horner 法で $$O(Ld^2)$$。零・定数多項式なら $$O(d)$$。

`ModInt<2>` 上で次数が 64 以下なら、ビット表現を使う [BinaryExtensionField](https://28q.github.io/eezCPLibrary/daily/math/BinaryExtensionField.hpp.html) も使える。

[QuotientAlgebra](https://28q.github.io/eezCPLibrary/fast/math/QuotientAlgebra.hpp.html) は整数商 $$\lfloor N/i\rfloor$$ ごとの累積値を使う Dirichlet 畳み込み用で、多項式を法とする本クラスとは異なる。

## 用途別の入口

- [`try_make_prime_field_extension(f)`](https://28q.github.io/eezCPLibrary/daily/math/PrimeFieldIrreducibility.hpp.html)：素数体上の多項式が既約か確認し、既約な場合だけ拡大体を作る。
- [`FiniteExtensionTransforms`](https://28q.github.io/eezCPLibrary/daily/math/FiniteExtensionTransforms.hpp.html)：有限体の Frobenius、共役、トレース、ノルム、最小多項式を求める。
- [`PolynomialExtensionMap`](https://28q.github.io/eezCPLibrary/daily/math/PolynomialExtensionMap.hpp.html)：生成元の像が既知なら、埋め込みや基底の変換を行う。像に入るかどうかも判定できる。
- [`QuadraticExtension<F,D>`](https://28q.github.io/eezCPLibrary/daily/math/QuadraticExtension.hpp.html)：二次式に限って固定長の係数2個で演算する。
- `BinaryExtensionField` と [`BinaryFieldAffinePlan`](https://28q.github.io/eezCPLibrary/daily/math/BinaryFieldAffinePlan.hpp.html)：標数2では元をビットで持ち、線形化多項式の反復や逆像を扱う。
