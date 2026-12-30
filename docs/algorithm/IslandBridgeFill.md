---
title: 二つの四連結成分間を連結する最少0→1変更
documentation_of: ../../daily/algorithm/IslandBridgeFill.hpp
---

陸地がちょうど二つの四連結成分を作る二値盤面に対し、海をできるだけ少なく陸に変えて二島を連結にする。

## API

`island_bridge_fill(p)`（名前空間 `eez::daily::board`）

返り値は埋め立てる海セルの列。島数が二でなければ `invalid_argument`。陸は `1`、海は `0`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/IslandBridgeFill.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=island_bridge_fill({"1001"});
    assert(p.size()==2);
}
~~~
{% endraw %}

## 判定の根拠

まず島を識別し、一方の全陸セルを同時に始点として幅優先探索する。他方に初めて隣接したセルまでの親列が橋。ある埋立てで連結になるなら、必ず元の二島の間に埋立てセルのみを内部に持つ経路があるため、最短経路の海セル数より少なくはできない。

## 計算量と契約

時間・空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
