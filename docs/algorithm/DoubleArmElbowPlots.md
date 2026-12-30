---
title: 二値格子で直交する長さ比 1:2 の連続区間の組数
documentation_of: ../../daily/algorithm/DoubleArmElbowPlots.hpp
---

二値盤の1の連続列から、同じ端点で直交する2本の線分を選ぶ。両方の長さが2以上で、一方がもう一方のちょうど2倍となる異なる組の数を求める。

## API

`double_arm_elbow_plots(bits)`。両辺の長さに共通の角も含める。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DoubleArmElbowPlots.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(double_arm_elbow_plots({"1111","1000"})==1);
}
~~~
{% endraw %}

## 正当性

各角から四方向の連続長を前計算する。短辺側の上限を a、長辺側の上限を b とすると短辺長は2から min(a,⌊b/2⌋) まで。長短を区別した直交方向組を全て足す。

## 計算量・制約

時間・空間ともに $O(HW)$。
