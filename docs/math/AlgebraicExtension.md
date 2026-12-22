---
title: 実行時に指定した多項式による代数拡大
documentation_of: ../../daily/math/AlgebraicExtension.hpp
---

<!-- eez:problem-statement -->

## 問題

体 $$F$$ 上のモニック多項式 $$f$$ が与えられる。$$f(T)=0$$ として式を計算し、
次数が $$\deg f$$ 未満の係数列で結果を表す。$$f$$ が可約でも剰余環として計算できる。

## 制約（適用条件）

法は正次数のモニック多項式で、係数は定数項から並べる。元は同じ順の固定長の係数列。異なる法で作った元は混ぜない。

## API

- `AlgebraicExtension<F> A(f)`：低次から並べた法の係数を受け取る。
- `AlgebraicExtension<F>::radical(k,a)`：法を $$T^k-a$$ と指定する。`k` は正とする。
- `A.basis(i)`、`A.as_base(x)`：$$T^i$$ の基底ベクトルと、定数元である場合の基礎体の値。
- `A.pow_sum(x,n)`：$$x^n$$ と $$1+x+\cdots+x^{n-1}$$。$$n=0$$ では $$(1,0)$$。
- `A.inverse(x)` は逆元がなければ `domain_error`。`try_inverse(x)` は `nullopt` を返す。

四則演算の詳しい前提は [PolynomialExtensionField](https://28q.github.io/eezCPLibrary/daily/math/PolynomialExtensionField.hpp.html)、
定数の根を追加する入口との比較は [FieldExtension](https://28q.github.io/eezCPLibrary/daily/math/FieldExtension.hpp.html) を参照。

## 計算量

次数を $$d$$ とし、基礎体の四則演算を定数時間とする。加減は $$O(d)$$、積は $$O(d^2)$$。
`pow_sum` は $$n\ge2$$ で $$O(d^2\log n)$$、$$n\le1$$ で $$O(d^2)$$ 以下。

~~~cpp
#include "daily/math/AlgebraicExtension.hpp"
#include "daily/math/Rational64.hpp"
#include <cassert>

int main() {
    using F = eez::daily::Rational64;
    const auto a = eez::daily::AlgebraicExtension<F>::radical(3, F(2,5));
    const auto t = a.generator();
    assert(a.pow(t,3) == a.constant(F(2,5)));
    assert(a.pow_sum(t,0).second == a.zero());
}
~~~
