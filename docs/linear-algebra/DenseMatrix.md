---
title: 密行列の積・累乗
documentation_of: ../../daily/linear-algebra/DenseMatrix.hpp
---

密行列 $A,B$ に対して積 $AB$ を求め、正方行列 $A$ と整数 $k\ge 0$ に対して累乗 $A^k$ を求める。
和・積・単位元を差し替えると、到達可能性や辺数を固定した最短路にも使える。

## API

- `DenseMatrix<T>(rows,cols,fill=T{})`：指定サイズ。添字は 0 始まりで `a(i,j)`、形状は `rows()`・`cols()`。
- `matrix_product(a,b,zero,add,mul)`：積。内側の次元が一致することが必要。
- `matrix_power(a,k,zero,one,add,mul)`：二分累乗。正方行列が必要。$k=0$ は単位行列。
- 省略時は `T{}`、`T{1}`、通常の和と積を使う。差し替える場合は半環の演算・単位元を渡す。

## 計算量

$N\times K$ と $K\times M$ の積は $O(NMK)$ 演算と $O(NM)$ の出力。$K=0$ なら出力をゼロで埋める。
正方 $N$ 次の累乗は $k\ge 2$ で $O(N^3\log k)$ 演算、追加領域は $O(N^2)$。

~~~cpp
#include <cassert>
#include "daily/linear-algebra/DenseMatrix.hpp"
int main() {
    eez::daily::DenseMatrix<int> a(2,2);
    a(0,0) = a(0,1) = a(1,0) = 1;
    assert(eez::daily::matrix_power(a, 10)(1,0) == 55);
}
~~~
