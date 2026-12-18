---
title: 密行列の積・累乗
documentation_of: ../../daily/linear-algebra/DenseMatrix.hpp
---

密行列 $A,B$ に対して積 $AB$ を求め、正方行列 $A$ と整数 $k\ge 0$ に対して累乗 $A^k$ を求める。
和・積・単位元を差し替えると、到達可能性や辺数を固定した最短路にも使える。

## API

- `DenseMatrix<T>(rows,cols,fill=T{})`：指定サイズ。添字は 0 始まりで `a(i,j)`、形状は `rows()`・`cols()`。
- `matrix_product(a,b,zero,add,mul)`：積。内側の次元が一致すること。係数の積の順序は $a_{ik}b_{kj}$。中間値も係数型に収める。
- `matrix_power(a,k,zero,one,add,mul)`：二分累乗。正方行列に対し、指数は `std::uint64_t`。$k=0$ は対角が `one`、それ以外が `zero` の行列。次元・形状が合わない入力はいずれも `std::invalid_argument`。
- 省略時は `T{}`、`T{1}`、通常の和と積を使う。差し替える場合は半環の演算・単位元を渡す。

## 計算量

$N\times K$ と $K\times M$ の積は $O(NMK)$ 回の半環演算と $O(NM)$ の出力領域。全次元が正なら時間 $O(NMK)$。$K=0$ なら `zero` で出力を埋め、$M=0$ なら半環演算はないが外側のループ $O(N+NK)$ は残る。
正方 $N$ 次の累乗は $k\ge 2$ で $O(N^3\log k)$ 演算、追加領域は $O(N^2)$。$k=0$ は単位行列の生成（入力が左辺値ならコピーも）に $O(N^2)$ 時間。$k=1$ は実装上積を1回行う。

~~~cpp
#include <cassert>
#include "daily/linear-algebra/DenseMatrix.hpp"
int main() {
    eez::daily::DenseMatrix<int> a(2,2);
    a(0,0) = a(0,1) = a(1,0) = 1;
    assert(eez::daily::matrix_power(a, 10)(1,0) == 55);
}
~~~
