---
title: ラグランジュ補間・連続点上の多項式評価
documentation_of: ../../daily/math/LagrangeInterpolation.hpp
---

互いに異なる標本点とその値に対して、全標本を通る次数制限付きの多項式を指定点で評価する。 標本数を $N$ とすると次数は $N$ 未満。
標本点が $0,1,\ldots,N-1$ のときは一次時間で求められる。

## API

- `eez::daily::LagrangeInterpolation(xs,ys)`：任意の固定点を前計算し、`eval(x)` で値を返す。
  同じ点が繰り返されたり長さが一致しなければ `std::invalid_argument`。
- `eez::daily::lagrange_consecutive(ys,x)`：標本点を $0,\ldots,N-1$ として値を返す。
  標数が正の場合は $N$ が標数以下であること。点が繰り返される条件なら `std::invalid_argument`。
- 評価点が標本点と一致してもよい。空の標本は零多項式とする。
  正確な加減乗算と逆元（`inv()` または $1$ からの除算）を使う。体なら異なる標本点で十分。可換環では任意点版の全標本点の差、連続点版の $(N-1)!$ が可逆であることが必要。合成数法では「非零」と「可逆」を区別し、呼び出し側で保証する。

## 計算量

任意点版は前計算 $O(N^2)$、照会1回 $O(N)$。連続点版は全体で $O(N)$。
いずれも $O(N)$ 領域。逆元は任意点版の前計算で1回、連続点版は空でない入力なら1回。任意点版の照会と空の連続点版では逆元は不要。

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
