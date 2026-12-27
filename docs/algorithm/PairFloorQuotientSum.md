---
title: 全ての異なる添字対について大きい値を小さい値で割った整数商の総和を求める
documentation_of: ../../daily/algorithm/PairFloorQuotientSum.hpp
---

正整数の列 $A$ が与えられる。相異なる添字の無順序対ごとに大きい値を小さい値で割り、小数点以下を切り捨てる。 得られた商の総和を求める。

## API

`pair_floor_quotient_sum(a)`。要素は正で100万以下、要素数100万以下。空列は0。

~~~cpp
#include "daily/algorithm/PairFloorQuotientSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{2,2,5}; assert(pair_floor_quotient_sum(a)==5);
}
~~~

## 正当性と計算量

小さい値 $d$ を固定する。商 $k$ となる大きい値の区間 $[kd,(k+1)d)$ の個数を度数の累積和で数え、$d$ の出現数と $k$ を掛ける。同値対だけは異なる添字を2つ選ぶ組合せとして別計上する。

最大値 $V$、個数 $N$ として時間 $O(N+V\log(V+2))$、空間 $O(V)$。
