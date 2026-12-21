---
title: 素体上の多項式の既約判定と拡大体の構築
documentation_of: ../../daily/math/PrimeFieldIrreducibility.hpp
---

## 問題

素体 \(\mathbb F_p\) 上の多項式 \(f(X)\) が与えられる。\(f\) が既約か判定し、既約なら \(\mathbb F_p[X]/(f)\) で四則演算できるようにする。

## API

- `is_irreducible_prime_field(f)`：正の次数の既約多項式なら `true`。零・定数は `false`。
- `try_make_prime_field_extension(f)`：既約ならモニック化した `PolynomialExtensionField<F>`、それ以外は `std::nullopt`。この関数だけで判定と構築を行う。

係数は定数項から順に `std::vector<F>` で渡す。最高次側の余分な 0 や非零定数倍は結果を変えない。
`F` は `ModInt<P>` など、\(\mathbb F_p\) の元を表す型。コンパイル時定数 `F::modulus()` が 32 ビット符号なし整数の範囲の素数であることを検査する。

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

\(d=\deg f\ge1\) とする。\(X^{p^d}-X\) は次数が \(d\) を割り切る既約多項式をちょうど 1 回ずつ含む。
そこで \(X^{p^d}\equiv X\pmod f\) を確認し、さらに \(d\) の各素因数 \(q\) について \(X^{p^{d/q}}-X\) と \(f\) が互いに素であることを確認する。
後者で \(d\) の真の約数を次数とする因子が除かれる。これは [Rabin の既約判定](https://doi.org/10.1137/0209024) の決定的な条件である。

入力の係数数を \(L\) とすると、時間は \(O(L+d^3\log p)\) 体演算。\(p\) 乗を剰余環内で順に \(d\) 回行い、\(p^d\) 自体は整数に格納しない。
入力用ベクトルを除く作業領域は \(O(d)\)、返す体の保持領域も \(O(d)\)。零・定数の判定は \(O(L)\)。

## 使い分け

- 入力の既約性が保証されている場合や可約な法での商環演算には、[PolynomialExtensionField](https://28q.github.io/eezCPLibrary/daily/math/PolynomialExtensionField.hpp.html) を直接構築すると判定を省ける。
- 実行時に定まる素数と整数係数で判定する場合は既存の [fast::PrimePolynomial::irreducible](https://28q.github.io/eezCPLibrary/fast/fps/PrimePolynomial.hpp.html) を使える。この daily 版は型付き係数を受け取り、そのまま使える拡大体を返す。
