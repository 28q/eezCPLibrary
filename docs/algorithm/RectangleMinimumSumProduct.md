---
title: 長方形内の最小値と総和の積を最大化する
documentation_of: ../../daily/algorithm/RectangleMinimumSumProduct.hpp
---

非負整数の盤に対し、空でない軸平行長方形に含まれる最小値と総和の積の最大値を求める。

## API

`rectangle_minimum_sum_product(a)`。値は非負 int32。答えが int64 を超えれば overflow_error。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RectangleMinimumSumProduct.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(rectangle_minimum_sum_product({{1,4},{2,3}})==21);
}
~~~
{% endraw %}

## 正当性

二つの行境界を固定し、列ごとの和と最小値を保持する。ある列の最小値を全体の最小としたとき、より小さい列の直前まで左右に広げても非負の和は減らない。この幅を単調スタックで、和を累積和で求める。

## 計算量・制約

$a=\min(H,W), b=\max(H,W)$ として時間 $O(a^2b)$、追加空間 $O(b)$。
