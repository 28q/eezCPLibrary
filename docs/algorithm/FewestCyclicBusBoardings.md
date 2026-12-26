---
title: 環状バス路線を乗り継いで目的停留所へ行く最少乗車回数
documentation_of: ../../daily/algorithm/FewestCyclicBusBoardings.hpp
---

## 問題

繰り返し巡回する路線の停留所列と二地点から、目的地までの乗車回数が最少の路線列を求める。

## API

`fewest_cyclic_bus_boardings(routes, source, target)`。停留所ラベルは任意の `int`、路線番号は列の添字。出発地と目的地が同じなら空の旅程が有効。異なる停留所間の移動時間は評価しない。

## 計算量

路線数を $R$、延べ停留所数を $S$、異なる停留所数を $V$ として時間 $O(R+S\log(V+2))$、空間 $O(R+S)$。

## なぜ正しいか

一度乗った環状路線上のすべての停留所へ一乗車で届く。路線を BFS し、その停留所を通る未探索の路線を次の層へ入れる。初めて訪ねた停留所の所属路線はこの時点で全て登録するから、同じ停留所の一覧を再走査する必要はない。親路線を逆にたどると最少乗車の旅程が復元できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FewestCyclicBusBoardings.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=fewest_cyclic_bus_boardings({{10,20,30},{30,40}},10,40);
    assert(r && *r==std::vector<int>({0,1}));
}
~~~
{% endraw %}
