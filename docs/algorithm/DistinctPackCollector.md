---
title: 一パック内は重複なしのカードを買い足し、全種類が集まる期待パック数を求める
documentation_of: ../../daily/algorithm/DistinctPackCollector.hpp
---

全 $C$ 種類から異なる $D$ 種を一様に選んだカードが一パックに入る。パック同士は独立で、初期所持は0種類。 全種類がそろうまでに買うパック数の期待値を返す。

## API

`distinct_pack_collector(types,per_pack)`。$0\le D\le C\le250$。空のパックでは非空の集合を集められないため `nullopt`。

~~~cpp
#include "daily/algorithm/DistinctPackCollector.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(distinct_pack_collector(2,1)==3.L && distinct_pack_collector(5,5)==1.L);
}
~~~

## 正当性と計算量

$i$ 種所持時に新たに $j$ 種を得るパック数は $w_j=\binom{C-i}j\binom i{D-j}$。$j=0$ だけが自己ループなので、$E_i=(\binom CD+\sum_{j>0}w_j E_{i+j})/\sum_{j>0}w_j$。分母は正の項を直接足し、近い浮動小数の引き算を避ける。

時間 $O(C^2)$、空間 $O(C^2)$。
