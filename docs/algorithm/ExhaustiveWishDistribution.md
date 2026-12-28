---
title: 在庫を一個も余らせず、希望ぴったりの受取人数を最大化する
documentation_of: ../../daily/algorithm/ExhaustiveWishDistribution.hpp
---

非負の個別希望数と在庫がある。各人に任意の非負整数を配り、全在庫を配り切る。 希望をちょうど満たせた最大人数と、元の人数順での配分を返す。

## API

`exhaustive_wish_distribution(wishes,stock)`。空の受取人に正の在庫がある場合だけ解なし。

~~~cpp
#include "daily/algorithm/ExhaustiveWishDistribution.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>a{2,1,1};auto z=exhaustive_wish_distribution(a,5);assert(z && z->first==2);
}
~~~

## 正当性と計算量

少ない希望から満たすと同じ個数を満たすのに必要な在庫は最小。残りは未達者に渡す。全希望を達成しても在庫が余れば一人が必ず超過する。

時間 $O(N\log N)$、空間 $O(N)$。
