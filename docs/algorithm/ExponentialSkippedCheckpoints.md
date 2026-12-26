---
title: 通過を省略するほど罰金が倍増するチェックポイント競走
documentation_of: ../../daily/algorithm/ExponentialSkippedCheckpoints.hpp
---

## 問題

平面上の順序付き地点の一部を飛ばして両端を結び、ユークリッド距離と省略個数の指数罰金の合計を最小にする。

## API

`exponential_skipped_checkpoints(points)`。`int32_t` 座標を格納した `(x,y)` 列。0, 1 地点の答えは 0。結果は `long double`、距離は浮動小数点による近似。罰金は飛ばした数 $s>0$ に対し $2^{s-1}$、$s=0$ では 0。

## 計算量

全隣接地点間のマンハッタン距離和を $B$、$K=\min(N,1+\lfloor\log_2\max(1,B)\rfloor)$ として時間 $O(NK^2)$、空間 $O(NK)$。

## なぜ正しいか

全地点を通過する場合のユークリッド距離は $B$ 以下なので、罰金だけで $B$ を超える候補は不要。直前に通った地点とその間で飛ばす個数を選ぶと遷移が定まり、地点と累積省略数による DP を使える。罰金での枝刈りは整数の上界と比較するため、浮動小数点の切り捨てには依存しない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ExponentialSkippedCheckpoints.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto x=exponential_skipped_checkpoints({{0,0},{3,4},{6,0}});
    assert(x==7);
}
~~~
{% endraw %}
