---
title: 1畳と半畳の枚数を指定して敷き詰める方法を数える
documentation_of: ../../daily/algorithm/SmallTatamiCount.hpp
---

面積16以下の長方形に、2セルのドミノ A 枚と1セルのモノミノ B 枚を敷き詰める。ドミノの向きは自由で、同種の畳を区別しないときの配置数を求める。

## API

`small_tatami_count(h,w,a,b)`。2A+B と面積が一致しない場合は0。0面積は両在庫0のときだけ1。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SmallTatamiCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(small_tatami_count(2,2,1,2)==4);
}
~~~
{% endraw %}

## 正当性

最初の未被覆セルを選び、モノミノを置くか、右または下へドミノを置く。左と上はすでに処理済みなので他の分岐はない。各完成配置の最初のタイルは一意であり、同じ配置を置く順序によって重複計数しない。

## 計算量・制約

$S=HW\le16$ として時間 $O(3^S)$、補助領域 $O(S)$。
