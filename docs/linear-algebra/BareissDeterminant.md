---
title: 分数を使わない整数行列式
documentation_of: ../../daily/linear-algebra/BareissDeterminant.hpp
---

整数の正方行列に対して、分数を作らず行列式を求める。 Bareiss 法で行を入れ替えながら消去を行い、各除算は数学的に割り切れる。

## API

- `eez::daily::bareiss_determinant(a)`：整数正方行列を `std::vector<std::vector<T>>` で渡し、`T` の行列式を返す。入力は値渡し。
  空行列では $1$、特異行列では $0$。正方形でなければ `std::invalid_argument`。
- 型には整数の正確な加減乗除を備えたものを使う。
  負の値も扱える型が必要。固定幅型では最終値だけでなく、除算前の積・差や最後の符号反転を含む中間値も範囲内に収まること。オーバーフローの検査はしない。
  大きな入力には多倍長整数型を渡す。

## 計算量

$N>0$ 次行列に対して $O(N^3)$ 回の整数演算、入力の書き換え用コピーを含む $O(N^2)$ 領域。空行列は定数時間・空間。
演算コストには、中間値のビット長による増加を含めない。

~~~cpp
#include <cassert>
#include "daily/linear-algebra/BareissDeterminant.hpp"
int main() {
    std::vector<std::vector<long long>> a{ {0,2}, {3,5} };
    assert(eez::daily::bareiss_determinant(a) == -6);
}
~~~
