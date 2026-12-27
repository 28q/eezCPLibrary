---
title: 大きさの異なるカップを一人一つずつ配り、指定比率を保つ最大共通量を求める
documentation_of: ../../daily/algorithm/ProportionalCupAllocation.hpp
---

各人の希望比率、各カップの容量、飲料の総在庫が与えられる。受取量は個人比率に共通の実数倍率を掛けた量とし、カップを自由に割り当てる。 実現可能な最大倍率を正確な分数で、対応するカップの割当とともに返す。

## API

`proportional_cup_allocation(ratios,capacities,stock)`。件数は同じ正数で10万以下、正比率の和・各容量・在庫は $10^9$ 以下。

~~~cpp
#include "daily/algorithm/ProportionalCupAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{2,1},b{3,5}; auto z=proportional_cup_allocation(a,b,20); assert(z.numerator==5 && z.denominator==2);
}
~~~

## 正当性と計算量

固定倍率で必要量を昇順に並べたとき、各容量の昇順との対応で入らない位置があれば、それより大きい要求に割り当てるカップが足りない。従って昇順の対応が全倍率に対して最善。容量対比率の最小と、総在庫対比率和の小さい方が最大倍率となる。

時間 $O(N\log N)$、空間 $O(N)$。
