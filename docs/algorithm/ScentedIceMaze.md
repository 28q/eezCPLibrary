---
title: 状態ビットの付与・解除・進入条件と方向制約付き格子最短路
documentation_of: ../../daily/algorithm/ScentedIceMaze.hpp
---

各セル属性は進入禁止 (0)、無条件進入可 (1)、状態ビットの設定 (2)、状態ビットが 1 の場合に進入可 (3)、状態ビットの解除と直進制約 (4) の5種類。左上から右下へ移動し、直進制約セルでは到着方向に進める限り直進する。 移動辺数の最小値を求める。到達不能なら空。

## API

`scented_ice_maze(a)`。開始・終了は普通床。氷上で直進不能なら、その同じ位置から別の向きに進める（停止のための追加1歩は不要）。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ScentedIceMaze.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(scented_ice_maze({{1,2,3,1}})==3);
    assert(!scented_ice_maze({{1,2,4,3,1}}));
}
~~~
{% endraw %}

## 正当性

セルに香りの有無と、氷上の強制方向を足した有限状態を使う。普通床に入れば強制方向を解除し、氷床で直進先に入れないときだけ方向を選び直す。全遷移は1歩なのでBFSの初回到着距離が最短である。

## 計算量・制約

時間・領域 $O(HW)$。状態数は高々10倍。
