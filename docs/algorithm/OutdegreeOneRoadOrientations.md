---
title: 無向グラフを全頂点出次数1に向き付ける方法数
documentation_of: ../../daily/algorithm/OutdegreeOneRoadOrientations.hpp
---

## 問題

無向道路に向きを付け、各駅からちょうど一本だけ出発できるようにする。実現する向き付けの総数を求める。

## API

`outdegree_one_road_orientations(n, roads, mod)`。自己ループを含まない無向グラフ。平行辺は区別する。空グラフの答えは 1 を法で割った余り。

## 計算量

時間・空間ともに $O(N+M)$。

## なぜ正しいか

各成分の出次数の和は辺数なので、辺数と頂点数が一致することが必要。そのとき成分には閉路が一つだけあり、枝の葉は内向きに強制され、閉路の二方向だけが自由。成分ごとの 2 通りを掛ける。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OutdegreeOneRoadOrientations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(outdegree_one_road_orientations(3,{{0,1},{1,2},{2,0}},100)==2);
}
~~~
{% endraw %}
