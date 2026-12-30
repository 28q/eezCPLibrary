---
title: 二方向の容量制限付き一様選択による菱形格子点の占有確率
documentation_of: ../../daily/algorithm/LayeredDiamondLanding.hpp
---

菱形を原点の鉛直線から順に落とす。空いた斜面が二つなら等確率で左右を選び、一方が満杯なら他方に落ちる。N個後に指定座標が占有される確率を求める。

## API

`layered_diamond_landing(n,x,y)`。N は0から百万、座標は絶対値1万以内、格子の非対応点の確率は0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LayeredDiamondLanding.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=layered_diamond_landing(3,2,0); assert(p>0.74999L && p<0.75001L);
}
~~~
{% endraw %}

## 正当性

層番号は (|x|+y)/2。内側の完成層を除くと左右斜面には同じ容量がある。t 回の公平な左右選択を用意したとき、一方の実際の個数は二項個数を [t−容量,容量] に切り詰めた値。したがって確定する上下限以外は通常の二項上側確率でよい。

## 計算量・制約

時間 $O(\sqrt{N})$、追加空間 $O(1)$。
