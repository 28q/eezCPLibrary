---
title: 二つの指定総和を整数対に分割して成分一致数を最小化
documentation_of: ../../daily/algorithm/AggregateScorelineAllocation.hpp
---

二チームが $N$ 試合で取った総得点を与える。各試合の二人の得点は任意の非負整数。 引き分けになる試合の最小数と、総得点に一致する全試合の得点を返す。

## API

`aggregate_scoreline_allocation(n,a,b)`。試合数1〜100万、各総得点は32ビット非負。

~~~cpp
#include "daily/algorithm/AggregateScorelineAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto s=aggregate_scoreline_allocation(4,1,1); assert(s.draws==2 && s.matches.size()==4);
}
~~~

## 正当性と計算量

引き分けでない各試合には最低1得点が要る。得点が足りなければ1点ずつ別の試合に置くとこの下界に一致。足りる場合は、得点を持つ各側に少なくとも一つの勝ち試合を与えて各試合を1対0か0対1にする。残りはその側の勝ち試合へ集めれば全て非引分のまま。1試合の場合は得点が既に決まる。

時間 $O(N)$、返却配列以外の空間 $O(1)$。
