---
title: 単調性を保つ区分三次補間 (PCHIP)
documentation_of: ../../daily/math/MonotoneCubicSpline.hpp
---

## 問題

厳密昇順の標本位置と各位置の値に対して、隣接標本間の単調性を保つ区分三次補間の値と傾きを求める。

## API

- `eez::daily::MonotoneCubicSpline(x,y)`：同じ長さの `std::vector<long double>` を渡す。節点が2個未満、横座標が厳密昇順でない、または標本に非有限値があれば `invalid_argument`。節点2個の場合は線形補間。
  途中の節点で、隣り合う区間の増減の向きが異なるか、片方が平坦なら傾きを0とする。
- `value(t)`・`derivative(t)` は補間値・一階導関数。両端を含む標本範囲内のみで、範囲外や非有限の照会点は `out_of_range`。

隣接点を通る区分三次 Hermite 補間。値と一階導関数は数学上連続だが、二階導関数の連続性は保証しない。
浮動小数点のため丸めがある。節点間隔・区間や節点の傾き・一階導関数の計算結果が非有限になると `overflow_error`。

## 計算量

前処理とメモリ $O(n)$、各照会 $O(\log n)$。

## 使用例

~~~cpp
#include "daily/math/MonotoneCubicSpline.hpp"
#include <cassert>
#include <cmath>
int main() {
    const eez::daily::MonotoneCubicSpline s({0,1,3}, {0,2,2});
    assert(s.value(1) == 2 && s.value(2) == 2 && s.derivative(1) == 0);
}
~~~
