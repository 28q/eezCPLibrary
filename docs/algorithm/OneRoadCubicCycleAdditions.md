---
title: 木に一辺追加して全頂点次数3の唯一閉路を作る頂点対数
documentation_of: ../../daily/algorithm/OneRoadCubicCycleAdditions.hpp
---

## 問題

木に未設の道路を一本加える。できる唯一の環の上の駅が追加後すべて次数 3 となるような駅対の数を求める。

## API

`one_road_cubic_cycle_additions(parent)`。張る辺は未設、自己ループ不可。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

新辺の両端は元の次数 2、元の道の内部頂点はすべて次数 3 でなければならない。したがって次数 3 だけのある連結成分の境界にある異なる次数 2 の二駅を選べばよい。同じ境界駅が同じ成分に二辺で接することや、同じ対が二つの成分に現れることは木では起こらない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OneRoadCubicCycleAdditions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(one_road_cubic_cycle_additions({-1,0,0,0,1,2,3})==3);
}
~~~
{% endraw %}
