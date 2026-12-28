---
title: 要素別単価で増加させ、全値を相異なる整数にする最小費用を求める
documentation_of: ../../daily/algorithm/PricedDistinctRaises.hpp
---

各品は開始値と一単位の増加費を持つ。各値を減らさず、全品に相異なる整数値を割り当てる。 費用の最小値と各品の終値を返す。

## API

`priced_distinct_raises(items)`。開始値と単価は32ビット非負値、10万品以下。費用が64ビットを超えると例外。

~~~cpp
#include "daily/algorithm/PricedDistinctRaises.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>>a{ {1,1},{1,8},{2,7} };auto z=priced_distinct_raises(a);assert(z.first==2&&z.second[0]==3);
}
~~~

## 正当性と計算量

各終値を昇順に埋める。確定可能な二品のうち高単価の品を後にすると、高単価の品と低単価の品を交換して損しない。従って開始済みの最大単価を先に確定する。候補が空の期間は次の開始値まで飛ばす。

時間 $O(N\log N)$、空間 $O(N)$。
