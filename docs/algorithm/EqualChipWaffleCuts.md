---
title: 全ての長方形に同じ個数のチップが入る格子切断
documentation_of: ../../daily/algorithm/EqualChipWaffleCuts.hpp
---

二値盤を $R$ 個の水平帯と $C$ 個の垂直帯に切り、$RC$ 個全ての非空長方形に等しい黒マス数を含められるかを判定する。

## API

`equal_chip_waffle_cuts(P,rows,cols)`（名前空間 `eez::daily::board`）

正の帯数を指定する（切断本数ではない）。`row_ends`, `col_ends` は最終辺を含む排他的な終端の列。`nullopt` は不可能。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/EqualChipWaffleCuts.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto r=equal_chip_waffle_cuts({"11","11"},2,2); assert(r && r->row_ends[0]==1);
}
~~~
{% endraw %}

## 判定の根拠

各水平帯の合計と各垂直帯の合計は強制される。累積和が必要量に達した最初の位置で切る。別の切り方で動かせるのは黒を一個も含まない行・列だけなので、最後に区画ごとの個数を照合すれば十分。

## 計算量と契約

時間 $O(HW+H+W)$、追加領域 $O(H+W)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
