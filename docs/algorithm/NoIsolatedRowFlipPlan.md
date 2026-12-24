---
title: 孤立セルがないように行を反転する
documentation_of: ../../daily/algorithm/NoIsolatedRowFlipPlan.hpp
---

二値盤面と行別の反転費用に対し、どのセルにも上下左右のどこかに同じ値のセルが隣接するように、行全体を反転する最小費用を求める。

## API

`no_isolated_row_flip_plan(p,price={})`（名前空間 `eez::daily::board`）

`optional<IsolateRowPlan>`。`rows` に選ぶ行、`cost` に費用。費用省略時は各行一手として最小回数を返す。正方形でなくてもよい。空盤面は零、隣がない単一セルは不能。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NoIsolatedRowFlipPlan.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=no_isolated_row_flip_plan({"0","1"},{9,2});
    assert(p && p->cost==2 && p->rows[0]==1);
}
~~~
{% endraw %}

## 判定の根拠

行 $i$ の条件は元盤面と $i-1,i,i+1$ の反転有無だけで定まる。上から反転を決め、次の行を追加する瞬間に現在行の全セルを検査する。直前二行の反転有無を状態にした四状態の DP で、すべての合法な選択の最小を取る。

## 計算量と契約

時間 $O(HW)$、追加空間 $O(H)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
