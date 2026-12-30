---
title: 連続行の選択列間の絶対差費用付き行別選択DP
documentation_of: ../../daily/algorithm/LateralCostRowSelection.hpp
---

整数の得点表から各行ちょうど一セルを選ぶ。次行に移るとき、列の違いの絶対値と指定された単価の積だけ費用を払う。合計得点から費用を引いた最大値を求める。

## API

`lateral_cost_row_selection(points,costs)`。非空表、行間単価は非負の32ビット整数で $H-1$ 個。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LateralCostRowSelection.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(lateral_cost_row_selection({{4,0},{0,5}},{2})==7);
}
~~~
{% endraw %}

## 正当性

前行の列から今行の列への到着価値を、左から伝播する場合と右から伝播する場合に分ける。1列移るごとに単価を引いた値とその列から直接来る値の大きい方を保てば全出発列を考慮できる。

## 計算量・制約

時間 $O(HW)$、領域 $O(W)$。結果は符号付き64ビット。
