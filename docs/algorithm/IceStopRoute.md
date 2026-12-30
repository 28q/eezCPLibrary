---
title: 壁・盤端で停止する直進移動の最短格子路
documentation_of: ../../daily/algorithm/IceStopRoute.hpp
---

壁付きの格子で、一方向を選ぶと次の壁または盤端の直前まで滑る。始点から終点にちょうど停止する経路のうち、移動セル数が最小のものを求める。

## API

`ice_stop_route(field,start,goal)`（名前空間 `eez::daily::board`）

床は `.`、壁は `#`。`optional<IceRoute>` の `distance,commands`。移動距離が同じなら指示回数も最小。途中で目標を通過するだけでは不可。到達不能は `nullopt`。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/IceStopRoute.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=ice_stop_route({"...."},{0,0},{0,3});
    assert(p && p->distance==3 && p->commands=="R");
}
~~~
{% endraw %}

## 判定の根拠

各床について、その横・縦の連続した床区間の端点を先に求める。一回の移動先はそのうち一つで、費用は端点までの距離と指示一回の組。辞書順コストで Dijkstra を行えば要求の二段階の最適性が得られる。

## 計算量と契約

床数 $F\ge2$ として時間 $O(HW+F\log F)$、空間 $O(HW)$。 幅ゼロの行も形状検査を行う。盤面の各辺とセル数は `INT_MAX-1` 以下。
