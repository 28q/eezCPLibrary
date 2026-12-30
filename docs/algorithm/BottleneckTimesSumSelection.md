---
title: K 要素部分集合における第一成分最大値と第二成分総和の積の最小化
documentation_of: ../../daily/algorithm/BottleneckTimesSumSelection.hpp
---

非負整数の二属性対 $(a_i,b_i)$ から異なる $K$ 個を選ぶ。第一属性の最悪値と第二属性の総量の積を評価する。 最小の積と、その値を実現する選択添字を返す。

## API

`bottleneck_times_sum_selection(items,k)`。32ビット非負の属性、件数100万まで。$K=0$ は値0、$K>N$ は `nullopt`。有限最小値が64ビットを超すと例外。

~~~cpp
#include "daily/algorithm/BottleneckTimesSumSelection.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {2,5},{4,1},{3,2} }; auto p=bottleneck_times_sum_selection(a,2); assert(p && p->value==12);
}
~~~

## 正当性と計算量

第一属性を昇順に走査し、各接頭辞で第二属性の小さい $K$ 個を最大ヒープに保つ。現在の第一属性を上限とした評価は、その選択の真の評価以上。一方、最適選択の第一属性最大値まで来たとき、接頭辞の小さい $K$ 個の総和は最適解以下である。したがって候補の最小は真の最適値と等しい。

品数 $N$ に対し時間 $O(N\log N)$、空間 $O(N)$。
