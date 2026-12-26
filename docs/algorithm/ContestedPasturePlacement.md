---
title: 競合する固定拠点より近くなるよう新拠点を置いて獲得量を最大化する
documentation_of: ../../daily/algorithm/ContestedPasturePlacement.hpp
---

## 問題

数直線上の重み付き地点と既設の競合拠点から、任意実座標に置ける新拠点K個でより近くにできる総重み。距離同点は相手側。

## API

`contested_pasture_placement(patches, rivals, k)` は各地点の `(int32_t 座標, uint32_t 重み)`、競合の座標列、新拠点数から `uint64_t` の最大獲得量を返す。競合と同じ座標の重みは獲得できない。競合がない場合は 1 拠点で全量を獲得する。

## 計算量

地点数を $N$、競合数を $M$ とすると時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

隣接する競合の間を $(l,r)$ とする。新拠点一つで左端 $a$、右端 $b$ の草地を両方獲得できる条件は $2(b-a)<r-l$。各地点の許容位置は開区間で、両端の制約が最も厳しいためである。二つの拠点を両競合のすぐ内側に置けば全量を取れる。よってこの区間の限界利益は左からの尺取りで求めた最大量と残量の順で非増加になる。両外側は一拠点で全量。全区間の限界利益の大きい順に採用すればよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ContestedPasturePlacement.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(contested_pasture_placement({{1,3},{9,4}},{0,10},1)==4);
}
~~~
{% endraw %}
