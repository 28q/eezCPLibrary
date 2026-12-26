---
title: 道路に料金を割り当て、指定三都市を順番に通る合計を最安にする
documentation_of: ../../daily/algorithm/AssignedRoadPricesThreeStop.hpp
---

## 問題

無向道路の重みに与えられた料金の多重集合を任意に割当てる。三都市 A→B→C の移動料金を最小化する。

## API

`assigned_road_prices_three_stop(n, roads, prices, a, b, c)`。各道路は無向、料金の個数は道路と一致。道路を通る度に同じ費用を支払い、$a\to b\to c$ と進む。到達不能は `nullopt`。

## 計算量

$M$ 道路、$N$ 都市で時間 $O(N+M\log M)$、空間 $O(N+M)$。

## なぜ正しいか

固定した料金に対し、中央都市 $b$ を根に最短路木を一つ取る。$a,c$ への二枝の最後の共通頂点を $x$ とすると、$b$ から $x$ への道だけ二度使う。三方向の各枝長はそれぞれ BFS 距離以上なので、昇順料金の累積和を $P$ として $P[d_b]+P[d_a+d_b+d_c]$ が下界。逆に三つの BFS 最短路を選び、$b$ 側の辺から安い順に割り当てればこの額以下で通れる。枝が重なった場合は、すでに割り当てた安価な辺を再利用するだけ。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AssignedRoadPricesThreeStop.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(assigned_road_prices_three_stop(3,{{0,1},{1,2}},{1,5},0,2,1)==7);
}
~~~
{% endraw %}
