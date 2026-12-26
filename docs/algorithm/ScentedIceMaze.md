---
title: 香りで開く通路と直進を強制する氷床の迷路を解く
documentation_of: ../../daily/algorithm/ScentedIceMaze.hpp
---

0=壁、1=普通床、2=香りを付ける床、3=香りがあるときだけ入れる床、4=香りを消す氷床の盤で、左上から右下への最少歩数を求める。氷上では進んだ方向に合法なら必ず直進する。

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
