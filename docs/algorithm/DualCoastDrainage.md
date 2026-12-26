---
title: 下りまたは水平移動で二つの海岸へ流れ出せるセルを列挙する
documentation_of: ../../daily/algorithm/DualCoastDrainage.hpp
---

標高盤の上辺・左辺を一方の海、下辺・右辺を他方の海とする。セルから、標高の上がらない4近傍移動でどちらの海にも個別に到達できる出発地点をすべて求める。

## API

`dual_coast_drainage(heights)`。下降は狭義でなく同標高も通行可。各海への経路は別々でよい。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DualCoastDrainage.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=dual_coast_drainage({{1,2},{3,4}});
    assert((a==std::vector<Cell>{{0,1},{1,0},{1,1}}));
}
~~~
{% endraw %}

## 正当性

水の流れを逆向きにすると、海岸の種セルから標高の下がらない経路を伸ばせる。各海ごとの多始点探索の共通部分が、両方に流出できるセルに厳密に対応する。

## 計算量・制約

時間・領域 $O(HW)$。
