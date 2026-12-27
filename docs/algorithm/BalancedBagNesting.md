---
title: 大きさが厳密に増える入れ子にして外袋数を最少にし、次に最大深さを最少にする
documentation_of: ../../daily/algorithm/BalancedBagNesting.hpp
---

大きさが一つの整数で表される袋を全て使い、同じ大きさを重ねずに小さい袋を大きい袋に順に入れる。 第一に外袋数、第二に最深の入れ子の長さを最小化する分割を元添字で返す。

## API

`balanced_bag_nesting(sizes)`。各入れ子は小さい順の元添字。空入力なら外袋0。

~~~cpp
#include "daily/algorithm/BalancedBagNesting.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> a{1,1,2,2,2,3}; auto p=balanced_bag_nesting(a); assert(p.size()==3 && p[0].size()==2);
}
~~~

## 正当性と計算量

同寸法は同じ入れ子に入れられないため最大頻数 $G$ 以上の外袋が必要。サイズ順に整列して $G$ 本へ巡回して配れば、各等値ブロックは高々 $G$ 個なので各列内は厳密増加する。長さの差も高々1となり、最大深さの下界 $\lceil N/G\rceil$ も達成する。

時間 $O(N\log N)$、空間 $O(N)$。
