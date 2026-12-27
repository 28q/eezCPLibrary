---
title: 三つの積のすべてが上限以下になる正整数の順序三つ組を数える
documentation_of: ../../daily/algorithm/ThreePairProductBound.hpp
---

正整数三つ組 $(x,y,z)$ のそれぞれの二要素積が、すべて $N$ 以下であるものを数える。順番を区別し、等値も許す。 条件を満たす総数を指定法で返す。

## API

`three_pair_product_bound(n,mod=998244353)`。$0\le N\le10^9$、法は任意の正の32ビット整数。

~~~cpp
#include "daily/algorithm/ThreePairProductBound.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(three_pair_product_bound(5)==17 && three_pair_product_bound(5,4)==1);
}
~~~

## 正当性と計算量

値を小さい順 $a\le b\le c$ に並べると制約は $bc\le N$ 一つである。中央値は $b\le\sqrt N$。$c=b$ のとき $a=b$ の一通りと $a<b$ の順序3通り、$c>b$ のとき $a=b$ は3通りで $a<b$ は6通り。各中央値について $c$ の範囲を一括して足す。

時間 $O(\sqrt N)$、空間 $O(1)$。
