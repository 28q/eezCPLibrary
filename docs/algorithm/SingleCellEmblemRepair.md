---
title: 一マスだけ塗り替えて 2×2 紋章の出現を最多にする
documentation_of: ../../daily/algorithm/SingleCellEmblemRepair.hpp
---

文字盤と 2×2 の紋章に対し、一マスを一文字に変えるか何もせず、完全一致する窓の数を最大化する。重なる出現も別々に数える。

## API

`single_cell_emblem_repair(board,motif)`。元のままが最適なら edit は空。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SingleCellEmblemRepair.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=single_cell_emblem_repair({"AB","XD"},{"AB","CD"}); assert(v.before==0 && v.best==1 && v.edit);
}
~~~
{% endraw %}

## 正当性

変更で失うのは変更点を含む一致窓だけであり、得るのは不一致位置がそこだけで要求文字が変更後と一致する窓だけである。窓ごとにこの損得を足す。

## 計算量・制約

時間・空間 $O(HW)$。変更後の候補は紋章の高々4文字。
