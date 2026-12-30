---
title: 一次元経路の距離予算内で初回回収重み和最大化
documentation_of: ../../daily/algorithm/LineHarvestBudget.hpp
---

## 問題

直線上の昇順の地点と各収穫量、開始座標、移動距離の予算から、1回ずつ回収できる総量の最大値を求める。

## API

`line_harvest_budget(x,mass,start,budget)` は最大収穫量 amount、回収インデックス半開区間、先に向かう側 left_firstを返す。

終点は自由。収穫量は非負32ビットで、同座標の複数地点も同時に回収できる。

## 計算量

N は入力要素数。 時間 $O(N)$、領域 $O(1)$。

## なぜ正しいか

回収地点は連続区間としてよく、両端を訪問する最短距離は左右への距離の和に短い方を加えた値。右端を増やすと許される左端も右へ単調に動く。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LineHarvestBudget.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto v=line_harvest_budget(std::vector<int>{2,5,8},std::vector<std::uint32_t>{4,2,7},5,3); assert(v.amount==9);
}
~~~
{% endraw %}
