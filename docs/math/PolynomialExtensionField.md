---
title: 多項式を法とする体拡大・剰余環の四則演算
documentation_of: ../../daily/math/PolynomialExtensionField.hpp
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
