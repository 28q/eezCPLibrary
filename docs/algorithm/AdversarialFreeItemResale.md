---
title: 買い手が指定個数を無料で取れる再販売で、仕入れ側の保証利益を最大化する
documentation_of: ../../daily/algorithm/AdversarialFreeItemResale.hpp
---

品ごとに仕入れ値と再販売値がある。仕入れる部分集合を選ぶと、買い手はそこから最大 $K$ 個を無料にし、残りを再販売値で引き取る。 最悪の無料選択に対する最大利益と、仕入品・その一つの最悪無料集合を返す。

## API

`adversarial_free_item_resale(items,k)`。値は非負32ビット、品数100万以下。仕入れなしの利益0も可。

~~~cpp
#include "daily/algorithm/AdversarialFreeItemResale.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>> a{ {1,9},{2,7},{3,8} };assert(adversarial_free_item_resale(a,1).profit==9);
}
~~~

## 正当性と計算量

買い手が無料にするのは再販売値が高い順の $K$ 品。再販売値降順の境を決めると、境より前から選ぶ無料分は仕入れ値の小さい $K$ 品、それより後からは再販売益が正の全品が最適。境を走査して接頭辞の小さい費用をヒープで保持する。

時間 $O(N\log N)$、空間 $O(N)$。
