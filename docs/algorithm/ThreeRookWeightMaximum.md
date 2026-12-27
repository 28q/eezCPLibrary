---
title: ちょうど3個の互いに利かないルークの重みを最大化する
documentation_of: ../../daily/algorithm/ThreeRookWeightMaximum.hpp
---

重み付き長方形盤に対し、相異なる3行・3列に一つずつルークを置くときの最大重み和を求める。すべて負でも3個を置く。

## API

`three_rook_weight_maximum(weights)`。二つの制約版を同じ線形時間のAPIで扱う。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ThreeRookWeightMaximum.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a{{-5,-1,-3},{-2,-7,-8},{-9,-6,-4}}; auto p=three_rook_weight_maximum(a); assert(p && p->score==-7);
}
~~~
{% endraw %}

## 正当性

真ん中の行に置く1個を固定し、その上と下から1個ずつ選ぶ。それぞれの帯では列が異なる上位3候補だけが必要で、他の2個の列を除外しても3候補のどれかが残る。各帯の上位3を前後の行方向で維持する。

## 計算量・制約

時間 $O(HW)$、空間 $O(H)$。
