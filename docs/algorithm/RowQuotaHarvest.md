---
title: 右下へ進み各行の上限までの商品を回収する
documentation_of: ../../daily/algorithm/RowQuotaHarvest.hpp
---

各セルに一つの価値と行ごとの回収上限がある。左上から右・下だけで右下まで進み、通ったセルの品を任意に回収するときの最大合計価値を求める。

## API

`row_quota_harvest(value,limit)`。非空長方形 `Matrix`、非負 int の上限が各行に1個。負の価値は取らなくてよい。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RowQuotaHarvest.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(row_quota_harvest({{3,4},{1,2}},{1,1})==6);
}
~~~
{% endraw %}

## 正当性

現在行の取得数別の最良値を左から更新する。上から入れば同じ行での取得数は0へリセットされるため、上のセルは最大値一つだけを保存する。同じ列で個数を降順更新すれば同じ品を二度選ばない。

## 計算量・制約

横幅 $W$、各行の上限を幅で切った最大を $K$ として時間 $O(HW(K+1))$、領域 $O(W+K)$。盤の形状検査込み。
