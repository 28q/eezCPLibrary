---
title: 三つの正整数を最少の単位変更で整除の鎖に直す
documentation_of: ../../daily/algorithm/NearestDivisibilityChain.hpp
---

三つの正整数を独立に1ずつ増減し、正のまま第一数が第二数を割り、第二数が第三数を割るようにする。 最小変更回数と変更後の一つの三つ組を返す。

## API

`nearest_divisibility_chain(a,b,c)`。各入力は正で10万以下。大小順の制約は入力に課さない。

~~~cpp
#include "daily/algorithm/NearestDivisibilityChain.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=nearest_divisibility_chain(1,2,3); assert(p.changes==1 && p.values[1]%p.values[0]==0);
}
~~~

## 正当性と計算量

$(1,1,c)$ が実現例なので、その費用を初期上界 $U$ とする。最適解の第一数は $a+U$、第二数は $b+U$ 以下。第一数を列挙し、その正倍数だけを第二数として走査する。第三数は第二数の正倍数のうち元の値に最も近い二候補を調べればよい。

入力上限を $M$ として時間 $O(M\log M)$、空間 $O(1)$。
