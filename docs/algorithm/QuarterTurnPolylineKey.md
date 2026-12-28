---
title: 並進・直角回転・逆順で一致する折れ線を分類する
documentation_of: ../../daily/algorithm/QuarterTurnPolylineKey.hpp
---

格子点列の形を平行移動・90度単位回転・逆順で同一視する。鏡映や拡縮は許さず、同形判定に使えるキーを返す。

## API

`quarter_turn_polyline_key(points)`。非空の順序付き点列。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/QuarterTurnPolylineKey.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=quarter_turn_polyline_key({{0,0},{1,0}});assert(p==quarter_turn_polyline_key({{7,4},{7,3}}));
}
~~~
{% endraw %}

## 正当性

並進は隣接差分で消える。4回転と2走査順をすべて適用した差分列の辞書順最小を取ると許容変換の軌道が一致するときに限り同じキーになる。

## 計算量・制約

時間・空間 $O(N)$。
