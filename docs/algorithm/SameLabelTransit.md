---
title: 隣接位置または同値ラベルへの遷移を許す一次元最短路
documentation_of: ../../daily/algorithm/SameLabelTransit.hpp
---

## 問題

一直線に並ぶ駅のラベル列と始終点に対し、隣駅または同じラベルの任意駅への移動回数を最小化する。

## API

`same_label_transit(labels,start,goal)` は始終点を含む最短駅列を返す。

ラベルは任意の int。同色移動も隣への移動も一手。

## 計算量

N は入力要素数。 時間 $O(N\log N)$、領域 $O(N)$。

## なぜ正しいか

あるラベルの駅を初めて探索から取り出した時、そのラベルの全駅に最短候補を配れる。同じラベルを再展開する必要はない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SameLabelTransit.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=same_label_transit(std::vector<int>{4,2,3,4},0,3); assert(p.size()==2);
}
~~~
{% endraw %}
