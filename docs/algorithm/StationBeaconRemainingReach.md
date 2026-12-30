---
title: 各頂点の半径以内の到達可能性と最大残余距離
documentation_of: ../../daily/algorithm/StationBeaconRemainingReach.hpp
---

## 問題

無向道路網と駅ごとの発信半径に対し、いずれかの発信から到達できる駅、および各駅に到達した後に残る最大伝播距離を求める。

## API

`station_beacon_remaining_reach(n, edges, sources)` は駅番号を $0,\dots,N-1$ とし、`sources` の各要素を `(駅, 半径)` とする。半径は非負。空の発信元も扱う。

## 計算量

発信元数 $S$ に対し、時間 $O((N+M+S)\log(N+M+S))$、空間 $O(N+M+S)$。

## なぜ正しいか

大きい残余距離から確定する。未処理の通知は辺を通るたびに弱くなるので、先に確定した駅に後からより強い通知が届くことはない。同じ駅に弱い通知を伝え直す必要はない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/StationBeaconRemainingReach.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto h = station_beacon_remaining_reach(4, {{0,1},{1,2}}, {{0,2},{1,0}});
    assert((h == std::vector<int>{2,1,0,-1}));
}
~~~
{% endraw %}
