---
title: 完全に単セルへ分割する直線切断で得る最大報酬
documentation_of: ../../daily/algorithm/RectangleMinimumCutReward.hpp
---

矩形の整数盤を、各回一枚に水平または垂直の完全な切れ目を入れて二分する。切る直前のその矩形内の最小値を得点として全セルを分離したときの最大得点を求める。

## API

`rectangle_minimum_cut_reward(values)`。負の得点でも最後まで分割する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RectangleMinimumCutReward.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(rectangle_minimum_cut_reward({{1,2},{3,4}})==5);
}
~~~
{% endraw %}

## 正当性

各矩形の最初の切れ目を全列挙する。切断後は二つの矩形が独立なので、それぞれの最適報酬を足して最大を選ぶ。部分矩形の最小値は一辺の一層を剥がす二項漸化式で得られる。

## 計算量・制約

時間 $O(H^2W^2(H+W))$、空間 $O(H^2W^2)$。各辺40以下。
