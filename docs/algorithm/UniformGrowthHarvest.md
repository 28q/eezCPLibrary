---
title: 植えた株を一律に育て、指定の高さ以上を一括収穫する
documentation_of: ../../daily/algorithm/UniformGrowthHarvest.hpp
---

高さ 0 の株をまとめて植える・全株を同じ非負量だけ育てる・指定高さ以上をすべて収穫する、という三操作を行う。 各収穫で取り除いた株数と残る株数を求める。

## API

`UniformGrowthHarvest g;`。`plant(count=1)`、`grow(delta)`、`harvest(min_height)`、`size()`。累積成長量または現在の株数が64ビットを超える更新は `overflow_error`。高さ 0 を収穫すると全株を回収する。

~~~cpp
#include "daily/algorithm/UniformGrowthHarvest.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    UniformGrowthHarvest g; g.plant(3); g.grow(4); g.plant(); g.grow(2); assert(g.harvest(5)==3 && g.size()==1);
}
~~~

## 正当性と計算量

累積成長量 $G$ を持ち、植えた時点 $g_i$ を記録すれば現在高は $G-g_i$。植え付け時点は単調なので、しきい値に達した株は常に先頭に並ぶ。同じ時点の株を一ロットにし、一度除いたロットは再訪しない。

全 $Q$ 操作で時間 $O(Q)$、空間は未収穫の植付ロット数に比例。
