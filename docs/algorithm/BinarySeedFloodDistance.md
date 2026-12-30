---
title: 固定点を含む同値連結成分の反転による全盤一致の最少回数
documentation_of: ../../daily/algorithm/BinarySeedFloodDistance.hpp
---

二値盤で種を一箇所固定し、その時点で種と同色・四近傍連結な全セルを反対色へ変える。盤全体が一つの成分になる最少手数を求める。

## API

`binary_seed_flood_distance(P,seed)`（名前空間 `eez::daily::board`）

種は盤内。`annexed[t]` は手番 $t$ に初めて種成分に入るセル数で、添字0は初期成分。目標色は指定せず、最後の色に揃えばよい。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BinarySeedFloodDistance.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=binary_seed_flood_distance({"0101"},{0,0}); assert(r.moves==3 && r.annexed[3]==1);
}
~~~
{% endraw %}

## 判定の根拠

同色辺を0、異色辺を1とした最短距離が加入手番に一致する。一手で隣の異色成分を全て取り込み、それより遠い成分には届かない。最大距離が全域加入に必要十分。

## 計算量と契約

時間・領域 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
