---
title: 三色の指定パターンをなす水平・垂直三連続セルの最大非重複選択
documentation_of: ../../daily/algorithm/OrderedSkewerPacking.hpp
---

三種類の異なる色の盤で、指定の三色が順に並ぶ横右・縦下の連続三マスを一本の串とする。マスを共有せずに選べる最多本数を求める。

## API

`ordered_skewer_packing(colors, order="RGW")`。order は相異なる3バイト。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OrderedSkewerPacking.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(ordered_skewer_packing({"RGW","RGW"})==2);
}
~~~
{% endraw %}

## 正当性

共通マスを持つなら、二本でその色が串の何番目かは同じである。平行な異なる串は重ならず、縦横の串が重なるのは中心が一致するか、同じ反対角線上で隣接する場合だけ。反対角線を独立に処理し、直前の中心が未使用・横・縦の三状態で最大化する。

## 計算量・制約

時間 $O(HW)$、入力を除く追加空間 $O(1)$。
