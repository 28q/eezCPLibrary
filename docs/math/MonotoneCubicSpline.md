---
title: 単調性を保つ区分三次補間 (PCHIP)
documentation_of: //daily/math/MonotoneCubicSpline.hpp
---

## 問題

昇順の標本点 \(x_i\) と値 \(y_i\) が与えられる。各標本を通り、隣接点の間で増減の向きを変えない補間値と傾きを求める。

## API

`MonotoneCubicSpline(x,y), value(t), derivative(t)`

節点は 2 個以上とし、横座標は厳密昇順・すべての標本は有限。
傾きの符号が変わる点または隣の区間が平坦な点では傾きを 0 とする。
`value(t)`、`derivative(t)` は閉区間内のみ。外挿はしない。
隣接点を通る区分三次 Hermite 補間。値と一階導関数は数学上連続だが、二階導関数の連続性は保証しない。
浮動小数点演算のため丸めがあり、極端な桁では前処理や微分がオーバーフローすることがある。

## 計算量

前処理とメモリ \(O(n)\)、各照会 \(O(\log n)\)。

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
