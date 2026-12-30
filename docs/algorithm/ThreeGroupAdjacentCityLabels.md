---
title: 隣接頂点の色差が1となる三整数ラベルの指定個数彩色
documentation_of: ../../daily/algorithm/ThreeGroupAdjacentCityLabels.hpp
---

## 問題

無向グラフの頂点へ1,2,3を指定個数だけ配り、すべての道路で端点のラベル差がちょうど1になる塗り分けを返す。

## API

`three_group_adjacent_city_labels(n, roads, counts)`。`counts` は 1,2,3 の個数で合計 $N$。実現不可能は `nullopt`。孤立頂点を含むグラフに対応。

## 計算量

連結成分数を $C$、ラベル 2 の指定個数を $K$ として時間 $O(N+M+CK)$、空間 $O(N+M)$。

## なぜ正しいか

隣接する二都市では片方だけが 2 になるから、各成分は二部グラフで、その片側すべてが 2 である。各成分の小さい側を基準にし、大きい側へ切り替えた時の増分で個数をちょうど合わせる 0/1 部分和を解く。各和へ初めて到達した成分を記録すれば全段の表なしで復元できる。残る頂点は互いに隣接しないので 1 と 3 を指定数ずつ割り当てられる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ThreeGroupAdjacentCityLabels.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=three_group_adjacent_city_labels(3,{{0,1},{1,2}},{1,1,1});
    assert(r && (*r)[1]==2 && (*r)[0]+(*r)[2]==4);
}
~~~
{% endraw %}
