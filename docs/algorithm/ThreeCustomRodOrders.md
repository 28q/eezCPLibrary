---
title: 棒をつなぎ長さを調節し、指定された三本を最小費用で作る
documentation_of: ../../daily/algorithm/ThreeCustomRodOrders.hpp
---

各材料棒は三注文のいずれかに一度使うか捨てられる。一注文に複数本を接合するたび定額費用がかかり、合計長は単位費用で伸縮できる。各注文に材料が少なくとも一本必要。 最少費用と材料別の割り当てを返す。

## API

`three_custom_rod_orders(rods,targets,join=10,unit=1)`、全長32ビット非負、材料高々12本、費用係数は16ビット。割当は0=未使用、1..3=注文。3本未満なら `nullopt`。

~~~cpp
#include "daily/algorithm/ThreeCustomRodOrders.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{10,5,8,2}; auto p=three_custom_rod_orders(a,{10,7,8},1); assert(p && p->cost==1);
}
~~~

## 正当性と計算量

一本ずつ四通りの用途を全列挙する。各グループの本数を $t$、長さ合計を $s$、目標を $L$ とすると、接合は必ず $t-1$ 回、伸縮は最低 $|s-L|$ 回でよい。接合後に一括で調節すればこの下限を達成する。

材料数 $N$ に対して時間 $O(4^N)$、空間 $O(N)$。
