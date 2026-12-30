---
title: 連続二辺の重み和の二乗を費用とする偶数長歩道最短路
documentation_of: ../../daily/algorithm/PairedEdgeSquareFares.hpp
---

## 問題

無向グラフで辺を二本ずつ使い、各組の重みの和の二乗を加算する。始点から各地点への条件付き最小費用。

## API

`paired_edge_square_fares(n, roads, s, max_states=8000000)`。`SquaredPairRoad{a,b,weight}` の重みは `uint8_t`。`vector<optional<uint64_t>>` を返し、奇数辺でしか行けない都市は空。始点の空旅程は 0。状態予算超過は `length_error`。

## 計算量

最大辺重みを $W$ として、時間 $O((N+M)(W+2)\log((N+M)(W+2)))$。距離表は $O(N(W+2))$、優先度付きキューを含む空間は $O((N+M)(W+2))$。

## なぜ正しいか

料金を払い切った状態と、一本目だけを歩いて一件の辺重みを保留中の状態を分ける。前者からは費用 0 で保留へ、後者からは重み和の二乗を払って精算済みへ戻る。元の偶数辺の歩道と、精算済みで始まり終わる状態経路が同額で対応するため、非負辺 Dijkstra 法で最少運賃になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PairedEdgeSquareFares.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=paired_edge_square_fares(3,{{0,1,2},{1,2,3}},0);
    assert(!r[1] && r[2]==25);
}
~~~
{% endraw %}
