---
title: ラグランジュ補間・連続点上の多項式評価
documentation_of: ../../daily/math/LagrangeInterpolation.hpp
---

互いに異なる $N$ 点 $(x_i,y_i)$ に対し、すべてを通る次数 $N$ 未満の多項式を、任意の点 $x$ で評価する。
標本点が $0,1,\ldots,N-1$ のときは一次時間で求められる。

## API

- `LagrangeInterpolation(xs,ys)`：任意の固定点を前計算し、`eval(x)` で値を返す。
  同じ点が繰り返されたり長さが一致しなければ `std::invalid_argument`。
- `lagrange_consecutive(ys,x)`：標本点を $0,\ldots,N-1$ として値を返す。
  標数が正の場合は $N$ が標数以下であること。点が繰り返される条件なら `std::invalid_argument`。
- 評価点が標本点と一致してもよい。空の標本は零多項式とする。
  係数・評価点には正確な加減乗算と逆元（`inv()` または除算）を備えた体を使う。

## 計算量

任意点版は前計算 $O(N^2)$、照会1回 $O(N)$。連続点版は全体で $O(N)$。
いずれも $O(N)$ 領域。除算は前計算または連続点版で1回だけ行う。

~~~cpp
#include <cassert>
#include "daily/math/LagrangeInterpolation.hpp"
#include "daily/convolution/ntt998.hpp"
int main() {
    // 1, 4, 9 are the values of (x+1)^2 at 0, 1, 2.
    using M = eez::daily::ntt998::mint;
    const std::vector<M> y{1,4,9};
    assert(eez::daily::lagrange_consecutive(y, 3) == 16);
}
~~~
