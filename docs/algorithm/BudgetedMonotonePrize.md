---
title: 使用予算別に右下経路の最大賞金を求める
documentation_of: ../../daily/algorithm/BudgetedMonotonePrize.hpp
---

盤面の各セルに非負の通過費と整数の賞金がある。左上から右下へ、右か下の一歩だけで移動する。出発・到着を含む総費用を予算以下にし、賞金総和を最大化する。

## API

`budgeted_monotone_prize(cost,prize,cap)`。負賞金・費用0を許す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BudgetedMonotonePrize.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a(2,std::vector<int>(2,1)),b(2,std::vector<int>(2,4)); auto z=budgeted_monotone_prize(a,b,3); assert(!z[2] && z[3]==12);
}
~~~
{% endraw %}

## 正当性

各セルと正確な費用ごとに直上または直左の最適値を選び、自セルの費用と得点を加える。終点の配列の累積最大を取れば上限制約の答えになる。

## 計算量・制約

予算 $K$ に対して時間 $O(HW(K+1))$、空間 $O(W(K+1))$。
