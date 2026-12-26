---
title: 平面の自由移動と特急道路を組み合わせて最少運賃にする
documentation_of: ../../daily/algorithm/SparseExpressManhattanTrip.hpp
---

## 問題

平面はマンハッタン距離で自由に移動できる。端点と料金が指定された有向特急を好きなだけ使い、出発地から目的地への最少運賃。

## API

`sparse_express_fare(start,finish,roads)`。 `ExpressPoint{x,y}` は 32 ビット整数座標、`ExpressRoad{from,to,cost}` は片方向の特急。自由移動と特急のどちらを何度使ってもよい。

## 計算量

特急数を $K$ として時間 $O(K^2)$、空間 $O(K)$。

## なぜ正しいか

特急と特急の間を自由移動する区間は、その両端のマンハッタン距離に短縮できる。特急の終点だけを状態に持ち、次の特急の始点へ歩く費用とその特急代を一辺として暗黙的に探索する。最後に目的地へ直接歩く候補を比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SparseExpressManhattanTrip.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<ExpressRoad> e{{{1,1},{5,5},1}};
    assert(sparse_express_fare({0,0},{6,5},e)==4);
}
~~~
{% endraw %}
