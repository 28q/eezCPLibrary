---
title: 全セルを出発点とする独立ランダムウォーク後の空セル数の期待値
documentation_of: ../../daily/algorithm/IndependentRobotVacancies.hpp
---

長方形盤の全セルに1台ずつロボットを置く。各刻、各ロボットが上下左右の合法な隣接セルから等確率・独立に1つを選ぶ。K刻後に無人となるセルの期待個数を求める。

## API

`independent_robot_vacancies(h,w,k)`。セル数≤256。盤外へは移動せず、角の選択肢は2つ、唯一のセルだけの盤ではその場に留まる。浮動小数計算。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/IndependentRobotVacancies.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto x=independent_robot_vacancies(1,2,5);
    assert(x.expected==0);
}
~~~
{% endraw %}

## 正当性

ロボット1台の始点ごとに K ステップの確率分布を伝播する。終点 v へ到達する確率 p に対し、その台が v にいない確率は 1−p。独立性から全台分の積が空である確率で、期待値の線形性によりそれを全セルで足す。

## 計算量・制約

$S=HW$ として時間 $O(S^2(K+1))$、領域 $O(S)$。
