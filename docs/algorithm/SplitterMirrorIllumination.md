---
title: 反射鏡と分岐器の盤で光が一度でも届くセルを求める
documentation_of: ../../daily/algorithm/SplitterMirrorIllumination.hpp
---

空・斜め鏡・縦横の分岐器の盤で、指定セルへ入る光の進行方向から出発する。鏡は直角に反射し、分岐器は向きが合わない光だけを2本へ分ける。照らされる領域を求める。

## API

`splitter_mirror_illumination(board,start,d)`。方向は上・右・下・左が0〜3。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SplitterMirrorIllumination.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=splitter_mirror_illumination({".|.","..."},{0,0},1); assert(z.count==3);
}
~~~
{% endraw %}

## 正当性

位置と入射方向が同じなら以後の分岐は決まっている。到達した有向状態の集合を一回ずつ辿れば、光がループしたり分岐後に合流しても取りこぼしも二重計数もない。

## 計算量・制約

時間・空間ともに $O(HW)$。
