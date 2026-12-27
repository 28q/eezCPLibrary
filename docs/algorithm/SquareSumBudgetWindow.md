---
title: 合計が予算を超えない非負正方形の最大辺長
documentation_of: ../../daily/algorithm/SquareSumBudgetWindow.hpp
---

非負整数盤と予算Bに対し、セル和がB以下の正方形部分盤の最大辺長、およびその左上を一つ求める。

## API

`square_sum_budget_window(matrix,budget)`。負のセルは不可。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SquareSumBudgetWindow.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=square_sum_budget_window({{1,1},{1,1}},4); assert(v.size==2 && (v.first==Cell{0,0}));
}
~~~
{% endraw %}

## 正当性

行優先で右下座標を走査する。現在の記録 L より大きな正方形がこの位置で初めて見つかるなら、左上側の辺長1小さい正方形は既に走査しており、その和は非負性により予算以下。したがって記録を L+1 だけ試せば十分。和は二次元累積和で取得する。

## 計算量・制約

時間・空間ともに $O(HW)$。
