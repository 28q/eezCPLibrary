---
title: 希望添字からの逐次空き位置割当における挿入順復元
documentation_of: ../../daily/algorithm/ParkingArrivalOrder.hpp
---

## 問題

円形の駐車場と、各車の希望枠・最終配置が与えられる。希望枠から時計回りに最初の空枠へ停める操作でその配置を作る到着順を求める。

## API

`parking_arrival_order(home,parked)` は可否・実際の入庫順を返す。

home の添字が車番号、parked は各枠の車番号（空は −1）。範囲外の値や重複車は invalid_argument。すべての車が一度ずつ停められなければ nullopt。

## 計算量

$N$ は枠数、$M$ は車の数。 時間 $O(N+M\log N)$、領域 $O(N+M\log N)$。

## なぜ正しいか

希望枠から最終枠の直前までは、その車が来る時点で全部埋まっていなければならない。最終空枠を通るなら不可能。その他は区間内の全車を先行条件とする有向辺で表し、トポロジカル順に入れれば必要十分。区間から1点への辺をセグメント木で圧縮する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ParkingArrivalOrder.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> home{0,0,1}, slots{0,2,1};
    auto s=parking_arrival_order(home,slots);assert(s && s->back()==1);
}
~~~
{% endraw %}
