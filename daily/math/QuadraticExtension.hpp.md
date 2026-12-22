---
data:
  _extendedDependsOn: []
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
    path: tests/quadratic_extension.cpp
    title: tests/quadratic_extension.cpp
  - icon: ':warning:'
    path: tests/unified_field_extension.cpp
    title: tests/unified_field_extension.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/QuadraticExtension.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/QuadraticExtension.hpp
  bundledCode: "#line 2 \"daily/math/QuadraticExtension.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/QuadraticExtension.hpp.html\n\
    \n#include <cstdint>\n#include <optional>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\n\n// a + b*u, with u^2 = D. F is an exact field; integers are embedded via\
    \ F(D).\n// For odd characteristic this is a field iff D is a nonsquare in F.\n\
    template<class F, std::int64_t D>\nstruct QuadraticExtension {\n    F a, b;\n\
    \    constexpr QuadraticExtension(F a = F(0), F b = F(0)) : a(a), b(b) {}\n  \
    \  static constexpr QuadraticExtension generator() { return {F(0), F(1)}; }\n\n\
    \    friend constexpr bool operator==(const QuadraticExtension&, const QuadraticExtension&)\
    \ = default;\n    constexpr QuadraticExtension operator-() const { return {F(0)-a,\
    \ F(0)-b}; }\n    constexpr QuadraticExtension conjugate() const { return {a,\
    \ F(0)-b}; }\n    constexpr F trace() const { return a+a; }\n    constexpr F norm()\
    \ const { return a*a - F(D)*(b*b); }\n    constexpr QuadraticExtension square()\
    \ const { return {a*a + F(D)*(b*b), (a+a)*b}; }\n\n    friend constexpr QuadraticExtension\
    \ operator+(QuadraticExtension x, QuadraticExtension y) {\n        return {x.a+y.a,\
    \ x.b+y.b};\n    }\n    friend constexpr QuadraticExtension operator-(QuadraticExtension\
    \ x, QuadraticExtension y) {\n        return {x.a-y.a, x.b-y.b};\n    }\n    friend\
    \ constexpr QuadraticExtension operator*(QuadraticExtension x, QuadraticExtension\
    \ y) {\n        return {x.a*y.a + F(D)*(x.b*y.b), x.a*y.b + x.b*y.a};\n    }\n\
    \    constexpr QuadraticExtension& operator+=(QuadraticExtension y) { return *this\
    \ = *this+y; }\n    constexpr QuadraticExtension& operator-=(QuadraticExtension\
    \ y) { return *this = *this-y; }\n    constexpr QuadraticExtension& operator*=(QuadraticExtension\
    \ y) { return *this = *this*y; }\n    constexpr QuadraticExtension pow(std::uint64_t\
    \ e) const {\n        QuadraticExtension x=*this, r(F(1));\n        while (e)\
    \ {\n            if (e & 1) r *= x;\n            e >>= 1;\n            if (e)\
    \ x = x.square();\n        }\n        return r;\n    }\n    std::optional<QuadraticExtension>\
    \ try_inverse() const {\n        const F n = norm();\n        if (n == F(0)) return\
    \ std::nullopt;\n        const F t = F(1)/n;\n        return QuadraticExtension{a*t,\
    \ (F(0)-b)*t};\n    }\n    friend QuadraticExtension operator/(QuadraticExtension\
    \ x, QuadraticExtension y) {\n        auto z = y.try_inverse();\n        if (!z)\
    \ throw std::domain_error(\"noninvertible quadratic element\");\n        return\
    \ x * *z;\n    }\n    QuadraticExtension& operator/=(QuadraticExtension y) { return\
    \ *this = *this/y; }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/QuadraticExtension.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/QuadraticExtension.hpp.html\n\
    \n#include <cstdint>\n#include <optional>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\n\n// a + b*u, with u^2 = D. F is an exact field; integers are embedded via\
    \ F(D).\n// For odd characteristic this is a field iff D is a nonsquare in F.\n\
    template<class F, std::int64_t D>\nstruct QuadraticExtension {\n    F a, b;\n\
    \    constexpr QuadraticExtension(F a = F(0), F b = F(0)) : a(a), b(b) {}\n  \
    \  static constexpr QuadraticExtension generator() { return {F(0), F(1)}; }\n\n\
    \    friend constexpr bool operator==(const QuadraticExtension&, const QuadraticExtension&)\
    \ = default;\n    constexpr QuadraticExtension operator-() const { return {F(0)-a,\
    \ F(0)-b}; }\n    constexpr QuadraticExtension conjugate() const { return {a,\
    \ F(0)-b}; }\n    constexpr F trace() const { return a+a; }\n    constexpr F norm()\
    \ const { return a*a - F(D)*(b*b); }\n    constexpr QuadraticExtension square()\
    \ const { return {a*a + F(D)*(b*b), (a+a)*b}; }\n\n    friend constexpr QuadraticExtension\
    \ operator+(QuadraticExtension x, QuadraticExtension y) {\n        return {x.a+y.a,\
    \ x.b+y.b};\n    }\n    friend constexpr QuadraticExtension operator-(QuadraticExtension\
    \ x, QuadraticExtension y) {\n        return {x.a-y.a, x.b-y.b};\n    }\n    friend\
    \ constexpr QuadraticExtension operator*(QuadraticExtension x, QuadraticExtension\
    \ y) {\n        return {x.a*y.a + F(D)*(x.b*y.b), x.a*y.b + x.b*y.a};\n    }\n\
    \    constexpr QuadraticExtension& operator+=(QuadraticExtension y) { return *this\
    \ = *this+y; }\n    constexpr QuadraticExtension& operator-=(QuadraticExtension\
    \ y) { return *this = *this-y; }\n    constexpr QuadraticExtension& operator*=(QuadraticExtension\
    \ y) { return *this = *this*y; }\n    constexpr QuadraticExtension pow(std::uint64_t\
    \ e) const {\n        QuadraticExtension x=*this, r(F(1));\n        while (e)\
    \ {\n            if (e & 1) r *= x;\n            e >>= 1;\n            if (e)\
    \ x = x.square();\n        }\n        return r;\n    }\n    std::optional<QuadraticExtension>\
    \ try_inverse() const {\n        const F n = norm();\n        if (n == F(0)) return\
    \ std::nullopt;\n        const F t = F(1)/n;\n        return QuadraticExtension{a*t,\
    \ (F(0)-b)*t};\n    }\n    friend QuadraticExtension operator/(QuadraticExtension\
    \ x, QuadraticExtension y) {\n        auto z = y.try_inverse();\n        if (!z)\
    \ throw std::domain_error(\"noninvertible quadratic element\");\n        return\
    \ x * *z;\n    }\n    QuadraticExtension& operator/=(QuadraticExtension y) { return\
    \ *this = *this/y; }\n};\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/QuadraticExtension.hpp
  requiredBy:
  - daily/math/QuadraticExtensionRoots.hpp
  - daily/math/FieldExtension.hpp
  - tests/quadratic_extension.cpp
  - tests/field_extensions_interop.cpp
  - tests/unified_field_extension.cpp
  timestamp: '2026-12-22 03:23:31+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/math/QuadraticExtension.hpp
layout: document
title: "\u4E8C\u6B21\u62E1\u5927\u306E\u56DB\u5247\u6F14\u7B97\u30FB\u7D2F\u4E57\u30FB\
  \u30CE\u30EB\u30E0"
---

## 問題

奇標数の体 $$F$$（または標数 $$0$$ の体）と整数 $$D$$ が与えられる。
$$u^2=D$$ とおき、$$a+bu$$ を係数の組 $$(a,b)$$ のまま扱う。
例えば $$(2+\sqrt{3})^n=A_n+B_n\sqrt{3}$$ の係数を、平方根を数値計算せずに求められる。

## API

`using Q = eez::daily::QuadraticExtension<F,D>;` とする。$$D$$ はコンパイル時の符号付き64ビット整数で、$$F$$ に写して使う。

- `Q(a,b)` は $$a+bu$$。`Q(a)` は定数、`Q()` は $$0$$、`Q::generator()` は $$u$$。係数は `.a`, `.b`。
- `+ - * /`, 複合代入、単項の `-`、`==` を使用できる。
- `x.conjugate()` は $$a-bu$$。`x.trace()` は $$2a$$、`x.norm()` は $$a^2-Db^2$$ を $$F$$ の元で返す。
- `x.square()` は $$x^2$$、`x.pow(n)` は非負64ビット整数 $$n$$ に対する $$x^n$$。$$0^0=1$$ とする。
- `x.try_inverse()` は逆元、なければ `std::nullopt`。存在しない逆元を使う `/`, `/=` は `std::domain_error`。

**体になる条件**：$$D$$ が $$F$$ の非平方元のとき $$F[u]/(u^2-D)$$ は二次拡大体。条件を自動判定しない。
平方元や $$D=0$$ でも商代数として計算できるが、非零でも割れない元がある。
例えば $$D=1$$ なら $$(1+u)(1-u)=0$$。
一般に $$x\bar{x}=\operatorname{Norm}(x)$$ なので、逆元があるのはノルムが非零のときに限る。

## 計算量

基礎体の演算を単位とすると、累乗は $$n\ge 2$$ で $$O(\log n)$$、その他は $$O(1)$$。各元は係数2個を保持する。
逆元・除算の成功時には基礎体での除算を1回行う。係数型には正確な体を指定する（例：素数法の `ModInt`）。
整数型の切り捨て除算、合成数法、丸めを伴う浮動小数点は想定しない。

## 使用例

~~~cpp
#include "daily/math/ModInt.hpp"
#include "daily/math/QuadraticExtension.hpp"
#include <cassert>
int main() {
    using F = eez::daily::ModInt<7>;
    using Q = eez::daily::QuadraticExtension<F, 3>;
    // (2+u)^3 = 26+15u, u^2=3.
    auto z = Q(2,1).pow(3);
    assert(z.a == F(26) && z.b == F(15));
    assert(z / Q(2,1) == Q(2,1).square());
}
~~~
