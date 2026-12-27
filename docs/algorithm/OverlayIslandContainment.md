---
title: 二枚の地図で陸地成分が丸ごと載っているかを調べる
documentation_of: ../../daily/algorithm/OverlayIslandContainment.hpp
---

同じ形の二値地図を重ねる。二枚目の各四連結な島について、一枚目の一つの島に完全に含まれるかと、対応する陸地の個数を求める。

## API

`overlay_island_containment(base,overlay)`。配列は代表セルの行優先順。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OverlayIslandContainment.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=overlay_island_containment({"110","000"},{"111","000"}); assert(v.size()==1 && v[0].cells==3 && v[0].overlap==2);
}
~~~
{% endraw %}

## 正当性

二枚目の各島は四近傍でつながっているため、全てのマスが一枚目でも陸地ならそのまま一枚目の一連結成分に属する。成分探索中に重なりを数えれば十分。

## 計算量・制約

時間・空間 $O(HW)$。
