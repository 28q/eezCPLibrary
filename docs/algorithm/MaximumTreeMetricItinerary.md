---
title: 樹上距離を移動費とする全都市巡回順で総距離を最大化
documentation_of: ../../daily/algorithm/MaximumTreeMetricItinerary.hpp
---

## 問題

非負重み木の全頂点を任意順に一度ずつ並べ、連続する頂点間の木距離の最大総和を求める。

## API

`maximum_tree_metric_itinerary(n,roads)`。`TreeMetricRoad{u,v,weight}` は非負の 32 ビット重みを持つ全域木。空の木も 0 とし、不正な木は `invalid_argument`、総距離が `uint64_t` に収まらなければ `overflow_error`。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

各辺が分ける小さい側の大きさを $s$ とすると、並びの移動はこの辺を高々 $2s$ 回横切る。重心が二つなら中央辺だけは高々 $N-1$ 回で、両重心を端点に置き左右を交互に並べると全上限を達成する。一重心なら、重心以外の端点への辺で最低一回分の損失が必要。重心と最小重みの隣辺の先を端点にし、異なる重心枝から交互に頂点を並べればこの辺だけ一回少ない。各枝は残り $N-1$ 頂点の半分（端数切り上げではなく、奇数個のときは一重心条件より切り捨て）以下なので、指定端点で終わる交互配置が存在する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MaximumTreeMetricItinerary.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<TreeMetricRoad>e{{0,1,2},{1,2,5}};
    assert(maximum_tree_metric_itinerary(3,e)==12);
}
~~~
{% endraw %}
