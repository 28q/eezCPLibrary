---
title: 障害を含まず盤に収まる菱形の中心を数える
documentation_of: ../../daily/algorithm/ClearDiamondCenters.hpp
---

二値盤の許可セルに、マンハッタン距離が R 以下の全セルが許可される菱形を置く。盤外にはみ出さない中心をすべて求める。

## API

`clear_diamond_centers(allowed,radius)`。1=許可、0=障害。半径0なら許可セルがすべて該当。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ClearDiamondCenters.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((clear_diamond_centers({"010","111","010"},1)==std::vector<Cell>{{1,1}}));
}
~~~
{% endraw %}

## 正当性

全障害と盤外を距離0の源とみなす。境界の許可セルは距離1で初期化し、マンハッタン距離変換を前方・後方の2走査で完了する。中心から禁止領域までの距離が R より大きいことが必要十分。

## 計算量・制約

時間・領域 $O(HW)$。
