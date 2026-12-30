---
title: 指定頂点で移動軸を切り替える巨大疎格子の最短路
documentation_of: ../../daily/algorithm/SparseAxisSwitchMansion.hpp
---

巨大整数格子の移動方向を水平か垂直の一方に制限し、指定セルに限り費用 1 で移動軸を変更できる。垂直移動で左上から出発するとき、右下への最短距離を求める。

## API

`sparse_axis_switch_mansion(h,w,switches)`。一歩1手、スイッチ重複は一つと扱う。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SparseAxisSwitchMansion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(sparse_axis_switch_mansion(3,4,{{2,0}})==6);
}
~~~
{% endraw %}

## 正当性

曲がるのはスイッチ上だけである。同じ行・列の重要点を並べて隣同士を距離重みで結び、縦横別の二状態と軸交換辺を用意すれば一歩ずつの移動と同じ最短距離を得る。

## 計算量・制約

スイッチ数 $K$ に対して時間 $O((K+1)\log(K+2))$、空間 $O(K+1)$。
