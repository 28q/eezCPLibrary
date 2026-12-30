---
title: 縦横の連続3セルを同時選択しない最大点集合
documentation_of: ../../daily/algorithm/NoCrowdedTriplesSeating.hpp
---

H×Wの座席に対し、横または縦に3つの連続する着席席がない条件での最大人数と、その一例を求める。

## API

`no_crowded_seating_capacity(h,w)` と `no_crowded_seating_layout(h,w)`。前者は盤を確保しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NoCrowdedTriplesSeating.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(no_crowded_seating_capacity(5,5)==17); auto seats=no_crowded_seating_layout(2,5); assert(seats[0]=="11011");
}
~~~
{% endraw %}

## 正当性

短辺2以下では長辺方向を各行独立に110の周期で埋める。両辺3以上では (行+列) mod 3 の最少頻度の剰余だけ空ければ ⌈2HW/3⌉ 人。上界には互いに素な直線3連を ⌊HW/3⌋ 個取ればよい。寸法から3ずつ帯を除くと残りは両辺3,4,5。辺3と4×4,4×5は帯で分けられ、5×5の例は ABCCC / ABDDD / AB.EF / GGGEF / HHHEF（同字が1本の直線3連）。

## 計算量・制約

最大人数は $O(1)$ 時間・空間、配置は $O(HW)$ 時間・空間。
