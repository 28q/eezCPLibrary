---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/gaussian_euclid.cpp
    title: tests/gaussian_euclid.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-math/yosupo-gcd-of-gaussian-integers.test.cpp
    title: verify/verify-yosupo-math/yosupo-gcd-of-gaussian-integers.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/math/GaussianEuclid.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/math/GaussianEuclid.hpp
  bundledCode: "#line 2 \"daily/math/GaussianEuclid.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/math/GaussianEuclid.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\n\nstruct GaussianInteger {\n    std::int64_t real, imag;\n    friend constexpr\
    \ bool operator==(GaussianInteger, GaussianInteger) = default;\n};\n\nstruct GaussianBezout\
    \ {\n    GaussianInteger gcd, u, v;\n};\n\nnamespace gaussian_euclid_detail {\n\
    using G = GaussianInteger;\nusing W = __int128_t;\nusing I = std::int64_t;\ninline\
    \ constexpr G zero{0, 0}, one{1, 0};\n\ninline void validate(G a) {\n    constexpr\
    \ I bound = I(1) << 61;\n    if (a.real < -bound || a.real > bound || a.imag <\
    \ -bound || a.imag > bound)\n        throw std::out_of_range(\"Gaussian component\
    \ exceeds 2^61\");\n}\n\ninline W norm(G a) { return W(a.real) * a.real + W(a.imag)\
    \ * a.imag; }\n\ninline I nearest(W x, W den) {\n    W q = x / den;\n    const\
    \ W rem = x % den;\n    if (rem > den / 2) ++q;\n    if (rem < -(den / 2)) --q;\n\
    \    return static_cast<I>(q);\n}\n\n// a - b*c, with the range guaranteed by\
    \ nearest division or the Bezout bound.\ninline G subtract_product(G a, G b, G\
    \ c) {\n    return {static_cast<I>(W(a.real) - W(b.real) * c.real + W(b.imag)\
    \ * c.imag),\n            static_cast<I>(W(a.imag) - W(b.real) * c.imag - W(b.imag)\
    \ * c.real)};\n}\n\ninline std::pair<G, G> divmod(G a, G b) {\n    const W den\
    \ = norm(b);\n    const G q{nearest(W(a.real) * b.real + W(a.imag) * b.imag, den),\n\
    \              nearest(W(a.imag) * b.real - W(a.real) * b.imag, den)};\n    return\
    \ {q, subtract_product(a, q, b)};\n}\n\n// Quarter-turns counterclockwise to reach\
    \ real>0, imag>=0, or leave zero unchanged.\ninline int turns(G a) {\n    if (a.imag\
    \ < 0) return a.real >= 0 ? 1 : 2;\n    if (a.real < 0 && a.imag == 0) return\
    \ 2;\n    return a.real <= 0 && a.imag > 0 ? 3 : 0;\n}\ninline G rotate(G a, int\
    \ t) {\n    if (t == 1) return {-a.imag, a.real};\n    if (t == 2) return {-a.real,\
    \ -a.imag};\n    if (t == 3) return {a.imag, -a.real};\n    return a;\n}\n} //\
    \ namespace gaussian_euclid_detail\n\ninline std::pair<GaussianInteger, GaussianInteger>\
    \ gaussian_divmod(\n    GaussianInteger a, GaussianInteger b) {\n    using namespace\
    \ gaussian_euclid_detail;\n    validate(a); validate(b);\n    if (b == zero) throw\
    \ std::domain_error(\"Gaussian division by zero\");\n    return divmod(a, b);\n\
    }\n\ninline GaussianInteger gaussian_gcd(GaussianInteger a, GaussianInteger b)\
    \ {\n    using namespace gaussian_euclid_detail;\n    validate(a); validate(b);\n\
    \    while (b != zero) {\n        const auto r = divmod(a, b).second;\n      \
    \  a = b; b = r;\n    }\n    return rotate(a, turns(a));\n}\n\ninline GaussianBezout\
    \ gaussian_extended_gcd(GaussianInteger a, GaussianInteger b) {\n    using namespace\
    \ gaussian_euclid_detail;\n    validate(a); validate(b);\n    G u = one, v = zero,\
    \ s = zero, t = one;\n    if (norm(a) < norm(b)) { std::swap(a, b); std::swap(u,\
    \ s); std::swap(v, t); }\n    while (b != zero) {\n        const auto [q, r] =\
    \ divmod(a, b);\n        if (r == zero) { a = b; u = s; v = t; break; }\n    \
    \    const G next_u = subtract_product(u, q, s), next_v = subtract_product(v,\
    \ q, t);\n        a = b; b = r;\n        u = s; s = next_u;\n        v = t; t\
    \ = next_v;\n    }\n    const int k = turns(a);\n    return {rotate(a, k), rotate(u,\
    \ k), rotate(v, k)};\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/math/GaussianEuclid.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/math/GaussianEuclid.hpp.html\n#include\
    \ <cstdint>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\n\nstruct GaussianInteger {\n    std::int64_t real, imag;\n    friend constexpr\
    \ bool operator==(GaussianInteger, GaussianInteger) = default;\n};\n\nstruct GaussianBezout\
    \ {\n    GaussianInteger gcd, u, v;\n};\n\nnamespace gaussian_euclid_detail {\n\
    using G = GaussianInteger;\nusing W = __int128_t;\nusing I = std::int64_t;\ninline\
    \ constexpr G zero{0, 0}, one{1, 0};\n\ninline void validate(G a) {\n    constexpr\
    \ I bound = I(1) << 61;\n    if (a.real < -bound || a.real > bound || a.imag <\
    \ -bound || a.imag > bound)\n        throw std::out_of_range(\"Gaussian component\
    \ exceeds 2^61\");\n}\n\ninline W norm(G a) { return W(a.real) * a.real + W(a.imag)\
    \ * a.imag; }\n\ninline I nearest(W x, W den) {\n    W q = x / den;\n    const\
    \ W rem = x % den;\n    if (rem > den / 2) ++q;\n    if (rem < -(den / 2)) --q;\n\
    \    return static_cast<I>(q);\n}\n\n// a - b*c, with the range guaranteed by\
    \ nearest division or the Bezout bound.\ninline G subtract_product(G a, G b, G\
    \ c) {\n    return {static_cast<I>(W(a.real) - W(b.real) * c.real + W(b.imag)\
    \ * c.imag),\n            static_cast<I>(W(a.imag) - W(b.real) * c.imag - W(b.imag)\
    \ * c.real)};\n}\n\ninline std::pair<G, G> divmod(G a, G b) {\n    const W den\
    \ = norm(b);\n    const G q{nearest(W(a.real) * b.real + W(a.imag) * b.imag, den),\n\
    \              nearest(W(a.imag) * b.real - W(a.real) * b.imag, den)};\n    return\
    \ {q, subtract_product(a, q, b)};\n}\n\n// Quarter-turns counterclockwise to reach\
    \ real>0, imag>=0, or leave zero unchanged.\ninline int turns(G a) {\n    if (a.imag\
    \ < 0) return a.real >= 0 ? 1 : 2;\n    if (a.real < 0 && a.imag == 0) return\
    \ 2;\n    return a.real <= 0 && a.imag > 0 ? 3 : 0;\n}\ninline G rotate(G a, int\
    \ t) {\n    if (t == 1) return {-a.imag, a.real};\n    if (t == 2) return {-a.real,\
    \ -a.imag};\n    if (t == 3) return {a.imag, -a.real};\n    return a;\n}\n} //\
    \ namespace gaussian_euclid_detail\n\ninline std::pair<GaussianInteger, GaussianInteger>\
    \ gaussian_divmod(\n    GaussianInteger a, GaussianInteger b) {\n    using namespace\
    \ gaussian_euclid_detail;\n    validate(a); validate(b);\n    if (b == zero) throw\
    \ std::domain_error(\"Gaussian division by zero\");\n    return divmod(a, b);\n\
    }\n\ninline GaussianInteger gaussian_gcd(GaussianInteger a, GaussianInteger b)\
    \ {\n    using namespace gaussian_euclid_detail;\n    validate(a); validate(b);\n\
    \    while (b != zero) {\n        const auto r = divmod(a, b).second;\n      \
    \  a = b; b = r;\n    }\n    return rotate(a, turns(a));\n}\n\ninline GaussianBezout\
    \ gaussian_extended_gcd(GaussianInteger a, GaussianInteger b) {\n    using namespace\
    \ gaussian_euclid_detail;\n    validate(a); validate(b);\n    G u = one, v = zero,\
    \ s = zero, t = one;\n    if (norm(a) < norm(b)) { std::swap(a, b); std::swap(u,\
    \ s); std::swap(v, t); }\n    while (b != zero) {\n        const auto [q, r] =\
    \ divmod(a, b);\n        if (r == zero) { a = b; u = s; v = t; break; }\n    \
    \    const G next_u = subtract_product(u, q, s), next_v = subtract_product(v,\
    \ q, t);\n        a = b; b = r;\n        u = s; s = next_u;\n        v = t; t\
    \ = next_v;\n    }\n    const int k = turns(a);\n    return {rotate(a, k), rotate(u,\
    \ k), rotate(v, k)};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/math/GaussianEuclid.hpp
  requiredBy:
  - tests/gaussian_euclid.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-math/yosupo-gcd-of-gaussian-integers.test.cpp
documentation_of: daily/math/GaussianEuclid.hpp
layout: document
title: "\u30AC\u30A6\u30B9\u6574\u6570\u306E\u9664\u7B97\u30FB\u6700\u5927\u516C\u7D04\
  \u6570\u30FBB\xE9zout \u4FC2\u6570"
---

整数係数の複素数 $a+bi$ が2個与えられる。余り付き除算、最大公約数、Bézout 係数を厳密な整数演算で求める。

## API

`eez::daily` 名前空間にあります。`GaussianInteger{real, imag}` の成分は `int64_t` です。

- `gaussian_divmod(a,b)`：`a=q*b+r` となる商 q と余り r を返します。
  a/b の実部・虚部をそれぞれ最も近い整数に丸め、ちょうど半分なら0に近い側を選びます。
  ノルムを $N(z)=\Re(z)^2+\Im(z)^2$ とすると $N(r)\le N(b)/2$。$b=0$ は `std::domain_error`。
- `gaussian_gcd(a,b)`：最大公約数を返します。非零なら、単元倍のうち実部が正、虚部が非負となるものを選びます。
  a=b=0 なら0です。
- `gaussian_extended_gcd(a,b)`：同じ規約の `gcd` と、
  元の入力順で `a*u+b*v=gcd` を満たす係数 `u,v` を返します。

入力各成分の絶対値は $2^{61}$ 以下です。範囲を超える場合は `std::out_of_range` です。
戻り値は符号付き64ビットで、中間計算に GCC / Clang の符号付き128ビット整数拡張を使います。
Bézout 係数は入力制限より大きい場合があります。

```cpp
#include "daily/math/GaussianEuclid.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const auto [q, r] = gaussian_divmod({7, 1}, {3, 0});
    assert((q == GaussianInteger{2, 0} && r == GaussianInteger{1, 1}));
    assert((gaussian_gcd({4, 2}, {2, 0}) == GaussianInteger{2, 0}));
}
```

## 計算量と値の範囲

余り付き除算は定数回の固定幅整数演算。最大入力成分の絶対値を $A$ とすると、$A\ge2$ で通常・拡張互除法は $O(\log A)$ 時間、$O(1)$ 空間。$A\le1$ は定数時間。係数が不要なら `gaussian_gcd` は係数を更新せずに計算する。

拡張版は初めにノルムの大きい方を前にします。以後の余りを r_k、
その係数を u_k、v_k とすると、隣接段の係数行列の行列式は単元です。
したがって `|u_(k+1) r_k| <= |b| + |u_k r_(k+1)|` が成り立ち、v 側も a を使った同じ式です。
2段で余りの絶対値が半分以下になるので、初回の係数も含め
`|u_(k+1) r_k| <= 2|b|`、`|v_(k+1) r_k| <= 2|a|` が従います。
非ゼロのガウス整数の絶対値は1以上なので、係数は符号付き64ビットに収まります。
最後に最大公約数と係数の両方に同じ単元を掛けます。

検証：[Gcd of Gaussian Integers](https://judge.yosupo.jp/problem/gcd_of_gaussian_integers)。
