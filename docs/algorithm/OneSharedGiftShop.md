---
title: 受取人数より一つ少ない店数で、最も低い贈り物の満足度を最大化する
documentation_of: ../../daily/algorithm/OneSharedGiftShop.hpp
---

店と受取人ごとの満足度表がある。各人へ一つずつ贈り、訪ねられる店数は人数 $N$ より一つ少ない。各店で複数人分を購入できる。 各人の満足度の最小値を最大化し、その値と店の割当を返す。

## API

`one_shared_gift_shop(joy)`。行は店、列は人。店1以上・人2以上・長方形表。満足度は符号付き32ビット。

~~~cpp
#include "daily/algorithm/OneSharedGiftShop.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::vector<std::int32_t>> j{ {2,8,1},{4,3,6} }; assert(one_shared_gift_shop(j).threshold==4);
}
~~~

## 正当性と計算量

全員を閾値以上にするには、各列に閾値以上の値があり、さらに同じ行で二つ以上の列が閾値を超える（等号可）ことが必要。後者の二人を同店に割り当て残りは個々の最良店にすれば十分。従って各列最大の最小と、各行で二番目に大きい値の最大の、小さい方が最適。

店数 $M$、人数 $N$ に対し時間 $O(MN)$、空間 $O(N)$。
