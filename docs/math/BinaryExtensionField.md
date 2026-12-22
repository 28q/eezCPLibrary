---
title: 二元拡大体の演算と二次方程式
documentation_of: ../../daily/math/BinaryExtensionField.hpp
---

## 問題

次数 $$B$$ のモニックな二元多項式が与えられる。既約か確認し、その多項式で定義される体 $$\mathrm{GF}(2^B)$$ 上で演算する。

## API

`BinaryExtensionField(degree,lower), add, multiply, power, inverse, trace, solve_artin_schreier`

$$1\le B\le64$$。法の最上位項 $$x^B$$ を除いた係数を `lower` として渡す。係数 $$x^i$$ がビット $$i$$。
法は $$x^B+\sum_{i<B}(\texttt{lower のビット }i)x^i$$ として解釈する。次数が範囲外・法が既約でない・`lower` の上位ビットが立つ場合は `std::invalid_argument`。入力の元も同じく下位 $$B$$ ビットで表し、上位ビットが立つ表現は `std::invalid_argument`（自動還元しない）。$$B=64$$ は全64ビットを使う。
`degree()` は次数。`add` は XOR。`power(a,e)` の指数は符号なし64ビットで、0乗は1。`inverse(0)` は `std::domain_error`。`trace(a)` は 0 または 1。`solve_artin_schreier(a)` は $$z^2+z=a$$ の解を一つ返し、なければ `std::nullopt`。可解条件は `trace(a)==0` で、もう一つの解は $$z+1$$（ビット表現で `z ^ 1`）。
これは入力多項式で決める座標表示であり、nim 積のビット表現とは一般に一致しない。

## 計算量

64ビットワード演算で、構築・逆元・トレース $$O(B^2)$$、加算 $$O(1)$$、乗算・二次式照会 $$O(B)$$。累乗は $$e\ge2$$ で $$O(B\log e)$$、指数0は定数時間。保持する二次式の消去表は長さ64の2配列。

## 使用例

~~~cpp
#include "daily/math/BinaryExtensionField.hpp"
#include <cassert>
#include <vector>
int main() {
    const eez::daily::BinaryExtensionField f(8,0x1b);
    assert(f.multiply(0x57,0x83)==0xc1);
    assert(f.multiply(0x57,f.inverse(0x57))==1);
}
~~~
