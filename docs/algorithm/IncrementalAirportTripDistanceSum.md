---
title: 辺および特殊頂点の逐次追加による全頂点対最短距離和更新
documentation_of: ../../daily/algorithm/IncrementalAirportTripDistanceSum.hpp
---

## 問題

無向道路または空港の新設が続く。任意の二空港は定額で直行できるとき、到達可能な全順序駅対の最短時間の和を求める。

## API

`IncrementalAirportTripDistanceSum(n,roads,airports,flight)`。`road(u,v,w)` と `airport(v)` で追加、`sum()` は未到達対を 0 とする総和（64 ビットを超えれば例外）。都市番号 0 始まり、道路は無向。

## 計算量

初期化時間 $O(N^3+M)$、追加・総和 $O(N^2)$、空間 $O(N^2)$。

## なぜ正しいか

空港間の直行辺は「各空港から仮想頂点へ運賃 $T$、仮想頂点から各空港へ 0」で正確に表せる。新しい有向辺によって縮む最短路は、その辺を一度だけ通る候補を調べればよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/IncrementalAirportTripDistanceSum.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using A=IncrementalAirportTripDistanceSum;
    A a(3,{{0,1,10}},{0},3); a.airport(2);
    assert(a.sum()==52);
}
~~~
{% endraw %}
