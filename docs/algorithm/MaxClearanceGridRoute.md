---
title: 指定点集合からの最小距離を最大化する格子経路
documentation_of: ../../daily/algorithm/MaxClearanceGridRoute.hpp
---

危険地点をマークした長方形で、左上から右下まで歩く。経路上から最寄り危険地点までのマンハッタン距離の最小値を最大にし、それを満たす最短の経路を一つ求める。

## API

`max_clearance_grid_route(g)`。危険地点は1で少なくとも一つ。危険地点上を通ってもよい。開始・終了を経路に含む。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MaxClearanceGridRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=max_clearance_grid_route({"001","000","000"});
    assert(a.clearance==2&&a.path.size()==5);
}
~~~
{% endraw %}

## 正当性

全危険地点から同時にBFSし、各セルの安全距離を得る。安全距離の大きい順に到達可能なボトルネック値を更新すると、右下を取り出した時の値が最適。最後にこの値以上のセルのみでもう一度BFSし、最短長の証拠経路を復元する。

## 計算量・制約

$N=HW$ として時間 $O(N\log N)$、領域 $O(N)$。
