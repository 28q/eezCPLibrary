---
title: 分数を使わない整数行列式
documentation_of: ../../daily/linear-algebra/BareissDeterminant.hpp
---

整数の正方行列 $A$ に対して、分数を作らずに行列式 $\det A$ を求める。
行基本変形の除算は、毎回割り切れる。

## API

- `bareiss_determinant(a)`：整数正方行列を行ベクトルの列として渡す。
  空行列では $1$、特異行列では $0$。正方形でなければ `std::invalid_argument`。
- 型には整数の正確な加減乗除を備えたものを使う。
  固定幅型では、除算前の積と差を含む中間値も範囲内に収まること。オーバーフローの検出はしない。
  大きな入力には多倍長整数型を渡す。

## 計算量

$N$ 次行列に対して $O(N^3)$ 回の整数演算、$O(N^2)$ 領域。
演算コストには、中間値のビット長による増加を含めない。

~~~cpp
#include <cassert>
#include "daily/linear-algebra/BareissDeterminant.hpp"
int main() {
    std::vector<std::vector<long long>> a{ {0,2}, {3,5} };
    assert(eez::daily::bareiss_determinant(a) == -6);
}
~~~
