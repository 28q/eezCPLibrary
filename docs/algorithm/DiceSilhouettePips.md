---
title: 画像のサイコロごとに独立した目の数を求める
documentation_of: ../../daily/algorithm/DiceSilhouettePips.hpp
---

背景・本体・目の3色の盤を与える。背景以外の四連結成分が一つのサイコロ、その中の目の連結成分が一つの点を表す。各サイコロの点の数と面積を求める。

## API

`dice_silhouette_pips(board)`。背景はドット、本体はアスタリスク、目はX。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DiceSilhouettePips.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b;b.emplace_back("X*X");assert(dice_silhouette_pips(b)[0].pips==2);
}
~~~
{% endraw %}

## 正当性

まず非背景成分にラベルを割り当てる。次にXだけで成分を数え、それを含む一つのサイコロに加算する。

## 計算量・制約

時間・空間 $O(HW)$。
