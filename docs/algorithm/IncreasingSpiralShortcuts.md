---
title: 時計回りの螺旋番号を増加させながら指定手数で中央へ到達
documentation_of: ../../daily/algorithm/IncreasingSpiralShortcuts.hpp
---

奇数辺長 N の正方格子に左上から時計回りの渦巻き順で番号1からN²を付ける。番号の大きい隣接マスだけへ移動し、ちょうど K 手で中央に到達する経路を構成する。

## API

`increasing_spiral_shortcuts(n,k)`。各番号は1始まり。連番をそのまま歩く部分は出力しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/IncreasingSpiralShortcuts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=increasing_spiral_shortcuts(5,4); assert(p && !p->empty()); assert(!increasing_spiral_shortcuts(5,3));
}
~~~
{% endraw %}

## 正当性

螺旋を t 手進んだ地点から中央までのマンハッタン距離を足した f(t) は、1手ごとに0または2だけ増える。最初は N−1、最後は N²−1。各マスには（中央を除き）大きい番号かつ中央に近い隣室があるため、f(t)=K の位置から距離を毎回1減らせばよい。輪の角でも周に沿って次の番号へ進む側は中央に近い。

## 計算量・制約

時間 $O(N+\log^2 N)$、出力を除く空間 $O(1)$。N は1から9999までの奇数。
