---
title: 二値行列の行和・列和を保つ2行2列の4セル反転による変換
documentation_of: ../../daily/algorithm/BinaryMarginSwitchPlan.hpp
---

二値行列 $P,Q$ に対し、任意の異なる二行と二列の交点の2×2小行列で、対角の値は等しく隣接値は異なる場合だけ四セルを同時反転できる。$P$ を $Q$ に変換できるかを判定し、操作列を求める。

## API

`binary_margin_switch_plan(p,q)`（名前空間 `eez::daily::board`）

`optional<vector<MarginSwitch>>` の `{r,s,c,d}` は選ぶ二行二列。不能なら `nullopt`。行和・列和を厳密に保存する合法手のみで、手数は最小とは限らない。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BinaryMarginSwitchPlan.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=binary_margin_switch_plan({"10","01"},{"01","10"});
    assert(p && p->size()==1);
}
~~~
{% endraw %}

## 判定の根拠

各行の和・各列の和の一致が必要。両者を同じ標準形へ移す。上から順に、その行の $1$ の数だけ残りの列和が大きい列を選ぶ（同点は添字順）。欲しい列 $c$ に $0$、余った列 $d$ に $1$ があれば、残り列和は $c\ge d$ なので下方に $c=1,d=0$ の行が必ずある。そこで交換してこの行を確定する。二つの標準化の片方を逆順にたどれば十分性と構成が得られる。

## 計算量と契約

時間 $O(HW(H+\log W))$（幅一以下は比較不要）、空間 $O(HW)$。 幅ゼロの入力も行数に比例する形状検査を行う。行長が不揃いなら `invalid_argument`。各辺とセル数は `INT_MAX-1` 以下。
