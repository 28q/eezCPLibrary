---
title: 連続後方ジャンプ禁止・禁止座標付き一次元最短路
documentation_of: ../../daily/algorithm/HomeJumpExcursion.hpp
---

## 問題

非負整数直線上で前進幅 a と後退幅 b が固定され、連続後退と禁止座標への着地を避けて目標座標に着く最少回数を求める。

## API

`home_jump_excursion(forward,back,goal,forbidden,budget=3000000)` は最少回数、不能なら `nullopt`を返す。

座標0から開始。禁止点が出発点や終点にあれば不能。探索上限が指定予算外なら length_error。

## 計算量

F は禁止点数。H は目標と最大禁止座標の大きい方に前進幅・後退幅を足した値。 時間 $O(H+F)$、領域 $O(H)$。

## なぜ正しいか

位置と直前が後退かを組にして幅優先探索する。a≧b なら目標より b を超えて進むと戻れない。a＜b のとき目標と禁止点すべてを越えた領域では、高すぎる山の後退をその直前の前進と入れ替えても同じ長さで合法に下げられる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/HomeJumpExcursion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto v=home_jump_excursion(3,2,5,std::vector<int>{}); assert(v && *v==5);
}
~~~
{% endraw %}
