---
title: 重み付き要素移送で各集合の個数を 1 にする最小費用
documentation_of: ../../daily/algorithm/OneItemPerBoxRelocation.hpp
---

品と箱は同数。各品の現在の箱と非負の移動費があり、任意の別箱へ動かす度に費用が掛かる。 全箱が一個入りになる最小費用と、移す品・移動先の組を返す。

## API

`one_item_per_box_relocation(items)`。箱番号は0始まり、費用は32ビット非負、100万品以下。

~~~cpp
#include "daily/algorithm/OneItemPerBoxRelocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::size_t,std::uint32_t>> a{ {0,5},{0,8},{1,10} }; assert(one_item_per_box_relocation(a).cost==5);
}
~~~

## 正当性と計算量

元から空でない各箱に残せる品は高々一個。各箱で移動費最大の品を残すと、残りの数は空箱数に等しく、一回ずつ別々の空箱へ移せる。したがって移動必須費用の下界と構成が一致する。

時間・空間 $O(N)$。
