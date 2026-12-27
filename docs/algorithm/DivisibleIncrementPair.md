---
title: 二つの正整数に加算し、後者が前者の倍数となる最小総増加量を求める
documentation_of: ../../daily/algorithm/DivisibleIncrementPair.hpp
---

正整数 $A,B$ にそれぞれ任意の非負整数を足す。二つ目を一つ目の正の倍数にしたい。 最小の総増加量と二数それぞれの増加量を返す。

## API

`divisible_increment_pair(a,b)`。$1\le A,B\le10^9$。元から倍数なら両加算は0。

~~~cpp
#include "daily/algorithm/DivisibleIncrementPair.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=divisible_increment_pair(11,23); assert(z.total==2 && z.first==1 && z.second==1);
}
~~~

## 正当性と計算量

一つ目を $s\ge A$ と固定すると最小の二つ目は $s\lceil B/s\rceil$。この商が同じ区間では費用が $s$ とともに増える。$\lceil B/s\rceil=1+\lfloor(B-1)/s\rfloor$ を使い、商一定区間の左端だけを評価する。$s\ge B$ では最初の候補だけで十分。

時間 $O(\sqrt B)$、空間 $O(1)$。
