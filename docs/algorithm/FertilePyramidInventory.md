---
title: 二値1セルのみからなる上下向き二等辺三角形の個数
documentation_of: ../../daily/algorithm/FertilePyramidInventory.hpp
---

二値盤の1だけでできる高さ2以上の二等辺三角形を数える。頂点から1段進むごとに、連続する底辺の幅は2マス増える。上向きと下向きを区別する。

## API

`fertile_pyramid_inventory(bits)`。頂点や底辺だけでなく内部も全て1。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FertilePyramidInventory.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=fertile_pyramid_inventory({"010","111"}); assert(p.first==1 && p.second==0);
}
~~~
{% endraw %}

## 正当性

各頂点からの最大高さは、次段の左・中・右の最大高さの最小に1を足した値。三つの小三角形の和集合が必要な底の部分をちょうど覆う。最大高さ h から高さ2以上が h−1 個得られ、上下を逆にしても同じ。

## 計算量・制約

時間 $O(HW)$、追加空間 $O(W)$。
