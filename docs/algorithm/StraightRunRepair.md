---
title: 横・縦の長さ K の連続区間を全指定値にする最小点変更数
documentation_of: ../../daily/algorithm/StraightRunRepair.hpp
---

良品 o、補修可能 .、補修不能 x からなる盤で、横または縦に連続した K マスをすべて良品にする最少補修数と位置を求める。

## API

`straight_run_repair(g,k)` は `optional<RunRepair>`。`begin` は列の開始座標、`vertical` は縦なら真。$K>0$。複数解では一つを返す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/StraightRunRepair.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=straight_run_repair({"x.o","ooo"},3);
    assert(p && p->repairs==0 && !p->vertical);
}
~~~
{% endraw %}

## 正当性

各候補はちょうど K マスの横または縦の窓。補修不能なマスが含まれなければ必要十分な変更数は点の個数で、両方をスライドしながら更新すれば各候補を一度ずつ調べられる。

## 計算量・制約

時間 $O(HW)$、出力以外の領域 $O(1)$（幅0は形状検査 $O(H)$）。
