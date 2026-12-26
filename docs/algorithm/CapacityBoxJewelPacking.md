---
title: 容量の異なる箱に互いに別の品を一つずつ入れて価値の合計を最大にする
documentation_of: ../../daily/algorithm/CapacityBoxJewelPacking.hpp
---

品には重さと価値があり、各品は高々一度使える。異なる容量の各箱に容量以下の重さの品を高々一つ入れる。 価値の最大合計と各箱の品番号を求める。

## API

`capacity_box_jewel_packing(items,capacity)`。品は32ビット非負の `{weight,value}`、32ビット件数以下。結果 `value,item_at_box` の空箱は `nullopt`。

~~~cpp
#include "daily/algorithm/CapacityBoxJewelPacking.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {2,9},{1,4},{3,8} }; std::vector<std::uint32_t> b{3,1}; assert(capacity_box_jewel_packing(a,b).value==13);
}
~~~

## 正当性と計算量

容量の小さい箱から扱い、その箱に入る未使用品の最大価値を選ぶ。最適解でその品が後ろの箱にあるなら現在の品と取り替えられ、後ろの箱はより大きいので適合性を保つ。選ばれていない場合もこの箱の品に代えると得点は下がらない。

品数 $N$・箱数 $B$ に対して時間 $O((N+B)\log(N+B+2))$、空間 $O(N+B)$。
