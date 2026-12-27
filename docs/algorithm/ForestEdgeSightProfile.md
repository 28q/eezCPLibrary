---
title: 外から見える木と四方の視距離の積を求める
documentation_of: ../../daily/algorithm/ForestEdgeSightProfile.hpp
---

高さ盤で各木から四方向を見て、初めて自分以上の高さに出会うまでの距離（その木を含む。無ければ外周まで）を調べる。方向のどれかで遮られない木の数と、四距離の積の最大を求める。

## API

`forest_edge_sight_profile(heights)`。端で外方向を見た距離は0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ForestEdgeSightProfile.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=forest_edge_sight_profile({{3,3,3},{3,1,3},{3,3,3}}); assert(v.visible==8 && v.max_score==1);
}
~~~
{% endraw %}

## 正当性

各行と列の両向きについて、高さが非増加になる位置スタックを維持し、自分より低い末尾を外す。最も近い同高以上が残ればそれまでの距離、空なら外周まででその方向から見える。各セルは各向きで一度ずつスタックに入出する。

## 計算量・制約

時間・空間ともに $O(HW)$。
