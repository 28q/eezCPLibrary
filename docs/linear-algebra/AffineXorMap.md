---
title: ビット列上のアフィン XOR 写像
documentation_of: ../../daily/linear-algebra/AffineXorMap.hpp
---

## 問題

固定幅のビット列に対して、XOR 線形写像の後に固定マスクを XOR する写像が与えられる。
写像の適用、合成、多数回の反復、または逆写像を求める。

## API

- `AffineXorMap(columns,offset=0)`: columns[i] は線形部による第 i 単位ビットの像。
  幅は列数で 0〜64。列と offset はその幅に収まる uint64_t。
- `identity(width)` / `apply(x)`: 恒等写像と適用。引数の上位に範囲外ビットがあれば std::out_of_range。
- `outer.compose(inner)`: 先に inner、次に outer を適用する。幅の不一致は std::invalid_argument。
- `power(k)`: 同じ写像を uint64_t の k 回繰り返す。k=0 は恒等写像。
- `rank()` / `inverse()`: 線形部の階数とアフィン写像全体の逆。全階数でなければ std::nullopt。
- `columns()` / `offset()` / `width()`: 線形部の各列、加算マスク、幅を返す。

## 計算量

幅を \\(W\\) とすると、適用は \\(O(W)\\) ワード演算、合成・階数・逆は \\(O(W^2)\\)。
$k>0$ の反復写像は、$k$ のビット長を $B$ とすると二分累乗で $O(W^2B)$ 時間。$k=0$ は恒等写像を初期化するだけ。
保存領域は \\(O(W)\\) 語。逆写像で使う掃き出しは uint64_t 二列の XOR で行う。

## 使用例

~~~cpp
#include "daily/linear-algebra/AffineXorMap.hpp"
#include <cassert>
int main() {
    const eez::daily::AffineXorMap step({2,1},1); // 交換して下位ビットを反転
    assert(step.power(2).apply(0)==3);
    assert(step.power(4).apply(2)==2);
    assert(step.inverse()->apply(step.apply(3))==3);
}
~~~
