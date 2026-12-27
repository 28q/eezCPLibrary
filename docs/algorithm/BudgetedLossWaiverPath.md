---
title: 損失をいくつか無効化できる右下路の利益を最大化する
documentation_of: ../../daily/algorithm/BudgetedLossWaiverPath.hpp
---

損益が整数で書かれた各マスを右か下に進む。始点と終点を含み、通った負のマスを高々 K 個だけ 0 とみなせるとき、利益の最大値を求める。

## API

`budgeted_loss_waiver_path(coins,k)`。入力 int32、結果 int64。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BudgetedLossWaiverPath.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(budgeted_loss_waiver_path({{-8,2},{1,-3}},1)==-1);
}
~~~
{% endraw %}

## 正当性

各マスについて無効化を使った回数別に最良値を持つ。そのまま受け取る遷移と、負の値だけ無効化する遷移を、上と左から比較する。始点も同じ二択を処理する。

## 計算量・制約

$K\leftarrow\min(K,H+W-1)$ として時間 $O(HW(K+1))$、空間 $O(W(K+1))$。
