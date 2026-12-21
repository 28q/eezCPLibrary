---
title: 有限体拡大の共役・トレース・ノルム・最小多項式
documentation_of: ../../daily/math/FiniteExtensionTransforms.hpp
---

## 問題

素数 \(p\)、次数 \(d\) のモニックな既約多項式 \(m\in\mathbb F_p[X]\)、および \(K=\mathbb F_p[X]/(m)\) の元 \(a\) が与えられる。
\(a\) の共役と最小多項式、部分体へのトレース・ノルムを求める。

## API

`FiniteExtensionTransforms<F> op(k)` は [PolynomialExtensionField](PolynomialExtensionField.hpp.html) の座標系と法をコピーする。
元は低次から並べた長さ \(d\) の係数列。以下で \(s\) は \(d\) の正の約数で、部分体 \(L=\mathbb F_{p^s}\) を指定する。

| 関数 | 戻り値 |
|---|---|
| `op.frobenius(a, j = 1)` | \(a^{p^j}\)。\(j\) は符号なし64ビット。 |
| `op.conjugates(a)` | \(a,a^p,a^{p^2},\ldots\) を最初の重複の直前まで並べた列。 |
| `op.in_subfield(a, s)` | \(a\in L\) か。 |
| `op.trace(a)`, `op.norm(a)` | \(K/\mathbb F_p\) のトレース・ノルム。戻り値は基礎体の係数型 `F`。 |
| `op.relative_trace(a, s)`, `op.relative_norm(a, s)` | \(K/L\) のトレース・ノルム。戻り値は **元の体 \(K\) の座標**。 |
| `op.minimal_polynomial(a)` | \(a\) を根とするモニックな最小多項式の係数列（定数項から）。 |

`F` は正確な素体の型で、整数から構築でき、四則演算・等値比較をもつこと。
`F::modulus()` がなければ `op(k,p)` の形で標数を渡す。
**素数性と \(m\) の既約性は呼び出し側の前提**で、構築時に証明しない。元の長さ不一致、無効な \(s\)、基礎体と矛盾すると判別できる標数には `std::invalid_argument`。

## 計算量

基礎体の演算回数。構築は \(O(d^3+d^2\log p)\)、保持領域は \(O(d^2)\)。\(p^d\) 自体を整数型に格納する必要はない。

- フロベニウスは線形写像として適用する。\(r=j\bmod d>0\) なら \(O(rd^2)\)、\(r=0\) ならコピーのみで \(O(d)\)。
- 共役列と最小多項式の計算は、ともに軌道長を \(t=[\mathbb F_p(a):\mathbb F_p]\) として \(O(td^2)\)。前者の出力・後者の作業領域は \(O(td)\)。
- 絶対トレースは \(O(d)\)。相対トレースも \(s=1\) ではこれを使う。絶対ノルム・相対演算は最悪 \(O(d^3)\)、\(s=d\) の相対演算はコピーのみ。

## 仕組み

\(\alpha=X\bmod m\) とすると、\(1,\alpha^p,(\alpha^p)^2,\ldots\) はフロベニウスの行列の列である。
絶対トレースはニュートン和で \(\operatorname{Tr}(\alpha^i)\) を前計算した線形形式。標数で割る処理はない。
相対トレース・ノルムは、\(a,a^{p^s},\ldots\) の **ちょうど \(d/s\) 項**の和・積をとる。\(a\) がより小さな部分体にあっても重複を落とさない。
最小多項式は [MatrixKrylov](../linear-algebra/MatrixKrylov.hpp.html) で \(1,a,a^2,\ldots\) の最初の一次従属関係を求める。

## 使用例

~~~cpp
#include "daily/math/FiniteExtensionTransforms.hpp"
#include "daily/math/ModInt.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    using F = ModInt<3>;
    PolynomialExtensionField<F> k({1, 0, 1});  // u^2 = -1
    FiniteExtensionTransforms op(k);
    auto u = k.generator(), a = k.add(k.one(), u);
    assert(op.frobenius(a) == k.sub(k.one(), u));  // (1+u)^3 = 1-u
    assert(op.trace(a) == F(2) && op.norm(a) == F(2));
    assert(op.minimal_polynomial(a) == std::vector<F>({2, 1, 1}));
}
~~~
