---
title: マンハッタン距離が閾値以下の点対数と順位選択
documentation_of: ../../daily/geometry/ManhattanDistancePairs.hpp
---

## 問題

固定した平面上の整数点列に対して、マンハッタン距離が指定値以下の点対の個数を求める。または全点対の距離を昇順に並べたときの指定順位の距離を求める。

## API

- `ManhattanDistancePairs(points)`：`Point{x,y}` の列。異なる入力番号の順序なし組を数える。同座標でも別の入力なら距離0の対になる。
- `pairs()`：全点対数。`count_at_most(radius)`：距離が `radius` 以下の点対数。閾値が点集合の直径以上なら、全件数を直ちに返す。
- `kth(k)`：0始まり順位 $k$ の距離。同じ距離でも異なる点対なら順位上は別の項目。範囲外（点が0個または1個の場合を含む）は `nullopt`。
- 入力の座標は絶対値 $2^{62}-1$ 以下。距離・順位・個数は符号なし64ビット。座標が範囲外なら `std::out_of_range`、全点対数が型に収まらなければ `std::length_error`。

~~~cpp
#include "daily/geometry/ManhattanDistancePairs.hpp"
#include <cassert>
int main() {
    using M=eez::daily::ManhattanDistancePairs;
    const M::Point points[] = { {0,0}, {0,0}, {1,2} };
    const M index(points);
    assert(index.count_at_most(2)==1 && index.kth(2)==3);
}
~~~

## 計算量

点数 $N$ に対して構築・閾値照会は各 $O(N\log N)$、領域 $O(N)$。
距離の最大値のビット数を $B$ として、順位選択は $O((B+1)N\log N)$（二分探索は最大64回）。

座標を $(x+y,x-y)$ に写すと、元のマンハッタン距離は変換後の最大座標差になる。一方の座標で窓を動かし、他方の座標差が閾値以下となる点数を Fenwick 木で数える。
