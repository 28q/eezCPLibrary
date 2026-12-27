---
title: 腕のある十字の和集合として印の集合を再現する
documentation_of: ../../daily/algorithm/PlusSilhouetteCover.hpp
---

二値盤に対して上下左右の腕が同じ正の長さの十字を何枚でも重ね、1のセル集合をちょうど再現できるかを求める。可能なら配置を返す。

## API

`plus_silhouette_cover(mark)`。全て0なら空の解。各十字は盤内に収まり、0を覆わない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PlusSilhouetteCover.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=plus_silhouette_cover({"010","111","010"}); assert(p && p->size()==1 && p->front().radius==1);
}
~~~
{% endraw %}

## 正当性

各中心から四方向への連続長の最小で最大十字を決める。解にある十字は同じ中心の最大十字に拡大しても0を覆わない。その全ての和集合が目標に一致することが必要十分。横・縦の線分を差分加算して線形時間で被覆を検査する。

## 計算量・制約

時間・空間 $O(HW)$、十字の個数は高々 $HW$。
