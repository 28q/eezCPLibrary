---
title: 有料の挿入と削除で正整数の初期区間を一個ずつそろえる
documentation_of: ../../daily/algorithm/PaidPrefixPermutationInventory.hpp
---

多重集合から一要素を一律費用で削除し、任意の正整数を一律費用で挿入できる。最終形はある $m\ge1$ に対し $1,\dots,m$ を一つずつ含む。 最小費用と、その達成形の最小の $m$ を返す。

## API

`paid_prefix_permutation_inventory(values,erase,insert)`。値は正の32ビット、100万件以下。入力が空でも最終形は空にできない。

~~~cpp
#include "daily/algorithm/PaidPrefixPermutationInventory.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,1,3};auto z=paid_prefix_permutation_inventory(a,4,2);assert(z.first==6&&z.second==3);
}
~~~

## 正当性と計算量

終端 $m$ までの異なる既存値数を $u$ とすると削除 $N-u$ 回、挿入 $m-u$ 回。次の既存値に届くまで $u$ は変わらないので、候補は1と各既存値で十分。

時間 $O(N\log N)$、空間 $O(N)$。
