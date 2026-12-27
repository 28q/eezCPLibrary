---
title: 容量の決まった各容器を同じ比率以上満たし、大きい容器の割当が少なくならないように配る
documentation_of: ../../daily/algorithm/OrderedFractionalCupFill.hpp
---

容器の容量、総量、共通の最低充填率 $p/q$ が与えられる。整数量を配り、容量が厳密に大きい容器には、小さい容器以上の量を入れる。 全量を分配する割当を返す。条件を満たさなければ解なし。

## API

`ordered_fractional_cup_fill(cap,total,p=1,q=2)`。容量・分子・分母は32ビット非負、$0\le p\le q$ かつ $q>0$。件数100万以下。

~~~cpp
#include "daily/algorithm/OrderedFractionalCupFill.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{8,7};auto z=ordered_fractional_cup_fill(a,10);assert(z && (*z)[0]+(*z)[1]==10 && (*z)[0]>=(*z)[1]);
}
~~~

## 正当性と計算量

各容器に最低量の切り上げを置く。この時点で容量順は保たれる。余りを容量降順に満杯になるまで入れると、それまでに増やした大容器は小容器より少なくならず、まだ増やしていない小容器は最低量のまま。

時間 $O(N\log N)$、空間 $O(N)$。
