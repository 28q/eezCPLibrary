---
title: 中心を二重に評価するL字部品を詰める
documentation_of: ../../daily/algorithm/WeightedElbowPacking.hpp
---

重み付きの小盤に、中心と直交する二つの隣マスを覆うL字部品を重なりなく配置する。各中心の重みを二重に、両腕の重みを一重に数えた合計の最大値を求める。

## API

`weighted_elbow_packing(weights)`。25マス以下。符号付き int32。部品の向きは四通り。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/WeightedElbowPacking.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(weighted_elbow_packing({{1,2},{3,4}})==13);
}
~~~
{% endraw %}

## 正当性

各マスを中心として使わない場合と、隣の二マスが空いている各向きを分けて列挙する。一つの部品には中心が一意なので、全ての配置がこれらの分岐に現れる。

## 計算量・制約

$S=HW\le25$ として時間 $O(5^S)$、空間 $O(S)$。実際には占有マスの重複で枝が減る。
