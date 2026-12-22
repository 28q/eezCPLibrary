---
title: 二次拡大の四則演算・累乗・ノルム
documentation_of: ../../daily/math/QuadraticExtension.hpp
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
