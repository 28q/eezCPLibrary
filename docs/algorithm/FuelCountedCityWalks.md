---
title: 一次元全結合グラフの距離和予算内の歩道数
documentation_of: ../../daily/algorithm/FuelCountedCityWalks.hpp
---

## 問題

数直線上の相異なる都市間を任意に移動でき、1回ごとに座標差の絶対値だけ燃料を使う。燃料予算内で始点から終点に到達して停止する経路列の個数を法 $m$ で求める。

## API

`fuel_counted_city_walks(x,s,t,fuel,mod)` は都市を0始まりの入力順に受け取り、経路数の剰余を返す。同じ都市への自己遷移は不可だが、終点を通りすぎてから戻ってもよい。$s=t$ の空経路も数える。座標は符号付き32ビット、法は任意の正の32ビット整数。

## 計算量

$F$ を燃料として、時間 $O(N\log N+N(F+1))$、領域 $O(N(F+1))$。

## なぜ正しいか

座標を昇順に整列する。左方向の全遷移和は隣の都市への直接遷移と、その隣の都市からさらに左への遷移和に分解できる。どちらも隣との距離だけ減らした燃料状態を参照し、右方向も同様。距離が正なので燃料の昇順で全状態が決まる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FuelCountedCityWalks.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> x{2,3,6,8,4};
    assert(fuel_counted_city_walks(x,1,3,5,1'000'000'007)==4);
}
~~~
{% endraw %}
