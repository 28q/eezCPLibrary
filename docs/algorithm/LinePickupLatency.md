---
title: 数直線の集荷順を選んで重み付き待ち時間を最小にする
documentation_of: ../../daily/algorithm/LinePickupLatency.hpp
---

## 問題

集荷地点・重みと1人の出発位置が与えられる。速さ1で数直線を動き、各地点の初回到着時刻と重みの積の総和を最小にする。

## API

`line_pickup_latency(start,pos,weights,max_locations=6000)` は最小の重み付き到着時間和を返す。

同じ座標の重みはまとめる。上限は始点を含む異なる座標数に対して適用し、超過は length_error。最小値が uint64_t に入らなければ overflow_error。最後に原点へ戻る必要はない。

## 計算量

$N$ は入力地点数、$K$ は始点を含む異なる座標数。 時間 $O(N\log(K+1)+K^2)$、領域 $O(K)$。

## なぜ正しいか

通り過ぎた地点をすぐ回収しても不利にならないので、既訪問地点は常に連続区間で、次は左右の隣接地点の一方となる。経過距離に未回収重量を掛ければその区間移動による総待ち時間が加算できる。区間長ごとに2端点のDPを計算し、前層だけ保持する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LinePickupLatency.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> p{-2,1};std::vector<std::uint32_t> w{1,4};
    assert(line_pickup_latency(0,p,w)==8);
}
~~~
{% endraw %}
