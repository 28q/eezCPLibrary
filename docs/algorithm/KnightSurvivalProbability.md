---
title: 各手で8方向を等確率に選ぶナイトが盤上に留まる確率
documentation_of: ../../daily/algorithm/KnightSurvivalProbability.hpp
---

長方形盤上の指定セルから、毎手ナイトの8着地点を等確率で選ぶ。盤外に出ればそこで失敗とし、K手すべてが盤内に留まる確率を求める。

## API

`knight_survival_probability(h,w,start,k)`。合法着地だけから等確率に選ぶ規則ではない。長い手数では浮動小数の丸め・アンダーフローがあり得る。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/KnightSurvivalProbability.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(knight_survival_probability(3,3,{0,0},2)==0.0625L);
}
~~~
{% endraw %}

## 正当性

各セルの「それまでに脱落せずここにいる」確率質量を8等分して盤内の遷移先にだけ加える。盤外分を捨てることが吸収を表す。最終分布の全和が求める確率となる。

## 計算量・制約

時間 $O(HW(K+1))$、領域 $O(HW)$。
